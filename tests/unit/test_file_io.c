#include <string.h>
#include "file_io.h"
#include "test_util.h"
#ifdef _WIN32
#include <direct.h>
#define make_dir(p) _mkdir(p)
#define remove_dir(p) _rmdir(p)
#else
#include <sys/stat.h>
#include <unistd.h>
#define make_dir(p) mkdir(p, 0700)
#define remove_dir(p) rmdir(p)
#endif

#define H "account_id,owner,status,balance,plan,transaction_count\n"
static Bank bank;                 
static int line;

static void put(const char *path, const char *data, size_t n)
{
    FILE *f = fopen(path, "wb");
    fwrite(data, 1, n, f);
    fclose(f);
}

static int load(const char *content)
{
    put("t_acc.csv", content, strlen(content));
    return load_accounts(&bank, "t_acc.csv", &line);
}

static int same(const char *path, const char *expected)
{
    char buf[2000];
    FILE *f = fopen(path, "rb");
    if (f == NULL) return 0;
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = '\0';
    return strcmp(buf, expected) == 0;
}

static void add(CommandType c, const char *id, const char *target,
                const char *owner, long amount, const char *company)
{
    Record r = {0};
    r.command = c;
    strcpy(r.account_id, id);
    strcpy(r.target_id, target);
    strcpy(r.owner, owner);
    r.amount = amount;
    strcpy(r.company, company);
    bank.history[bank.history_count++] = r;
}

