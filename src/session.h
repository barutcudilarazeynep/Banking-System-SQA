#ifndef SESSION_H
#define SESSION_H

#include "common.h"

int session_login(Session *session, const Bank *bank,
                  int is_admin, const char *owner);
int session_logout(Session *session);

int is_usable_account(const Account *account);

int is_account_owner(const Session *session, const Account *account,
                     const char *admin_owner);

int can_use_account(const Session *session, const Account *account,
                    const char *owner);

#endif
