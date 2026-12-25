#include <string.h>
#include "session.h"

int is_usable_account(const Account *account)
{
    return account->status == STATUS_ACTIVE && !account->created_this_session;
}

int is_account_owner(const Session *session, const Account *account,
                     const char *admin_owner)
{
    const char *name = session->is_admin ? admin_owner : session->owner;

    return name != NULL && strcmp(account->owner, name) == 0;
}

int session_login(Session *session, const Bank *bank,
                  int is_admin, const char *owner)
{
    if (session->logged_in)
        return 0;

    if (is_admin)
    {
        memset(session, 0, sizeof(*session));
        session->logged_in = 1;
        session->is_admin = 1;
        return 1;
    }

    if (owner == NULL)
        return 0;

    for (int i = 0; i < bank->account_count; i++)
    {
        const Account *account = &bank->accounts[i];

        if (strcmp(account->owner, owner) == 0 && is_usable_account(account))
        {
            memset(session, 0, sizeof(*session));
            session->logged_in = 1;
            strcpy(session->owner, account->owner);
            return 1;
        }
    }

    return 0;
}

int session_logout(Session *session)
{
    if (!session->logged_in)
        return 0;

    memset(session, 0, sizeof(*session));

    return 1;
}

int can_use_account(const Session *session, const Account *account,
                    const char *owner)
{
    if (!session->logged_in || account == NULL || !is_usable_account(account))
        return 0;

    return is_account_owner(session, account, owner);
}
