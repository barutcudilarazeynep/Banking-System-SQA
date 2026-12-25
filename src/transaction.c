#include <string.h>
#include "transaction.h"
#include "session.h"


long calculate_fee(Plan plan)
{
    return plan == PLAN_SP ? FEE_SP : FEE_NP;
}


const char *tx_message(TxStatus status)
{
    switch (status) {
    case TX_OK:            return "Transaction successful.";
    case TX_NOT_LOGGED_IN: return "Error: please login first.";
    case TX_BAD_AMOUNT:    return "Error: amount must be positive.";
    case TX_BAD_COMPANY:   return "Error: unknown company code.";
    case TX_SAME_ACCOUNT:  return "Error: accounts must be different.";
    case TX_NOT_FOUND:     return "Error: account not found.";
    case TX_NOT_OWNER:     return "Error: owner does not match account.";
    case TX_NEW_ACCOUNT:   return "Error: account is usable next session.";
    case TX_DISABLED:      return "Error: account is disabled.";
    case TX_LIMIT:         return "Error: session limit exceeded.";
    case TX_INSUFFICIENT:  return "Error: insufficient funds.";
    case TX_BALANCE_MAX:   return "Error: maximum balance exceeded.";
    case TX_HISTORY_FULL:  return "Error: session history is full.";
    case TX_COUNT_MAX:     return "Error: transaction count limit reached.";
    }
    return "Error: unknown status.";
}


static TxStatus check_usable(const Account *a)
{
    if (a == NULL) return TX_NOT_FOUND;
    if (a->created_this_session) return TX_NEW_ACCOUNT;
    if (a->status != STATUS_ACTIVE) return TX_DISABLED;
    if (a->transaction_count >= MAX_TX_COUNT) return TX_COUNT_MAX;
    return TX_OK;
}


static TxStatus check_initiator(Bank *bank, const Session *s,
                                const char *admin_owner, const char *id,
                                Account **out)
{
    Account *a = find_account(bank, id);

    if (a == NULL) return TX_NOT_FOUND;
    if (!is_account_owner(s, a, admin_owner)) return TX_NOT_OWNER;
    *out = a;
    return check_usable(a);
}


static int over_limit(const Session *s, long used, long amount, long limit)
{

    return !s->is_admin && amount > limit - used;
}


static void record(Bank *bank, CommandType cmd, const char *id,
                   const char *target, const char *company, long amount)
{
    Record *r = &bank->history[bank->history_count++];
    memset(r, 0, sizeof *r);
    r->command = cmd;
    strcpy(r->account_id, id);
    if (target != NULL) strcpy(r->target_id, target);
    if (company != NULL) strcpy(r->company, company);
    r->amount = amount;
}


static TxStatus check_request(const Bank *bank, const Session *s, long amount)
{
    if (!s->logged_in) return TX_NOT_LOGGED_IN;
    if (amount <= 0) return TX_BAD_AMOUNT;
    if (bank->history_count >= MAX_HISTORY) return TX_HISTORY_FULL;
    return TX_OK;
}

TxStatus do_withdrawal(Bank *bank, Session *s, const char *admin_owner,
                       const char *id, long amount)
{
    Account *a = NULL;
    long fee;
    TxStatus st = check_request(bank, s, amount);
    if (st != TX_OK) return st;
    st = check_initiator(bank, s, admin_owner, id, &a);
    if (st != TX_OK) return st;
    if (over_limit(s, s->withdrawn, amount, LIMIT_WITHDRAWAL))
        return TX_LIMIT;
    fee = calculate_fee(a->plan);
    if (amount > a->balance - fee) return TX_INSUFFICIENT;


    a->balance -= amount + fee;
    a->transaction_count++;
    if (!s->is_admin) s->withdrawn += amount;
    record(bank, CMD_WITHDRAWAL, a->id, NULL, NULL, amount);
    return TX_OK;
}

TxStatus do_deposit(Bank *bank, Session *s, const char *admin_owner,
                    const char *id, long amount)
{
    Account *a = NULL;
    long fee;
    TxStatus st = check_request(bank, s, amount);
    if (st != TX_OK) return st;
    st = check_initiator(bank, s, admin_owner, id, &a);
    if (st != TX_OK) return st;
    fee = calculate_fee(a->plan);

    if (amount < fee - a->balance) return TX_INSUFFICIENT;

    if (amount > MAX_BALANCE - a->balance + fee) return TX_BALANCE_MAX;

    a->balance += amount - fee;
    a->transaction_count++;
    record(bank, CMD_DEPOSIT, a->id, NULL, NULL, amount);
    return TX_OK;
}

TxStatus do_transfer(Bank *bank, Session *s, const char *admin_owner,
                     const char *source_id, const char *target_id, long amount)
{
    Account *src = NULL, *dst;
    long fee;
    TxStatus st = check_request(bank, s, amount);
    if (st != TX_OK) return st;
    if (strcmp(source_id, target_id) == 0) return TX_SAME_ACCOUNT;
    st = check_initiator(bank, s, admin_owner, source_id, &src);
    if (st != TX_OK) return st;
    dst = find_account(bank, target_id);
    st = check_usable(dst);
    if (st != TX_OK) return st;
    if (over_limit(s, s->transferred, amount, LIMIT_TRANSFER))
        return TX_LIMIT;
    fee = calculate_fee(src->plan);
    if (amount > src->balance - fee) return TX_INSUFFICIENT;
    if (amount > MAX_BALANCE - dst->balance) return TX_BALANCE_MAX;


    src->balance -= amount + fee;
    dst->balance += amount;
    src->transaction_count++;
    dst->transaction_count++;
    if (!s->is_admin) s->transferred += amount;
    record(bank, CMD_TRANSFER, src->id, dst->id, NULL, amount);
    return TX_OK;
}


static int company_index(const char *company)
{
    static const char *codes[] = { "EC", "CQ", "FI" };
    for (int i = 0; i < 3; i++)
        if (strcmp(company, codes[i]) == 0) return i;
    return -1;
}

TxStatus do_paybill(Bank *bank, Session *s, const char *admin_owner,
                    const char *id, const char *company, long amount)
{
    Account *a = NULL;
    long fee;
    int c;
    TxStatus st = check_request(bank, s, amount);
    if (st != TX_OK) return st;
    c = company_index(company);
    if (c < 0) return TX_BAD_COMPANY;
    st = check_initiator(bank, s, admin_owner, id, &a);
    if (st != TX_OK) return st;
    if (over_limit(s, s->paid[c], amount, LIMIT_PAYBILL))
        return TX_LIMIT;
    fee = calculate_fee(a->plan);
    if (amount > a->balance - fee) return TX_INSUFFICIENT;

    a->balance -= amount + fee;
    a->transaction_count++;
    if (!s->is_admin) s->paid[c] += amount;
    record(bank, CMD_PAYBILL, a->id, NULL, company, amount);
    return TX_OK;
}
