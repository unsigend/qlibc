#include <stdlib.h>
#include <string.h>
#include <utest.h>

UTEST_CASE(memchr)
{
    char one[16];

    EXPECT_NULL(memchr("abcd", 'z', 4));
    strcpy(one, "abcd");
    EXPECT_EQ_PTR(memchr(one, 'c', 4), one + 2);
    EXPECT_EQ_PTR(memchr(one, ~0xff | 'c', 4), one + 2);
    EXPECT_EQ_PTR(memchr(one, 'd', 4), one + 3);
    EXPECT_EQ_PTR(memchr(one, 'a', 4), one);
    EXPECT_EQ_PTR(memchr(one, '\0', 5), one + 4);
    strcpy(one, "ababa");
    EXPECT_EQ_PTR(memchr(one, 'b', 5), one + 1);
    EXPECT_NULL(memchr(one, 'b', 0));
    EXPECT_EQ_PTR(memchr(one, 'a', 1), one);
    strcpy(one, "a\203b");
    EXPECT_EQ_PTR(memchr(one, 0203, 3), one + 1);
}

UTEST_CASE(memcmp)
{
    EXPECT_EQ_INT(memcmp("a", "a", 1), 0);
    EXPECT_EQ_INT(memcmp("abc", "abc", 3), 0);
    EXPECT_TRUE(memcmp("abcd", "abcf", 4) < 0);
    EXPECT_TRUE(memcmp("abcf", "abcd", 4) > 0);
    EXPECT_TRUE(memcmp("a\203", "a\003", 2) > 0);
    EXPECT_TRUE(memcmp("a\003", "a\203", 2) < 0);
    EXPECT_EQ_INT(memcmp("abcf", "abcd", 3), 0);
    EXPECT_EQ_INT(memcmp("abc", "def", 0), 0);
}

UTEST_CASE(memcpy)
{
    char one[32];
    char two[32];

    EXPECT_EQ_PTR(memcpy(one, "abc", 4), one);
    EXPECT_EQ_STR(one, "abc");
    strcpy(one, "abcdefgh");
    memcpy(one + 1, "xyz", 2);
    EXPECT_EQ_STR(one, "axydefgh");
    strcpy(one, "abc");
    memcpy(one, "xyz", 0);
    EXPECT_EQ_STR(one, "abc");
    strcpy(one, "hi there");
    strcpy(two, "foo");
    memcpy(two, one, 9);
    EXPECT_EQ_STR(two, "hi there");
    EXPECT_EQ_STR(one, "hi there");
}

UTEST_CASE(memmove)
{
    char one[32];
    char two[32];

    EXPECT_EQ_PTR(memmove(one, "abc", 4), one);
    EXPECT_EQ_STR(one, "abc");
    strcpy(one, "abcdefgh");
    memmove(one + 1, "xyz", 2);
    EXPECT_EQ_STR(one, "axydefgh");
    strcpy(one, "abc");
    memmove(one, "xyz", 0);
    EXPECT_EQ_STR(one, "abc");
    strcpy(one, "hi there");
    strcpy(two, "foo");
    memmove(two, one, 9);
    EXPECT_EQ_STR(two, "hi there");
    EXPECT_EQ_STR(one, "hi there");
    strcpy(one, "abcdefgh");
    memmove(one + 1, one, 9);
    EXPECT_EQ_STR(one, "aabcdefgh");
    strcpy(one, "abcdefgh");
    memmove(one + 1, one + 2, 7);
    EXPECT_EQ_STR(one, "acdefgh");
    strcpy(one, "abcdefgh");
    memmove(one, one, 9);
    EXPECT_EQ_STR(one, "abcdefgh");
}

UTEST_CASE(memset)
{
    char one[16];
    int i;

    strcpy(one, "abcdefgh");
    EXPECT_EQ_PTR(memset(one + 1, 'x', 3), one + 1);
    EXPECT_EQ_STR(one, "axxxefgh");
    memset(one + 2, 'y', (0));
    EXPECT_EQ_STR(one, "axxxefgh");
    memset(one + 5, 0, 1);
    EXPECT_EQ_STR(one, "axxxe");
    EXPECT_EQ_STR(one + 6, "gh");
    memset(one + 2, 010045, 1);
    EXPECT_EQ_STR(one, "ax\045xe");
    memset(one, 0x101, sizeof(one));
    for (i = 0; i < (int)sizeof(one); i++)
        EXPECT_EQ_CHAR(one[i], '\01');
}

UTEST_CASE(strcat)
{
    char one[32];
    char two[16];

    strcpy(one, "ijk");
    EXPECT_EQ_PTR(strcat(one, "lmn"), one);
    EXPECT_EQ_STR(one, "ijklmn");
    strcpy(one, "x");
    strcat(one, "yz");
    EXPECT_EQ_STR(one, "xyz");
    EXPECT_EQ_STR(one + 4, "mn");
    strcpy(one, "gh");
    strcpy(two, "ef");
    strcat(one, two);
    EXPECT_EQ_STR(one, "ghef");
    EXPECT_EQ_STR(two, "ef");
    strcpy(one, "");
    strcat(one, "");
    EXPECT_EQ_STR(one, "");
    strcpy(one, "ab");
    strcat(one, "");
    EXPECT_EQ_STR(one, "ab");
    strcpy(one, "");
    strcat(one, "cd");
    EXPECT_EQ_STR(one, "cd");
}

