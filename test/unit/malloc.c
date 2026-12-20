#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <utest.h>

UTEST_CASE(malloc)
{
    unsigned char *p;
    unsigned char *q;
    size_t i;

    p = malloc(1);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    p[0] = 0xa5;
    EXPECT_EQ_UCHAR(p[0], 0xa5);
    free(p);

    p = malloc(16);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    for (i = 0; i < 16; i++)
        p[i] = (unsigned char)i;
    for (i = 0; i < 16; i++)
        EXPECT_EQ_UCHAR(p[i], (unsigned char)i);
    free(p);

    p = malloc(64);
    q = malloc(64);
    EXPECT_NOTNULL(p);
    EXPECT_NOTNULL(q);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    EXPECT_EQ_UINT((uintptr_t)q % alignof(max_align_t), 0);
    EXPECT_NE_PTR(p, q);
    p[0] = 1;
    q[0] = 2;
    EXPECT_EQ_UCHAR(p[0], 1);
    EXPECT_EQ_UCHAR(q[0], 2);
    free(p);
    free(q);
}

UTEST_CASE(calloc)
{
    unsigned char *p;
    size_t i;

    p = calloc(1, 1);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    EXPECT_EQ_UCHAR(p[0], 0);
    p[0] = 7;
    EXPECT_EQ_UCHAR(p[0], 7);
    free(p);

    p = calloc(8, 4);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    for (i = 0; i < 32; i++)
        EXPECT_EQ_UCHAR(p[i], 0);
    p[0] = 1;
    p[31] = 2;
    EXPECT_EQ_UCHAR(p[0], 1);
    EXPECT_EQ_UCHAR(p[31], 2);
    free(p);

    p = calloc(3, sizeof(int));
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    EXPECT_EQ_INT(((int *)p)[0], 0);
    EXPECT_EQ_INT(((int *)p)[1], 0);
    EXPECT_EQ_INT(((int *)p)[2], 0);
    free(p);
}

UTEST_CASE(realloc)
{
    unsigned char *p;
    unsigned char *q;
    size_t i;

    p = realloc(NULL, 16);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    for (i = 0; i < 16; i++)
        p[i] = (unsigned char)(0x10 + i);

    q = realloc(p, 32);
    EXPECT_NOTNULL(q);
    EXPECT_EQ_UINT((uintptr_t)q % alignof(max_align_t), 0);
    for (i = 0; i < 16; i++)
        EXPECT_EQ_UCHAR(q[i], (unsigned char)(0x10 + i));
    q[16] = 0xaa;
    q[31] = 0xbb;
    EXPECT_EQ_UCHAR(q[16], 0xaa);
    EXPECT_EQ_UCHAR(q[31], 0xbb);

    p = realloc(q, 8);
    EXPECT_NOTNULL(p);
    EXPECT_EQ_UINT((uintptr_t)p % alignof(max_align_t), 0);
    for (i = 0; i < 8; i++)
        EXPECT_EQ_UCHAR(p[i], (unsigned char)(0x10 + i));
    free(p);
}

UTEST_CASE(free)
{
    void *p;

    free(NULL);

    p = malloc(8);
    EXPECT_NOTNULL(p);
    free(p);

    p = calloc(4, 4);
    EXPECT_NOTNULL(p);
    free(p);

    p = realloc(NULL, 8);
    EXPECT_NOTNULL(p);
    free(p);
}

UTEST_SUITE(malloc)
{
    UTEST_RUNCASE(malloc);
    UTEST_RUNCASE(calloc);
    UTEST_RUNCASE(realloc);
    UTEST_RUNCASE(free);
}
