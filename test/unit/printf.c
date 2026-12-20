#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <utest.h>

UTEST_CASE(out)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "a");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, sizeof(buf), "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, sizeof(buf), "hello\nworld");
    EXPECT_EQ_INT(n, 11);
    EXPECT_EQ_STR(buf, "hello\nworld");

    n = snprintf(buf, sizeof(buf), "a\tb");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\tb");

    n = snprintf(buf, sizeof(buf), "a\rb");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\rb");

    n = snprintf(buf, sizeof(buf), "a\\b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\\b");

    n = snprintf(buf, sizeof(buf), "a\"b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\"b");

    n = snprintf(buf, sizeof(buf), "a\vb");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\vb");

    n = snprintf(buf, sizeof(buf), "a\bb");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\bb");

    n = snprintf(buf, sizeof(buf), "a\fb");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\fb");

    n = snprintf(buf, sizeof(buf), "a\ab");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a\ab");

    n = snprintf(buf, sizeof(buf), "a\?b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a?b");

    n = snprintf(buf, sizeof(buf), "a\'b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "a'b");

    n = snprintf(buf, sizeof(buf),
                 "a\x41"
                 "b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "aAb");

    n = snprintf(buf, sizeof(buf), "a\101b");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "aAb");

    n = snprintf(buf, sizeof(buf), "a\0b");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, 1, "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, 2, "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "h");

    n = snprintf(buf, 6, "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, 0, "hello");
    EXPECT_EQ_INT(n, 5);

    n = snprintf(buf, 0, "");
    EXPECT_EQ_INT(n, 0);

    n = snprintf(buf, sizeof(buf), "\n\t\r\v\b\f\a\\\"\?\'");
    EXPECT_EQ_INT(n, 11);
    EXPECT_EQ_STR(buf, "\n\t\r\v\b\f\a\\\"\?\'");

    n = snprintf(buf, sizeof(buf), "0123456789");
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0123456789");

    n = snprintf(buf, sizeof(buf), " \t\n ");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, " \t\n ");
}

UTEST_CASE(c)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%c", 'a');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, sizeof(buf), "%c", 'A');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "A");

    n = snprintf(buf, sizeof(buf), "%c", '0');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");

    n = snprintf(buf, sizeof(buf), "%c", ' ');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, " ");

    n = snprintf(buf, sizeof(buf), "%c", '\n');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "\n");

    n = snprintf(buf, sizeof(buf), "%c", '\t');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "\t");

    n = snprintf(buf, sizeof(buf), "%c", 65);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "A");

    n = snprintf(buf, sizeof(buf), "%c", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(buf[0], 0);
    EXPECT_EQ_INT(buf[1], 0);

    n = snprintf(buf, sizeof(buf), "%c%c%c", 'a', 'b', 'c');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "abc");

    n = snprintf(buf, sizeof(buf), "x%cy", 'a');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "xay");

    n = snprintf(buf, sizeof(buf), "%cxy", 'a');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "axy");

    n = snprintf(buf, sizeof(buf), "%c%c", 'a', '\n');
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "a\n");

    n = snprintf(buf, sizeof(buf), "%c", (unsigned char)127);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "\x7f");

    n = snprintf(buf, 1, "%c", 'a');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, 2, "%c", 'a');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, 0, "%c", 'a');
    EXPECT_EQ_INT(n, 1);

    n = snprintf(buf, sizeof(buf), "%5c", 'a');
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "    a");

    n = snprintf(buf, sizeof(buf), "%-5c", 'a');
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "a    ");

    n = snprintf(buf, sizeof(buf), "%3c", 'x');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "  x");

    n = snprintf(buf, sizeof(buf), "%-3c", 'x');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "x  ");

    n = snprintf(buf, sizeof(buf), "%*c", 5, 'a');
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "    a");

    n = snprintf(buf, sizeof(buf), "%*c", 3, 'x');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "  x");

    n = snprintf(buf, sizeof(buf), "%-*c", 5, 'a');
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "a    ");

    n = snprintf(buf, sizeof(buf), "%*c", 0, 'x');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "x");

    n = snprintf(buf, sizeof(buf), "%*c", 1, 'x');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "x");

    n = snprintf(buf, sizeof(buf), "%*c", -3, 'x');
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "x  ");

    n = snprintf(buf, sizeof(buf), "%-*c", 1, 'a');
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, sizeof(buf), "%10c", '\0');
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_INT(buf[9], 0);

    n = snprintf(buf, sizeof(buf), "%-10c", '\0');
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_INT(buf[0], 0);

    n = snprintf(buf, sizeof(buf), "%*c", 10, '\0');
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_INT(buf[9], 0);

    n = snprintf(buf, sizeof(buf), "%-*c", 10, '\0');
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_INT(buf[0], 0);

    n = snprintf(buf, sizeof(buf), "%c%c%c%c", '1', '2', '3', '4');
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "1234");

    n = snprintf(buf, sizeof(buf), "%2c", '\n');
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, " \n");

    n = snprintf(buf, sizeof(buf), "%-2c", '\n');
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "\n ");
}

