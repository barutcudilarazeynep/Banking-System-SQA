#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "account.h"
#include "session.h"
#include "file_io.h"
#include "validation.h"
#include "transaction.h"

#define ACCOUNTS_FILE "accounts.csv"
#define HISTORY_FILE "transactions.csv"

/* Bank is too large for the stack */
static Bank bank;
static Session session;

/* End of input before logout: nothing is saved */
static void end_incomplete(void)
{
    printf("\nSession incomplete. Changes discarded.\n");
    exit(0);
}

/*
 * The Windows console sends letters such as Turkish ones in its own code page,
 * but the CSV files are UTF-8. Returns 0 if the converted line does not fit.
 */
static int to_utf8(char text[], int size)
{
#ifdef _WIN32
    DWORD mode;
    wchar_t wide[256];
    char utf8[768];

    /* Input from a file or pipe is already UTF-8 */
    if (text[0] == '\0' || !GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode))
        return 1;

    if (MultiByteToWideChar(GetConsoleCP(), 0, text, -1, wide, 256) == 0
        || WideCharToMultiByte(CP_UTF8, 0, wide, -1, utf8, sizeof(utf8), NULL, NULL) == 0
        || strlen(utf8) >= (size_t)size)
        return 0;

    strcpy(text, utf8);
#else
    (void)text;
    (void)size;
#endif
    return 1;
}

/* Read one line. Returns 0 if the line is rejected. */
static int read_line(const char *prompt, char text[], int size)
{
    int c;
    int length = 0;
    int bad = 0;

    printf("%s", prompt);
    fflush(stdout);

    while ((c = getchar()) != EOF && c != '\n')
    {
        if (c == '\0' || length >= size - 1)
            bad = 1;
        else
            text[length++] = (char)c;
    }

    if (c == EOF && length == 0 && !bad)
        end_incomplete();

    if (length > 0 && text[length - 1] == '\r')
        length--;

    text[length] = '\0';

    if (!bad && !to_utf8(text, size))
        bad = 1;

    if (bad)
        printf("Invalid input: line too long or unreadable.\n");

    return !bad;
}

static void print_result(Result result)
{
    static const char *messages[] = {
        "Operation successful.", "Admin permission required.",
        "Invalid account ID.", "Invalid owner name.", "Invalid balance.",
        "Account number already used.", "Account list is full.",
        "Session history is full.", "Account not found.",
        "Owner does not match.", "Account created in this session.",
        "Account is disabled.", "Invalid plan change.",
        "Transaction count limit reached."
    };

    printf("%s\n", messages[result]);
}

static void handle_login(void)
{
    char mode[128], owner[128] = "";
    int is_admin;
    int error_line = 0;

    if (session.logged_in)
    {
        printf("Already logged in.\n");
        return;
    }

    if (!read_line("Mode (admin/standard): ", mode, sizeof(mode)))
        return;

    is_admin = strcmp(mode, "admin") == 0;

    if (!is_valid_role(mode))
    {
        printf("Invalid mode.\n");
        return;
    }

    if (!is_admin && !read_line("Owner: ", owner, sizeof(owner)))
        return;

    /* FS-01: stop without changing the files if loading fails */
    if (load_accounts(&bank, ACCOUNTS_FILE, &error_line) != FILE_OK)
    {
        printf("Cannot load %s (line %d). Program stopped.\n",
               ACCOUNTS_FILE, error_line);
        exit(1);
    }

    if (session_login(&session, &bank, is_admin, owner))
        printf("Login successful.\n");
    else
        printf("Login failed.\n");
}

static void handle_admin_command(CommandType command)
{
    char id[128], owner[128], amount[128];
    long balance;
    Result result;

    if (!session.is_admin)
    {
        print_result(ERR_NOT_ADMIN);
        return;
    }

    if (!read_line("Account ID: ", id, sizeof(id))
        || !read_line("Owner: ", owner, sizeof(owner)))
        return;

    if (!is_valid_account_id(id))
    {
        print_result(ERR_INVALID_ID);
        return;
    }

    if (command == CMD_CREATE)
    {
        if (!read_line("Initial balance (TL): ", amount, sizeof(amount)))
            return;

        if (!parse_amount(amount, &balance))
        {
            printf("Invalid amount.\n");
            return;
        }

        result = create_account(&bank, &session, id, owner, balance);
    }
    else if (command == CMD_DELETE)
    {
        result = delete_account(&bank, &session, id, owner);
    }
    else if (command == CMD_DISABLE)
    {
        result = disable_account(&bank, &session, id, owner);
    }
    else
    {
        result = change_plan(&bank, &session, id, owner);
    }

    print_result(result);
}

static void handle_transaction(CommandType command)
{
    char id[128], target[128] = "", owner[128] = "";
    char company[128] = "", text[128];
    const char *admin_owner = NULL;
    long amount;
    TxStatus status;

    if (!read_line("Account ID: ", id, sizeof(id)))
        return;

    if (!is_valid_account_id(id))
    {
        print_result(ERR_INVALID_ID);
        return;
    }

    if (session.is_admin)
    {
        if (!read_line("Owner: ", owner, sizeof(owner)))
            return;
        admin_owner = owner;
    }

    if (command == CMD_TRANSFER)
    {
        if (!read_line("Target account ID: ", target, sizeof(target)))
            return;

        if (!is_valid_account_id(target))
        {
            print_result(ERR_INVALID_ID);
            return;
        }
    }

    if (command == CMD_PAYBILL
        && !read_line("Company code (EC/CQ/FI): ", company, sizeof(company)))
        return;

    if (!read_line("Amount (TL): ", text, sizeof(text)))
        return;

    if (!parse_amount(text, &amount))
    {
        printf("Invalid amount.\n");
        return;
    }

    if (command == CMD_WITHDRAWAL)
        status = do_withdrawal(&bank, &session, admin_owner, id, amount);
    else if (command == CMD_DEPOSIT)
        status = do_deposit(&bank, &session, admin_owner, id, amount);
    else if (command == CMD_TRANSFER)
        status = do_transfer(&bank, &session, admin_owner, id, target, amount);
    else
        status = do_paybill(&bank, &session, admin_owner, id, company, amount);

    printf("%s\n", tx_message(status));
}

int main(void)
{
    char text[128];
    CommandType command;

    printf("--- BANKING SYSTEM ---\n");

    while (1)
    {
        if (!read_line("\nCommand: ", text, sizeof(text)))
            continue;

        command = parse_command(text);

        if (command == CMD_LOGIN)
        {
            handle_login();
            continue;
        }

        if (!session.logged_in)
        {
            printf("Login required.\n");
            continue;
        }

        switch (command)
        {
        case CMD_LOGOUT:
            if (save_files(&bank, ACCOUNTS_FILE, HISTORY_FILE) != FILE_OK)
            {
                printf("Could not save the files.\n");
                return 1;
            }
            session_logout(&session);
            printf("Logout successful.\n");
            return 0;

        case CMD_CREATE:
        case CMD_DELETE:
        case CMD_DISABLE:
        case CMD_CHANGEPLAN:
            handle_admin_command(command);
            break;

        case CMD_WITHDRAWAL:
        case CMD_TRANSFER:
        case CMD_PAYBILL:
        case CMD_DEPOSIT:
            handle_transaction(command);
            break;

        default:
            printf("Invalid command.\n");
        }
    }
}
