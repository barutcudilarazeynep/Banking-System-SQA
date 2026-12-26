#include <stdio.h>
#include <string.h>
#include "transaction.h"
#include "test_util.h"

static Bank bank, before;        /* before: "hiçbir şey değişmedi mi" kontrolü */
static Session s, s_before;

static void add(const char *id, const char *owner, long bal, Plan plan)
{
    Account *a = &bank.accounts[bank.account_count++];
    strcpy(a->id, id);
    strcpy(a->owner, owner);
    a->balance = bal;
    a->plan = plan;
}

/* Her test temiz veriyle başlar */
static void reset(void)
{
    memset(&bank, 0, sizeof bank);
    memset(&s, 0, sizeof s);
    add("00001", "Ahmet", 150000, PLAN_SP);
    add("00002", "Mehmet", 30000, PLAN_NP);
    add("00003", "Ayse", 5000, PLAN_SP);
    add("00004", "Ahmet", 500000, PLAN_NP);
    bank.accounts[2].status = STATUS_DISABLED;
    s.logged_in = 1;
    strcpy(s.owner, "Ahmet");
}

static void snapshot(void) { before = bank; s_before = s; }
static int unchanged(void)
{
    return memcmp(&bank, &before, sizeof bank) == 0 &&
           memcmp(&s, &s_before, sizeof s) == 0;
}
/* Rejected: correct status AND nothing changed */
#define REJECT(id, call, code) do { snapshot(); TxStatus r_ = (call);          \
    int same_ = unchanged(), ok_ = r_ == (code) && same_;                       \
    ok_ ? passed++ : failed++;                                                  \
    printf("%s | %s | expected=%s (%d), nothing changed | actual=%d, %s | %s\n", \
           id, #call, #code, (int)(code), (int)r_,                              \
           same_ ? "nothing changed" : "STATE CHANGED", ok_ ? "PASS" : "FAIL"); \
} while (0)
#define W(id, amt) do_withdrawal(&bank, &s, NULL, id, amt)
#define D(id, amt) do_deposit(&bank, &s, NULL, id, amt)
#define T(a, b, amt) do_transfer(&bank, &s, NULL, a, b, amt)
#define P(id, c, amt) do_paybill(&bank, &s, NULL, id, c, amt)
#define BAL(i) bank.accounts[i].balance

/* Sabit seed'li basit rastgele sayı üreteci: her bilgisayarda aynı dizi */
static unsigned long seed = 12345;
static long rnd(long n)
{
    seed = (seed * 1103515245UL + 12345UL) & 0x7fffffffUL;
    return (long)((seed >> 8) % (unsigned long)n);
}

