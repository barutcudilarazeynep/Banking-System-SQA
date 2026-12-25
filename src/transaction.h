#ifndef TRANSACTION_H          /* çift eklemeye karşı koruma */
#define TRANSACTION_H

#include "common.h"

/* Bir işlemin sonucu: başarılı ya da hangi sebeple reddedildiği */
typedef enum {
    TX_OK,
    TX_NOT_LOGGED_IN,
    TX_BAD_AMOUNT,
    TX_BAD_COMPANY,
    TX_SAME_ACCOUNT,
    TX_NOT_FOUND,
    TX_NOT_OWNER,
    TX_NEW_ACCOUNT,
    TX_DISABLED,
    TX_LIMIT,
    TX_INSUFFICIENT,
    TX_BALANCE_MAX,
    TX_HISTORY_FULL,
    TX_COUNT_MAX
} TxStatus;

long calculate_fee(Plan plan);
const char *tx_message(TxStatus status);

/* admin_owner: yalnızca admin modunda kullanılır, standard modda NULL ver. */
TxStatus do_withdrawal(Bank *bank, Session *s, const char *admin_owner,
                       const char *id, long amount);
TxStatus do_deposit(Bank *bank, Session *s, const char *admin_owner,
                    const char *id, long amount);
TxStatus do_transfer(Bank *bank, Session *s, const char *admin_owner,
                     const char *source_id, const char *target_id, long amount);
TxStatus do_paybill(Bank *bank, Session *s, const char *admin_owner,
                    const char *id, const char *company, long amount);

#endif