UTEST_CASE(strchr)
{
    char one[16];

    EXPECT_NULL(strchr("abcd", 'z'));
    strcpy(one, "abcd");
    EXPECT_EQ_PTR(strchr(one, 'c'), one + 2);
    EXPECT_EQ_PTR(strchr(one, 'd'), one + 3);
    EXPECT_EQ_PTR(strchr(one, 'a'), one);
    EXPECT_EQ_PTR(strchr(one, '\0'), one + 4);
    strcpy(one, "ababa");
    EXPECT_EQ_PTR(strchr(one, 'b'), one + 1);
    strcpy(one, "");
    EXPECT_NULL(strchr(one, 'b'));
    EXPECT_EQ_PTR(strchr(one, '\0'), one);
}

UTEST_CASE(strcmp)
{
    EXPECT_EQ_INT(strcmp("", ""), 0);
    EXPECT_EQ_INT(strcmp("a", "a"), 0);
    EXPECT_EQ_INT(strcmp("abc", "abc"), 0);
    EXPECT_TRUE(strcmp("abc", "abcd") < 0);
    EXPECT_TRUE(strcmp("abcd", "abc") > 0);
    EXPECT_TRUE(strcmp("abcd", "abce") < 0);
    EXPECT_TRUE(strcmp("abce", "abcd") > 0);
    EXPECT_TRUE(strcmp("a\203", "a") > 0);
    EXPECT_TRUE(strcmp("a\203", "a\003") > 0);
}

UTEST_CASE(strcpy)
{
    char one[32];
    char two[32];

    EXPECT_EQ_PTR(strcpy(one, "abcd"), one);
    EXPECT_EQ_STR(one, "abcd");
    strcpy(one, "x");
    EXPECT_EQ_STR(one, "x");
    EXPECT_EQ_STR(one + 2, "cd");
    strcpy(two, "hi there");
    strcpy(one, two);
    EXPECT_EQ_STR(one, "hi there");
    EXPECT_EQ_STR(two, "hi there");
    strcpy(one, "");
    EXPECT_EQ_STR(one, "");
}