int main(void)
{
    /* Ücretler */
    CHECK("TC-F01 SP fee", calculate_fee(PLAN_SP), 5);
    CHECK("TC-F02 NP fee", calculate_fee(PLAN_NP), 10);

    /* PDF 4.3 örneği */
    reset();
    CHECK("TC-E01 withdraw 200", W("00001", 20000), TX_OK);
    REJECT("TC-E02 withdraw 300.01", W("00001", 30001), TX_LIMIT);
    CHECK("TC-E03 transfer 100", T("00001", "00002", 10000), TX_OK);
    CHECK("TC-E04 paybill EC 50", P("00001", "EC", 5000), TX_OK);
    CHECK("TC-E05 final state", BAL(0) == 114985 && BAL(1) == 40000 &&
          bank.accounts[0].transaction_count == 3 &&
          bank.accounts[1].transaction_count == 1 && bank.history_count == 3, 1);

    /* Withdrawal */
    reset(); CHECK("TC-W01 exact limit", W("00001", 50000), TX_OK);
    REJECT("TC-W02 limit+1 cumulative", W("00001", 1), TX_LIMIT);
    REJECT("TC-W03 limit shared by accounts", W("00004", 1), TX_LIMIT);
    reset(); BAL(0) = 50005; CHECK("TC-W04 balance to zero", W("00001", 50000) == TX_OK && BAL(0) == 0, 1);
    reset(); BAL(0) = 50004;
    REJECT("TC-W05 one kurus short", W("00001", 50000), TX_INSUFFICIENT);
    REJECT("TC-W06 zero amount", W("00001", 0), TX_BAD_AMOUNT);
    REJECT("TC-W07 not found", W("99999", 1), TX_NOT_FOUND);
    REJECT("TC-W08 other owner", W("00002", 1), TX_NOT_OWNER);
    strcpy(s.owner, "Ayse");
    REJECT("TC-W09 disabled", W("00003", 1), TX_DISABLED);
    reset(); bank.accounts[0].created_this_session = 1;
    REJECT("TC-W10 new account", W("00001", 1), TX_NEW_ACCOUNT);
    reset(); s.logged_in = 0;
    REJECT("TC-W11 not logged in", W("00001", 1), TX_NOT_LOGGED_IN);

    /* Deposit */
    reset(); CHECK("TC-D01 deposit", D("00001", 10000) == TX_OK && BAL(0) == 159995, 1);
    reset(); BAL(0) = MAX_BALANCE - 95;
    CHECK("TC-D02 reach max", D("00001", 100) == TX_OK && BAL(0) == MAX_BALANCE, 1);
    REJECT("TC-D03 above max", D("00001", 6), TX_BALANCE_MAX);
    reset(); BAL(0) = 0;
    REJECT("TC-D04 fee makes negative", D("00001", 4), TX_INSUFFICIENT);
    CHECK("TC-D05 amount equals fee", D("00001", 5) == TX_OK && BAL(0) == 0, 1);

    /* Transfer */
    reset(); CHECK("TC-T01 exact limit", T("00004", "00002", 100000) == TX_OK &&
          BAL(3) == 399990 && BAL(1) == 130000, 1);
    REJECT("TC-T02 above limit", T("00001", "00002", 1), TX_LIMIT);
    reset();
    REJECT("TC-T03 same account", T("00001", "00001", 1), TX_SAME_ACCOUNT);
    REJECT("TC-T04 target missing", T("00001", "99999", 1), TX_NOT_FOUND);
    REJECT("TC-T05 target disabled", T("00001", "00003", 1), TX_DISABLED);
    bank.accounts[1].created_this_session = 1;
    REJECT("TC-T06 target new", T("00001", "00002", 1), TX_NEW_ACCOUNT);
    reset(); BAL(1) = MAX_BALANCE;
    REJECT("TC-T07 target max", T("00001", "00002", 1), TX_BALANCE_MAX);
    reset(); BAL(0) = 100;
    REJECT("TC-T08 insufficient", T("00001", "00002", 96), TX_INSUFFICIENT);

    /* Paybill */
    reset(); CHECK("TC-P01 exact limit", P("00004", "EC", 200000), TX_OK);
    REJECT("TC-P02 above limit", P("00004", "EC", 1), TX_LIMIT);
    CHECK("TC-P03 other company", P("00004", "CQ", 1), TX_OK);
    CHECK("TC-P04 third company", P("00004", "FI", 1), TX_OK);
    REJECT("TC-P05 bad company", P("00004", "XX", 1), TX_BAD_COMPANY);
    REJECT("TC-P06 lowercase", P("00004", "ec", 1), TX_BAD_COMPANY);
    reset(); BAL(0) = 100;
    REJECT("TC-P07 insufficient", P("00001", "EC", 96), TX_INSUFFICIENT);

    /* Admin */
    reset(); s.is_admin = 1; s.owner[0] = '\0';
    CHECK("TC-A01 admin exempt", do_withdrawal(&bank, &s, "Ahmet", "00004", 60000)
          == TX_OK && BAL(3) == 439990 && s.withdrawn == 0, 1);
    REJECT("TC-A02 admin wrong name",
           do_withdrawal(&bank, &s, "ahmet", "00004", 1), TX_NOT_OWNER);

    /* Geçmiş kaydı, dolu geçmiş ve mesajlar */
    reset();
    CHECK("TC-H01 history fields", T("00001", "00002", 100) == TX_OK &&
          bank.history[0].command == CMD_TRANSFER &&
          strcmp(bank.history[0].account_id, "00001") == 0 &&
          strcmp(bank.history[0].target_id, "00002") == 0 &&
          bank.history[0].amount == 100 && bank.history[0].owner[0] == '\0', 1);
    bank.history_count = MAX_HISTORY;
    REJECT("TC-H02 history full", W("00001", 1), TX_HISTORY_FULL);
    int msg_ok = 1;
    for (int i = TX_OK; i <= TX_HISTORY_FULL; i++)
        if (strcmp(tx_message((TxStatus)i), "Error: unknown status.") == 0) msg_ok = 0;
    CHECK("TC-M01 every status has message", msg_ok, 1);
    CHECK("TC-M02 unknown status", strcmp(tx_message((TxStatus)99), "Error: unknown status."), 0);

    /* Eksik karar dalları */
    reset(); s.is_admin = 1;
    REJECT("TC-A03 admin no name", W("00001", 1), TX_NOT_OWNER);
    CHECK("TC-A04 admin transfer", do_transfer(&bank, &s, "Ahmet", "00004",
          "00002", 150000) == TX_OK && s.transferred == 0, 1);
    CHECK("TC-A05 admin paybill", do_paybill(&bank, &s, "Ahmet", "00004",
          "EC", 250000) == TX_OK && s.paid[0] == 0, 1);
    reset();
    REJECT("TC-D06 deposit zero", D("00001", 0), TX_BAD_AMOUNT);
    REJECT("TC-T09 transfer zero", T("00001", "00002", 0), TX_BAD_AMOUNT);
    REJECT("TC-P08 paybill zero", P("00001", "EC", 0), TX_BAD_AMOUNT);

    /* Rastgele test: her adımda değişmez kurallar kontrol edilir */
    reset();
    int bad = 0;
    const char *ids[] = { "00001", "00002", "00003", "00004", "99999" };
    const char *codes[] = { "EC", "CQ", "FI", "XX" };
    for (int i = 0; i < 1000; i++) {
        const char *a = ids[rnd(5)], *b = ids[rnd(5)];
        long amt = rnd(60000) - 100, total = 0, total_before = 0;
        int op = (int)rnd(4);
        TxStatus r;
        snapshot();
        for (int k = 0; k < 4; k++) total_before += BAL(k);
        if (op == 0) r = W(a, amt);
        else if (op == 1) r = D(a, amt);
        else if (op == 2) r = T(a, b, amt);
        else r = P(a, codes[rnd(4)], amt);
        for (int k = 0; k < 4; k++) {
            total += BAL(k);
            if (BAL(k) < 0 || BAL(k) > MAX_BALANCE) bad++;
        }
        if (r != TX_OK && !unchanged()) bad++;
        if (r == TX_OK && op == 2 && total_before - total != 5 &&
            total_before - total != 10) bad++;   /* transferde sadece ücret azalır */
        if (s.withdrawn > LIMIT_WITHDRAWAL || s.transferred > LIMIT_TRANSFER) bad++;
    }
    CHECK("TC-R01 1000 random ops, seed 12345", bad, 0);

    /* A standard user has no session limit for deposits (GR-04) */
    reset();
    CHECK("TC-D07 large deposit", D("00001", 5000000) == TX_OK && BAL(0) == 5149995, 1);

    /* Error priority: the request breaks two rules, the first check wins (GR-06) */
    reset(); s.logged_in = 0;
    REJECT("TC-PR01 login before amount", W("00001", 0), TX_NOT_LOGGED_IN);
    reset();
    REJECT("TC-PR02 amount before account", W("99999", 0), TX_BAD_AMOUNT);
    REJECT("TC-PR03 owner before limit", W("00002", 50001), TX_NOT_OWNER);
    strcpy(s.owner, "Ayse");
    REJECT("TC-PR04 status before limit", W("00003", 50001), TX_DISABLED);
    reset(); BAL(0) = 100;
    REJECT("TC-PR05 limit before funds", W("00001", 50001), TX_LIMIT);

    /* Regression: transaction count limit */
    reset(); bank.accounts[0].transaction_count = MAX_TX_COUNT;
    REJECT("TC-RG01 withdrawal at count limit", W("00001", 100), TX_COUNT_MAX);
    REJECT("TC-RG02 deposit at count limit", D("00001", 100), TX_COUNT_MAX);
    reset(); bank.accounts[1].transaction_count = MAX_TX_COUNT;
    REJECT("TC-RG03 transfer target at count limit", T("00001", "00002", 100), TX_COUNT_MAX);
    reset(); bank.accounts[0].transaction_count = MAX_TX_COUNT - 1;
    CHECK("TC-RG04 last allowed transaction", W("00001", 100), TX_OK);

    return SUMMARY();
}
