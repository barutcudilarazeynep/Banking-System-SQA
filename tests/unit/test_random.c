
#include <stdio.h>
#include <string.h>
#include "validation.h"

#define SEED 2026u
static unsigned state = SEED;
static unsigned next(void) { state = state * 1103515245u + 12345u; return state >> 16; }


static int oracle(const char *s)
{
    size_t n = strspn(s, "0123456789"), m;
    if (n == 0) return 0;
    if (s[n] == '\0') return 1;
    if (s[n] != '.') return 0;
    m = strspn(s + n + 1, "0123456789");
    return m >= 1 && m <= 2 && s[n + 1 + m] == '\0';
}

int main(void)
{
    const char *alphabet = "0123456789012345678..,- x";
    int accepted = 0, rejected = 0, failures = 0;

    for (int t = 0; t < 1000; t++) {
        char s[10];
        int len = (int)(next() % 9);
        long k = -7;
        for (int i = 0; i < len; i++) s[i] = alphabet[next() % strlen(alphabet)];
        s[len] = '\0';

        int got = parse_amount(s, &k);
        got ? accepted++ : rejected++;
        if (got != oracle(s) || (!got && k != -7) || (got && k < 0)) {
            failures++;
            printf("FAIL case=%d input=\"%s\"\n", t, s);
        }
    }
    printf("RND-01 | 1000 random amount strings | expected=0 mismatches | actual=%d | %s\n",
           failures, failures ? "FAIL" : "PASS");
    printf("seed=%u cases=1000 accepted=%d rejected=%d failures=%d\n",
           SEED, accepted, rejected, failures);
    return failures != 0;
}
