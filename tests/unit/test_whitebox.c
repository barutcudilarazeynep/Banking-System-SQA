/* White-box tests: paths, conditions and loop counts used in docs/WHITE_BOX.md */
#include <string.h>
#include "account.h"
#include "session.h"
#include "transaction.h"
#include "test_util.h"

static Bank bank;
static Session s;

static void add(const char *id, const char *owner)
{
    Account *a = &bank.accounts[bank.account_count++];

    memset(a, 0, sizeof(*a));
    strcpy(a->id, id);
    strcpy(a->owner, owner);
    a->balance = 100000;
}

/* accounts: how many of the sample accounts exist */
static void reset(int accounts)
{
    static const char *ids[] = { "00001", "00002", "00003" };
    static const char *owners[] = { "Ahmet", "Mehmet", "Ayse" };

    bank.account_count = 0;
    bank.history_count = 0;
    for (int i = 0; i < accounts; i++)
        add(ids[i], owners[i]);
    memset(&s, 0, sizeof(s));
}

static void standard(void)
{
    reset(3);
    s.logged_in = 1;
    strcpy(s.owner, "Ahmet");
}

static TxStatus withdraw(const char *id, long amount)
{
    return do_withdrawal(&bank, &s, NULL, id, amount);
}

int main(void)
{
    /* session_login: paths and compound condition */
    reset(3); s.logged_in = 1;
    CHECK("WB-L01", session_login(&s, &bank, 1, NULL), 0);
    reset(3);
    CHECK("WB-L02", session_login(&s, &bank, 1, NULL), 1);
    reset(3);
    CHECK("WB-L03", session_login(&s, &bank, 0, NULL), 0);
    reset(0);
    CHECK("WB-L04", session_login(&s, &bank, 0, "Ahmet"), 0);      /* loop: 0 */
    reset(1);
    CHECK("WB-L05", session_login(&s, &bank, 0, "Ahmet"), 1);      /* loop: 1 */
    reset(2);
    CHECK("WB-L06", session_login(&s, &bank, 0, "Mehmet"), 1);     /* loop: 2 */
    reset(3);
    CHECK("WB-L07", session_login(&s, &bank, 0, "Nobody"), 0);     /* loop: many */
    reset(3); bank.accounts[0].status = STATUS_DISABLED;
    CHECK("WB-L08", session_login(&s, &bank, 0, "Ahmet"), 0);
    reset(3); bank.accounts[0].created_this_session = 1;
    CHECK("WB-L09", session_login(&s, &bank, 0, "Ahmet"), 0);

    /* find_account loop: 0, 1, 2 and many iterations */
    reset(0);
    CHECK("WB-F00", find_account(&bank, "00001") == NULL, 1);
    reset(3);
    CHECK("WB-F01", find_account(&bank, "00001") == &bank.accounts[0], 1);
    CHECK("WB-F02", find_account(&bank, "00002") == &bank.accounts[1], 1);
    CHECK("WB-F03", find_account(&bank, "00003") == &bank.accounts[2], 1);

    /* do_withdrawal: one test per path */
    standard(); s.logged_in = 0;
    CHECK("WB-W01", withdraw("00001", 100), TX_NOT_LOGGED_IN);
    standard();
    CHECK("WB-W02", withdraw("00001", 0), TX_BAD_AMOUNT);
    standard(); bank.history_count = MAX_HISTORY;
    CHECK("WB-W03", withdraw("00001", 100), TX_HISTORY_FULL);
    standard();
    CHECK("WB-W04", withdraw("99999", 100), TX_NOT_FOUND);
    standard();
    CHECK("WB-W05", withdraw("00002", 100), TX_NOT_OWNER);
    standard(); bank.accounts[0].created_this_session = 1;
    CHECK("WB-W06", withdraw("00001", 100), TX_NEW_ACCOUNT);
    standard(); bank.accounts[0].status = STATUS_DISABLED;
    CHECK("WB-W07", withdraw("00001", 100), TX_DISABLED);
    standard(); bank.accounts[0].transaction_count = MAX_TX_COUNT;
    CHECK("WB-W08", withdraw("00001", 100), TX_COUNT_MAX);
    standard();
    CHECK("WB-W09", withdraw("00001", LIMIT_WITHDRAWAL + 1), TX_LIMIT);
    standard(); bank.accounts[0].balance = 100;
    CHECK("WB-W10", withdraw("00001", 100), TX_INSUFFICIENT);
    standard();
    CHECK("WB-W11", withdraw("00001", 100), TX_OK);
    CHECK("WB-W12", s.withdrawn, 100);

    /* over_limit: administrator, so the second condition is skipped */
    reset(3); s.logged_in = 1; s.is_admin = 1;
    CHECK("WB-W13", do_withdrawal(&bank, &s, "Ahmet", "00001", LIMIT_WITHDRAWAL + 1), TX_OK);
    CHECK("WB-W14", s.withdrawn, 0);

    /* company_index loop: found at 1st, 2nd, 3rd code and not found */
    standard();
    CHECK("WB-C01", do_paybill(&bank, &s, NULL, "00001", "EC", 100), TX_OK);
    CHECK("WB-C02", do_paybill(&bank, &s, NULL, "00001", "CQ", 100), TX_OK);
    CHECK("WB-C03", do_paybill(&bank, &s, NULL, "00001", "FI", 100), TX_OK);
    CHECK("WB-C04", do_paybill(&bank, &s, NULL, "00001", "XX", 100), TX_BAD_COMPANY);

    /* can_use_account: each condition of the guard */
    standard(); s.logged_in = 0;
    CHECK("WB-U01", can_use_account(&s, &bank.accounts[0], NULL), 0);
    standard();
    CHECK("WB-U02", can_use_account(&s, NULL, NULL), 0);
    standard(); bank.accounts[0].status = STATUS_DISABLED;
    CHECK("WB-U03", can_use_account(&s, &bank.accounts[0], NULL), 0);
    standard();
    CHECK("WB-U04", can_use_account(&s, &bank.accounts[0], NULL), 1);

    return SUMMARY();
}
