#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <utest.h>

UTEST_CASE(atoi)
{
    char lim[32];

    EXPECT_EQ_INT(atoi("0"), 0);
    EXPECT_EQ_INT(atoi("1"), 1);
    EXPECT_EQ_INT(atoi("9"), 9);
    EXPECT_EQ_INT(atoi("10"), 10);
    EXPECT_EQ_INT(atoi("99"), 99);
    EXPECT_EQ_INT(atoi("100"), 100);
    EXPECT_EQ_INT(atoi("123"), 123);
    EXPECT_EQ_INT(atoi("999"), 999);
    EXPECT_EQ_INT(atoi("1000"), 1000);
    EXPECT_EQ_INT(atoi("456789"), 456789);
    EXPECT_EQ_INT(atoi("-0"), 0);
    EXPECT_EQ_INT(atoi("-1"), -1);
    EXPECT_EQ_INT(atoi("-9"), -9);
    EXPECT_EQ_INT(atoi("-10"), -10);
    EXPECT_EQ_INT(atoi("-99"), -99);
    EXPECT_EQ_INT(atoi("-100"), -100);
    EXPECT_EQ_INT(atoi("-123"), -123);
    EXPECT_EQ_INT(atoi("-456789"), -456789);
    EXPECT_EQ_INT(atoi("+0"), 0);
    EXPECT_EQ_INT(atoi("+1"), 1);
    EXPECT_EQ_INT(atoi("+123"), 123);
    EXPECT_EQ_INT(atoi("+456789"), 456789);
    EXPECT_EQ_INT(atoi("  0"), 0);
    EXPECT_EQ_INT(atoi("  123"), 123);
    EXPECT_EQ_INT(atoi("  -123"), -123);
    EXPECT_EQ_INT(atoi("  +123"), 123);
    EXPECT_EQ_INT(atoi("\t123"), 123);
    EXPECT_EQ_INT(atoi("\n123"), 123);
    EXPECT_EQ_INT(atoi("\r123"), 123);
    EXPECT_EQ_INT(atoi("\v123"), 123);
    EXPECT_EQ_INT(atoi("\f123"), 123);
    EXPECT_EQ_INT(atoi("  \t  \n  123"), 123);
    EXPECT_EQ_INT(atoi("123abc"), 123);
    EXPECT_EQ_INT(atoi("123 456"), 123);
    EXPECT_EQ_INT(atoi("123+456"), 123);
    EXPECT_EQ_INT(atoi("123-456"), 123);
    EXPECT_EQ_INT(atoi("-123abc"), -123);
    EXPECT_EQ_INT(atoi(""), 0);
    EXPECT_EQ_INT(atoi("abc"), 0);
    EXPECT_EQ_INT(atoi("  "), 0);
    EXPECT_EQ_INT(atoi("  abc"), 0);
    EXPECT_EQ_INT(atoi("+"), 0);
    EXPECT_EQ_INT(atoi("-"), 0);
    EXPECT_EQ_INT(atoi("+abc"), 0);
    EXPECT_EQ_INT(atoi("-abc"), 0);
    EXPECT_EQ_INT(atoi("000"), 0);
    EXPECT_EQ_INT(atoi("0000"), 0);
    EXPECT_EQ_INT(atoi("000123"), 123);
    sprintf(lim, "%d", INT_MAX);
    EXPECT_EQ_INT(atoi(lim), INT_MAX);
    sprintf(lim, "%d", INT_MIN);
    EXPECT_EQ_INT(atoi(lim), INT_MIN);
    if (INT_MAX >= 2147483646)
        EXPECT_EQ_INT(atoi("2147483646"), 2147483646);
    if (INT_MIN <= -2147483647)
        EXPECT_EQ_INT(atoi("-2147483647"), -2147483647);
}

