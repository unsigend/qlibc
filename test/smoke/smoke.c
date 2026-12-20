/* qlibc - A light-weight and portable C standard library
 * Copyright (C) 2025-2027 Yixiang Qiu
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

/* Linked against crt1.o and libqlibc.a only, no host libc: checks that the
 * startup code, argv/envp, stdio, malloc and exit work end to end.
 * Run as: QLIBC_SMOKE=ok smoke a b */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failed;

#define CHECK(cond)                                                            \
    do {                                                                       \
        if (!(cond)) {                                                         \
            printf("smoke: %s:%d: %s\n", __FILE__, __LINE__, #cond);           \
            failed = 1;                                                        \
        }                                                                      \
    } while (0)

static int cmp_int(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

int main(int argc, char *argv[])
{
    char buf[64];
    int nums[] = {3, 1, 2};
    char *s;

    CHECK(argc == 3);
    CHECK(argc == 3 && strcmp(argv[1], "a") == 0 && strcmp(argv[2], "b") == 0);
    CHECK(getenv("QLIBC_SMOKE") && strcmp(getenv("QLIBC_SMOKE"), "ok") == 0);

    snprintf(buf, sizeof(buf), "%d %s %x %lld", -42, "str", 255,
             -1234567890123LL);
    CHECK(strcmp(buf, "-42 str ff -1234567890123") == 0);

    s = strdup("qlibc");
    CHECK(s && strlen(s) == 5);
    free(s);

    qsort(nums, 3, sizeof(nums[0]), cmp_int);
    CHECK(nums[0] == 1 && nums[1] == 2 && nums[2] == 3);

    printf("smoke: %s\n", failed ? "FAILED" : "ok");
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
