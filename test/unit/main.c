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

/* Test runner. Usage: qlibc-test [-jN] [suite]
 * Every test/unit/<suite>.c defines UTEST_SUITE(<suite>); the Makefile lists
 * them in the generated suites.h, so a new suite needs no change here. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utest.h>

#define NTHREADS 5
#define NTHREADMAX 64

#define QLIBC_SUITE(name) extern UTEST_SUITE(name);
#include "suites.h"
#undef QLIBC_SUITE

int main(int argc, char *argv[])
{
    int nthreads = NTHREADS;
    const char *suite = "all";

    UTEST_INIT(UTF_STOPONASS | UTF_SHOWSUITE | UTF_STOPONCASE);

#define QLIBC_SUITE(name) UTEST_ADDSUITE(name);
#include "suites.h"
#undef QLIBC_SUITE

    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "-j", 2) == 0) {
            nthreads = atoi(argv[i] + 2);
            if (nthreads <= 0 || nthreads > NTHREADMAX) {
                fprintf(stderr, "invalid number of threads: %s\n", argv[i] + 2);
                return EXIT_FAILURE;
            }
        } else {
            suite = argv[i];
        }
    }

    if (strcmp(suite, "all") == 0) {
        printf("qlibc: running all test suites with %d threads\n", nthreads);
        UTEST_RUNSUITES_THREAD(nthreads);
    } else {
        /* one suite: show every case */
        UTEST_ADDFLAG(UTF_SHOWCASE);
        if (UTEST_RUNSUITE(suite) != 0) {
            fprintf(stderr, "unknown test suite: %s\n", suite);
            UTEST_SHOWSUITES();
            UTEST_FINI();
            return EXIT_FAILURE;
        }
    }

    return UTEST_FINI() == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
