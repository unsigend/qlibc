#include <limits.h>
#include <stdlib.h>
#include <utest.h>

UTEST_CASE(abs)
{
    EXPECT_EQ_INT(abs(0), 0);
    EXPECT_EQ_INT(abs(1), 1);
    EXPECT_EQ_INT(abs(-1), 1);
    EXPECT_EQ_INT(abs(123), 123);
    EXPECT_EQ_INT(abs(-123), 123);
    EXPECT_EQ_INT(abs(INT_MAX), INT_MAX);
    EXPECT_EQ_INT(abs(-INT_MAX), INT_MAX);
    EXPECT_EQ_INT(abs(42), 42);
    EXPECT_EQ_INT(abs(-42), 42);
    if (INT_MAX >= 2000000000) {
        EXPECT_EQ_INT(abs(2000000000), 2000000000);
        EXPECT_EQ_INT(abs(-2000000000), 2000000000);
    }
}

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

static int cmp_char(const void *a, const void *b)
{
    char x = *(const char *)a;
    char y = *(const char *)b;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

static int cmp_long(const void *a, const void *b)
{
    long x = *(const long *)a;
    long y = *(const long *)b;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

struct rec {
    int id;
    int age;
};

static int cmp_id(const void *a, const void *b)
{
    int x = ((const struct rec *)a)->id;
    int y = ((const struct rec *)b)->id;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

static int cmp_age(const void *a, const void *b)
{
    int x = ((const struct rec *)a)->age;
    int y = ((const struct rec *)b)->age;

    if (x < y)
        return -1;
    if (x > y)
        return 1;
    return 0;
}

UTEST_CASE(bsearch)
{
    int *p;
    char *cp;
    long *lp;
    struct rec *rp;
    int key;
    char ckey;
    long lkey;
    struct rec rkey;

    {
        int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

        key = 5;
        p = bsearch(&key, arr, 10, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr + 4);
        EXPECT_EQ_INT(*p, 5);

        key = 1;
        p = bsearch(&key, arr, 10, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr);

        key = 10;
        p = bsearch(&key, arr, 10, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr + 9);

        key = 7;
        p = bsearch(&key, arr, 10, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr + 6);

        key = 0;
        EXPECT_NULL(bsearch(&key, arr, 10, sizeof(int), cmp_int));
        key = 11;
        EXPECT_NULL(bsearch(&key, arr, 10, sizeof(int), cmp_int));
    }

    {
        int arr[] = {5};

        key = 5;
        p = bsearch(&key, arr, 1, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr);

        key = 3;
        EXPECT_NULL(bsearch(&key, arr, 1, sizeof(int), cmp_int));
        key = 5;
        EXPECT_NULL(bsearch(&key, arr, 0, sizeof(int), cmp_int));
    }

    {
        int arr[] = {1, 3, 5, 7, 9};

        key = 5;
        p = bsearch(&key, arr, 5, sizeof(int), cmp_int);
        EXPECT_EQ_PTR(p, arr + 2);

        key = 4;
        EXPECT_NULL(bsearch(&key, arr, 5, sizeof(int), cmp_int));
        key = 1;
        EXPECT_EQ_PTR(bsearch(&key, arr, 5, sizeof(int), cmp_int), arr);
        key = 9;
        EXPECT_EQ_PTR(bsearch(&key, arr, 5, sizeof(int), cmp_int), arr + 4);
    }

    {
        int arr[] = {-10, -5, 0, 5, 10};

        key = 0;
        EXPECT_EQ_PTR(bsearch(&key, arr, 5, sizeof(int), cmp_int), arr + 2);
        key = -10;
        EXPECT_EQ_PTR(bsearch(&key, arr, 5, sizeof(int), cmp_int), arr);
        key = 10;
        EXPECT_EQ_PTR(bsearch(&key, arr, 5, sizeof(int), cmp_int), arr + 4);
        key = -7;
        EXPECT_NULL(bsearch(&key, arr, 5, sizeof(int), cmp_int));
    }

    {
        int arr[] = {2, 2, 2, 2, 2};

        key = 2;
        p = bsearch(&key, arr, 5, sizeof(int), cmp_int);
        EXPECT_NOTNULL(p);
        EXPECT_EQ_INT(*p, 2);
        EXPECT_TRUE(p >= arr && p < arr + 5);
    }

    {
        int arr[] = {1, 2, 2, 2, 5};

        key = 2;
        p = bsearch(&key, arr, 5, sizeof(int), cmp_int);
        EXPECT_NOTNULL(p);
        EXPECT_EQ_INT(*p, 2);
        EXPECT_TRUE(p >= arr + 1 && p <= arr + 3);
    }

    {
        char arr[] = {'a', 'b', 'c', 'd', 'e'};

        ckey = 'c';
        cp = bsearch(&ckey, arr, 5, sizeof(char), cmp_char);
        EXPECT_EQ_PTR(cp, arr + 2);
        ckey = 'a';
        EXPECT_EQ_PTR(bsearch(&ckey, arr, 5, sizeof(char), cmp_char), arr);
        ckey = 'e';
        EXPECT_EQ_PTR(bsearch(&ckey, arr, 5, sizeof(char), cmp_char), arr + 4);
        ckey = 'z';
        EXPECT_NULL(bsearch(&ckey, arr, 5, sizeof(char), cmp_char));
    }

    {
        long arr[] = {100L, 200L, 300L, 400L, 500L};

        lkey = 300L;
        lp = bsearch(&lkey, arr, 5, sizeof(long), cmp_long);
        EXPECT_EQ_PTR(lp, arr + 2);
        lkey = 150L;
        EXPECT_NULL(bsearch(&lkey, arr, 5, sizeof(long), cmp_long));
    }

    {
        struct rec people[] = {
            {1, 25}, {2, 30}, {3, 35}, {4, 40}, {5, 45},
        };

        rkey.id = 3;
        rkey.age = 0;
        rp = bsearch(&rkey, people, 5, sizeof(people[0]), cmp_id);
        EXPECT_EQ_PTR(rp, people + 2);
        EXPECT_EQ_INT(rp->id, 3);

        rkey.id = 6;
        EXPECT_NULL(bsearch(&rkey, people, 5, sizeof(people[0]), cmp_id));

        rkey.id = 0;
        rkey.age = 35;
        rp = bsearch(&rkey, people, 5, sizeof(people[0]), cmp_age);
        EXPECT_EQ_PTR(rp, people + 2);
        EXPECT_EQ_INT(rp->age, 35);

        rkey.age = 20;
        EXPECT_NULL(bsearch(&rkey, people, 5, sizeof(people[0]), cmp_age));
    }

    {
        int arr[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

        key = 50;
        EXPECT_EQ_PTR(bsearch(&key, arr, 10, sizeof(int), cmp_int), arr + 4);
        key = 55;
        EXPECT_NULL(bsearch(&key, arr, 10, sizeof(int), cmp_int));
    }

    {
        int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

        key = 8;
        EXPECT_EQ_PTR(bsearch(&key, arr, 15, sizeof(int), cmp_int), arr + 7);
        key = 16;
        EXPECT_NULL(bsearch(&key, arr, 15, sizeof(int), cmp_int));
    }

    {
        int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};

        key = 11;
        EXPECT_EQ_PTR(bsearch(&key, arr, 10, sizeof(int), cmp_int), arr + 5);
        key = 12;
        EXPECT_NULL(bsearch(&key, arr, 10, sizeof(int), cmp_int));
    }
}

UTEST_CASE(div)
{
    div_t r;

    r = div(7, 3);
    EXPECT_EQ_INT(r.quot, 2);
    EXPECT_EQ_INT(r.rem, 1);
    EXPECT_EQ_INT(r.quot * 3 + r.rem, 7);

    r = div(-7, 3);
    EXPECT_EQ_INT(r.quot, -2);
    EXPECT_EQ_INT(r.rem, -1);
    EXPECT_EQ_INT(r.quot * 3 + r.rem, -7);

    r = div(7, -3);
    EXPECT_EQ_INT(r.quot, -2);
    EXPECT_EQ_INT(r.rem, 1);
    EXPECT_EQ_INT(r.quot * (-3) + r.rem, 7);

    r = div(-7, -3);
    EXPECT_EQ_INT(r.quot, 2);
    EXPECT_EQ_INT(r.rem, -1);
    EXPECT_EQ_INT(r.quot * (-3) + r.rem, -7);

    r = div(6, 3);
    EXPECT_EQ_INT(r.quot, 2);
    EXPECT_EQ_INT(r.rem, 0);

    r = div(0, 5);
    EXPECT_EQ_INT(r.quot, 0);
    EXPECT_EQ_INT(r.rem, 0);

    r = div(INT_MAX, 1);
    EXPECT_EQ_INT(r.quot, INT_MAX);
    EXPECT_EQ_INT(r.rem, 0);

    r = div(INT_MAX, INT_MAX);
    EXPECT_EQ_INT(r.quot, 1);
    EXPECT_EQ_INT(r.rem, 0);

    r = div(-INT_MAX, INT_MAX);
    EXPECT_EQ_INT(r.quot, -1);
    EXPECT_EQ_INT(r.rem, 0);
}

UTEST_CASE(labs)
{
    EXPECT_EQ_INT(labs(0L), 0L);
    EXPECT_EQ_INT(labs(1L), 1L);
    EXPECT_EQ_INT(labs(-1L), 1L);
    EXPECT_EQ_INT(labs(123L), 123L);
    EXPECT_EQ_INT(labs(-123L), 123L);
    EXPECT_EQ_INT(labs(LONG_MAX), LONG_MAX);
    EXPECT_EQ_INT(labs(-LONG_MAX), LONG_MAX);
    EXPECT_EQ_INT(labs(42L), 42L);
    EXPECT_EQ_INT(labs(-42L), 42L);
    EXPECT_EQ_INT(labs(2000000000L), 2000000000L);
    EXPECT_EQ_INT(labs(-2000000000L), 2000000000L);
#if LONG_MAX > 0x7fffffffL
    EXPECT_EQ_INT(labs(9000000000000000000L), 9000000000000000000L);
    EXPECT_EQ_INT(labs(-9000000000000000000L), 9000000000000000000L);
#endif
}

UTEST_CASE(ldiv)
{
    ldiv_t r;

    r = ldiv(7L, 3L);
    EXPECT_EQ_INT(r.quot, 2L);
    EXPECT_EQ_INT(r.rem, 1L);
    EXPECT_EQ_INT(r.quot * 3L + r.rem, 7L);

    r = ldiv(-7L, 3L);
    EXPECT_EQ_INT(r.quot, -2L);
    EXPECT_EQ_INT(r.rem, -1L);
    EXPECT_EQ_INT(r.quot * 3L + r.rem, -7L);

    r = ldiv(7L, -3L);
    EXPECT_EQ_INT(r.quot, -2L);
    EXPECT_EQ_INT(r.rem, 1L);
    EXPECT_EQ_INT(r.quot * (-3L) + r.rem, 7L);

    r = ldiv(-7L, -3L);
    EXPECT_EQ_INT(r.quot, 2L);
    EXPECT_EQ_INT(r.rem, -1L);
    EXPECT_EQ_INT(r.quot * (-3L) + r.rem, -7L);

    r = ldiv(6L, 3L);
    EXPECT_EQ_INT(r.quot, 2L);
    EXPECT_EQ_INT(r.rem, 0L);

    r = ldiv(0L, 5L);
    EXPECT_EQ_INT(r.quot, 0L);
    EXPECT_EQ_INT(r.rem, 0L);

    r = ldiv(LONG_MAX, 1L);
    EXPECT_EQ_INT(r.quot, LONG_MAX);
    EXPECT_EQ_INT(r.rem, 0L);

    r = ldiv(LONG_MAX, LONG_MAX);
    EXPECT_EQ_INT(r.quot, 1L);
    EXPECT_EQ_INT(r.rem, 0L);

    r = ldiv(-LONG_MAX, LONG_MAX);
    EXPECT_EQ_INT(r.quot, -1L);
    EXPECT_EQ_INT(r.rem, 0L);
}

UTEST_CASE(llabs)
{
    EXPECT_EQ_INT(llabs(0LL), 0LL);
    EXPECT_EQ_INT(llabs(1LL), 1LL);
    EXPECT_EQ_INT(llabs(-1LL), 1LL);
    EXPECT_EQ_INT(llabs(123LL), 123LL);
    EXPECT_EQ_INT(llabs(-123LL), 123LL);
    EXPECT_EQ_INT(llabs(456789LL), 456789LL);
    EXPECT_EQ_INT(llabs(-456789LL), 456789LL);
    EXPECT_EQ_INT(llabs(1000LL), 1000LL);
    EXPECT_EQ_INT(llabs(-1000LL), 1000LL);
    EXPECT_EQ_INT(llabs(32767LL), 32767LL);
    EXPECT_EQ_INT(llabs(-32767LL), 32767LL);
    EXPECT_EQ_INT(llabs(2147483647LL), 2147483647LL);
    EXPECT_EQ_INT(llabs(-2147483647LL), 2147483647LL);
    EXPECT_EQ_INT(llabs(LLONG_MAX), LLONG_MAX);
    EXPECT_EQ_INT(llabs(-LLONG_MAX), LLONG_MAX);
    EXPECT_EQ_INT(llabs(42LL), 42LL);
    EXPECT_EQ_INT(llabs(-42LL), 42LL);
    EXPECT_EQ_INT(llabs(999LL), 999LL);
    EXPECT_EQ_INT(llabs(-999LL), 999LL);
    EXPECT_EQ_INT(llabs(2000000000LL), 2000000000LL);
    EXPECT_EQ_INT(llabs(-2000000000LL), 2000000000LL);
    EXPECT_EQ_INT(llabs(9000000000LL), 9000000000LL);
    EXPECT_EQ_INT(llabs(-9000000000LL), 9000000000LL);
    EXPECT_EQ_INT(llabs(5000000000000LL), 5000000000000LL);
    EXPECT_EQ_INT(llabs(-5000000000000LL), 5000000000000LL);
    EXPECT_EQ_INT(llabs(9000000000000000000LL), 9000000000000000000LL);
    EXPECT_EQ_INT(llabs(-9000000000000000000LL), 9000000000000000000LL);
}

UTEST_CASE(lldiv)
{
    lldiv_t r;

    r = lldiv(7LL, 3LL);
    EXPECT_EQ_INT(r.quot, 2LL);
    EXPECT_EQ_INT(r.rem, 1LL);
    EXPECT_EQ_INT(r.quot * 3LL + r.rem, 7LL);

    r = lldiv(-7LL, 3LL);
    EXPECT_EQ_INT(r.quot, -2LL);
    EXPECT_EQ_INT(r.rem, -1LL);
    EXPECT_EQ_INT(r.quot * 3LL + r.rem, -7LL);

    r = lldiv(7LL, -3LL);
    EXPECT_EQ_INT(r.quot, -2LL);
    EXPECT_EQ_INT(r.rem, 1LL);
    EXPECT_EQ_INT(r.quot * (-3LL) + r.rem, 7LL);

    r = lldiv(-7LL, -3LL);
    EXPECT_EQ_INT(r.quot, 2LL);
    EXPECT_EQ_INT(r.rem, -1LL);
    EXPECT_EQ_INT(r.quot * (-3LL) + r.rem, -7LL);

    r = lldiv(6LL, 3LL);
    EXPECT_EQ_INT(r.quot, 2LL);
    EXPECT_EQ_INT(r.rem, 0LL);

    r = lldiv(0LL, 5LL);
    EXPECT_EQ_INT(r.quot, 0LL);
    EXPECT_EQ_INT(r.rem, 0LL);

    r = lldiv(LLONG_MAX, 1LL);
    EXPECT_EQ_INT(r.quot, LLONG_MAX);
    EXPECT_EQ_INT(r.rem, 0LL);

    r = lldiv(LLONG_MAX, LLONG_MAX);
    EXPECT_EQ_INT(r.quot, 1LL);
    EXPECT_EQ_INT(r.rem, 0LL);

    r = lldiv(-LLONG_MAX, LLONG_MAX);
    EXPECT_EQ_INT(r.quot, -1LL);
    EXPECT_EQ_INT(r.rem, 0LL);

    r = lldiv(9223372036854775807LL, 1000000000LL);
    EXPECT_EQ_INT(r.quot, 9223372036854775807LL / 1000000000LL);
    EXPECT_EQ_INT(r.rem, 9223372036854775807LL % 1000000000LL);
    EXPECT_EQ_INT(r.quot * 1000000000LL + r.rem, 9223372036854775807LL);
}

static int cmp_int_desc(const void *a, const void *b)
{
    return cmp_int(b, a);
}

static int sorted_int(const int *a, size_t n)
{
    size_t i;

    for (i = 1; i < n; i++) {
        if (a[i - 1] > a[i])
            return 0;
    }
    return 1;
}

UTEST_CASE(qsort)
{
    int key;

    {
        int arr[] = {1};
        qsort(arr, 1, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 1);
        qsort(arr, 0, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 1);
    }

    {
        int arr[] = {2, 1};
        qsort(arr, 2, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[1], 2);
    }

    {
        int arr[] = {3, 1, 2};
        qsort(arr, 3, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[1], 2);
        EXPECT_EQ_INT(arr[2], 3);
    }

    {
        int arr[] = {1, 2, 3, 4, 5};
        qsort(arr, 5, sizeof(int), cmp_int);
        EXPECT_TRUE(sorted_int(arr, 5));
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[4], 5);
    }

    {
        int arr[] = {5, 4, 3, 2, 1};
        qsort(arr, 5, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[1], 2);
        EXPECT_EQ_INT(arr[2], 3);
        EXPECT_EQ_INT(arr[3], 4);
        EXPECT_EQ_INT(arr[4], 5);
    }

    {
        int arr[] = {4, 1, 5, 2, 3};
        qsort(arr, 5, sizeof(int), cmp_int);
        EXPECT_TRUE(sorted_int(arr, 5));
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[4], 5);
    }

    {
        int arr[] = {2, 2, 2, 2};
        qsort(arr, 4, sizeof(int), cmp_int);
        EXPECT_EQ_INT(arr[0], 2);
        EXPECT_EQ_INT(arr[1], 2);
        EXPECT_EQ_INT(arr[2], 2);
        EXPECT_EQ_INT(arr[3], 2);
    }

    {
        int arr[] = {3, 1, 2, 1, 3};
        qsort(arr, 5, sizeof(int), cmp_int);
        EXPECT_TRUE(sorted_int(arr, 5));
        EXPECT_EQ_INT(arr[0], 1);
        EXPECT_EQ_INT(arr[1], 1);
        EXPECT_EQ_INT(arr[2], 2);
        EXPECT_EQ_INT(arr[3], 3);
        EXPECT_EQ_INT(arr[4], 3);
    }

    {
        int arr[] = {-5, 2, -1, 0, 4, -3};
        qsort(arr, 6, sizeof(int), cmp_int);
        EXPECT_TRUE(sorted_int(arr, 6));
        EXPECT_EQ_INT(arr[0], -5);
        EXPECT_EQ_INT(arr[1], -3);
        EXPECT_EQ_INT(arr[2], -1);
        EXPECT_EQ_INT(arr[3], 0);
        EXPECT_EQ_INT(arr[4], 2);
        EXPECT_EQ_INT(arr[5], 4);
    }

    {
        int arr[] = {1, 4, 2, 5, 3};
        qsort(arr, 5, sizeof(int), cmp_int_desc);
        EXPECT_EQ_INT(arr[0], 5);
        EXPECT_EQ_INT(arr[1], 4);
        EXPECT_EQ_INT(arr[2], 3);
        EXPECT_EQ_INT(arr[3], 2);
        EXPECT_EQ_INT(arr[4], 1);
    }

    {
        char arr[] = {'d', 'a', 'c', 'b'};
        qsort(arr, 4, sizeof(char), cmp_char);
        EXPECT_EQ_CHAR(arr[0], 'a');
        EXPECT_EQ_CHAR(arr[1], 'b');
        EXPECT_EQ_CHAR(arr[2], 'c');
        EXPECT_EQ_CHAR(arr[3], 'd');
    }

    {
        long arr[] = {400L, 100L, 300L, 200L};
        qsort(arr, 4, sizeof(long), cmp_long);
        EXPECT_EQ_INT(arr[0], 100L);
        EXPECT_EQ_INT(arr[1], 200L);
        EXPECT_EQ_INT(arr[2], 300L);
        EXPECT_EQ_INT(arr[3], 400L);
    }

    {
        struct rec people[] = {
            {3, 35}, {1, 25}, {5, 45}, {2, 30}, {4, 40},
        };
        qsort(people, 5, sizeof(people[0]), cmp_id);
        EXPECT_EQ_INT(people[0].id, 1);
        EXPECT_EQ_INT(people[1].id, 2);
        EXPECT_EQ_INT(people[2].id, 3);
        EXPECT_EQ_INT(people[3].id, 4);
        EXPECT_EQ_INT(people[4].id, 5);
        EXPECT_EQ_INT(people[0].age, 25);
        EXPECT_EQ_INT(people[2].age, 35);
    }

    {
        int arr[] = {9, 4, 7, 1, 6, 2, 8, 3, 5};
        qsort(arr, 9, sizeof(int), cmp_int);
        EXPECT_TRUE(sorted_int(arr, 9));
        key = 1;
        EXPECT_EQ_PTR(bsearch(&key, arr, 9, sizeof(int), cmp_int), arr);
        key = 9;
        EXPECT_EQ_PTR(bsearch(&key, arr, 9, sizeof(int), cmp_int), arr + 8);
        key = 6;
        EXPECT_EQ_PTR(bsearch(&key, arr, 9, sizeof(int), cmp_int), arr + 5);
        key = 0;
        EXPECT_NULL(bsearch(&key, arr, 9, sizeof(int), cmp_int));
    }
}

UTEST_SUITE(stdlib)
{
    UTEST_RUNCASE(abs);
    UTEST_RUNCASE(bsearch);
    UTEST_RUNCASE(div);
    UTEST_RUNCASE(labs);
    UTEST_RUNCASE(ldiv);
    UTEST_RUNCASE(llabs);
    UTEST_RUNCASE(lldiv);
    UTEST_RUNCASE(qsort);
}
