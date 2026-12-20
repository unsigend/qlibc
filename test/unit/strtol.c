#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <utest.h>

#define CHECK(s, base, exp, left)                                              \
    do {                                                                       \
        char *ep;                                                              \
        long v = strtol((s), &ep, (base));                                     \
        EXPECT_EQ_INT(v, (long)(exp));                                         \
        EXPECT_EQ_CHAR(*ep, (left));                                           \
    } while (0)

UTEST_CASE(strtol)
{
    char *ep;
    char lim[64];
    long v;

    CHECK("123", 0, 123L, '\0');
    CHECK("+123", 0, 123L, '\0');
    CHECK("  123", 0, 123L, '\0');
    CHECK(" 123 ", 0, 123L, ' ');
    CHECK("   -17", 0, -17L, '\0');
    CHECK("0123", 0, 0123L, '\0');
    CHECK("0123a", 0, 0123L, 'a');
    CHECK("01239", 0, 0123L, '9');
    CHECK("0x123", 0, 0x123L, '\0');
    CHECK("-0x123", 0, -0x123L, '\0');
    CHECK("0x0xc", 0, 0L, 'x');
    CHECK(" +0x123fg", 0, 0x123fL, 'g');
    CHECK("123", 16, 0x123L, '\0');
    CHECK("0x123", 16, 0x123L, '\0');
    CHECK("123", 8, 0123L, '\0');
    CHECK("0123", 8, 0123L, '\0');
    CHECK("0123", 10, 123L, '\0');
    CHECK("0x123", 10, 0L, 'x');
    CHECK("abcd", 16, 0xabcdL, '\0');
    CHECK("AbCd", 16, 0xabcdL, '\0');
    CHECK("0xABCD", 16, 0xabcdL, '\0');
    CHECK("0Xabcd", 16, 0xabcdL, '\0');
    CHECK("0xyz", 35, 33L * 35L + 34L, 'z');
    CHECK("yz!", 36, 34L * 36L + 35L, '!');
    CHECK("-yz", 36, -(34L * 36L + 35L), '\0');
    CHECK("GhI4", 20, ((16L * 20L + 17L) * 20L + 18L) * 20L + 4L, '\0');
    CHECK("0", 10, 0L, '\0');
    CHECK("-0", 10, 0L, '\0');
    CHECK("+0", 10, 0L, '\0');
    CHECK("000123", 10, 123L, '\0');
    CHECK("\t123", 10, 123L, '\0');
    CHECK("\n123", 10, 123L, '\0');
    CHECK("\r123", 10, 123L, '\0');
    CHECK("\v123", 10, 123L, '\0');
    CHECK("\f123", 10, 123L, '\0');
    CHECK("123abc", 10, 123L, 'a');
    CHECK("123 456", 10, 123L, ' ');
    CHECK("123+456", 10, 123L, '+');
    CHECK("-123abc", 10, -123L, 'a');
    CHECK("1010", 2, 10L, '\0');
    CHECK("2", 2, 0L, '2');
    CHECK("10", 3, 3L, '\0');
    CHECK("13", 4, 7L, '\0');
    CHECK("0x", 0, 0L, 'x');
    CHECK("0x", 16, 0L, 'x');
    CHECK("0xG", 16, 0L, 'x');
    CHECK("08", 8, 0L, '8');
    CHECK("08", 0, 0L, '8');
    CHECK("0x8", 0, 8L, '\0');
    CHECK("", 10, 0L, '\0');
    CHECK("abc", 10, 0L, 'a');
    CHECK("  ", 10, 0L, ' ');
    CHECK("  abc", 10, 0L, ' ');
    CHECK("+", 10, 0L, '+');
    CHECK("-", 10, 0L, '-');
    CHECK("+abc", 10, 0L, '+');
    CHECK("-abc", 10, 0L, '-');

    ep = (char *)0x1;
    v = strtol("abc", &ep, 10);
    EXPECT_EQ_INT(v, 0L);
    EXPECT_EQ_STR(ep, "abc");

    ep = (char *)0x1;
    v = strtol("", &ep, 10);
    EXPECT_EQ_INT(v, 0L);
    EXPECT_EQ_STR(ep, "");

    ep = (char *)0x1;
    v = strtol("  ", &ep, 10);
    EXPECT_EQ_INT(v, 0L);
    EXPECT_EQ_STR(ep, "  ");

    ep = (char *)0x1;
    v = strtol("+", &ep, 10);
    EXPECT_EQ_INT(v, 0L);
    EXPECT_EQ_STR(ep, "+");

    EXPECT_EQ_INT(strtol("123", NULL, 10), 123L);

    sprintf(lim, "%ld", LONG_MAX);
    CHECK(lim, 10, LONG_MAX, '\0');
    sprintf(lim, "%ld", LONG_MIN);
    CHECK(lim, 10, LONG_MIN, '\0');

    sprintf(lim, "%ld0", LONG_MAX);
    errno = 0;
    v = strtol(lim, &ep, 10);
    EXPECT_EQ_INT(v, LONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');

    sprintf(lim, "%ld0", LONG_MIN);
    errno = 0;
    v = strtol(lim, &ep, 10);
    EXPECT_EQ_INT(v, LONG_MIN);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');
}

#undef CHECK

#define CHECK(s, base, exp, left)                                              \
    do {                                                                       \
        char *ep;                                                              \
        long long v = strtoll((s), &ep, (base));                               \
        EXPECT_EQ_INT(v, (long long)(exp));                                    \
        EXPECT_EQ_CHAR(*ep, (left));                                           \
    } while (0)

UTEST_CASE(strtoll)
{
    char *ep;
    char lim[64];
    long long v;

    CHECK("123", 0, 123LL, '\0');
    CHECK("+123", 0, 123LL, '\0');
    CHECK("  123", 0, 123LL, '\0');
    CHECK(" 123 ", 0, 123LL, ' ');
    CHECK("   -17", 0, -17LL, '\0');
    CHECK("0123", 0, 0123LL, '\0');
    CHECK("0123a", 0, 0123LL, 'a');
    CHECK("01239", 0, 0123LL, '9');
    CHECK("0x123", 0, 0x123LL, '\0');
    CHECK("-0x123", 0, -0x123LL, '\0');
    CHECK("0x0xc", 0, 0LL, 'x');
    CHECK(" +0x123fg", 0, 0x123fLL, 'g');
    CHECK("123", 16, 0x123LL, '\0');
    CHECK("0x123", 16, 0x123LL, '\0');
    CHECK("123", 8, 0123LL, '\0');
    CHECK("0123", 8, 0123LL, '\0');
    CHECK("0123", 10, 123LL, '\0');
    CHECK("0x123", 10, 0LL, 'x');
    CHECK("abcd", 16, 0xabcdLL, '\0');
    CHECK("AbCd", 16, 0xabcdLL, '\0');
    CHECK("0xABCD", 16, 0xabcdLL, '\0');
    CHECK("0Xabcd", 16, 0xabcdLL, '\0');
    CHECK("0xyz", 35, 33LL * 35LL + 34LL, 'z');
    CHECK("yz!", 36, 34LL * 36LL + 35LL, '!');
    CHECK("-yz", 36, -(34LL * 36LL + 35LL), '\0');
    CHECK("GhI4", 20, ((16LL * 20LL + 17LL) * 20LL + 18LL) * 20LL + 4LL, '\0');
    CHECK("99000000001", 0, 1000000000LL * 99LL + 1LL, '\0');
    CHECK("0", 10, 0LL, '\0');
    CHECK("-0", 10, 0LL, '\0');
    CHECK("000123", 10, 123LL, '\0');
    CHECK("\t123", 10, 123LL, '\0');
    CHECK("\n123", 10, 123LL, '\0');
    CHECK("\r123", 10, 123LL, '\0');
    CHECK("\v123", 10, 123LL, '\0');
    CHECK("\f123", 10, 123LL, '\0');
    CHECK("123abc", 10, 123LL, 'a');
    CHECK("123 456", 10, 123LL, ' ');
    CHECK("-123abc", 10, -123LL, 'a');
    CHECK("1010", 2, 10LL, '\0');
    CHECK("2", 2, 0LL, '2');
    CHECK("0x", 0, 0LL, 'x');
    CHECK("0x", 16, 0LL, 'x');
    CHECK("0xG", 16, 0LL, 'x');
    CHECK("08", 8, 0LL, '8');
    CHECK("08", 0, 0LL, '8');
    CHECK("0x8", 0, 8LL, '\0');
    CHECK("", 10, 0LL, '\0');
    CHECK("abc", 10, 0LL, 'a');
    CHECK("  ", 10, 0LL, ' ');
    CHECK("+", 10, 0LL, '+');
    CHECK("-", 10, 0LL, '-');
    CHECK("+abc", 10, 0LL, '+');
    CHECK("-abc", 10, 0LL, '-');
    CHECK("2147483647", 10, 2147483647LL, '\0');
    CHECK("-2147483648", 10, -2147483648LL, '\0');

    ep = (char *)0x1;
    v = strtoll("abc", &ep, 10);
    EXPECT_EQ_INT(v, 0LL);
    EXPECT_EQ_STR(ep, "abc");

    EXPECT_EQ_INT(strtoll("123", NULL, 10), 123LL);

    sprintf(lim, "%lld", LLONG_MAX);
    CHECK(lim, 10, LLONG_MAX, '\0');
    sprintf(lim, "%lld", LLONG_MIN);
    CHECK(lim, 10, LLONG_MIN, '\0');

    sprintf(lim, "%lld0", LLONG_MAX);
    errno = 0;
    v = strtoll(lim, &ep, 10);
    EXPECT_EQ_INT(v, LLONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');

    sprintf(lim, "%lld0", LLONG_MIN);
    errno = 0;
    v = strtoll(lim, &ep, 10);
    EXPECT_EQ_INT(v, LLONG_MIN);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');
}

#undef CHECK

#define CHECK(s, base, exp, left)                                              \
    do {                                                                       \
        char *ep;                                                              \
        unsigned long v = strtoul((s), &ep, (base));                           \
        EXPECT_EQ_UINT(v, (unsigned long)(exp));                               \
        EXPECT_EQ_CHAR(*ep, (left));                                           \
    } while (0)

UTEST_CASE(strtoul)
{
    char *ep;
    char lim[64];
    unsigned long v;

    CHECK("  0", 0, 0UL, '\0');
    CHECK("123", 0, 123UL, '\0');
    CHECK("+123", 0, 123UL, '\0');
    CHECK("  123", 0, 123UL, '\0');
    CHECK(" 123 ", 0, 123UL, ' ');
    CHECK("0123", 0, 0123UL, '\0');
    CHECK("0123a", 0, 0123UL, 'a');
    CHECK("01239", 0, 0123UL, '9');
    CHECK("0x123", 0, 0x123UL, '\0');
    CHECK("0x0xc", 0, 0UL, 'x');
    CHECK(" +0x123fg", 0, 0x123fUL, 'g');
    CHECK("123", 16, 0x123UL, '\0');
    CHECK("0x123", 16, 0x123UL, '\0');
    CHECK("123", 8, 0123UL, '\0');
    CHECK("0123", 8, 0123UL, '\0');
    CHECK("0123", 10, 123UL, '\0');
    CHECK("0x123", 10, 0UL, 'x');
    CHECK("abcd", 16, 0xabcdUL, '\0');
    CHECK("AbCd", 16, 0xabcdUL, '\0');
    CHECK("0xABCD", 16, 0xabcdUL, '\0');
    CHECK("0Xabcd", 16, 0xabcdUL, '\0');
    CHECK("0xyz", 35, 33UL * 35UL + 34UL, 'z');
    CHECK("yz!", 36, 34UL * 36UL + 35UL, '!');
    CHECK("GhI4", 20, ((16UL * 20UL + 17UL) * 20UL + 18UL) * 20UL + 4UL, '\0');
    CHECK("0xffffffffg", 0, 0xffffffffUL, 'g');
    CHECK("0", 10, 0UL, '\0');
    CHECK("000123", 10, 123UL, '\0');
    CHECK("\t123", 10, 123UL, '\0');
    CHECK("\n123", 10, 123UL, '\0');
    CHECK("\r123", 10, 123UL, '\0');
    CHECK("\v123", 10, 123UL, '\0');
    CHECK("\f123", 10, 123UL, '\0');
    CHECK("123abc", 10, 123UL, 'a');
    CHECK("123 456", 10, 123UL, ' ');
    CHECK("1010", 2, 10UL, '\0');
    CHECK("2", 2, 0UL, '2');
    CHECK("0x", 0, 0UL, 'x');
    CHECK("0x", 16, 0UL, 'x');
    CHECK("0xG", 16, 0UL, 'x');
    CHECK("08", 8, 0UL, '8');
    CHECK("08", 0, 0UL, '8');
    CHECK("0x8", 0, 8UL, '\0');
    CHECK("", 10, 0UL, '\0');
    CHECK("abc", 10, 0UL, 'a');
    CHECK("  ", 10, 0UL, ' ');
    CHECK("+", 10, 0UL, '+');
    CHECK("-", 10, 0UL, '-');
    CHECK("+abc", 10, 0UL, '+');
    CHECK("-abc", 10, 0UL, '-');
    CHECK("-0", 10, 0UL, '\0');
    CHECK("-1", 10, 0UL - 1UL, '\0');
    CHECK("-123", 10, 0UL - 123UL, '\0');

    ep = (char *)0x1;
    v = strtoul("abc", &ep, 10);
    EXPECT_EQ_UINT(v, 0UL);
    EXPECT_EQ_STR(ep, "abc");

    EXPECT_EQ_UINT(strtoul("123", NULL, 10), 123UL);

    sprintf(lim, "%lu", ULONG_MAX);
    CHECK(lim, 10, ULONG_MAX, '\0');

    sprintf(lim, "%lu0", ULONG_MAX);
    errno = 0;
    v = strtoul(lim, &ep, 10);
    EXPECT_EQ_UINT(v, ULONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');

    sprintf(lim, "-%lu0", ULONG_MAX);
    errno = 0;
    v = strtoul(lim, &ep, 10);
    EXPECT_EQ_UINT(v, ULONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');
}

#undef CHECK

#define CHECK(s, base, exp, left)                                              \
    do {                                                                       \
        char *ep;                                                              \
        unsigned long long v = strtoull((s), &ep, (base));                     \
        EXPECT_EQ_UINT(v, (unsigned long long)(exp));                          \
        EXPECT_EQ_CHAR(*ep, (left));                                           \
    } while (0)

UTEST_CASE(strtoull)
{
    char *ep;
    char lim[64];
    unsigned long long v;

    CHECK("  0", 0, 0ULL, '\0');
    CHECK("123", 0, 123ULL, '\0');
    CHECK("+123", 0, 123ULL, '\0');
    CHECK("  123", 0, 123ULL, '\0');
    CHECK(" 123 ", 0, 123ULL, ' ');
    CHECK("0123", 0, 0123ULL, '\0');
    CHECK("0123a", 0, 0123ULL, 'a');
    CHECK("01239", 0, 0123ULL, '9');
    CHECK("0x123", 0, 0x123ULL, '\0');
    CHECK("0x0xc", 0, 0ULL, 'x');
    CHECK(" +0x123fg", 0, 0x123fULL, 'g');
    CHECK("123", 16, 0x123ULL, '\0');
    CHECK("0x123", 16, 0x123ULL, '\0');
    CHECK("123", 8, 0123ULL, '\0');
    CHECK("0123", 8, 0123ULL, '\0');
    CHECK("0123", 10, 123ULL, '\0');
    CHECK("0x123", 10, 0ULL, 'x');
    CHECK("abcd", 16, 0xabcdULL, '\0');
    CHECK("AbCd", 16, 0xabcdULL, '\0');
    CHECK("0xABCD", 16, 0xabcdULL, '\0');
    CHECK("0Xabcd", 16, 0xabcdULL, '\0');
    CHECK("0xyz", 35, 33ULL * 35ULL + 34ULL, 'z');
    CHECK("yz!", 36, 34ULL * 36ULL + 35ULL, '!');
    CHECK("GhI4", 20, ((16ULL * 20ULL + 17ULL) * 20ULL + 18ULL) * 20ULL + 4ULL,
          '\0');
    CHECK("0xffffffffg", 0, 0xffffffffULL, 'g');
    CHECK("0", 10, 0ULL, '\0');
    CHECK("000123", 10, 123ULL, '\0');
    CHECK("\t123", 10, 123ULL, '\0');
    CHECK("\n123", 10, 123ULL, '\0');
    CHECK("\r123", 10, 123ULL, '\0');
    CHECK("\v123", 10, 123ULL, '\0');
    CHECK("\f123", 10, 123ULL, '\0');
    CHECK("123abc", 10, 123ULL, 'a');
    CHECK("123 456", 10, 123ULL, ' ');
    CHECK("1010", 2, 10ULL, '\0');
    CHECK("2", 2, 0ULL, '2');
    CHECK("0x", 0, 0ULL, 'x');
    CHECK("0x", 16, 0ULL, 'x');
    CHECK("0xG", 16, 0ULL, 'x');
    CHECK("08", 8, 0ULL, '8');
    CHECK("08", 0, 0ULL, '8');
    CHECK("0x8", 0, 8ULL, '\0');
    CHECK("", 10, 0ULL, '\0');
    CHECK("abc", 10, 0ULL, 'a');
    CHECK("  ", 10, 0ULL, ' ');
    CHECK("+", 10, 0ULL, '+');
    CHECK("-", 10, 0ULL, '-');
    CHECK("+abc", 10, 0ULL, '+');
    CHECK("-abc", 10, 0ULL, '-');
    CHECK("-0", 10, 0ULL, '\0');
    CHECK("-1", 10, 0ULL - 1ULL, '\0');
    CHECK("-123", 10, 0ULL - 123ULL, '\0');
    CHECK("99000000001", 0, 1000000000ULL * 99ULL + 1ULL, '\0');

    ep = (char *)0x1;
    v = strtoull("abc", &ep, 10);
    EXPECT_EQ_UINT(v, 0ULL);
    EXPECT_EQ_STR(ep, "abc");

    EXPECT_EQ_UINT(strtoull("123", NULL, 10), 123ULL);

    sprintf(lim, "%llu", ULLONG_MAX);
    CHECK(lim, 10, ULLONG_MAX, '\0');

    sprintf(lim, "%llu0", ULLONG_MAX);
    errno = 0;
    v = strtoull(lim, &ep, 10);
    EXPECT_EQ_UINT(v, ULLONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');

    sprintf(lim, "-%llu0", ULLONG_MAX);
    errno = 0;
    v = strtoull(lim, &ep, 10);
    EXPECT_EQ_UINT(v, ULLONG_MAX);
    EXPECT_EQ_INT(errno, ERANGE);
    EXPECT_EQ_CHAR(*ep, '\0');
}

#undef CHECK

UTEST_SUITE(strtol)
{
    UTEST_RUNCASE(strtol);
    UTEST_RUNCASE(strtoll);
    UTEST_RUNCASE(strtoul);
    UTEST_RUNCASE(strtoull);
}