UTEST_CASE(atol)
{
    char lim[32];

    EXPECT_EQ_INT(atol("0"), 0L);
    EXPECT_EQ_INT(atol("1"), 1L);
    EXPECT_EQ_INT(atol("9"), 9L);
    EXPECT_EQ_INT(atol("10"), 10L);
    EXPECT_EQ_INT(atol("99"), 99L);
    EXPECT_EQ_INT(atol("100"), 100L);
    EXPECT_EQ_INT(atol("123"), 123L);
    EXPECT_EQ_INT(atol("999"), 999L);
    EXPECT_EQ_INT(atol("1000"), 1000L);
    EXPECT_EQ_INT(atol("456789"), 456789L);
    EXPECT_EQ_INT(atol("1234567890"), 1234567890L);
    EXPECT_EQ_INT(atol("-0"), 0L);
    EXPECT_EQ_INT(atol("-1"), -1L);
    EXPECT_EQ_INT(atol("-9"), -9L);
    EXPECT_EQ_INT(atol("-10"), -10L);
    EXPECT_EQ_INT(atol("-99"), -99L);
    EXPECT_EQ_INT(atol("-100"), -100L);
    EXPECT_EQ_INT(atol("-123"), -123L);
    EXPECT_EQ_INT(atol("-456789"), -456789L);
    EXPECT_EQ_INT(atol("-1234567890"), -1234567890L);
    EXPECT_EQ_INT(atol("+0"), 0L);
    EXPECT_EQ_INT(atol("+1"), 1L);
    EXPECT_EQ_INT(atol("+123"), 123L);
    EXPECT_EQ_INT(atol("+456789"), 456789L);
    EXPECT_EQ_INT(atol("+1234567890"), 1234567890L);
    EXPECT_EQ_INT(atol("  0"), 0L);
    EXPECT_EQ_INT(atol("  123"), 123L);
    EXPECT_EQ_INT(atol("  -123"), -123L);
    EXPECT_EQ_INT(atol("  +123"), 123L);
    EXPECT_EQ_INT(atol("\t123"), 123L);
    EXPECT_EQ_INT(atol("\n123"), 123L);
    EXPECT_EQ_INT(atol("\r123"), 123L);
    EXPECT_EQ_INT(atol("\v123"), 123L);
    EXPECT_EQ_INT(atol("\f123"), 123L);
    EXPECT_EQ_INT(atol("  \t  \n  123"), 123L);
    EXPECT_EQ_INT(atol("123abc"), 123L);
    EXPECT_EQ_INT(atol("123 456"), 123L);
    EXPECT_EQ_INT(atol("123+456"), 123L);
    EXPECT_EQ_INT(atol("123-456"), 123L);
    EXPECT_EQ_INT(atol("-123abc"), -123L);
    EXPECT_EQ_INT(atol(""), 0L);
    EXPECT_EQ_INT(atol("abc"), 0L);
    EXPECT_EQ_INT(atol("  "), 0L);
    EXPECT_EQ_INT(atol("  abc"), 0L);
    EXPECT_EQ_INT(atol("+"), 0L);
    EXPECT_EQ_INT(atol("-"), 0L);
    EXPECT_EQ_INT(atol("+abc"), 0L);
    EXPECT_EQ_INT(atol("-abc"), 0L);
    EXPECT_EQ_INT(atol("000"), 0L);
    EXPECT_EQ_INT(atol("0000"), 0L);
    EXPECT_EQ_INT(atol("000123"), 123L);
    EXPECT_EQ_INT(atol("2147483647"), 2147483647L);
    EXPECT_EQ_INT(atol("-2147483648"), -2147483648L);
    sprintf(lim, "%ld", LONG_MAX);
    EXPECT_EQ_INT(atol(lim), LONG_MAX);
    sprintf(lim, "%ld", LONG_MIN);
    EXPECT_EQ_INT(atol(lim), LONG_MIN);
    if (LONG_MAX >= 123456789012345L)
        EXPECT_EQ_INT(atol("123456789012345"), 123456789012345L);
}