UTEST_CASE(s)
{
    char buf[256];
    int n;
    const char *longstr = "01234567890123456789012345678901234567890123456789"
                          "01234567890123456789012345678901234567890123456789";

    n = snprintf(buf, sizeof(buf), "%s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, sizeof(buf), "%s", "");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%s", "a");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, sizeof(buf), "x%s y", "ab");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "xab y");

    n = snprintf(buf, sizeof(buf), "%sxy", "ab");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "abxy");

    n = snprintf(buf, sizeof(buf), "xy%s", "ab");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "xyab");

    n = snprintf(buf, sizeof(buf), "%s%s", "a", "b");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ab");

    n = snprintf(buf, sizeof(buf), "%.3s", "hello");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "hel");

    n = snprintf(buf, sizeof(buf), "%.0s", "hello");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%.10s", "hi");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "hi");

    n = snprintf(buf, sizeof(buf), "%.5s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, sizeof(buf), "%.1s", "hello");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "h");

    n = snprintf(buf, sizeof(buf), "x%.2sy", "abcd");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "xaby");

    n = snprintf(buf, sizeof(buf), "%s", "hello\nworld");
    EXPECT_EQ_INT(n, 11);
    EXPECT_EQ_STR(buf, "hello\nworld");

    n = snprintf(buf, 1, "%s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, 3, "%s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "he");

    n = snprintf(buf, 6, "%s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, 0, "%s", "hello");
    EXPECT_EQ_INT(n, 5);

    n = snprintf(buf, sizeof(buf), "%.3s", "ab");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ab");

    n = snprintf(buf, 2, "%.5s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "h");

    n = snprintf(buf, 4, "%.3s", "hello");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "hel");

    n = snprintf(buf, sizeof(buf), "%s", longstr);
    EXPECT_EQ_INT(n, 100);
    EXPECT_EQ_STR(buf, longstr);

    n = snprintf(buf, sizeof(buf), "%.50s", longstr);
    EXPECT_EQ_INT(n, 50);
    EXPECT_EQ_STR(buf, "01234567890123456789012345678901234567890123456789");

    n = snprintf(buf, 60, "%s", longstr);
    EXPECT_EQ_INT(n, 100);
    EXPECT_EQ_STR(
        buf, "01234567890123456789012345678901234567890123456789012345678");

    n = snprintf(buf, sizeof(buf), "%8s", "hi");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "      hi");

    n = snprintf(buf, sizeof(buf), "%-8s", "hi");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "hi      ");

    n = snprintf(buf, sizeof(buf), "%5s", "hello");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hello");

    n = snprintf(buf, sizeof(buf), "%-5s", "ab");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "ab   ");

    n = snprintf(buf, sizeof(buf), "%5s", "");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "     ");

    n = snprintf(buf, sizeof(buf), "%-5s", "");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "     ");

    n = snprintf(buf, sizeof(buf), "%8.3s", "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "     hel");

    n = snprintf(buf, sizeof(buf), "%-8.3s", "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "hel     ");

    n = snprintf(buf, sizeof(buf), "%*s", 5, "hi");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   hi");

    n = snprintf(buf, sizeof(buf), "%.*s", 3, "hello");
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "hel");

    n = snprintf(buf, sizeof(buf), "%*.*s", 8, 3, "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "     hel");

    n = snprintf(buf, sizeof(buf), "%-*.*s", 8, 3, "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "hel     ");

    n = snprintf(buf, sizeof(buf), "%.*s", 0, "hello");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%.*s", 5, "hi");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "hi");

    n = snprintf(buf, sizeof(buf), "%*s", -5, "hi");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "hi   ");

    n = snprintf(buf, sizeof(buf), "%*s", 0, "x");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "x");

    n = snprintf(buf, sizeof(buf), "%*.*s", -8, 3, "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "hel     ");

    n = snprintf(buf, sizeof(buf), "%8.0s", "");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "        ");

    n = snprintf(buf, sizeof(buf), "%-8.0s", "");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "        ");

    n = snprintf(buf, sizeof(buf), "%.0s", "");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%1s", "ab");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ab");

    n = snprintf(buf, sizeof(buf), "%-1s", "ab");
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ab");

    n = snprintf(buf, sizeof(buf), "%10.2s", "abcdef");
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "        ab");

    n = snprintf(buf, sizeof(buf), "%-10.2s", "abcdef");
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "ab        ");

    n = snprintf(buf, sizeof(buf), "%.*s", 1, "x");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "x");

    n = snprintf(buf, sizeof(buf), "%*.*s", 4, 2, "abcd");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "  ab");

    n = snprintf(buf, sizeof(buf), "%-*.*s", 4, 2, "abcd");
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "ab  ");

    n = snprintf(buf, sizeof(buf), "%s", "\0");
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%.3s", "a\0b");
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");

    n = snprintf(buf, sizeof(buf), "%5.s", "xyz");
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "     ");
}

