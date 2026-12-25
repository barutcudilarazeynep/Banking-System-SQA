#include <ctype.h>
#include <string.h>
#include "validation.h"


int is_valid_account_id(const char *text)
{
    if (text == NULL) {
        return 0;
    }
    if (strlen(text) != 5) {
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
    }
    if (strcmp(text, "00000") == 0) {
        return 0;
    }
    return 1;
}


/*
 * Number of characters in a UTF-8 text, or -1 if the bytes are not valid UTF-8.
 * The second byte has a smaller range after E0, ED, F0 and F4.
 */
static int utf8_length(const char *text)
{
    const unsigned char *p = (const unsigned char *)text;
    int count = 0;

    while (*p != '\0') {
        unsigned char low = 0x80, high = 0xBF;
        int extra;

        if (*p < 0x80) {
            extra = 0;
        } else if (*p >= 0xC2 && *p <= 0xDF) {
            extra = 1;
        } else if (*p >= 0xE0 && *p <= 0xEF) {
            extra = 2;
            if (*p == 0xE0) low = 0xA0;
            if (*p == 0xED) high = 0x9F;
        } else if (*p >= 0xF0 && *p <= 0xF4) {
            extra = 3;
            if (*p == 0xF0) low = 0x90;
            if (*p == 0xF4) high = 0x8F;
        } else {
            return -1;
        }
        p++;

        for (int i = 0; i < extra; i++, p++) {
            if (*p < low || *p > high) {
                return -1;
            }
            low = 0x80;
            high = 0xBF;
        }
        count++;
    }
    return count;
}


/* GR-01: 1-20 characters, not only spaces, no comma, quote or line break */
int is_valid_name(const char *text)
{
    int length;

    if (text == NULL || strlen(text) >= NAME_LEN) {
        return 0;
    }
    if (strpbrk(text, ",\"\r\n") != NULL) {
        return 0;
    }
    if (strspn(text, " ") == strlen(text)) {
        return 0;
    }
    length = utf8_length(text);
    return length >= 1 && length <= MAX_NAME_CHARS;
}


int parse_amount(const char *text, long *kurus)
{
    long lira = 0;
    long cents = 0;
    int i = 0;

    if (text == NULL || kurus == NULL || !isdigit((unsigned char)text[0])) {
        return 0;
    }
    while (isdigit((unsigned char)text[i])) {
        lira = lira * 10 + (text[i] - '0');
        if (lira > AMOUNT_CAP_LIRA) {
            lira = AMOUNT_CAP_LIRA;
        }
        i++;
    }
    if (text[i] == '.') {
        i++;
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
        cents = (text[i] - '0') * 10;
        i++;
        if (isdigit((unsigned char)text[i])) {
            cents += text[i] - '0';
            i++;
        }
    }
    if (text[i] != '\0') {
        return 0;
    }
    *kurus = lira * 100 + cents;
    return 1;
}

CommandType parse_command(const char *text)
{
    const char *names[] = {
        "login", "logout", "withdrawal", "transfer", "paybill",
        "deposit", "create", "delete", "disable", "changeplan"
    };

    if (text == NULL) {
        return CMD_INVALID;
    }
    for (int i = 0; i < 10; i++) {
        if (strcmp(text, names[i]) == 0) {
            return (CommandType)(i + 1);
        }
    }
    return CMD_INVALID;
}

int is_valid_role(const char *text)
{
    return text != NULL &&
           (strcmp(text, "standard") == 0 || strcmp(text, "admin") == 0);
}

int is_valid_company(const char *text)
{
    return text != NULL &&
           (strcmp(text, "EC") == 0 || strcmp(text, "CQ") == 0 ||
            strcmp(text, "FI") == 0);
}