UTEST_CASE(atoll)
{
    char lim[32];

    EXPECT_EQ_INT(atoll("0"), 0LL);
    EXPECT_EQ_INT(atoll("1"), 1LL);
    EXPECT_EQ_INT(atoll("9"), 9LL);
    EXPECT_EQ_INT(atoll("10"), 10LL);
    EXPECT_EQ_INT(atoll("99"), 99LL);
    EXPECT_EQ_INT(atoll("100"), 100LL);
    EXPECT_EQ_INT(atoll("123"), 123LL);
    EXPECT_EQ_INT(atoll("999"), 999LL);
    EXPECT_EQ_INT(atoll("1000"), 1000LL);
    EXPECT_EQ_INT(atoll("456789"), 456789LL);
    EXPECT_EQ_INT(atoll("1234567890"), 1234567890LL);
    EXPECT_EQ_INT(atoll("123456789012345"), 123456789012345LL);
    EXPECT_EQ_INT(atoll("-0"), 0LL);
    EXPECT_EQ_INT(atoll("-1"), -1LL);
    EXPECT_EQ_INT(atoll("-9"), -9LL);
    EXPECT_EQ_INT(atoll("-10"), -10LL);
    EXPECT_EQ_INT(atoll("-99"), -99LL);
    EXPECT_EQ_INT(atoll("-100"), -100LL);
    EXPECT_EQ_INT(atoll("-123"), -123LL);
    EXPECT_EQ_INT(atoll("-456789"), -456789LL);
    EXPECT_EQ_INT(atoll("-1234567890"), -1234567890LL);
    EXPECT_EQ_INT(atoll("-123456789012345"), -123456789012345LL);
    EXPECT_EQ_INT(atoll("+0"), 0LL);
    EXPECT_EQ_INT(atoll("+1"), 1LL);
    EXPECT_EQ_INT(atoll("+123"), 123LL);
    EXPECT_EQ_INT(atoll("+456789"), 456789LL);
    EXPECT_EQ_INT(atoll("+1234567890"), 1234567890LL);
    EXPECT_EQ_INT(atoll("+123456789012345"), 123456789012345LL);
    EXPECT_EQ_INT(atoll("  0"), 0LL);
    EXPECT_EQ_INT(atoll("  123"), 123LL);
    EXPECT_EQ_INT(atoll("  -123"), -123LL);
    EXPECT_EQ_INT(atoll("  +123"), 123LL);
    EXPECT_EQ_INT(atoll("\t123"), 123LL);
    EXPECT_EQ_INT(atoll("\n123"), 123LL);
    EXPECT_EQ_INT(atoll("\r123"), 123LL);
    EXPECT_EQ_INT(atoll("\v123"), 123LL);
    EXPECT_EQ_INT(atoll("\f123"), 123LL);
    EXPECT_EQ_INT(atoll("  \t  \n  123"), 123LL);
    EXPECT_EQ_INT(atoll("123abc"), 123LL);
    EXPECT_EQ_INT(atoll("123 456"), 123LL);
    EXPECT_EQ_INT(atoll("123+456"), 123LL);
    EXPECT_EQ_INT(atoll("123-456"), 123LL);
    EXPECT_EQ_INT(atoll("-123abc"), -123LL);
    EXPECT_EQ_INT(atoll(""), 0LL);
    EXPECT_EQ_INT(atoll("abc"), 0LL);
    EXPECT_EQ_INT(atoll("  "), 0LL);
    EXPECT_EQ_INT(atoll("  abc"), 0LL);
    EXPECT_EQ_INT(atoll("+"), 0LL);
    EXPECT_EQ_INT(atoll("-"), 0LL);
    EXPECT_EQ_INT(atoll("+abc"), 0LL);
    EXPECT_EQ_INT(atoll("-abc"), 0LL);
    EXPECT_EQ_INT(atoll("000"), 0LL);
    EXPECT_EQ_INT(atoll("0000"), 0LL);
    EXPECT_EQ_INT(atoll("000123"), 123LL);
    EXPECT_EQ_INT(atoll("2147483647"), 2147483647LL);
    EXPECT_EQ_INT(atoll("-2147483648"), -2147483648LL);
    sprintf(lim, "%lld", LLONG_MAX);
    EXPECT_EQ_INT(atoll(lim), LLONG_MAX);
    sprintf(lim, "%lld", LLONG_MIN);
    EXPECT_EQ_INT(atoll(lim), LLONG_MIN);
    sprintf(lim, "%lld", LLONG_MAX - 1);
    EXPECT_EQ_INT(atoll(lim), LLONG_MAX - 1);
    sprintf(lim, "%lld", LLONG_MIN + 1);
    EXPECT_EQ_INT(atoll(lim), LLONG_MIN + 1);
}

UTEST_SUITE(atoi)
{
    UTEST_RUNCASE(atoi);
    UTEST_RUNCASE(atol);
    UTEST_RUNCASE(atoll);
}
