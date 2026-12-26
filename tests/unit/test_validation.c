#include <string.h>
#include "validation.h"
#include "test_util.h"


static long amt(const char *s) { long k = -1; return parse_amount(s, &k) ? k : -1; }

int main(void)
{
    char overflow[200];
    long k = 777;

    CHECK("V01", is_valid_account_id("00001"), 1);
    CHECK("V02", is_valid_account_id("99999"), 1);
    CHECK("V03", is_valid_account_id("00000"), 0);
    CHECK("V04", is_valid_account_id("1234"), 0);
    CHECK("V05", is_valid_account_id("123456"), 0);
    CHECK("V06", is_valid_account_id("12X45"), 0);
    CHECK("V07", is_valid_account_id(""), 0);
    CHECK("V08", is_valid_account_id(NULL), 0);

    CHECK("V10", is_valid_name("A"), 1);
    CHECK("V11", is_valid_name("abcdefghijklmnopqrst"), 1);
    CHECK("V12", is_valid_name("abcdefghijklmnopqrstu"), 0);
    CHECK("V13", is_valid_name(""), 0);
    CHECK("V14", is_valid_name("   "), 0);
    CHECK("V15", is_valid_name("Ali Can"), 1);
    CHECK("V16", is_valid_name("Ali,Can"), 0);
    CHECK("V17", is_valid_name("Ali\"Can"), 0);
    CHECK("V18", is_valid_name("Ali\n"), 0);
    CHECK("V19", is_valid_name("Ali\r"), 0);
    CHECK("V20", is_valid_name("Ay\xC5\x9F" "e"), 1);
    CHECK("V21", is_valid_name(NULL), 0);
    memset(overflow, '\x80', sizeof overflow);       
    overflow[0] = 'a';
    overflow[sizeof overflow - 1] = '\0';
    CHECK("V22", is_valid_name(overflow), 0);
    CHECK("V23", is_valid_name("Al"), 1);                            

    /* Regression: broken UTF-8 must be rejected, Turkish letters accepted */
    CHECK("V24", is_valid_name("\x80"), 0);
    CHECK("V25", is_valid_name("Ali\xC5"), 0);
    CHECK("V26", is_valid_name("Ay\x9F" "e"), 0);
    CHECK("V27", is_valid_name("\xC0\xAF"), 0);
    CHECK("V28", is_valid_name("\xE0\x80\x80"), 0);
    CHECK("V29", is_valid_name("\xED\xA0\x80"), 0);
    CHECK("V90", is_valid_name("\xF4\x90\x80\x80"), 0);
    CHECK("V91", is_valid_name("\xF0\x80\x80\x80"), 0);
    CHECK("V92", is_valid_name("\xC3\xA7\xC4\x9F\xC4\xB1\xC3\xB6\xC5\x9F\xC3\xBC\xC3\x87\xC4\x9E\xC4\xB0\xC3\x96\xC5\x9E\xC3\x9C"), 1);
    CHECK("V93", is_valid_name("\xE2\x82\xAC"), 1);
    CHECK("V94", is_valid_name("\xF0\x9F\x98\x80"), 1);

    CHECK("V95", is_valid_name("\xF5\x80\x80\x80"), 0);

    CHECK("V30", amt("0"), 0);
    CHECK("V31", amt("0.01"), 1);
    CHECK("V32", amt("12.5"), 1250);
    CHECK("V33", amt("99999.98"), 9999998);
    CHECK("V34", amt("99999.99"), 9999999);
    CHECK("V35", amt("100000.00"), 10000000);        
    CHECK("V36", amt("999999999999999999999"), 100000000);
    /* Regression: an amount just above the maximum balance must not shrink */
    CHECK("V96", amt("100001.00"), 10000100);
    CHECK("V97", amt("500000"), 50000000);
    CHECK("V37", amt(""), -1);
    CHECK("V38", amt("abc"), -1);
    CHECK("V39", amt("-5"), -1);
    CHECK("V40", amt(".5"), -1);
    CHECK("V41", amt("5."), -1);
    CHECK("V42", amt("5.123"), -1);
    CHECK("V43", amt("5,50"), -1);
    CHECK("V44", amt(NULL), -1);
    CHECK("V45", parse_amount("5", NULL), 0);
    CHECK("V46", (parse_amount("1x", &k), k), 777);  

    CHECK("V50", parse_command("login"), CMD_LOGIN);
    CHECK("V51", parse_command("logout"), CMD_LOGOUT);
    CHECK("V52", parse_command("withdrawal"), CMD_WITHDRAWAL);
    CHECK("V53", parse_command("transfer"), CMD_TRANSFER);
    CHECK("V54", parse_command("paybill"), CMD_PAYBILL);
    CHECK("V55", parse_command("deposit"), CMD_DEPOSIT);
    CHECK("V56", parse_command("create"), CMD_CREATE);
    CHECK("V57", parse_command("delete"), CMD_DELETE);
    CHECK("V58", parse_command("disable"), CMD_DISABLE);
    CHECK("V59", parse_command("changeplan"), CMD_CHANGEPLAN);
    CHECK("V60", parse_command("DEPOSIT"), CMD_INVALID);
    CHECK("V61", parse_command(""), CMD_INVALID);
    CHECK("V62", parse_command(NULL), CMD_INVALID);

    CHECK("V70", is_valid_role("admin"), 1);
    CHECK("V71", is_valid_role("standard"), 1);
    CHECK("V72", is_valid_role("root"), 0);
    CHECK("V73", is_valid_role(NULL), 0);
    CHECK("V80", is_valid_company("EC"), 1);
    CHECK("V81", is_valid_company("CQ"), 1);
    CHECK("V82", is_valid_company("FI"), 1);
    CHECK("V83", is_valid_company("ec"), 0);
    CHECK("V84", is_valid_company("XX"), 0);
    CHECK("V85", is_valid_company(NULL), 0);

    return SUMMARY();
}