UTEST_CASE(di)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%d", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%d", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%d", -1);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "-1");
    n = snprintf(buf, sizeof(buf), "%d", 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%d", -42);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "-42");
    n = snprintf(buf, sizeof(buf), "%i", 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%i", -42);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "-42");
    n = snprintf(buf, sizeof(buf), "%.3d", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%.5d", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00042");
    n = snprintf(buf, sizeof(buf), "%.1d", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%.0d", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.3d", -1);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-001");
    n = snprintf(buf, sizeof(buf), "%.2d", 7);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "07");
    n = snprintf(buf, sizeof(buf), "x%d y", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "x42 y");
    n = snprintf(buf, sizeof(buf), "%d%d", 1, 2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "12");
    n = snprintf(buf, sizeof(buf), "%d", 12345);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "12345");
    n = snprintf(buf, sizeof(buf), "%d", -12345);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "-12345");
    n = snprintf(buf, sizeof(buf), "%.6d", 123);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "000123");
    n = snprintf(buf, sizeof(buf), "%.4d", -99);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "-0099");
    n = snprintf(buf, 1, "%d", 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, 3, "%d", 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, 0, "%d", 42);
    EXPECT_EQ_INT(n, 2);
    n = snprintf(buf, sizeof(buf), "%.0d", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%.0i", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%d", 9);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "9");
    n = snprintf(buf, sizeof(buf), "%d", 10);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%d", 99);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "99");
    n = snprintf(buf, sizeof(buf), "%d", 100);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "100");
    n = snprintf(buf, sizeof(buf), "%d", -9);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "-9");
    n = snprintf(buf, sizeof(buf), "%d", -100);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-100");
    n = snprintf(buf, sizeof(buf), "%.2d", 123);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "123");
    n = snprintf(buf, sizeof(buf), "%.10d", 1);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000001");
    n = snprintf(buf, sizeof(buf), "%.4d", 99999);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "99999");
    n = snprintf(buf, sizeof(buf), "%d %d", 0, -1);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0 -1");
    n = snprintf(buf, sizeof(buf), "%d %i", 42, 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42 42");
    n = snprintf(buf, sizeof(buf), "%dxy", 12);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "12xy");
    n = snprintf(buf, sizeof(buf), "xy%d", 12);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "xy12");
    n = snprintf(buf, 2, "%d", 9);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "9");
    n = snprintf(buf, 4, "%d", -1);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "-1");
    n = snprintf(buf, 2, "%.3d", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%d", 999999);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "999999");
    n = snprintf(buf, sizeof(buf), "%d", -999999);
    EXPECT_EQ_INT(n, 7);
    EXPECT_EQ_STR(buf, "-999999");
    n = snprintf(buf, sizeof(buf), "%.1d", 5);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "5");
    n = snprintf(buf, sizeof(buf), "%.0d", 7);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "7");

    n = snprintf(buf, sizeof(buf), "%d", INT_MAX);
    EXPECT_GT_INT(n, 0);
    if (INT_MAX == 2147483647) {
        EXPECT_EQ_INT(n, 10);
        EXPECT_EQ_STR(buf, "2147483647");
    }
    n = snprintf(buf, sizeof(buf), "%d", INT_MIN);
    EXPECT_GT_INT(n, 0);
    if (INT_MIN == (-2147483647 - 1)) {
        EXPECT_EQ_INT(n, 11);
        EXPECT_EQ_STR(buf, "-2147483648");
    }
    n = snprintf(buf, sizeof(buf), "%i", INT_MAX);
    if (INT_MAX == 2147483647)
        EXPECT_EQ_STR(buf, "2147483647");
    n = snprintf(buf, sizeof(buf), "%i", INT_MIN);
    if (INT_MIN == (-2147483647 - 1))
        EXPECT_EQ_STR(buf, "-2147483648");
    n = snprintf(buf, sizeof(buf), "%.12d", INT_MAX);
    if (INT_MAX == 2147483647) {
        EXPECT_EQ_INT(n, 12);
        EXPECT_EQ_STR(buf, "002147483647");
    }
    n = snprintf(buf, sizeof(buf), "%.12d", INT_MIN);
    if (INT_MIN == (-2147483647 - 1)) {
        EXPECT_EQ_INT(n, 13);
        EXPECT_EQ_STR(buf, "-002147483648");
    }

    n = snprintf(buf, sizeof(buf), "%5d", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5d", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%5d", -42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  -42");
    n = snprintf(buf, sizeof(buf), "%-5d", -42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "-42  ");
    n = snprintf(buf, sizeof(buf), "%3d", 1234);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "1234");
    n = snprintf(buf, sizeof(buf), "%5i", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "    1");
    n = snprintf(buf, sizeof(buf), "%-5i", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "1    ");
    n = snprintf(buf, sizeof(buf), "%05d", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00042");
    n = snprintf(buf, sizeof(buf), "%05d", -42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "-0042");
    n = snprintf(buf, sizeof(buf), "%05i", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00001");
    n = snprintf(buf, sizeof(buf), "%08d", 123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%5.3d", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  001");
    n = snprintf(buf, sizeof(buf), "%8.4d", 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");
    n = snprintf(buf, sizeof(buf), "%-5.3d", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "001  ");
    n = snprintf(buf, sizeof(buf), "%*d", 5, 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%*d", -5, 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%-05d", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.*d", 3, 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%*.*d", 8, 4, 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");
    n = snprintf(buf, sizeof(buf), "%*.*i", 6, 2, 7);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "    07");
    n = snprintf(buf, sizeof(buf), "%-*.*d", 8, 4, 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0042    ");
    n = snprintf(buf, sizeof(buf), "%ld", 42L);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%ld", -123L);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-123");
    n = snprintf(buf, sizeof(buf), "%lld", 42LL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%lld", -123LL);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-123");
    n = snprintf(buf, sizeof(buf), "%lld", LLONG_MAX);
    if (LLONG_MAX == 9223372036854775807LL) {
        EXPECT_EQ_INT(n, 19);
        EXPECT_EQ_STR(buf, "9223372036854775807");
    }
    n = snprintf(buf, sizeof(buf), "%lld", LLONG_MIN);
    if (LLONG_MIN == (-9223372036854775807LL - 1)) {
        EXPECT_EQ_INT(n, 20);
        EXPECT_EQ_STR(buf, "-9223372036854775808");
    }
    n = snprintf(buf, sizeof(buf), "%zd", (ptrdiff_t)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%zd", (ptrdiff_t)-123);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-123");
    n = snprintf(buf, sizeof(buf), "%li", 99L);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "99");
    n = snprintf(buf, sizeof(buf), "%5ld", 42L);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5ld", 42L);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.3ld", 1L);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08ld", 123L);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%.3lld", 1LL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08zd", (ptrdiff_t)123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%hd", (short)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%hd", (short)-123);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "-123");
    n = snprintf(buf, sizeof(buf), "%hi", (short)99);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "99");
    n = snprintf(buf, sizeof(buf), "%5hd", (short)42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5hd", (short)42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.3hd", (short)1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08hd", (short)123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%hhd", (signed char)-1);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "-1");
    n = snprintf(buf, sizeof(buf), "%hhd", (signed char)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%*d", 0, 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%*d", 1, 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%.*d", 0, 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.*d", 0, 5);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "5");
    n = snprintf(buf, sizeof(buf), "%*.*d", 10, 0, 0);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "          ");
    n = snprintf(buf, sizeof(buf), "%ld", 1234567890L);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "1234567890");
    n = snprintf(buf, sizeof(buf), "%ld", -1234567890L);
    EXPECT_EQ_INT(n, 11);
    EXPECT_EQ_STR(buf, "-1234567890");
    n = snprintf(buf, sizeof(buf), "%010d", 42);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000042");
    n = snprintf(buf, sizeof(buf), "%010d", -42);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "-000000042");
    n = snprintf(buf, sizeof(buf), "%0.5d", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00001");
    n = snprintf(buf, sizeof(buf), "%0.5d", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%0.5i", 123);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00123");
    n = snprintf(buf, sizeof(buf), "%*.*d", 5, 0, 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "     ");
    n = snprintf(buf, sizeof(buf), "%-*.*d", 5, 0, 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "     ");
    n = snprintf(buf, sizeof(buf), "%*d", -8, 123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "123     ");
    n = snprintf(buf, sizeof(buf), "%*.*d", 6, -1, 42);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "    42");
    n = snprintf(buf, sizeof(buf), "%hd", SHRT_MAX);
    if (SHRT_MAX == 32767) {
        EXPECT_EQ_INT(n, 5);
        EXPECT_EQ_STR(buf, "32767");
    }
    n = snprintf(buf, sizeof(buf), "%hd", SHRT_MIN);
    if (SHRT_MIN == -32768) {
        EXPECT_EQ_INT(n, 6);
        EXPECT_EQ_STR(buf, "-32768");
    }
    n = snprintf(buf, sizeof(buf), "%lli", 0LL);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%zd", (ptrdiff_t)0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%1d", 12345);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "12345");
    n = snprintf(buf, sizeof(buf), "%-1d", 12345);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "12345");
}