UTEST_CASE(strcspn)
{
    EXPECT_EQ_UINT(strcspn("", ""), 0);
    EXPECT_EQ_UINT(strcspn("", "abc"), 0);
    EXPECT_EQ_UINT(strcspn("abc", ""), 3);
    EXPECT_EQ_UINT(strcspn("abc", "abc"), 0);
    EXPECT_EQ_UINT(strcspn("abcba", "qx"), 5);
    EXPECT_EQ_UINT(strcspn("abcba", "cx"), 2);
    EXPECT_EQ_UINT(strcspn("abc", "a"), 0);
    EXPECT_EQ_UINT(strcspn("abc", "b"), 1);
    EXPECT_EQ_UINT(strcspn("abc", "c"), 2);
    EXPECT_EQ_UINT(strcspn("abc", "ab"), 0);
    EXPECT_EQ_UINT(strcspn("abc", "ac"), 0);
    EXPECT_EQ_UINT(strcspn("abc", "bc"), 1);
    EXPECT_EQ_UINT(strcspn("hello", "helo"), 0);
    EXPECT_EQ_UINT(strcspn("hello", "h"), 0);
    EXPECT_EQ_UINT(strcspn("hello", "e"), 1);
    EXPECT_EQ_UINT(strcspn("hello", "l"), 2);
    EXPECT_EQ_UINT(strcspn("hello", "o"), 4);
    EXPECT_EQ_UINT(strcspn("hello", "xyz"), 5);
    EXPECT_EQ_UINT(strcspn("hello", " "), 5);
    EXPECT_EQ_UINT(strcspn("hello world", " "), 5);
    EXPECT_EQ_UINT(strcspn("hello world", "w"), 6);
    EXPECT_EQ_UINT(strcspn("hello,world", ","), 5);
    EXPECT_EQ_UINT(strcspn("hello,world", ",."), 5);
    EXPECT_EQ_UINT(strcspn("path/to/file", "/"), 4);
    EXPECT_EQ_UINT(strcspn("path/to/file", "/\\"), 4);
    EXPECT_EQ_UINT(strcspn("12345", "1"), 0);
    EXPECT_EQ_UINT(strcspn("12345", "5"), 4);
    EXPECT_EQ_UINT(strcspn("12345", "6"), 5);
    EXPECT_EQ_UINT(strcspn("abc123", "123"), 3);
    EXPECT_EQ_UINT(strcspn("abc123", "abc"), 0);
    EXPECT_EQ_UINT(strcspn("123abc", "abc"), 3);
    EXPECT_EQ_UINT(strcspn("123abc", "123"), 0);
    EXPECT_EQ_UINT(strcspn("aaa", "a"), 0);
    EXPECT_EQ_UINT(strcspn("aaa", "b"), 3);
    EXPECT_EQ_UINT(strcspn("aabbcc", "a"), 0);
    EXPECT_EQ_UINT(strcspn("aabbcc", "b"), 2);
    EXPECT_EQ_UINT(strcspn("aabbcc", "c"), 4);
    EXPECT_EQ_UINT(strcspn("aabbcc", "d"), 6);
    EXPECT_EQ_UINT(strcspn("   hello", "h"), 3);
    EXPECT_EQ_UINT(strcspn("   hello", " "), 0);
    EXPECT_EQ_UINT(strcspn("   hello", "helo"), 3);
    EXPECT_EQ_UINT(strcspn("\t\n\vhello", "h"), 3);
    EXPECT_EQ_UINT(strcspn("\t\n\vhello", "\t\n\v"), 0);
    EXPECT_EQ_UINT(strcspn("   \t\n  ", "a"), 7);
    EXPECT_EQ_UINT(strcspn("   \t\n  ", " "), 0);
    EXPECT_EQ_UINT(strcspn("   \t\n  ", "\t"), 3);
    EXPECT_EQ_UINT(strcspn("   \t\n  ", "\n"), 4);
    EXPECT_EQ_UINT(strcspn("test", "t"), 0);
    EXPECT_EQ_UINT(strcspn("test", "e"), 1);
    EXPECT_EQ_UINT(strcspn("test", "s"), 2);
    EXPECT_EQ_UINT(strcspn("test", "x"), 4);
    EXPECT_EQ_UINT(strcspn("prefixsuffix", "s"), 6);
    EXPECT_EQ_UINT(strcspn("prefixsuffix", "pre"), 0);
    EXPECT_EQ_UINT(strcspn("prefixsuffix", "fix"), 3);
    EXPECT_EQ_UINT(strcspn("ABC", "A"), 0);
    EXPECT_EQ_UINT(strcspn("ABC", "B"), 1);
    EXPECT_EQ_UINT(strcspn("ABC", "C"), 2);
    EXPECT_EQ_UINT(strcspn("ABC", "BC"), 1);
    EXPECT_EQ_UINT(strcspn("ABC", "D"), 3);
    EXPECT_EQ_UINT(strcspn("0123456789", "0"), 0);
    EXPECT_EQ_UINT(strcspn("0123456789", "5"), 5);
    EXPECT_EQ_UINT(strcspn("0123456789", "9"), 9);
    EXPECT_EQ_UINT(strcspn("0123456789", "a"), 10);
    EXPECT_EQ_UINT(strcspn("abcdefghijklmnopqrstuvwxyz", "a"), 0);
    EXPECT_EQ_UINT(strcspn("abcdefghijklmnopqrstuvwxyz", "z"), 25);
    EXPECT_EQ_UINT(strcspn("abcdefghijklmnopqrstuvwxyz", "m"), 12);
    EXPECT_EQ_UINT(strcspn("abcdefghijklmnopqrstuvwxyz", "0123456789"), 26);
    EXPECT_EQ_UINT(strcspn("test123", "0123456789"), 4);
    EXPECT_EQ_UINT(strcspn("123test", "0123456789"), 0);
    EXPECT_EQ_UINT(strcspn("test", "0123456789"), 4);
    EXPECT_EQ_UINT(strcspn("111222333", "2"), 3);
    EXPECT_EQ_UINT(strcspn("111222333", "3"), 6);
    EXPECT_EQ_UINT(strcspn("111222333", "4"), 9);
    EXPECT_EQ_UINT(strcspn("ABCDEF", "F"), 5);
    EXPECT_EQ_UINT(strcspn("ABCDEF", "DEF"), 3);
    EXPECT_EQ_UINT(strcspn("a\203b", "\203"), 1);
    EXPECT_EQ_UINT(strcspn("a\203b", "b"), 2);
    EXPECT_EQ_UINT(strcspn("\203abc", "abc"), 1);
}

UTEST_CASE(strdup)
{
    char *p = strdup("abcdef");
    char *e = strdup("");

    EXPECT_NOTNULL(p);
    EXPECT_EQ_STR(p, "abcdef");
    EXPECT_NOTNULL(e);
    EXPECT_EQ_STR(e, "");
    free(p);
    free(e);
}

UTEST_CASE(strlen)
{
    EXPECT_EQ_UINT(strlen(""), 0);
    EXPECT_EQ_UINT(strlen("a"), 1);
    EXPECT_EQ_UINT(strlen("abcd"), 4);
}

