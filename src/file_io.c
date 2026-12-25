#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file_io.h"
#include "validation.h"

#define LINE_LEN 256
#define FIELDS 6
#define ACCOUNT_HEADER "account_id,owner,status,balance,plan,transaction_count"
#define HISTORY_HEADER "command,account_id,target_id,owner,amount,company"


static int read_line(FILE *f, char *line)
{
    int n = 0;
    int c;

    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (c == '\0' || n >= LINE_LEN - 1) {
            return -1;
        }
        line[n++] = (char)c;
    }
    if (ferror(f)) {
        return -1;
    }
    if (c == EOF && n == 0) {
        return 0;
    }
    if (n > 0 && line[n - 1] == '\r') {
        n--;
    }
    line[n] = '\0';
    return 1;
}


static int split(char *line, char *field[])
{
    int count = 1;
    field[0] = line;
    for (char *p = line; *p != '\0'; p++) {
        if (*p == ',') {
            if (count == FIELDS) {
                return 0;
            }
            *p = '\0';
            field[count++] = p + 1;
        }
    }
    return count == FIELDS;
}


/* Digits only, 0 to MAX_TX_COUNT; checked before multiplying, so no overflow */
static int parse_count(const char *text, int *count)
{
    int value = 0;

    if (text[0] == '\0') {
        return 0;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        int digit = text[i] - '0';
        if (digit < 0 || digit > 9 || value > (MAX_TX_COUNT - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *count = value;
    return 1;
}


static int parse_account(char *line, Account *a)
{
    char *f[FIELDS];
    const char *dot;

    if (!split(line, f)) return 0;
    if (!is_valid_account_id(f[0]) || !is_valid_name(f[1])) return 0;
    if (strcmp(f[2], "A") != 0 && strcmp(f[2], "D") != 0) return 0;
    dot = strchr(f[3], '.');
    if (dot == NULL || strlen(dot) != 3) return 0;
    if (!parse_amount(f[3], &a->balance)) return 0;
    if (a->balance > MAX_BALANCE) return 0;
    if (strcmp(f[4], "SP") != 0 && strcmp(f[4], "NP") != 0) return 0;
    if (!parse_count(f[5], &a->transaction_count)) return 0;

    strcpy(a->id, f[0]);
    strcpy(a->owner, f[1]);
    a->status = (f[2][0] == 'A') ? STATUS_ACTIVE : STATUS_DISABLED;
    a->plan = (f[4][0] == 'S') ? PLAN_SP : PLAN_NP;
    a->created_this_session = 0;
    a->deleted = 0;
    return 1;
}

FileResult load_accounts(Bank *bank, const char *path, int *error_line)
{
    static char seen[100000];
    char line[LINE_LEN];
    FileResult result = FILE_OK;
    int status;
    FILE *f;

    if (bank == NULL || path == NULL || error_line == NULL) {
        return FILE_OPEN_ERROR;
    }

    bank->account_count = 0;
    bank->history_count = 0;
    *error_line = 0;
    memset(seen, 0, sizeof seen);

    f = fopen(path, "rb");
    if (f == NULL) {
        return FILE_OPEN_ERROR;
    }
    *error_line = 1;
    if (read_line(f, line) != 1 || strcmp(line, ACCOUNT_HEADER) != 0) {
        result = FILE_BAD_HEADER;
    }
    while (result == FILE_OK && (status = read_line(f, line)) != 0) {
        Account a;
        (*error_line)++;
        if (status < 0 || !parse_account(line, &a)) {
            result = FILE_BAD_RECORD;
        } else if (seen[atoi(a.id)]) {
            result = FILE_DUPLICATE;
        } else if (bank->account_count >= MAX_ACCOUNTS) {
            result = FILE_BAD_RECORD;
        } else {
            seen[atoi(a.id)] = 1;
            bank->accounts[bank->account_count++] = a;
        }
    }
    fclose(f);
    if (result == FILE_OK) {
        *error_line = 0;
    } else {
        bank->account_count = 0;
    }
    return result;
}


static int by_id(const void *a, const void *b)
{
    return strcmp(((const Account *)a)->id, ((const Account *)b)->id);
}

static void write_accounts(FILE *f, Bank *bank)
{
    qsort(bank->accounts, (size_t)bank->account_count, sizeof(Account), by_id);
    fprintf(f, "%s\n", ACCOUNT_HEADER);
    for (int i = 0; i < bank->account_count; i++) {
        const Account *a = &bank->accounts[i];
        if (a->deleted) {
            continue;
        }
        fprintf(f, "%s,%s,%c,%ld.%02ld,%s,%d\n",
                a->id, a->owner,
                a->status == STATUS_ACTIVE ? 'A' : 'D',
                a->balance / 100, a->balance % 100,
                a->plan == PLAN_SP ? "SP" : "NP",
                a->transaction_count);
    }
}

static void write_history(FILE *f, const Bank *bank)
{
    static const char *names[] = {
        "", "login", "logout", "withdrawal", "transfer", "paybill",
        "deposit", "create", "delete", "disable", "changeplan"
    };

    fprintf(f, "%s\n", HISTORY_HEADER);
    for (int i = 0; i < bank->history_count; i++) {
        const Record *r = &bank->history[i];
        CommandType c = r->command;
        int has_amount = (c == CMD_WITHDRAWAL || c == CMD_TRANSFER || c == CMD_PAYBILL ||
                          c == CMD_DEPOSIT || c == CMD_CREATE);


        fprintf(f, "%s,%s,%s,%s,", names[c], r->account_id,
                c == CMD_TRANSFER ? r->target_id : "",
                c == CMD_CREATE ? r->owner : "");
        if (has_amount) {
            fprintf(f, "%ld.%02ld", r->amount / 100, r->amount % 100);
        }
        fprintf(f, ",%s\n", c == CMD_PAYBILL ? r->company : "");
    }
}


static int close_ok(FILE *f)
{
    int failed = ferror(f);
    return fclose(f) == 0 && !failed;
}



static int make_name(char *out, size_t size, const char *path, const char *suffix)
{
    int n;
    if (out == NULL || path == NULL || suffix == NULL) return 0;
    n = snprintf(out, size, "%s%s", path, suffix);
    return n >= 0 && (size_t)n < size;
}

static int move_old_file(const char *path, const char *backup, int *had_old)
{
    if (rename(path, backup) == 0) {
        *had_old = 1;
        return 1;
    }
    if (errno == ENOENT) {
        *had_old = 0;
        return 1;
    }
    return 0;
}

static void restore_file(const char *path, const char *backup, int had_old)
{
    if (had_old) {
        (void)rename(backup, path);
    }
}

FileResult save_files(Bank *bank, const char *accounts_path, const char *history_path)
{
    char tmp_a[512], tmp_h[512], bak_a[512], bak_h[512];
    FILE *fa, *fh;
    int ok_a, ok_h, old_a = 0, old_h = 0;

    if (bank == NULL || accounts_path == NULL || history_path == NULL ||
        accounts_path[0] == '\0' || history_path[0] == '\0' ||
        bank->account_count < 0 || bank->account_count > MAX_ACCOUNTS ||
        bank->history_count < 0 || bank->history_count > MAX_HISTORY) {
        return FILE_WRITE_ERROR;
    }
    if (strcmp(accounts_path, history_path) == 0 ||
        !make_name(tmp_a, sizeof tmp_a, accounts_path, ".tmp") ||
        !make_name(tmp_h, sizeof tmp_h, history_path, ".tmp") ||
        !make_name(bak_a, sizeof bak_a, accounts_path, ".bak") ||
        !make_name(bak_h, sizeof bak_h, history_path, ".bak")) {
        return FILE_WRITE_ERROR;
    }


    for (int i = 0; i < bank->history_count; i++) {
        if (bank->history[i].command < CMD_LOGIN ||
            bank->history[i].command > CMD_CHANGEPLAN) {
            return FILE_WRITE_ERROR;
        }
    }

    fa = fopen(tmp_a, "wb");
    if (fa == NULL) return FILE_WRITE_ERROR;
    fh = fopen(tmp_h, "wb");
    if (fh == NULL) {
        (void)fclose(fa);
        (void)remove(tmp_a);
        return FILE_WRITE_ERROR;
    }

    write_accounts(fa, bank);
    write_history(fh, bank);
    ok_a = close_ok(fa);
    ok_h = close_ok(fh);
    if (!ok_a || !ok_h) {
        (void)remove(tmp_a);
        (void)remove(tmp_h);
        return FILE_WRITE_ERROR;
    }


    if (!move_old_file(accounts_path, bak_a, &old_a)) goto fail;
    if (!move_old_file(history_path, bak_h, &old_h)) {
        restore_file(accounts_path, bak_a, old_a);
        goto fail;
    }

    if (rename(tmp_a, accounts_path) != 0) {
        restore_file(accounts_path, bak_a, old_a);
        restore_file(history_path, bak_h, old_h);
        goto fail;
    }
    if (rename(tmp_h, history_path) != 0) {
        (void)remove(accounts_path);
        restore_file(accounts_path, bak_a, old_a);
        restore_file(history_path, bak_h, old_h);
        goto fail;
    }

    if (old_a) (void)remove(bak_a);
    if (old_h) (void)remove(bak_h);
    return FILE_OK;

fail:
    (void)remove(tmp_a);
    (void)remove(tmp_h);
    return FILE_WRITE_ERROR;
}