UTEST_CASE(o)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%o", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%o", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%o", 7);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "7");
    n = snprintf(buf, sizeof(buf), "%o", 8);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%o", 9);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "11");
    n = snprintf(buf, sizeof(buf), "%o", 10);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "12");
    n = snprintf(buf, sizeof(buf), "%o", 64);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "100");
    n = snprintf(buf, sizeof(buf), "%o", 511);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "777");
    n = snprintf(buf, sizeof(buf), "%o", 512);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "1000");
    n = snprintf(buf, sizeof(buf), "%.0o", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.0o", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%.3o", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%.5o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00010");
    n = snprintf(buf, sizeof(buf), "%.1o", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%.2o", 8);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%.4o", 777);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "1411");
    n = snprintf(buf, sizeof(buf), "x%o y", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "x10 y");
    n = snprintf(buf, sizeof(buf), "%o%o", 1, 2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "12");
    n = snprintf(buf, sizeof(buf), "%o", 63u);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "77");
    n = snprintf(buf, 1, "%o", 8);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, 4, "%o", 64);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "100");
    n = snprintf(buf, 0, "%o", 8);
    EXPECT_EQ_INT(n, 2);
    n = snprintf(buf, sizeof(buf), "%.10o", 1);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000001");
    n = snprintf(buf, sizeof(buf), "%.2o", 100);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "144");
    n = snprintf(buf, sizeof(buf), "%o", UINT_MAX);
    if (UINT_MAX == 4294967295u) {
        EXPECT_EQ_INT(n, 11);
        EXPECT_EQ_STR(buf, "37777777777");
    }
    n = snprintf(buf, sizeof(buf), "%o", UINT_MAX - 1);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "37777777776");
    n = snprintf(buf, sizeof(buf), "%.12o", UINT_MAX);
    if (UINT_MAX == 4294967295u) {
        EXPECT_EQ_INT(n, 12);
        EXPECT_EQ_STR(buf, "037777777777");
    }
    n = snprintf(buf, sizeof(buf), "%5o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%5o", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "    0");
    n = snprintf(buf, sizeof(buf), "%-5o", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0    ");
    n = snprintf(buf, sizeof(buf), "%05o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00010");
    n = snprintf(buf, sizeof(buf), "%05o", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%08o", 64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000100");
    n = snprintf(buf, sizeof(buf), "%#o", 8);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "010");
    n = snprintf(buf, sizeof(buf), "%#o", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%#o", 64);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0100");
    n = snprintf(buf, sizeof(buf), "%#o", 1);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "01");
    n = snprintf(buf, sizeof(buf), "%5.3o", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  001");
    n = snprintf(buf, sizeof(buf), "%8.4o", 64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0100");
    n = snprintf(buf, sizeof(buf), "%*o", 5, 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%.*o", 3, 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%*.*o", 8, 4, 64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0100");
    n = snprintf(buf, sizeof(buf), "%#5o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  010");
    n = snprintf(buf, sizeof(buf), "%-#5o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "010  ");
    n = snprintf(buf, sizeof(buf), "%#05o", 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00010");
    n = snprintf(buf, sizeof(buf), "%#*.*o", 8, 4, 64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0100");
    n = snprintf(buf, sizeof(buf), "%lo", 42UL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "52");
    n = snprintf(buf, sizeof(buf), "%llo", 42ULL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "52");
    n = snprintf(buf, sizeof(buf), "%zo", (size_t)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "52");
    n = snprintf(buf, sizeof(buf), "%5lo", 8UL);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5zo", (size_t)8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.3lo", 1UL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08lo", 64UL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000100");
    n = snprintf(buf, sizeof(buf), "%.3llo", 1ULL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08zo", (size_t)64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000100");
    n = snprintf(buf, sizeof(buf), "%#lo", 8UL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "010");
    n = snprintf(buf, sizeof(buf), "%#5llo", 8ULL);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  010");
    n = snprintf(buf, sizeof(buf), "%ho", (unsigned short)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "52");
    n = snprintf(buf, sizeof(buf), "%5ho", (unsigned short)8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5ho", (unsigned short)8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.3ho", (unsigned short)1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08ho", (unsigned short)64);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000100");
    n = snprintf(buf, sizeof(buf), "%#ho", (unsigned short)8);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "010");
    n = snprintf(buf, sizeof(buf), "%hho", (unsigned char)8);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%*o", 0, 8);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%*o", -5, 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.*o", 0, 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.*o", 0, 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%*.*o", 8, 0, 0);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "        ");
    n = snprintf(buf, sizeof(buf), "%#.0o", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%#.0o", 1);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "01");
    n = snprintf(buf, sizeof(buf), "%#8o", 8);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "     010");
    n = snprintf(buf, sizeof(buf), "%#-8o", 8);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "010     ");
    n = snprintf(buf, sizeof(buf), "%#*o", 5, 8);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  010");
    n = snprintf(buf, sizeof(buf), "%0.5o", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00001");
    n = snprintf(buf, sizeof(buf), "%0.5o", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%*.*o", 6, -1, 64);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "   100");
}

UTEST_CASE(u)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%u", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%u", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%u", 9);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "9");
    n = snprintf(buf, sizeof(buf), "%u", 10);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%u", 99);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "99");
    n = snprintf(buf, sizeof(buf), "%u", 100);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "100");
    n = snprintf(buf, sizeof(buf), "%u", 999999);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "999999");
    n = snprintf(buf, sizeof(buf), "%u", UINT_MAX);
    if (UINT_MAX == 4294967295u) {
        EXPECT_EQ_INT(n, 10);
        EXPECT_EQ_STR(buf, "4294967295");
    }
    n = snprintf(buf, sizeof(buf), "%u", UINT_MAX - 1);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "4294967294");
    n = snprintf(buf, sizeof(buf), "%.0u", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.0u", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%.3u", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%.5u", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00042");
    n = snprintf(buf, sizeof(buf), "%.1u", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%.2u", 123);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "123");
    n = snprintf(buf, sizeof(buf), "%.12u", UINT_MAX);
    if (UINT_MAX == 4294967295u) {
        EXPECT_EQ_INT(n, 12);
        EXPECT_EQ_STR(buf, "004294967295");
    }
    n = snprintf(buf, sizeof(buf), "x%u y", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "x42 y");
    n = snprintf(buf, sizeof(buf), "%u%u", 1, 2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "12");
    n = snprintf(buf, 1, "%u", 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, 0, "%u", 42);
    EXPECT_EQ_INT(n, 2);
    n = snprintf(buf, sizeof(buf), "%.10u", 1);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000001");
    n = snprintf(buf, sizeof(buf), "%u", (unsigned)-1);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "4294967295");
    n = snprintf(buf, sizeof(buf), "%u", USHRT_MAX);
    if (USHRT_MAX == 65535)
        EXPECT_EQ_STR(buf, "65535");
    n = snprintf(buf, sizeof(buf), "%u", UCHAR_MAX);
    if (UCHAR_MAX == 255)
        EXPECT_EQ_STR(buf, "255");
    n = snprintf(buf, sizeof(buf), "%5u", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5u", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%5u", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "    0");
    n = snprintf(buf, sizeof(buf), "%-5u", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0    ");
    n = snprintf(buf, sizeof(buf), "%05u", 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00042");
    n = snprintf(buf, sizeof(buf), "%05u", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%08u", 123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%5.3u", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  001");
    n = snprintf(buf, sizeof(buf), "%8.4u", 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");
    n = snprintf(buf, sizeof(buf), "%*u", 5, 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%.*u", 3, 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%*.*u", 8, 4, 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");
    n = snprintf(buf, sizeof(buf), "%-5.3u", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "001  ");
    n = snprintf(buf, sizeof(buf), "%-*.*u", 8, 4, 42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0042    ");
    n = snprintf(buf, sizeof(buf), "%lu", 42UL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%lu", ULONG_MAX);
    if (ULONG_MAX == 0xffffffffffffffffUL) {
        EXPECT_EQ_STR(buf, "18446744073709551615");
    } else if (ULONG_MAX == 4294967295UL) {
        EXPECT_EQ_STR(buf, "4294967295");
    }
    n = snprintf(buf, sizeof(buf), "%llu", 42ULL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%llu", ULLONG_MAX);
    if (ULLONG_MAX == 18446744073709551615ULL)
        EXPECT_EQ_STR(buf, "18446744073709551615");
    n = snprintf(buf, sizeof(buf), "%zu", (size_t)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%5lu", 42UL);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5zu", (size_t)42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.3lu", 1UL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08lu", 123UL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%.3llu", 1ULL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08zu", (size_t)123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%hu", (unsigned short)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%5hu", (unsigned short)42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   42");
    n = snprintf(buf, sizeof(buf), "%-5hu", (unsigned short)42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.3hu", (unsigned short)1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08hu", (unsigned short)123);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000123");
    n = snprintf(buf, sizeof(buf), "%hhu", (unsigned char)42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%*u", 0, 42);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "42");
    n = snprintf(buf, sizeof(buf), "%*u", -5, 42);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "42   ");
    n = snprintf(buf, sizeof(buf), "%.*u", 0, 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.*u", 0, 5);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "5");
    n = snprintf(buf, sizeof(buf), "%*.*u", 10, 0, 0);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "          ");
    n = snprintf(buf, sizeof(buf), "%-*.*u", 10, 0, 0);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "          ");
    n = snprintf(buf, sizeof(buf), "%*.*u", 6, -1, 42);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "    42");
    n = snprintf(buf, sizeof(buf), "%010u", 42);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000042");
    n = snprintf(buf, sizeof(buf), "%010u", 0);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "0000000000");
    n = snprintf(buf, sizeof(buf), "%0.5u", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00001");
    n = snprintf(buf, sizeof(buf), "%0.5u", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%hu", USHRT_MAX);
    if (USHRT_MAX == 65535)
        EXPECT_EQ_STR(buf, "65535");
    n = snprintf(buf, sizeof(buf), "%1u", 12345);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "12345");
    n = snprintf(buf, sizeof(buf), "%-1u", 12345);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "12345");
    n = snprintf(buf, sizeof(buf), "%zu", (size_t)0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
}

UTEST_CASE(x)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%x", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%x", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%x", 9);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "9");
    n = snprintf(buf, sizeof(buf), "%x", 10);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "a");
    n = snprintf(buf, sizeof(buf), "%x", 15);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "f");
    n = snprintf(buf, sizeof(buf), "%x", 16);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%x", 255);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%x", 256);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "100");
    n = snprintf(buf, sizeof(buf), "%X", 10);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "A");
    n = snprintf(buf, sizeof(buf), "%X", 15);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "F");
    n = snprintf(buf, sizeof(buf), "%X", 255);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "FF");
    n = snprintf(buf, sizeof(buf), "%X", 0xabc);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "ABC");
    n = snprintf(buf, sizeof(buf), "%x", 0xabc);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "abc");
    n = snprintf(buf, sizeof(buf), "%.0x", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.0x", 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%.3x", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%.4x", 0xff);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "00ff");
    n = snprintf(buf, sizeof(buf), "%.4X", 0xff);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "00FF");
    n = snprintf(buf, sizeof(buf), "%.1x", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "x%x y", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "x10 y");
    n = snprintf(buf, sizeof(buf), "%x%x", 1, 2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "12");
    n = snprintf(buf, sizeof(buf), "%x", 0xdeadu);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "dead");
    n = snprintf(buf, sizeof(buf), "%X", 0xdeadu);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "DEAD");
    n = snprintf(buf, 1, "%x", 16);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, 4, "%x", 255);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, 0, "%x", 16);
    EXPECT_EQ_INT(n, 2);
    n = snprintf(buf, sizeof(buf), "%.8x", 0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "000000ff");
    n = snprintf(buf, sizeof(buf), "%.2x", 0x123);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "123");
    n = snprintf(buf, sizeof(buf), "%x", UINT_MAX);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "ffffffff");
    n = snprintf(buf, sizeof(buf), "%X", UINT_MAX);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "FFFFFFFF");
    n = snprintf(buf, sizeof(buf), "%.10x", UINT_MAX);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "00ffffffff");
    n = snprintf(buf, sizeof(buf), "%.10X", UINT_MAX);
    if (UINT_MAX == 4294967295u)
        EXPECT_EQ_STR(buf, "00FFFFFFFF");
    n = snprintf(buf, sizeof(buf), "%5x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%5X", 255);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   FF");
    n = snprintf(buf, sizeof(buf), "%-5X", 255);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "FF   ");
    n = snprintf(buf, sizeof(buf), "%05x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00010");
    n = snprintf(buf, sizeof(buf), "%05X", 255);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "000FF");
    n = snprintf(buf, sizeof(buf), "%08x", 0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "000000ff");
    n = snprintf(buf, sizeof(buf), "%#x", 255);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0xff");
    n = snprintf(buf, sizeof(buf), "%#x", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%#08x", 0);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000000");
    n = snprintf(buf, sizeof(buf), "%#x", 0xabc);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0xabc");
    n = snprintf(buf, sizeof(buf), "%#X", 255);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0XFF");
    n = snprintf(buf, sizeof(buf), "%#X", 0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
    n = snprintf(buf, sizeof(buf), "%#X", 0xabc);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0XABC");
    n = snprintf(buf, sizeof(buf), "%5.3x", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "  001");
    n = snprintf(buf, sizeof(buf), "%8.4x", 0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    00ff");
    n = snprintf(buf, sizeof(buf), "%*x", 5, 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%.*x", 3, 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%*.*x", 8, 4, 0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    00ff");
    n = snprintf(buf, sizeof(buf), "%#5x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, " 0x10");
    n = snprintf(buf, sizeof(buf), "%-#5x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0x10 ");
    n = snprintf(buf, sizeof(buf), "%#05x", 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "0x010");
    n = snprintf(buf, sizeof(buf), "%#*.*x", 8, 4, 0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "  0x00ff");
    n = snprintf(buf, sizeof(buf), "%lx", 0xffUL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%llx", 0xffULL);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%llx", ULLONG_MAX);
    if (ULLONG_MAX == 18446744073709551615ULL)
        EXPECT_EQ_STR(buf, "ffffffffffffffff");
    n = snprintf(buf, sizeof(buf), "%zx", (size_t)0xff);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%lX", 0xabcUL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "ABC");
    n = snprintf(buf, sizeof(buf), "%llX", 0xabcULL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "ABC");
    n = snprintf(buf, sizeof(buf), "%zX", (size_t)0xabc);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "ABC");
    n = snprintf(buf, sizeof(buf), "%5lx", 16UL);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5zx", (size_t)16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.3lx", 1UL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08lx", 0xffUL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "000000ff");
    n = snprintf(buf, sizeof(buf), "%.3llx", 1ULL);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08zx", (size_t)0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "000000ff");
    n = snprintf(buf, sizeof(buf), "%#lx", 255UL);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0xff");
    n = snprintf(buf, sizeof(buf), "%#5llX", 16ULL);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, " 0X10");
    n = snprintf(buf, sizeof(buf), "%hx", (unsigned short)0xff);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%hX", (unsigned short)0xabc);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "ABC");
    n = snprintf(buf, sizeof(buf), "%5hx", (unsigned short)16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "   10");
    n = snprintf(buf, sizeof(buf), "%-5hx", (unsigned short)16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.3hx", (unsigned short)1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "001");
    n = snprintf(buf, sizeof(buf), "%08hx", (unsigned short)0xff);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "000000ff");
    n = snprintf(buf, sizeof(buf), "%#hx", (unsigned short)255);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_STR(buf, "0xff");
    n = snprintf(buf, sizeof(buf), "%hhx", (unsigned char)0xff);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "ff");
    n = snprintf(buf, sizeof(buf), "%*x", 0, 16);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "10");
    n = snprintf(buf, sizeof(buf), "%*x", -5, 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "10   ");
    n = snprintf(buf, sizeof(buf), "%.*x", 0, 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%.*x", 0, 1);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "1");
    n = snprintf(buf, sizeof(buf), "%*.*x", 8, 0, 0);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "        ");
    n = snprintf(buf, sizeof(buf), "%#.0x", 0);
    EXPECT_EQ_INT(n, 0);
    EXPECT_EQ_STR(buf, "");
    n = snprintf(buf, sizeof(buf), "%#.0x", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "0x1");
    n = snprintf(buf, sizeof(buf), "%#.0X", 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "0X1");
    n = snprintf(buf, sizeof(buf), "%#8x", 16);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0x10");
    n = snprintf(buf, sizeof(buf), "%#-8x", 16);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0x10    ");
    n = snprintf(buf, sizeof(buf), "%#8X", 255);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0XFF");
    n = snprintf(buf, sizeof(buf), "%#*x", 5, 16);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, " 0x10");
    n = snprintf(buf, sizeof(buf), "%0.5x", 1);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00001");
    n = snprintf(buf, sizeof(buf), "%0.5x", 0);
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "00000");
    n = snprintf(buf, sizeof(buf), "%*.*x", 6, -1, 0xff);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_STR(buf, "    ff");
    n = snprintf(buf, sizeof(buf), "%1x", 0x123);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "123");
    n = snprintf(buf, sizeof(buf), "%-1x", 0x123);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(buf, "123");
    n = snprintf(buf, sizeof(buf), "%zx", (size_t)0);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "0");
}

