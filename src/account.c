#include <string.h>
#include "account.h"
#include "session.h"
#include "validation.h"

Account *find_account(Bank *bank, const char *id)
{
    for (int i = 0; i < bank->account_count; i++)
    {
        if (strcmp(bank->accounts[i].id, id) == 0)
            return &bank->accounts[i];
    }

    return NULL;
}

/* A deleted number cannot be used again in this session (FR-07) */
static int was_deleted(const Bank *bank, const char *id)
{
    for (int i = 0; i < bank->history_count; i++)
    {
        if (bank->history[i].command == CMD_DELETE
            && strcmp(bank->history[i].account_id, id) == 0)
            return 1;
    }

    return 0;
}

/* Caller must check that the history is not full */
static void add_record(Bank *bank, CommandType command, const char *id,
                       const char *owner, long amount)
{
    Record *record = &bank->history[bank->history_count++];

    memset(record, 0, sizeof(*record));
    record->command = command;
    strcpy(record->account_id, id);
    strcpy(record->owner, owner);
    record->amount = amount;
}

Result create_account(Bank *bank, const Session *session,
                      const char *id, const char *owner, long balance)
{
    Account *account;

    if (!session->logged_in || !session->is_admin)
        return ERR_NOT_ADMIN;
    if (!is_valid_account_id(id))
        return ERR_INVALID_ID;
    if (!is_valid_name(owner))
        return ERR_INVALID_OWNER;
    if (balance < 0 || balance > MAX_BALANCE)
        return ERR_INVALID_BALANCE;
    if (find_account(bank, id) != NULL || was_deleted(bank, id))
        return ERR_ID_USED;
    if (bank->account_count >= MAX_ACCOUNTS)
        return ERR_FULL;
    if (bank->history_count >= MAX_HISTORY)
        return ERR_HISTORY_FULL;

    account = &bank->accounts[bank->account_count++];

    memset(account, 0, sizeof(*account));
    strcpy(account->id, id);
    strcpy(account->owner, owner);
    account->status = STATUS_ACTIVE;
    account->balance = balance;
    account->plan = PLAN_SP;
    account->transaction_count = 1;
    account->created_this_session = 1;

    add_record(bank, CMD_CREATE, id, owner, balance);

    return RESULT_OK;
}

/* Common checks for delete, disable and changeplan */
static Result check_admin_account(Bank *bank, const Session *session,
                                  const char *id, const char *owner,
                                  Account **found)
{
    Account *account;

    if (!session->logged_in || !session->is_admin)
        return ERR_NOT_ADMIN;

    account = find_account(bank, id);

    if (account == NULL)
        return ERR_NOT_FOUND;
    if (!is_account_owner(session, account, owner))
        return ERR_OWNER_MISMATCH;
    if (account->created_this_session)
        return ERR_NEW_ACCOUNT;
    if (bank->history_count >= MAX_HISTORY)
        return ERR_HISTORY_FULL;

    *found = account;

    return RESULT_OK;
}

Result delete_account(Bank *bank, const Session *session,
                      const char *id, const char *owner)
{
    Account *account;
    Result result = check_admin_account(bank, session, id, owner, &account);
    int index;

    if (result != RESULT_OK)
        return result;

    add_record(bank, CMD_DELETE, id, "", 0);

    /* Remove from the list; earlier Account pointers become invalid */
    index = (int)(account - bank->accounts);
    memmove(account, account + 1,
            (size_t)(bank->account_count - index - 1) * sizeof(Account));
    bank->account_count--;

    return RESULT_OK;
}

Result disable_account(Bank *bank, const Session *session,
                       const char *id, const char *owner)
{
    Account *account;
    Result result = check_admin_account(bank, session, id, owner, &account);

    if (result != RESULT_OK)
        return result;
    if (account->status != STATUS_ACTIVE)
        return ERR_DISABLED;
    if (account->transaction_count >= MAX_TX_COUNT)
        return ERR_COUNT_MAX;

    account->status = STATUS_DISABLED;
    account->transaction_count++;
    add_record(bank, CMD_DISABLE, id, "", 0);

    return RESULT_OK;
}

Result change_plan(Bank *bank, const Session *session,
                   const char *id, const char *owner)
{
    Account *account;
    Result result = check_admin_account(bank, session, id, owner, &account);

    if (result != RESULT_OK)
        return result;
    if (account->status != STATUS_ACTIVE)
        return ERR_DISABLED;
    if (account->plan != PLAN_SP)
        return ERR_PLAN;
    if (account->transaction_count >= MAX_TX_COUNT)
        return ERR_COUNT_MAX;

    account->plan = PLAN_NP;
    account->transaction_count++;
    add_record(bank, CMD_CHANGEPLAN, id, "", 0);

    return RESULT_OK;
}