UTEST_CASE(strncat)
{
    char one[32];
    char two[16];

    strcpy(one, "ijk");
    EXPECT_EQ_PTR(strncat(one, "lmn", 3), one);
    EXPECT_EQ_STR(one, "ijklmn");
    strcpy(one, "x");
    strncat(one, "yz", 3);
    EXPECT_EQ_STR(one, "xyz");
    EXPECT_EQ_STR(one + 4, "mn");
    strcpy(one, "gh");
    strcpy(two, "ef");
    strncat(one, two, 2);
    EXPECT_EQ_STR(one, "ghef");
    EXPECT_EQ_STR(two, "ef");
    strcpy(one, "");
    strncat(one, "", 1);
    EXPECT_EQ_STR(one, "");
    strcpy(one, "ab");
    strncat(one, "", 1);
    EXPECT_EQ_STR(one, "ab");
    strcpy(one, "");
    strncat(one, "cd", 2);
    EXPECT_EQ_STR(one, "cd");
    strcpy(one, "ab");
    strncat(one, "cdef", 2);
    EXPECT_EQ_STR(one, "abcd");
    strncat(one, "gh", 0);
    EXPECT_EQ_STR(one, "abcd");
    strncat(one, "gh", 2);
    EXPECT_EQ_STR(one, "abcdgh");
}

UTEST_CASE(strncmp)
{
    EXPECT_EQ_INT(strncmp("", "", 99), 0);
    EXPECT_EQ_INT(strncmp("a", "a", 99), 0);
    EXPECT_EQ_INT(strncmp("abc", "abc", 99), 0);
    EXPECT_TRUE(strncmp("abc", "abcd", 99) < 0);
    EXPECT_TRUE(strncmp("abcd", "abc", 99) > 0);
    EXPECT_TRUE(strncmp("abcd", "abce", 99) < 0);
    EXPECT_TRUE(strncmp("abce", "abcd", 99) > 0);
    EXPECT_TRUE(strncmp("a\203", "a", 2) > 0);
    EXPECT_TRUE(strncmp("a\203", "a\003", 2) > 0);
    EXPECT_EQ_INT(strncmp("abce", "abcd", 3), 0);
    EXPECT_EQ_INT(strncmp("abce", "abc", 3), 0);
    EXPECT_TRUE(strncmp("abcd", "abce", 4) < 0);
    EXPECT_EQ_INT(strncmp("abc", "def", 0), 0);
}

UTEST_CASE(strncpy)
{
    char one[32];
    char two[32];

    EXPECT_EQ_PTR(strncpy(one, "abc", 4), one);
    EXPECT_EQ_STR(one, "abc");
    strcpy(one, "abcdefgh");
    strncpy(one, "xyz", 2);
    EXPECT_EQ_STR(one, "xycdefgh");
    strcpy(one, "abcdefgh");
    strncpy(one, "xyz", 3);
    EXPECT_EQ_STR(one, "xyzdefgh");
    strcpy(one, "abcdefgh");
    strncpy(one, "xyz", 4);
    EXPECT_EQ_STR(one, "xyz");
    EXPECT_EQ_STR(one + 4, "efgh");
    strcpy(one, "abcdefgh");
    strncpy(one, "xyz", 5);
    EXPECT_EQ_STR(one, "xyz");
    EXPECT_EQ_STR(one + 4, "");
    EXPECT_EQ_STR(one + 5, "fgh");
    strcpy(one, "abc");
    strncpy(one, "xyz", 0);
    EXPECT_EQ_STR(one, "abc");
    strncpy(one, "", 2);
    EXPECT_EQ_STR(one, "");
    EXPECT_EQ_STR(one + 1, "");
    EXPECT_EQ_STR(one + 2, "c");
    strcpy(one, "hi there");
    strncpy(two, one, 9);
    EXPECT_EQ_STR(two, "hi there");
    EXPECT_EQ_STR(one, "hi there");
}