UTEST_CASE(p)
{
    char buf[256];
    int var;
    char cvar;
    void *ptr = &var;
    int n;

    n = snprintf(buf, sizeof(buf), "%p", (void *)&var);
    EXPECT_GT_INT(n, 0);
    EXPECT_EQ_CHAR(buf[n], '\0');

    n = snprintf(buf, sizeof(buf), "%p", (void *)&cvar);
    EXPECT_GT_INT(n, 0);
    EXPECT_EQ_CHAR(buf[n], '\0');

    n = snprintf(buf, sizeof(buf), "%p", ptr);
    EXPECT_GT_INT(n, 0);
    EXPECT_EQ_CHAR(buf[n], '\0');

    n = snprintf(buf, sizeof(buf), "x%py", (void *)&var);
    EXPECT_GE_INT(n, 3);
    EXPECT_EQ_CHAR(buf[0], 'x');
    EXPECT_EQ_CHAR(buf[n - 1], 'y');
    EXPECT_EQ_CHAR(buf[n], '\0');

    n = snprintf(buf, sizeof(buf), "%p---", (void *)&var);
    EXPECT_GE_INT(n, 4);
    EXPECT_EQ_CHAR(buf[n - 3], '-');
    EXPECT_EQ_CHAR(buf[n - 2], '-');
    EXPECT_EQ_CHAR(buf[n - 1], '-');

    n = snprintf(buf, sizeof(buf), "addr=%p", (void *)&var);
    EXPECT_GE_INT(n, 5);
    EXPECT_EQ_CHAR(buf[0], 'a');
    EXPECT_EQ_CHAR(buf[4], '=');

    n = snprintf(buf, 0, "%p", (void *)&var);
    EXPECT_GT_INT(n, 0);

    n = snprintf(buf, 1, "%p", (void *)&var);
    EXPECT_GT_INT(n, 0);
    EXPECT_EQ_STR(buf, "");

    n = snprintf(buf, sizeof(buf), "%20p", (void *)&var);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%-20p", (void *)&var);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%*p", 20, (void *)&var);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%-*p", 20, (void *)&var);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%*p", 0, (void *)&var);
    EXPECT_GT_INT(n, 0);

    n = snprintf(buf, sizeof(buf), "%*p", -20, (void *)&var);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%5p", (void *)&var);
    EXPECT_GE_INT(n, 5);

    n = snprintf(buf, sizeof(buf), "%-5p", (void *)&var);
    EXPECT_GE_INT(n, 5);
}

