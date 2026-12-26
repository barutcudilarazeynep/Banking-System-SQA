/* One output line per check: ID | input | expected | actual | verdict */
#include <stdio.h>
static int passed = 0, failed = 0;

#define CHECK(id, actual_expr, expected) do {                        \
    long actual_ = (long)(actual_expr), expected_ = (long)(expected);\
    int ok_ = actual_ == expected_;                                  \
    ok_ ? passed++ : failed++;                                       \
    printf("%s | %s | expected=%s (%ld) | actual=%ld | %s\n",        \
           id, #actual_expr, #expected, expected_, actual_,          \
           ok_ ? "PASS" : "FAIL");                                   \
} while (0)

#define SUMMARY() (printf("TOTAL pass=%d fail=%d\n", passed, failed), failed != 0)