UTEST_CASE(strpbrk)
{
    char one[32];

    EXPECT_NULL(strpbrk("abcd", "z"));
    strcpy(one, "abcd");
    EXPECT_EQ_PTR(strpbrk(one, "c"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "d"), one + 3);
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_NULL(strpbrk(one, ""));
    EXPECT_EQ_PTR(strpbrk(one, "cb"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "ac"), one);
    strcpy(one, "abcabdea");
    EXPECT_EQ_PTR(strpbrk(one, "b"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "cb"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "db"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "efgh"), one + 6);
    strcpy(one, "");
    EXPECT_NULL(strpbrk(one, "bc"));
    EXPECT_NULL(strpbrk(one, ""));
    strcpy(one, "hello");
    EXPECT_EQ_PTR(strpbrk(one, "h"), one);
    EXPECT_EQ_PTR(strpbrk(one, "e"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "l"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "o"), one + 4);
    EXPECT_EQ_PTR(strpbrk(one, "helo"), one);
    EXPECT_NULL(strpbrk(one, "xyz"));
    EXPECT_NULL(strpbrk(one, "ABC"));
    strcpy(one, "a");
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_EQ_PTR(strpbrk(one, "ab"), one);
    EXPECT_NULL(strpbrk(one, "b"));
    strcpy(one, "abc");
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_EQ_PTR(strpbrk(one, "b"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "c"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "ab"), one);
    EXPECT_EQ_PTR(strpbrk(one, "bc"), one + 1);
    strcpy(one, "12345");
    EXPECT_EQ_PTR(strpbrk(one, "54321"), one);
    EXPECT_EQ_PTR(strpbrk(one, "5"), one + 4);
    EXPECT_NULL(strpbrk(one, "a"));
    strcpy(one, "abc123");
    EXPECT_EQ_PTR(strpbrk(one, "123"), one + 3);
    EXPECT_EQ_PTR(strpbrk(one, "abc"), one);
    strcpy(one, "123abc");
    EXPECT_EQ_PTR(strpbrk(one, "abc"), one + 3);
    EXPECT_EQ_PTR(strpbrk(one, "123"), one);
    strcpy(one, "aaa");
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_NULL(strpbrk(one, "b"));
    strcpy(one, "aabbcc");
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_EQ_PTR(strpbrk(one, "b"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "c"), one + 4);
    EXPECT_NULL(strpbrk(one, "d"));
    strcpy(one, "   hello");
    EXPECT_EQ_PTR(strpbrk(one, " "), one);
    EXPECT_EQ_PTR(strpbrk(one, "h"), one + 3);
    EXPECT_EQ_PTR(strpbrk(one, "helo"), one + 3);
    strcpy(one, "\t\n\vhello");
    EXPECT_EQ_PTR(strpbrk(one, "\t\n\v"), one);
    EXPECT_EQ_PTR(strpbrk(one, "h"), one + 3);
    strcpy(one, "prefixsuffix");
    EXPECT_EQ_PTR(strpbrk(one, "s"), one + 6);
    EXPECT_EQ_PTR(strpbrk(one, "pre"), one);
    EXPECT_EQ_PTR(strpbrk(one, "fix"), one + 3);
    strcpy(one, "ABC");
    EXPECT_EQ_PTR(strpbrk(one, "A"), one);
    EXPECT_EQ_PTR(strpbrk(one, "B"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "C"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "BC"), one + 1);
    EXPECT_NULL(strpbrk(one, "abc"));
    strcpy(one, "0123456789");
    EXPECT_EQ_PTR(strpbrk(one, "5"), one + 5);
    EXPECT_EQ_PTR(strpbrk(one, "9"), one + 9);
    EXPECT_NULL(strpbrk(one, "a"));
    strcpy(one, "abcdefghijklmnopqrstuvwxyz");
    EXPECT_EQ_PTR(strpbrk(one, "a"), one);
    EXPECT_EQ_PTR(strpbrk(one, "m"), one + 12);
    EXPECT_EQ_PTR(strpbrk(one, "z"), one + 25);
    EXPECT_NULL(strpbrk(one, "0123456789"));
    strcpy(one, "hello,world");
    EXPECT_EQ_PTR(strpbrk(one, ","), one + 5);
    EXPECT_EQ_PTR(strpbrk(one, ",."), one + 5);
    strcpy(one, "path/to/file");
    EXPECT_EQ_PTR(strpbrk(one, "/"), one + 4);
    EXPECT_EQ_PTR(strpbrk(one, "/\\"), one + 4);
    strcpy(one, "test123");
    EXPECT_EQ_PTR(strpbrk(one, "123"), one + 4);
    strcpy(one, "123test");
    EXPECT_EQ_PTR(strpbrk(one, "test"), one + 3);
    strcpy(one, "mississippi");
    EXPECT_EQ_PTR(strpbrk(one, "i"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "s"), one + 2);
    EXPECT_EQ_PTR(strpbrk(one, "p"), one + 8);
    strcpy(one, "programming");
    EXPECT_EQ_PTR(strpbrk(one, "gram"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "ing"), one + 3);
    strcpy(one, "a1b2c3");
    EXPECT_EQ_PTR(strpbrk(one, "123"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "abc"), one);
    strcpy(one, "!!!");
    EXPECT_EQ_PTR(strpbrk(one, "!"), one);
    EXPECT_NULL(strpbrk(one, "@"));
    strcpy(one, "a\203b");
    EXPECT_EQ_PTR(strpbrk(one, "\203"), one + 1);
    EXPECT_EQ_PTR(strpbrk(one, "b\203"), one + 1);
}

UTEST_CASE(strrchr)
{
    char one[16];

    EXPECT_NULL(strrchr("abcd", 'z'));
    strcpy(one, "abcd");
    EXPECT_EQ_PTR(strrchr(one, 'c'), one + 2);
    EXPECT_EQ_PTR(strrchr(one, 'd'), one + 3);
    EXPECT_EQ_PTR(strrchr(one, 'a'), one);
    EXPECT_EQ_PTR(strrchr(one, '\0'), one + 4);
    strcpy(one, "ababa");
    EXPECT_EQ_PTR(strrchr(one, 'b'), one + 3);
    strcpy(one, "");
    EXPECT_NULL(strrchr(one, 'b'));
    EXPECT_EQ_PTR(strrchr(one, '\0'), one);
}