int main(void)
{
    char longline[400];
    const char nul[] = H "00001,Ali,A,1.00,SP,0\0junk\n";

    remove("t_missing.csv");
    CHECK("F01", load_accounts(&bank, "t_missing.csv", &line), FILE_OPEN_ERROR);
    CHECK("F02", load(""), FILE_BAD_HEADER);
    CHECK("F03", load("id,owner\n"), FILE_BAD_HEADER);
    CHECK("F04", load(H), FILE_OK);
    CHECK("F05", bank.account_count, 0);
    CHECK("F06", load(H "00001,Ali,A,0.00,SP,0\n00002,Veli,D,99999.99,NP,7\n"), FILE_OK);
    CHECK("F07", bank.accounts[1].balance, 9999999);
    CHECK("F08", bank.accounts[1].status, STATUS_DISABLED);
    CHECK("F09", bank.accounts[1].plan, PLAN_NP);
    CHECK("F10", bank.accounts[1].transaction_count, 7);
    CHECK("F11", load("account_id,owner,status,balance,plan,transaction_count\r\n00001,Ali,A,1.00,SP,0\r\n"), FILE_OK);
    CHECK("F12", load(H "00001,Ali,A,1.00,SP,0"), FILE_OK);          
    CHECK("F13", load_accounts(&bank, ".", &line) != FILE_OK, 1);    

    CHECK("F20", load(H "00000,Ali,A,1.00,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F21", load(H "00001, ,A,1.00,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F22", load(H "00001,Ali,X,1.00,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F23", load(H "00001,Ali,A,100000.00,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F24", load(H "00001,Ali,A,1.0,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F25", load(H "00001,Ali,A,1,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F26", load(H "00001,Ali,A,abc,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F27", load(H "00001,Ali,A,ab.cd,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F28", load(H "00001,Ali,A,1.00,XX,0\n"), FILE_BAD_RECORD);
    CHECK("F29", load(H "00001,Ali,A,1.00,SP,-1\n"), FILE_BAD_RECORD);
    CHECK("F30", load(H "00001,Ali,A,1.00,SP,\n"), FILE_BAD_RECORD);
    CHECK("F31", load(H "00001,Ali,A,1.00,SP,1000000000\n"), FILE_BAD_RECORD);
    CHECK("F32", load(H "00001,Ali,A,1.00,SP\n"), FILE_BAD_RECORD);
    CHECK("F33", load(H "00001,Ali,A,1.00,SP,0,x\n"), FILE_BAD_RECORD);
    CHECK("F34", load(H "\n"), FILE_BAD_RECORD);
    CHECK("F35", load(H "00001,Ali,A,1.00,SP,0\n00001,Veli,A,1.00,SP,0\n"), FILE_DUPLICATE);
    CHECK("F36", line, 3);
    CHECK("F37", bank.account_count, 0);                             
    memset(longline, 'a', sizeof longline);
    memcpy(longline, H, strlen(H));
    longline[sizeof longline - 1] = '\0';
    CHECK("F38", load(longline), FILE_BAD_RECORD);
    put("t_acc.csv", nul, sizeof nul - 1);
    CHECK("F39", load_accounts(&bank, "t_acc.csv", &line), FILE_BAD_RECORD);

    
    load(H "00003,Ayse,D,50.00,SP,0\n00001,Ahmet,A,1500.00,SP,0\n00002,Mehmet,A,300.00,NP,0\n");
    bank.accounts[1].balance = 114985; bank.accounts[1].transaction_count = 3;
    bank.accounts[2].balance = 40000;  bank.accounts[2].transaction_count = 1;
    add(CMD_WITHDRAWAL, "00001", "", "", 20000, "");
    add(CMD_TRANSFER, "00001", "00002", "", 10000, "");
    add(CMD_PAYBILL, "00001", "", "", 5000, "EC");
    CHECK("F40", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_OK);
    CHECK("F41", same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n00003,Ayse,D,50.00,SP,0\n"), 1);
    CHECK("F42", same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n"
        "withdrawal,00001,,,200.00,\ntransfer,00001,00002,,100.00,\npaybill,00001,,,50.00,EC\n"), 1);
    CHECK("F43", load_accounts(&bank, "t_acc.csv", &line), FILE_OK); 
    CHECK("F44", bank.accounts[0].balance, 114985);

    
    bank.accounts[2].deleted = 1;
    add(CMD_DEPOSIT, "00001", "", "", 5, "");
    add(CMD_CREATE, "00009", "", "Can", 0, "");
    add(CMD_DELETE, "00003", "", "", 0, "");
    add(CMD_DISABLE, "00002", "", "", 0, "");
    add(CMD_CHANGEPLAN, "00001", "", "", 0, "");
    CHECK("F50", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_OK);
    CHECK("F51", same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n"), 1);
    CHECK("F52", same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n"
        "deposit,00001,,,0.05,\ncreate,00009,,Can,0.00,\ndelete,00003,,,,\ndisable,00002,,,,\nchangeplan,00001,,,,\n"), 1);
    bank.history_count = 0;
    save_files(&bank, "t_acc.csv", "t_trx.csv");
    CHECK("F53", same("t_trx.csv", "command,account_id,target_id,owner,amount,company\n"), 1);

    CHECK("F60", save_files(&bank, "no_dir/a.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    CHECK("F61", save_files(&bank, "t_acc.csv", "no_dir/t.csv"), FILE_WRITE_ERROR);
    CHECK("F63", save_files(&bank, ".", "t_trx.csv"), FILE_WRITE_ERROR);  
    CHECK("F62", same("t_acc.csv", H "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n"), 1);

    /* Regression: UTF-8 names in accounts.csv */
    CHECK("F70", load(H "00001,Ay\x9F" "e,A,1.00,SP,0\n"), FILE_BAD_RECORD);
    CHECK("F71", line, 2);
    CHECK("F72", load(H "00001,Ay\xC5\x9F" "e,A,1.00,SP,0\n"), FILE_OK);
    CHECK("F73", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_OK);
    CHECK("F74", same("t_acc.csv", H "00001,Ay\xC5\x9F" "e,A,1.00,SP,0\n"), 1);

    /* Regression: the largest transaction count can be saved and read again */
    CHECK("F80", load(H "00001,Ali,A,1.00,SP,999999999\n"), FILE_OK);
    CHECK("F81", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_OK);
    CHECK("F82", load_accounts(&bank, "t_acc.csv", &line), FILE_OK);
    CHECK("F83", bank.accounts[0].transaction_count, MAX_TX_COUNT);
    CHECK("F84", load(H "00001,Ali,A,1.00,SP,99999999999999999999\n"), FILE_BAD_RECORD);
    CHECK("F85", load(H "00001,Ali,A,1.00,SP,12a\n"), FILE_BAD_RECORD);

    /* Fault injection: a folder blocks each temporary and backup file */
    load(H "00001,Ali,A,1.00,SP,0\n");
    save_files(&bank, "t_acc.csv", "t_trx.csv");
    bank.accounts[0].balance = 999;
    make_dir("t_acc.csv.tmp");
    CHECK("F90", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    remove_dir("t_acc.csv.tmp");
    make_dir("t_trx.csv.tmp");
    CHECK("F91", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    remove_dir("t_trx.csv.tmp");
    make_dir("t_acc.csv.bak");
    CHECK("F92", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    remove_dir("t_acc.csv.bak");
    make_dir("t_trx.csv.bak");
    CHECK("F93", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    remove_dir("t_trx.csv.bak");
    CHECK("F94", same("t_acc.csv", H "00001,Ali,A,1.00,SP,0\n"), 1);

    /* The largest possible file: every ID from 00001 to 99999 */
    {
        FILE *f = fopen("t_acc.csv", "wb");
        fprintf(f, "%s", H);
        for (int i = 1; i < MAX_ACCOUNTS; i++) fprintf(f, "%05d,Ali,A,1.00,SP,0\n", i);
        fclose(f);
        CHECK("F112", load_accounts(&bank, "t_acc.csv", &line), FILE_OK);
    }

    /* Missing arguments and impossible states */
    CHECK("F95", load_accounts(NULL, "t_acc.csv", &line), FILE_OPEN_ERROR);
    CHECK("F96", load_accounts(&bank, NULL, &line), FILE_OPEN_ERROR);
    CHECK("F97", load_accounts(&bank, "t_acc.csv", NULL), FILE_OPEN_ERROR);
    CHECK("F98", save_files(NULL, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    CHECK("F99", save_files(&bank, NULL, "t_trx.csv"), FILE_WRITE_ERROR);
    CHECK("F100", save_files(&bank, "t_acc.csv", NULL), FILE_WRITE_ERROR);
    CHECK("F101", save_files(&bank, "", "t_trx.csv"), FILE_WRITE_ERROR);
    CHECK("F102", save_files(&bank, "t_acc.csv", ""), FILE_WRITE_ERROR);
    CHECK("F103", save_files(&bank, "t_acc.csv", "t_acc.csv"), FILE_WRITE_ERROR);
    bank.account_count = -1;
    CHECK("F104", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.account_count = MAX_ACCOUNTS + 1;
    CHECK("F105", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.account_count = 0;
    bank.history_count = -1;
    CHECK("F106", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.history_count = MAX_HISTORY + 1;
    CHECK("F107", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.history_count = 1;
    bank.history[0].command = CMD_INVALID;
    CHECK("F108", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.history[0].command = (CommandType)99;
    CHECK("F109", save_files(&bank, "t_acc.csv", "t_trx.csv"), FILE_WRITE_ERROR);
    bank.history_count = 0;
    memset(longline, 'p', sizeof longline);
    longline[sizeof longline - 1] = '\0';
    char longpath[600];
    memset(longpath, 'p', sizeof longpath);
    longpath[sizeof longpath - 1] = '\0';
    CHECK("F110", save_files(&bank, longpath, "t_trx.csv"), FILE_WRITE_ERROR);
    CHECK("F111", save_files(&bank, "t_acc.csv", longpath), FILE_WRITE_ERROR);

    /* First save: neither file exists yet */
    remove("t_new_a.csv");
    remove("t_new_h.csv");
    load(H "00001,Ali,A,1.00,SP,0\n");
    CHECK("F113", save_files(&bank, "t_new_a.csv", "t_new_h.csv"), FILE_OK);
    CHECK("F114", same("t_new_a.csv", H "00001,Ali,A,1.00,SP,0\n"), 1);
    remove("t_new_a.csv");
    remove("t_new_h.csv");

    remove("t_acc.csv");
    remove("t_trx.csv");
    return SUMMARY();
}
