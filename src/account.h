#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "common.h"

typedef enum {
    RESULT_OK,
    ERR_NOT_ADMIN,
    ERR_INVALID_ID,
    ERR_INVALID_OWNER,
    ERR_INVALID_BALANCE,
    ERR_ID_USED,
    ERR_FULL,
    ERR_HISTORY_FULL,
    ERR_NOT_FOUND,
    ERR_OWNER_MISMATCH,
    ERR_NEW_ACCOUNT,
    ERR_DISABLED,
    ERR_PLAN,
    ERR_COUNT_MAX
} Result;

Result create_account(Bank *bank, const Session *session,
                      const char *id, const char *owner, long balance);
Result delete_account(Bank *bank, const Session *session,
                      const char *id, const char *owner);
Result disable_account(Bank *bank, const Session *session,
                       const char *id, const char *owner);
Result change_plan(Bank *bank, const Session *session,
                   const char *id, const char *owner);

#endif