UTEST_CASE(strspn)
{
    EXPECT_EQ_UINT(strspn("", ""), 0);
    EXPECT_EQ_UINT(strspn("", "abc"), 0);
    EXPECT_EQ_UINT(strspn("abc", ""), 0);
    EXPECT_EQ_UINT(strspn("abc", "abc"), 3);
    EXPECT_EQ_UINT(strspn("abcba", "abc"), 5);
    EXPECT_EQ_UINT(strspn("abcba", "ab"), 2);
    EXPECT_EQ_UINT(strspn("abc", "qx"), 0);
    EXPECT_EQ_UINT(strspn("abc", "a"), 1);
    EXPECT_EQ_UINT(strspn("abc", "b"), 0);
    EXPECT_EQ_UINT(strspn("abc", "c"), 0);
    EXPECT_EQ_UINT(strspn("abc", "ab"), 2);
    EXPECT_EQ_UINT(strspn("abc", "ac"), 1);
    EXPECT_EQ_UINT(strspn("abc", "bc"), 0);
    EXPECT_EQ_UINT(strspn("abc", "cba"), 3);
    EXPECT_EQ_UINT(strspn("hello", "helo"), 5);
    EXPECT_EQ_UINT(strspn("hello", "hel"), 4);
    EXPECT_EQ_UINT(strspn("hello", "h"), 1);
    EXPECT_EQ_UINT(strspn("hello", "e"), 0);
    EXPECT_EQ_UINT(strspn("hello", "lo"), 0);
    EXPECT_EQ_UINT(strspn("12345", "54321"), 5);
    EXPECT_EQ_UINT(strspn("12345", "1234"), 4);
    EXPECT_EQ_UINT(strspn("12345", "5"), 0);
    EXPECT_EQ_UINT(strspn("abc123", "abc"), 3);
    EXPECT_EQ_UINT(strspn("abc123", "123"), 0);
    EXPECT_EQ_UINT(strspn("123abc", "123"), 3);
    EXPECT_EQ_UINT(strspn("123abc", "abc"), 0);
    EXPECT_EQ_UINT(strspn("aaa", "a"), 3);
    EXPECT_EQ_UINT(strspn("aaa", "aa"), 3);
    EXPECT_EQ_UINT(strspn("aaa", "b"), 0);
    EXPECT_EQ_UINT(strspn("aabbcc", "a"), 2);
    EXPECT_EQ_UINT(strspn("aabbcc", "ab"), 4);
    EXPECT_EQ_UINT(strspn("aabbcc", "abc"), 6);
    EXPECT_EQ_UINT(strspn("aabbcc", "c"), 0);
    EXPECT_EQ_UINT(strspn("   hello", " "), 3);
    EXPECT_EQ_UINT(strspn("   hello", " h"), 4);
    EXPECT_EQ_UINT(strspn("   hello", "helo"), 0);
    EXPECT_EQ_UINT(strspn("\t\n\vhello", "\t\n\v "), 3);
    EXPECT_EQ_UINT(strspn("   \t\n  ", " \t\n"), 7);
    EXPECT_EQ_UINT(strspn("   \t\n  ", " "), 3);
    EXPECT_EQ_UINT(strspn("   \t\n  ", "\t"), 0);
    EXPECT_EQ_UINT(strspn("test", "tes"), 4);
    EXPECT_EQ_UINT(strspn("test", "est"), 4);
    EXPECT_EQ_UINT(strspn("test", "t"), 1);
    EXPECT_EQ_UINT(strspn("test", "ts"), 1);
    EXPECT_EQ_UINT(strspn("test", "te"), 2);
    EXPECT_EQ_UINT(strspn("test", "et"), 2);
    EXPECT_EQ_UINT(strspn("test", "es"), 0);
    EXPECT_EQ_UINT(strspn("prefixsuffix", "prefix"), 6);
    EXPECT_EQ_UINT(strspn("prefixsuffix", "fix"), 0);
    EXPECT_EQ_UINT(strspn("ABC", "ABC"), 3);
    EXPECT_EQ_UINT(strspn("ABC", "AB"), 2);
    EXPECT_EQ_UINT(strspn("ABC", "BC"), 0);
    EXPECT_EQ_UINT(strspn("ABCabc", "ABC"), 3);
    EXPECT_EQ_UINT(strspn("ABCabc", "abc"), 0);
    EXPECT_EQ_UINT(strspn("ABCabc", "AaBbCc"), 6);
    EXPECT_EQ_UINT(strspn("abcdefghijklmnopqrstuvwxyz", "abcdefghijklmnopqrstuvwxyz"),
                   26);
    EXPECT_EQ_UINT(strspn("abcdefghijklmnopqrstuvwxyz", "abc"), 3);
    EXPECT_EQ_UINT(strspn("abcdefghijklmnopqrstuvwxyz", "xyz"), 0);
    EXPECT_EQ_UINT(strspn("abcdef", "fedcba"), 6);
    EXPECT_EQ_UINT(strspn("mississippi", "mis"), 8);
    EXPECT_EQ_UINT(strspn("mississippi", "mip"), 2);
    EXPECT_EQ_UINT(strspn("programming", "prog"), 5);
    EXPECT_EQ_UINT(strspn("programming", "gram"), 0);
    EXPECT_EQ_UINT(strspn("111222333", "123"), 9);
    EXPECT_EQ_UINT(strspn("111222333", "12"), 6);
    EXPECT_EQ_UINT(strspn("111222333", "3"), 0);
    EXPECT_EQ_UINT(strspn("a1b2c3", "abc"), 1);
    EXPECT_EQ_UINT(strspn("a1b2c3", "123"), 0);
    EXPECT_EQ_UINT(strspn("!!!", "!@"), 3);
    EXPECT_EQ_UINT(strspn("!!!", "@"), 0);
    EXPECT_EQ_UINT(strspn("---", "-_"), 3);
    EXPECT_EQ_UINT(strspn("a\203b", "a\203"), 2);
    EXPECT_EQ_UINT(strspn("a\203b", "a"), 1);
    EXPECT_EQ_UINT(strspn("\203abc", "abc"), 0);
}