UTEST_CASE(mix)
{
    char buf[256];
    int n;

    n = snprintf(buf, sizeof(buf), "%-*c", 5, 'x');
    EXPECT_EQ_INT(n, 5);
    EXPECT_EQ_STR(buf, "x    ");

    n = snprintf(buf, sizeof(buf), "%-*.*s", 8, 3, "hello");
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "hel     ");

    n = snprintf(buf, sizeof(buf), "%-*.*ld", 8, 4, 42L);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0042    ");

    n = snprintf(buf, sizeof(buf), "%-*.*li", 8, 4, 42L);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0042    ");

    n = snprintf(buf, sizeof(buf), "%#-*.*lo", 8, 4, 64UL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0100    ");

    n = snprintf(buf, sizeof(buf), "%#-*.*lx", 8, 4, 0xffUL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0x00ff  ");

    n = snprintf(buf, sizeof(buf), "%#-*.*lX", 8, 4, 0xffUL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0X00FF  ");

    n = snprintf(buf, sizeof(buf), "%-*.*lu", 8, 4, 42UL);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0042    ");

    n = snprintf(buf, sizeof(buf), "%-*p", 20, (void *)&n);
    EXPECT_GE_INT(n, 20);

    n = snprintf(buf, sizeof(buf), "%*.*lld", 10, 5, 42LL);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "     00042");

    n = snprintf(buf, sizeof(buf), "%-*.*lld", 10, 5, 42LL);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "00042     ");

    n = snprintf(buf, sizeof(buf), "%*.*hd", 8, 4, (short)42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");

    n = snprintf(buf, sizeof(buf), "%*.*zu", 8, 4, (size_t)42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");

    n = snprintf(buf, sizeof(buf), "%#*.*llo", 10, 4, 64ULL);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "      0100");

    n = snprintf(buf, sizeof(buf), "%#*.*llx", 10, 4, 0xffULL);
    EXPECT_EQ_INT(n, 10);
    EXPECT_EQ_STR(buf, "    0x00ff");

    n = snprintf(buf, sizeof(buf), "%*.*hu", 8, 4, (unsigned short)42);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "    0042");

    n = snprintf(buf, sizeof(buf), "%08ld", 42L);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000042");

    n = snprintf(buf, sizeof(buf), "%#08o", 8u);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "00000010");

    n = snprintf(buf, sizeof(buf), "%#08x", 0xffu);
    EXPECT_EQ_INT(n, 8);
    EXPECT_EQ_STR(buf, "0x0000ff");

    n = snprintf(buf, sizeof(buf), "%hhd %hhu %hho %hhx", (signed char)-1,
                 (unsigned char)255, (unsigned char)8, (unsigned char)0xff);
    EXPECT_EQ_STR(buf, "-1 255 10 ff");
}

UTEST_SUITE(printf)
{
    UTEST_RUNCASE(out);
    UTEST_RUNCASE(c);
    UTEST_RUNCASE(s);
    UTEST_RUNCASE(di);
    UTEST_RUNCASE(o);
    UTEST_RUNCASE(u);
    UTEST_RUNCASE(x);
    UTEST_RUNCASE(p);
    UTEST_RUNCASE(mix);
}
