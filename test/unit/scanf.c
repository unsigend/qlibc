#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <utest.h>

UTEST_CASE(in)
{
    int n;

    n = sscanf("", "");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("x", "x");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("xy", "xy");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("hello", "hello");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("a b", "a b");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("x", "y");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("", "x");
    EXPECT_EQ_INT(n, -1);

    n = sscanf("x", "");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("x y", "x y");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("%", "%%");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("%%", "%%%%");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("50%", "50%%");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("x%y", "x%%y");
    EXPECT_EQ_INT(n, 0);

    n = sscanf("", "%%");
    EXPECT_EQ_INT(n, -1);

    n = sscanf("x", "%%");
    EXPECT_EQ_INT(n, 0);
}

UTEST_CASE(in_c)
{
    char buf[16];
    char ch;
    int n, d;

    n = sscanf("a", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'a');

    n = sscanf("A", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'A');

    n = sscanf("0", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, '0');

    n = sscanf(" ", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, ' ');

    n = sscanf("\n", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, '\n');

    n = sscanf("\t", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, '\t');

    n = sscanf("", "%c", &ch);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("ab", "%c%c", &ch, buf);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'a');
    EXPECT_EQ_INT((unsigned char)buf[0], 'b');

    n = sscanf("abc", "%c%c%c", &ch, buf, buf + 1);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT((unsigned char)ch, 'a');
    EXPECT_EQ_INT((unsigned char)buf[0], 'b');
    EXPECT_EQ_INT((unsigned char)buf[1], 'c');

    n = sscanf("xay", "x%cy", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'a');

    n = sscanf("a\n", "%c%c", &ch, buf);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'a');
    EXPECT_EQ_INT((unsigned char)buf[0], '\n');

    n = sscanf("  x", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, ' ');

    n = sscanf("xy", "%1c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'x');

    n = sscanf("xyz", "%2c", buf);
    buf[2] = '\0';
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "xy");

    n = sscanf("hello", "%3c", buf);
    buf[3] = '\0';
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(buf, "hel");

    /* %5c needs exactly 5 characters: input failure before any conversion */
    n = sscanf("ab", "%5c", buf);
    EXPECT_EQ_INT(n, EOF);

    /* failure after one conversion returns the count so far */
    n = sscanf("xab", "%c%5c", &ch, buf);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'x');

    n = sscanf("x", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'x');

    n = sscanf("\x7f", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 0x7f);

    n = sscanf("\r", "%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, '\r');

    n = sscanf("a b", "%c %c", &ch, buf);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'a');
    EXPECT_EQ_INT((unsigned char)buf[0], 'b');

    n = sscanf("a\tb", "%c%c", &ch, buf);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'a');
    EXPECT_EQ_INT((unsigned char)buf[0], '\t');

    n = sscanf("xy", "%c%c", &ch, buf);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'x');
    EXPECT_EQ_INT((unsigned char)buf[0], 'y');

    n = sscanf("x", "x%c", &ch);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("ay", "%cy", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'a');

    n = sscanf("1 42 x", "%c %d %c", &ch, &d, buf);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT((unsigned char)ch, '1');
    EXPECT_EQ_INT(d, 42);
    EXPECT_EQ_INT((unsigned char)buf[0], 'x');

    n = sscanf("1 42", "%c %d", &ch, &d);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, '1');
    EXPECT_EQ_INT(d, 42);

    n = sscanf("1234", "%2c%2c", buf, buf + 2);
    buf[4] = '\0';
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(buf, "1234");

    n = sscanf("ab", "%*c%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'b');

    n = sscanf("xyz", "%*c%*c%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'z');

    n = sscanf("abcd", "%*2c%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'c');
}

UTEST_CASE(in_s)
{
    char a[64], b[64], c[64];
    int n;

    n = sscanf("hello", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hello");

    n = sscanf("a", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "a");

    n = sscanf("", "%s", a);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("  world", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "world");

    n = sscanf("\t\n foo", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "foo");

    n = sscanf("hello world", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hello");

    n = sscanf("a b c", "%s%s%s", a, b, c);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(a, "a");
    EXPECT_EQ_STR(b, "b");
    EXPECT_EQ_STR(c, "c");

    n = sscanf("foo bar baz", "%s%s%s", a, b, c);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_STR(a, "foo");
    EXPECT_EQ_STR(b, "bar");
    EXPECT_EQ_STR(c, "baz");

    n = sscanf("   ", "%s", a);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("x", "x%s", a);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("x y", "x %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "y");

    n = sscanf("hello", "%3s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hel");

    n = sscanf("ab", "%5s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "ab");

    n = sscanf("abcdef", "%3s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "abc");

    n = sscanf("a b", "%1s%1s", a, b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(a, "a");
    EXPECT_EQ_STR(b, "b");

    n = sscanf("hello\nworld", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hello");

    n = sscanf("n=test", "n=%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "test");

    n = sscanf("id:foo", "id:%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "foo");

    n = sscanf("x42", "x%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "42");

    n = sscanf("word\trest", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "word");

    n = sscanf("one two", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "one");

    n = sscanf("a b", "%s %s", a, b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(a, "a");
    EXPECT_EQ_STR(b, "b");

    n = sscanf("single", "%10s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "single");

    n = sscanf("toolong", "%3s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "too");

    n = sscanf("x", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "x");

    n = sscanf("  x  ", "%s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "x");

    n = sscanf("skip me", "%*s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "me");

    n = sscanf("a b c", "%*s %*s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "c");

    n = sscanf("hello world", "%*5s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "world");
}

UTEST_CASE(in_d)
{
    int n, v, a, b, c;
    long ld;
    long long lld;
    short hd;
    signed char hhd;
    ptrdiff_t zd;

    n = sscanf("0", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 0);
    n = sscanf("1", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 1);
    n = sscanf("42", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("-1", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -1);
    n = sscanf("-42", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -42);
    n = sscanf("+99", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 99);
    n = sscanf("  123", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 123);
    n = sscanf("\t\n  -7", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -7);
    n = sscanf("9", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 9);
    n = sscanf("99", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 99);
    n = sscanf("100", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 100);
    n = sscanf("-9", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -9);
    n = sscanf("-100", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -100);
    n = sscanf("1234567890", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 1234567890);
    n = sscanf("-1234567890", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -1234567890);

    if (INT_MAX == 2147483647) {
        n = sscanf("2147483647", "%d", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_INT(v, INT_MAX);
    }
    if (INT_MIN == (-2147483647 - 1)) {
        n = sscanf("-2147483648", "%d", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_INT(v, INT_MIN);
    }

    n = sscanf("x42", "%d", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("", "%d", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("   ", "%d", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("abc", "%d", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("42abc", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("0x10", "%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 0);
    n = sscanf("x42", "x%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("x42y", "x%dy", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("n=42", "n=%d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);

    n = sscanf("12 34", "%d %d", &a, &b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT(a, 12);
    EXPECT_EQ_INT(b, 34);
    n = sscanf("1 2 3", "%d%d%d", &a, &b, &c);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT(a, 1);
    EXPECT_EQ_INT(b, 2);
    EXPECT_EQ_INT(c, 3);
    n = sscanf("1", "%d %d", &a, &b);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(a, 1);

    n = sscanf("42", "%3d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("12345", "%3d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 123);
    n = sscanf("12345", "%5d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 12345);
    n = sscanf("-99", "%5d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -99);
    n = sscanf("-123", "%4d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -123);
    n = sscanf("12", "%10d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 12);
    n = sscanf("  42", "%5d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);

    n = sscanf("42", "%ld", &ld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(ld, 42L);
    n = sscanf("-123", "%ld", &ld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(ld, -123L);
    n = sscanf("42", "%lld", &lld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(lld, 42LL);
    n = sscanf("-123", "%lld", &lld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(lld, -123LL);
    n = sscanf("42", "%hd", &hd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(hd, 42);
    n = sscanf("-123", "%hd", &hd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(hd, -123);
    n = sscanf("42", "%hhd", &hhd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(hhd, 42);
    n = sscanf("42", "%zd", &zd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(zd, 42);

    n = sscanf("1 2", "%*d %d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 2);
    n = sscanf("99 42", "%*d %d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("12345", "%*3d %d", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 45);
}

UTEST_CASE(in_i)
{
    int n, v, a, b, c;
    long ld;
    long long lld;
    short hd;
    signed char hhd;
    ptrdiff_t zd;

    n = sscanf("42", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("0", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 0);
    n = sscanf("-42", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -42);
    n = sscanf("+99", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 99);
    n = sscanf("0x10", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 16);
    n = sscanf("0X10", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 16);
    n = sscanf("0x1a", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 26);
    n = sscanf("0xff", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 255);
    n = sscanf("0xFF", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 255);
    n = sscanf("-0x10", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -16);
    n = sscanf("+0x20", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 32);
    n = sscanf("  0x1a", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 26);
    n = sscanf("010", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 8);
    n = sscanf("012", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 10);
    n = sscanf("07", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 7);
    n = sscanf("08", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 0);
    n = sscanf("0177", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 127);
    n = sscanf("-010", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, -8);
    n = sscanf("  077", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 63);

    if (INT_MAX == 2147483647) {
        n = sscanf("0x7fffffff", "%i", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_INT(v, INT_MAX);
    }

    n = sscanf("x42", "%i", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("", "%i", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("   ", "%i", &v);
    EXPECT_EQ_INT(n, -1);
    /* a 0x prefix without hex digits is a matching failure */
    n = sscanf("0x", "%i", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("0xg", "%i", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("42abc", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 42);
    n = sscanf("0x10g", "%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 16);
    n = sscanf("n=0x1a", "n=%i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 26);

    n = sscanf("0x10 010 10", "%i %i %i", &a, &b, &c);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT(a, 16);
    EXPECT_EQ_INT(b, 8);
    EXPECT_EQ_INT(c, 10);

    n = sscanf("0x10", "%5i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 16);
    n = sscanf("0x123", "%3i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 1);
    n = sscanf("010", "%4i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 8);

    n = sscanf("0x10", "%li", &ld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(ld, 16L);
    n = sscanf("010", "%li", &ld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(ld, 8L);
    n = sscanf("0x10", "%lli", &lld);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(lld, 16LL);
    n = sscanf("0x10", "%hi", &hd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(hd, 16);
    n = sscanf("0x1a", "%hhi", &hhd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(hhd, 26);
    n = sscanf("0x10", "%zi", &zd);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(zd, 16);

    n = sscanf("1 2", "%*i %i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 2);
    n = sscanf("0x10 20", "%*i %i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 20);
    n = sscanf("12345", "%*3i %i", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(v, 45);
}

UTEST_CASE(in_o)
{
    int n;
    unsigned u, u2;
    unsigned long lu;
    unsigned long long llu;
    unsigned short hu;
    unsigned char hhu;
    size_t zu;

    n = sscanf("0", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 0u);
    n = sscanf("1", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 1u);
    n = sscanf("7", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 7u);
    n = sscanf("10", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 8u);
    n = sscanf("12", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 10u);
    n = sscanf("77", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 63u);
    n = sscanf("100", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 64u);
    n = sscanf("777", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 511u);
    n = sscanf("0777", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 511u);
    n = sscanf("  77", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 63u);

    if (UINT_MAX == 4294967295u) {
        n = sscanf("037777777777", "%o", &u);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(u, UINT_MAX);
    }

    n = sscanf("8", "%o", &u);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("08", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 0u);
    n = sscanf("x77", "%o", &u);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("", "%o", &u);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("   ", "%o", &u);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("77abc", "%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 63u);
    n = sscanf("n=77", "n=%o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 63u);

    n = sscanf("10 20", "%o %o", &u, &u2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_UINT(u, 8u);
    EXPECT_EQ_UINT(u2, 16u);

    n = sscanf("12345", "%3o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 83u);

    n = sscanf("77", "%lo", &lu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(lu, 63UL);
    n = sscanf("77", "%llo", &llu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(llu, 63ULL);
    n = sscanf("177", "%ho", &hu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hu, 127u);
    n = sscanf("377", "%hho", &hhu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hhu, 0xffu);
    n = sscanf("77", "%zo", &zu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(zu, 63u);

    n = sscanf("10 20", "%*o %o", &u2);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u2, 16u);
    n = sscanf("123 77", "%*3o %o", &u2);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u2, 63u);
}

UTEST_CASE(in_u)
{
    int n;
    unsigned v, a, b;
    unsigned long lu;
    unsigned long long llu;
    unsigned short hu;
    unsigned char hhu;
    size_t zu;

    n = sscanf("0", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0u);
    n = sscanf("1", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 1u);
    n = sscanf("42", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 42u);
    n = sscanf("  123", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 123u);
    n = sscanf("\t\n  99", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 99u);
    n = sscanf("1234567890", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 1234567890u);

    if (UINT_MAX == 4294967295u) {
        n = sscanf("4294967295", "%u", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, UINT_MAX);
    }

    n = sscanf("x42", "%u", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("", "%u", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("   ", "%u", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("abc", "%u", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("42abc", "%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 42u);
    n = sscanf("x42", "x%u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 42u);

    n = sscanf("12 34", "%u %u", &a, &b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_UINT(a, 12u);
    EXPECT_EQ_UINT(b, 34u);

    n = sscanf("42", "%3u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 42u);
    n = sscanf("12345", "%3u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 123u);

    n = sscanf("42", "%lu", &lu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(lu, 42UL);
    n = sscanf("42", "%llu", &llu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(llu, 42ULL);
    n = sscanf("42", "%hu", &hu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hu, 42u);
    n = sscanf("42", "%hhu", &hhu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hhu, 42u);
    n = sscanf("42", "%zu", &zu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(zu, 42u);

    n = sscanf("1 2", "%*u %u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 2u);
    n = sscanf("12345", "%*3u %u", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 45u);
}

UTEST_CASE(in_x)
{
    int n;
    unsigned v, a, b;
    unsigned long lu;
    unsigned long long llu;
    unsigned short hu;
    unsigned char hhu;
    size_t zu;

    n = sscanf("0", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0u);
    n = sscanf("1", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 1u);
    n = sscanf("a", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 10u);
    n = sscanf("A", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 10u);
    n = sscanf("f", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 15u);
    n = sscanf("F", "%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 15u);
    n = sscanf("10", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 16u);
    n = sscanf("ff", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 255u);
    n = sscanf("FF", "%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 255u);
    n = sscanf("0x10", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 16u);
    n = sscanf("0X1a", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 26u);
    n = sscanf("0XABC", "%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0xabcu);
    n = sscanf("abcdef", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0xabcdefu);
    n = sscanf("ABCDEF", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0xabcdefu);
    n = sscanf("aBcDeF", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0xabcdefu);
    n = sscanf("  0x20", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 32u);
    n = sscanf("  0X20", "%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 32u);

    if (INT_MAX == 2147483647) {
        n = sscanf("7fffffff", "%x", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, (unsigned)INT_MAX);
        n = sscanf("7FFFFFFF", "%X", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, (unsigned)INT_MAX);
    }
    if (UINT_MAX == 4294967295u) {
        n = sscanf("ffffffff", "%x", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, UINT_MAX);
        n = sscanf("FFFFFFFF", "%X", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, UINT_MAX);
        n = sscanf("DEADBEEF", "%x", &v);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_UINT(v, 0xdeadbeefu);
    }

    n = sscanf("x42", "%x", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("", "%x", &v);
    EXPECT_EQ_INT(n, -1);
    n = sscanf("   ", "%x", &v);
    EXPECT_EQ_INT(n, -1);
    /* a 0x prefix without hex digits is a matching failure */
    n = sscanf("0x", "%x", &v);
    EXPECT_EQ_INT(n, 0);
    n = sscanf("42g", "%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0x42u);
    n = sscanf("42G", "%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0x42u);
    n = sscanf("n=0x1a", "n=%x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 26u);
    n = sscanf("n=0X1A", "n=%X", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 26u);

    n = sscanf("10 ff", "%x %x", &a, &b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_UINT(a, 16u);
    EXPECT_EQ_UINT(b, 255u);
    n = sscanf("10 FF", "%X %X", &a, &b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_UINT(a, 16u);
    EXPECT_EQ_UINT(b, 255u);

    n = sscanf("0x123", "%5x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0x123u);

    n = sscanf("ff", "%lx", &lu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(lu, 255UL);
    n = sscanf("FF", "%lX", &lu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(lu, 255UL);
    n = sscanf("ff", "%hx", &hu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hu, 255u);
    n = sscanf("ff", "%hhx", &hhu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(hhu, 255u);
    n = sscanf("deadbeef", "%llx", &llu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(llu, 0xdeadbeefULL);
    n = sscanf("ff", "%zx", &zu);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(zu, 255u);

    n = sscanf("10 ff", "%*x %x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 255u);
    n = sscanf("0x123 ab", "%*5x %x", &v);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(v, 0xabu);
}

UTEST_CASE(in_p)
{
    char fmt[64];
    int n;
    int var;
    char cvar;
    int arr[4];
    void *q, *p1, *p2;

    n = snprintf(fmt, sizeof(fmt), "%p", (void *)&var);
    EXPECT_GT_INT(n, 0);
    n = sscanf(fmt, "%p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&var);

    n = snprintf(fmt, sizeof(fmt), "%p", (void *)&cvar);
    EXPECT_GT_INT(n, 0);
    n = sscanf(fmt, "%p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&cvar);

    n = snprintf(fmt, sizeof(fmt), "%p", (void *)&arr[0]);
    n = sscanf(fmt, "%p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&arr[0]);

    n = sscanf("", "%p", &q);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("   ", "%p", &q);
    EXPECT_EQ_INT(n, -1);

    n = sscanf("xyz", "%p", &q);
    EXPECT_EQ_INT(n, 0);

    n = snprintf(fmt, sizeof(fmt), "addr=%p", (void *)&var);
    n = sscanf(fmt, "addr=%p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&var);

    n = snprintf(fmt, sizeof(fmt), "%p %p", (void *)&var, (void *)&cvar);
    n = sscanf(fmt, "%p %p", &p1, &p2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_PTR(p1, (void *)&var);
    EXPECT_EQ_PTR(p2, (void *)&cvar);

    n = snprintf(fmt, sizeof(fmt), "%pxxx", (void *)&var);
    n = sscanf(fmt, "%p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&var);

    n = snprintf(fmt, sizeof(fmt), "%p %p", (void *)&var, (void *)&cvar);
    n = sscanf(fmt, "%*p %p", &q);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_PTR(q, (void *)&cvar);
}

UTEST_CASE(in_mix)
{
    char a[64], b[64], ch;
    int n, d, d1, d2;
    short hd;
    signed char hhd;
    long ld;
    long long lld;
    unsigned u;
    unsigned char hhu;
    unsigned short hu;
    unsigned long lu;
    unsigned long long llu;
    size_t z;
    void *p;

    n = sscanf("1 2", "%*d %d", &d);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(d, 2);

    n = sscanf("12345", "%*3d %d", &d);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(d, 45);

    n = sscanf("1 2 3", "%hd %ld %lld", &hd, &ld, &lld);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT(hd, 1);
    EXPECT_EQ_INT(ld, 2L);
    EXPECT_EQ_INT(lld, 3LL);

    n = sscanf("0x10 42", "%*i %d", &d);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(d, 42);

    n = sscanf("1 2 3", "%hu %lu %llu", &hu, &lu, &llu);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_UINT(hu, 1u);
    EXPECT_EQ_UINT(lu, 2UL);
    EXPECT_EQ_UINT(llu, 3ULL);

    n = sscanf("12345", "%*3u %u", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 45u);

    n = sscanf("10 77", "%*o %o", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 63u);

    n = sscanf("0x10 ff", "%*x %x", &u);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(u, 255u);

    n = sscanf("skip me", "%*s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "me");

    n = sscanf("foo bar baz", "%*s %*s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "baz");

    n = sscanf("hello world", "%*5s %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "world");

    n = sscanf("ab", "%*c%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'b');

    n = sscanf("xyz", "%*2c%c", &ch);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT((unsigned char)ch, 'z');

    {
        char fmt[64];
        int x, y;

        n = snprintf(fmt, sizeof(fmt), "%p %p", (void *)&x, (void *)&y);
        n = sscanf(fmt, "%*p %p", &p);
        EXPECT_EQ_INT(n, 1);
        EXPECT_EQ_PTR(p, (void *)&y);
    }

    n = sscanf("42", "%zu", &z);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_UINT(z, 42u);

    n = sscanf("42 foo 0xff", "%d %3s %x", &d, a, &u);
    EXPECT_EQ_INT(n, 3);
    EXPECT_EQ_INT(d, 42);
    EXPECT_EQ_STR(a, "foo");
    EXPECT_EQ_UINT(u, 255u);

    n = sscanf("id:123 name:test", "id:%d name:%s", &d, a);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT(d, 123);
    EXPECT_EQ_STR(a, "test");

    n = sscanf("skip 1 2", "%*s %d %d", &d1, &d2);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT(d1, 1);
    EXPECT_EQ_INT(d2, 2);

    n = sscanf("1 x hello", "%*d %c %s", &ch, a);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT((unsigned char)ch, 'x');
    EXPECT_EQ_STR(a, "hello");

    n = sscanf("0x10 010", "%x %lo", &u, &lu);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_UINT(u, 16u);
    EXPECT_EQ_UINT(lu, 8UL);

    n = sscanf("     42 12345", "%d %ld", &d, &ld);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT(d, 42);
    EXPECT_EQ_INT(ld, 12345L);

    n = sscanf("  hello   world  ", "%s %s", a, b);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_STR(a, "hello");
    EXPECT_EQ_STR(b, "world");

    n = sscanf("50% done", "50%% %s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "done");

    n = sscanf("100%", "%d%%", &d);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(d, 100);

    n = sscanf("42 abcdef", "%d %3s", &d, a);
    EXPECT_EQ_INT(n, 2);
    EXPECT_EQ_INT(d, 42);
    EXPECT_EQ_STR(a, "abc");

    n = sscanf("1 2 3 4", "%hhd %hd %d %ld", &hhd, &hd, &d, &ld);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_INT(hhd, 1);
    EXPECT_EQ_INT(hd, 2);
    EXPECT_EQ_INT(d, 3);
    EXPECT_EQ_INT(ld, 4L);

    n = sscanf("1 2 3 4", "%hhu %hu %u %lu", &hhu, &hu, &u, &lu);
    EXPECT_EQ_INT(n, 4);
    EXPECT_EQ_UINT(hhu, 1u);
    EXPECT_EQ_UINT(hu, 2u);
    EXPECT_EQ_UINT(u, 3u);
    EXPECT_EQ_UINT(lu, 4UL);

    n = sscanf("12345", "%3d", &d);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_INT(d, 123);

    n = sscanf("hello", "%5s", a);
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hello");

    n = sscanf("hello", "%3c", a);
    a[3] = '\0';
    EXPECT_EQ_INT(n, 1);
    EXPECT_EQ_STR(a, "hel");
}

UTEST_SUITE(scanf)
{
    UTEST_RUNCASE(in);
    UTEST_RUNCASE(in_c);
    UTEST_RUNCASE(in_s);
    UTEST_RUNCASE(in_d);
    UTEST_RUNCASE(in_i);
    UTEST_RUNCASE(in_o);
    UTEST_RUNCASE(in_u);
    UTEST_RUNCASE(in_x);
    UTEST_RUNCASE(in_p);
    UTEST_RUNCASE(in_mix);
}