UTEST_CASE(strstr)
{
    char one[32];

    EXPECT_NULL(strstr("abcd", "z"));
    EXPECT_NULL(strstr("abcd", "abx"));
    strcpy(one, "abcd");
    EXPECT_EQ_PTR(strstr(one, "c"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "bc"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "d"), one + 3);
    EXPECT_EQ_PTR(strstr(one, "cd"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "abc"), one);
    EXPECT_EQ_PTR(strstr(one, "abcd"), one);
    EXPECT_NULL(strstr(one, "abcde"));
    EXPECT_NULL(strstr(one, "de"));
    EXPECT_EQ_PTR(strstr(one, ""), one);
    strcpy(one, "ababa");
    EXPECT_EQ_PTR(strstr(one, "ba"), one + 1);
    strcpy(one, "");
    EXPECT_NULL(strstr(one, "b"));
    EXPECT_EQ_PTR(strstr(one, ""), one);
    strcpy(one, "bcbca");
    EXPECT_EQ_PTR(strstr(one, "bca"), one + 2);
    strcpy(one, "bbbcabbca");
    EXPECT_EQ_PTR(strstr(one, "bbca"), one + 1);
    strcpy(one, "hello");
    EXPECT_EQ_PTR(strstr(one, "hello"), one);
    EXPECT_EQ_PTR(strstr(one, "hell"), one);
    EXPECT_EQ_PTR(strstr(one, "ello"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "ell"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "lo"), one + 3);
    EXPECT_EQ_PTR(strstr(one, "h"), one);
    EXPECT_EQ_PTR(strstr(one, "e"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "l"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "o"), one + 4);
    EXPECT_EQ_PTR(strstr(one, ""), one);
    EXPECT_NULL(strstr(one, "world"));
    EXPECT_NULL(strstr(one, "x"));
    EXPECT_NULL(strstr(one, "xyz"));
    strcpy(one, "a");
    EXPECT_EQ_PTR(strstr(one, ""), one);
    EXPECT_EQ_PTR(strstr(one, "a"), one);
    EXPECT_NULL(strstr(one, "b"));
    strcpy(one, "abc");
    EXPECT_EQ_PTR(strstr(one, "abc"), one);
    EXPECT_EQ_PTR(strstr(one, "ab"), one);
    EXPECT_EQ_PTR(strstr(one, "bc"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "a"), one);
    EXPECT_EQ_PTR(strstr(one, "b"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "c"), one + 2);
    EXPECT_NULL(strstr(one, "d"));
    strcpy(one, "Hello World");
    EXPECT_EQ_PTR(strstr(one, "Hello"), one);
    EXPECT_EQ_PTR(strstr(one, "World"), one + 6);
    EXPECT_EQ_PTR(strstr(one, " "), one + 5);
    EXPECT_EQ_PTR(strstr(one, "lo"), one + 3);
    EXPECT_EQ_PTR(strstr(one, "Wor"), one + 6);
    EXPECT_NULL(strstr(one, "hello"));
    EXPECT_NULL(strstr(one, "world"));
    strcpy(one, "aabbcc");
    EXPECT_EQ_PTR(strstr(one, "aa"), one);
    EXPECT_EQ_PTR(strstr(one, "bb"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "cc"), one + 4);
    strcpy(one, "test");
    EXPECT_EQ_PTR(strstr(one, "test"), one);
    EXPECT_EQ_PTR(strstr(one, "tes"), one);
    EXPECT_EQ_PTR(strstr(one, "est"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "st"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "t"), one);
    strcpy(one, "testtest");
    EXPECT_EQ_PTR(strstr(one, "test"), one);
    strcpy(one, "prefixsuffix");
    EXPECT_EQ_PTR(strstr(one, "prefix"), one);
    EXPECT_EQ_PTR(strstr(one, "suffix"), one + 6);
    EXPECT_EQ_PTR(strstr(one, "fix"), one + 3);
    strcpy(one, "12345");
    EXPECT_EQ_PTR(strstr(one, "123"), one);
    EXPECT_EQ_PTR(strstr(one, "234"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "345"), one + 2);
    EXPECT_EQ_PTR(strstr(one, "45"), one + 3);
    EXPECT_NULL(strstr(one, "678"));
    strcpy(one, "xxxxx");
    EXPECT_EQ_PTR(strstr(one, "xx"), one);
    EXPECT_EQ_PTR(strstr(one, "xxx"), one);
    strcpy(one, "ababab");
    EXPECT_EQ_PTR(strstr(one, "ab"), one);
    EXPECT_EQ_PTR(strstr(one, "ba"), one + 1);
    strcpy(one, "mississippi");
    EXPECT_EQ_PTR(strstr(one, "issi"), one + 1);
    EXPECT_EQ_PTR(strstr(one, "ssippi"), one + 5);
    EXPECT_NULL(strstr(one, "mississippis"));
    strcpy(one, "a\203bc");
    EXPECT_EQ_PTR(strstr(one, "\203b"), one + 1);
    EXPECT_NULL(strstr(one, "\204"));
}

