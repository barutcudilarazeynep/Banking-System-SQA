#ifndef SESSION_H
#define SESSION_H

#include "common.h"

/* Return 1 on success, 0 on failure */
int session_login(Session *session, const Bank *bank,
                  int is_admin, const char *owner);
int session_logout(Session *session);

/* Active and not created in this session (FR-06) */
int is_usable_account(const Account *account);

/* Standard user: own name. Administrator: the owner name that was typed. */
int is_account_owner(const Session *session, const Account *account,
                     const char *admin_owner);

/* May this session take money from the account? */
int can_use_account(const Session *session, const Account *account,
                    const char *owner);

#endif
