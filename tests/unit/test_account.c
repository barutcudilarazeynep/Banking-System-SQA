#include <stdio.h>
#include <string.h>
#include "account.h"
#include "session.h"
#include "validation.h"
#include "test_util.h"

static Bank bank;
static Session session;

/* Same starting state for every test group */
static void reset(int admin)
{
    static const Account sample[] = {
        {"00001", "Ahmet", STATUS_ACTIVE, 150000, PLAN_SP, 0, 0, 0},
        {"00002", "Mehmet", STATUS_ACTIVE, 30000, PLAN_NP, 0, 0, 0},
        {"00003", "Ayse", STATUS_DISABLED, 5000, PLAN_SP, 0, 0, 0}
    };

    memcpy(bank.accounts, sample, sizeof(sample));
    bank.account_count = 3;
    bank.history_count = 0;
    memset(&session, 0, sizeof(session));

    if (admin)
        session_login(&session, &bank, 1, NULL);
}

static Result create(const char *id, const char *owner, long balance)
{
    return create_account(&bank, &session, id, owner, balance);
}

int main(void)
{
    long v = -1;

    /* GR-01 account number */
    CHECK("TC-ID01", is_valid_account_id("00001"), 1);
    CHECK("TC-ID02", is_valid_account_id("99999"), 1);
    CHECK("TC-ID03", is_valid_account_id("00000"), 0);
    CHECK("TC-ID04", is_valid_account_id("1234"), 0);
    CHECK("TC-ID05", is_valid_account_id("123456"), 0);
    CHECK("TC-ID06", is_valid_account_id("12X45"), 0);

    /* GR-01 owner name */
    CHECK("TC-N01", is_valid_name(""), 0);
    CHECK("TC-N02", is_valid_name("A"), 1);
    CHECK("TC-N03", is_valid_name("abcdefghijklmnopqrst"), 1);   /* 20 */
    CHECK("TC-N04", is_valid_name("abcdefghijklmnopqrstu"), 0); /* 21 */
    CHECK("TC-N05", is_valid_name("   "), 0);
    CHECK("TC-N06", is_valid_name("Ali Can"), 1);
    CHECK("TC-N07", is_valid_name("Ali,Can"), 0);
    CHECK("TC-N08", is_valid_name("Ali\"Can"), 0);
    CHECK("TC-N09", is_valid_name("Ali\nCan"), 0);
    /* Regression: broken UTF-8 was accepted and the saved file could not be loaded */
    CHECK("TC-N10", is_valid_name("\x80"), 0);
    CHECK("TC-N11", is_valid_name("Ay\x9F" "e"), 0);          /* Windows code page byte */
    CHECK("TC-N12", is_valid_name("Ali\xC5"), 0);             /* cut character */
    CHECK("TC-N13", is_valid_name("Ay\xC5\x9F" "e \xC3\x87" "elik"), 1);

    /* GR-02 money */
    CHECK("TC-AMT01", parse_amount("0", &v) && v == 0, 1);
    CHECK("TC-AMT02", parse_amount("12", &v) && v == 1200, 1);
    CHECK("TC-AMT03", parse_amount("12.5", &v) && v == 1250, 1);
    CHECK("TC-AMT04", parse_amount("12.05", &v) && v == 1205, 1);
    CHECK("TC-AMT05", parse_amount("99999.99", &v) && v == MAX_BALANCE, 1);
    CHECK("TC-AMT06", parse_amount("", &v), 0);
    CHECK("TC-AMT07", parse_amount("abc", &v), 0);
    CHECK("TC-AMT08", parse_amount("-1", &v), 0);
    CHECK("TC-AMT09", parse_amount("1.", &v), 0);
    CHECK("TC-AMT10", parse_amount(".5", &v), 0);
    CHECK("TC-AMT11", parse_amount("1.005", &v), 0);
    CHECK("TC-AMT12", parse_amount("1,50", &v), 0);
    CHECK("TC-AMT13", parse_amount("999999999999999999999", &v) && v > MAX_BALANCE, 1);

    /* FR-06 create */
    reset(0);
    CHECK("TC-C01", create("00004", "Ali", 0), ERR_NOT_ADMIN);
    reset(1);
    CHECK("TC-C02", create("00004", "Ali", 0), RESULT_OK);
    CHECK("TC-C03", bank.account_count == 4
          && bank.accounts[3].status == STATUS_ACTIVE
          && bank.accounts[3].plan == PLAN_SP
          && bank.accounts[3].transaction_count == 1, 1);
    CHECK("TC-C04", disable_account(&bank, &session, "00004", "Ali"), ERR_NEW_ACCOUNT);
    CHECK("TC-C05", create("00004", "Veli", 0), ERR_ID_USED);
    CHECK("TC-C06", create("00005", "Ali", MAX_BALANCE), RESULT_OK);
    CHECK("TC-C07", create("00006", "Ali", MAX_BALANCE + 1), ERR_INVALID_BALANCE);
    CHECK("TC-C08", create("00006", "Ali", -1), ERR_INVALID_BALANCE);
    CHECK("TC-C09", create("00000", "Ali", 0), ERR_INVALID_ID);
    CHECK("TC-C10", create("00006", " ", 0), ERR_INVALID_OWNER);
    CHECK("TC-C11", bank.history_count == 2
          && bank.history[0].command == CMD_CREATE, 1);

    /* FR-07 delete */
    reset(1);
    CHECK("TC-DEL01", delete_account(&bank, &session, "00009", "Ali"), ERR_NOT_FOUND);
    CHECK("TC-DEL02", delete_account(&bank, &session, "00001", "ahmet"), ERR_OWNER_MISMATCH);
    CHECK("TC-DEL03", delete_account(&bank, &session, "00001", "Ahmet"), RESULT_OK);
    CHECK("TC-DEL04", find_account(&bank, "00001") == NULL && bank.account_count == 2, 1);
    CHECK("TC-DEL05", create("00001", "Ali", 0), ERR_ID_USED);
    CHECK("TC-DEL06", delete_account(&bank, &session, "00003", "Ayse"), RESULT_OK);

    /* FR-08 disable */
    reset(1);
    CHECK("TC-S01", disable_account(&bank, &session, "00001", "Ahmet"), RESULT_OK);
    CHECK("TC-S02", bank.accounts[0].status == STATUS_DISABLED
          && bank.accounts[0].transaction_count == 1, 1);
    CHECK("TC-S03", disable_account(&bank, &session, "00001", "Ahmet"), ERR_DISABLED);
    CHECK("TC-S04", bank.accounts[0].transaction_count == 1
          && bank.history_count == 1, 1);

    /* FR-09 changeplan */
    reset(1);
    CHECK("TC-PL01", change_plan(&bank, &session, "00001", "Ahmet"), RESULT_OK);
    CHECK("TC-PL02", bank.accounts[0].plan, PLAN_NP);
    CHECK("TC-PL03", change_plan(&bank, &session, "00001", "Ahmet"), ERR_PLAN);
    CHECK("TC-PL04", change_plan(&bank, &session, "00003", "Ayse"), ERR_DISABLED);
    reset(0);
    CHECK("TC-PL05", change_plan(&bank, &session, "00001", "Ahmet"), ERR_NOT_ADMIN);

    /* FR-01 login, FR-10 logout */
    reset(0);
    CHECK("TC-L01", session_login(&session, &bank, 0, "Ayse"), 0);
    CHECK("TC-L02", session_login(&session, &bank, 0, "ahmet"), 0);
    CHECK("TC-L03", session.logged_in, 0);
    CHECK("TC-L04", session_login(&session, &bank, 0, "Ahmet"), 1);
    CHECK("TC-L05", !session_login(&session, &bank, 1, NULL) && !session.is_admin, 1);
    CHECK("TC-L06", can_use_account(&session, &bank.accounts[0], NULL), 1);
    CHECK("TC-L07", can_use_account(&session, &bank.accounts[1], NULL), 0);
    session.withdrawn = 100;
    CHECK("TC-L08", session_logout(&session) && session.withdrawn == 0, 1);
    CHECK("TC-L09", session_logout(&session), 0);

    /* Regression: transaction count limit */
    reset(1);
    bank.accounts[0].transaction_count = MAX_TX_COUNT;
    CHECK("TC-RG10", disable_account(&bank, &session, "00001", "Ahmet"), ERR_COUNT_MAX);
    CHECK("TC-RG11", change_plan(&bank, &session, "00001", "Ahmet"), ERR_COUNT_MAX);
    CHECK("TC-RG12", bank.accounts[0].status == STATUS_ACTIVE && bank.accounts[0].plan == PLAN_SP && bank.history_count == 0, 1);
    CHECK("TC-RG13", delete_account(&bank, &session, "00001", "Ahmet"), RESULT_OK);

    /* Full lists and a standard user */
    reset(1);
    bank.account_count = MAX_ACCOUNTS;
    CHECK("TC-C20", create("00009", "Ali", 0), ERR_FULL);
    reset(1);
    bank.history_count = MAX_HISTORY;
    CHECK("TC-C21", create("00009", "Ali", 0), ERR_HISTORY_FULL);
    CHECK("TC-C22", delete_account(&bank, &session, "00001", "Ahmet"), ERR_HISTORY_FULL);
    reset(0);
    session_login(&session, &bank, 0, "Ahmet");
    CHECK("TC-C23", create("00009", "Ali", 0), ERR_NOT_ADMIN);
    CHECK("TC-C24", delete_account(&bank, &session, "00001", "Ahmet"), ERR_NOT_ADMIN);
    reset(1);
    delete_account(&bank, &session, "00002", "Mehmet");
    CHECK("TC-C25", create("00009", "Ali", 0), RESULT_OK);

    return SUMMARY();
}