UTEST_CASE(strtok)
{
    char one[32];
    char two[16];
    char *tok;

    strcpy(one, "first, second, third");
    tok = strtok(one, ", ");
    EXPECT_EQ_STR(tok, "first");
    EXPECT_EQ_STR(one, "first");
    tok = strtok(NULL, ", ");
    EXPECT_EQ_STR(tok, "second");
    tok = strtok(NULL, ", ");
    EXPECT_EQ_STR(tok, "third");
    EXPECT_NULL(strtok(NULL, ", "));
    strcpy(one, ", first, ");
    tok = strtok(one, ", ");
    EXPECT_EQ_STR(tok, "first");
    EXPECT_NULL(strtok(NULL, ", "));
    strcpy(one, "1a, 1b; 2a, 2b");
    tok = strtok(one, ", ");
    EXPECT_EQ_STR(tok, "1a");
    tok = strtok(NULL, "; ");
    EXPECT_EQ_STR(tok, "1b");
    tok = strtok(NULL, ", ");
    EXPECT_EQ_STR(tok, "2a");
    strcpy(two, "x-y");
    tok = strtok(two, "-");
    EXPECT_EQ_STR(tok, "x");
    tok = strtok(NULL, "-");
    EXPECT_EQ_STR(tok, "y");
    EXPECT_NULL(strtok(NULL, "-"));
    strcpy(one, "a,b, c,, ,d");
    tok = strtok(one, ", ");
    EXPECT_EQ_STR(tok, "a");
    tok = strtok(NULL, ", ");
    EXPECT_EQ_STR(tok, "b");
    tok = strtok(NULL, " ,");
    EXPECT_EQ_STR(tok, "c");
    tok = strtok(NULL, " ,");
    EXPECT_EQ_STR(tok, "d");
    EXPECT_NULL(strtok(NULL, ", "));
    EXPECT_NULL(strtok(NULL, ", "));
    strcpy(one, ", ");
    EXPECT_NULL(strtok(one, ", "));
    strcpy(one, "");
    EXPECT_NULL(strtok(one, ", "));
    strcpy(one, "abc");
    tok = strtok(one, ", ");
    EXPECT_EQ_STR(tok, "abc");
    EXPECT_NULL(strtok(NULL, ", "));
    strcpy(one, "abc");
    tok = strtok(one, "");
    EXPECT_EQ_STR(tok, "abc");
    EXPECT_NULL(strtok(NULL, ""));
    strcpy(one, "abcdefgh");
    strcpy(one, "a,b,c");
    tok = strtok(one, ",");
    EXPECT_EQ_STR(tok, "a");
    tok = strtok(NULL, ",");
    EXPECT_EQ_STR(tok, "b");
    tok = strtok(NULL, ",");
    EXPECT_EQ_STR(tok, "c");
    EXPECT_NULL(strtok(NULL, ","));
    EXPECT_EQ_STR(one + 6, "gh");
    EXPECT_EQ_STR(one, "a");
    EXPECT_EQ_STR(one + 2, "b");
    EXPECT_EQ_STR(one + 4, "c");
}

UTEST_SUITE(string)
{
    UTEST_RUNCASE(memchr);
    UTEST_RUNCASE(memcmp);
    UTEST_RUNCASE(memcpy);
    UTEST_RUNCASE(memmove);
    UTEST_RUNCASE(memset);
    UTEST_RUNCASE(strcat);
    UTEST_RUNCASE(strchr);
    UTEST_RUNCASE(strcmp);
    UTEST_RUNCASE(strcpy);
    UTEST_RUNCASE(strcspn);
    UTEST_RUNCASE(strdup);
    UTEST_RUNCASE(strlen);
    UTEST_RUNCASE(strncat);
    UTEST_RUNCASE(strncmp);
    UTEST_RUNCASE(strncpy);
    UTEST_RUNCASE(strpbrk);
    UTEST_RUNCASE(strrchr);
    UTEST_RUNCASE(strspn);
    UTEST_RUNCASE(strstr);
    UTEST_RUNCASE(strtok);
}
