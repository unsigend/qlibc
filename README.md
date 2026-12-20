<p align="center">
  <img src="assets/logo.png" alt="qlibc" width="400">
</p>

<p align="center">
  A minimal, freestanding C standard library for Linux and qunix.<br>
  A subset of ISO C and POSIX, built directly on Linux system calls, with no host libc.
</p>

<p align="center">
  <a href="https://github.com/unsigend/qlibc/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/unsigend/qlibc/ci.yml?branch=main&label=CI" alt="CI"></a>
  <img src="https://img.shields.io/badge/version-0.2.0-blue" alt="version">
  <img src="https://img.shields.io/badge/C-11-A8B9CC?logo=c&logoColor=white" alt="C11">
  <img src="https://img.shields.io/badge/arch-x86__64%20%7C%20i386%20%7C%20aarch64-lightgrey" alt="architectures">
  <a href="LICENSE"><img src="https://img.shields.io/github/license/unsigend/qlibc?color=green" alt="license"></a>
</p>

---

## Features

- **Freestanding:** talks to the kernel through its own system call layer, needs nothing but a compiler and `libgcc`.
- **Small and readable:** one function per source file, plain C11 with GNU extensions.
- **Portable:** x86_64, i386 and aarch64 share one source tree; architecture code is limited to `arch/<arch>/`.
- **Self-contained startup:** its own `crt1.o`, `main(argc, argv, envp)`, `atexit` and constructors / destructors.
- **Tested:** unit tests for ctype, string, stdlib, `malloc`, `strto*`, `atoi`, `printf` and `scanf`, plus a standalone smoke test, on all three architectures in CI.

## Supported targets

| Architecture | Kernel | Build | Status |
|---|---|---|---|
| x86_64 | Linux | native or `CROSS_COMPILE=x86_64-linux-gnu-` | CI: debug and release |
| i386 | Linux | `ARCH=i386` on an x86_64 compiler (`-m32`) | CI: debug and release |
| aarch64 | Linux | native or `CROSS_COMPILE=aarch64-linux-gnu-` | CI: debug and release |

## Quick start

Requires GCC or Clang and GNU Make on Linux.

```sh
make all        # build/<arch>-debug/lib/libqlibc.a and crt1.o
make test       # run the unit tests
make smoke      # link a program against qlibc alone and run it
```

On macOS, which cannot build Linux binaries, run the same commands in a Linux container (requires Docker):

```sh
make docker                     # shell in container qlibc-aarch64, native on Apple Silicon
make docker ARCH=x86_64         # shell in container qlibc-x86_64, emulated
make docker ARCH=i386           # shell in container qlibc-i386, emulated, builds with -m32
make docker CMD="make test"     # run one command in the container and return
```

Each architecture has its own image and container, both named `qlibc-<arch>`. The container mounts the repository at `/qlibc` with `ARCH` already set, and the next `make docker` reuses it. Run `make docker-clean` after changing the `Dockerfile`.

## Build

```sh
make all                        # library and startup object
make DEBUG=0 all                # -O2 instead of -O0 -g
make ARCH=i386 all              # another architecture
make CC=clang all               # another compiler
make CROSS_COMPILE=aarch64-linux-gnu- all
```

| Option | Values | Default |
|---|---|---|
| `ARCH` | `x86_64`, `i386`, `aarch64` | from `$(CC) -dumpmachine` |
| `DEBUG` | `1` (`-O0 -g`), `0` (`-O2`) | `1` |
| `CC` | any GCC-compatible compiler | `$(CROSS_COMPILE)gcc` |
| `CROSS_COMPILE` | toolchain prefix | empty |
| `USE_HOST_LIBC` | `1`, `0`: see [Testing](#testing) | `1` |

Options can also be set in the environment. Each architecture and mode builds into its own directory:

```
build/<arch>-<debug|release>/
└── lib/
    ├── libqlibc.a
    └── crt1.o
```

## Usage

Compile against the qlibc headers, then link `crt1.o`, `libqlibc.a` and `libgcc` without the host libc. For `ARCH=x86_64` and `DEBUG=1`:

```sh
cc -ffreestanding -nostdinc -fno-stack-protector \
   -I include -I arch/x86_64 -I arch/generic -c prog.c

cc -static -nostdlib -o prog build/x86_64-debug/lib/crt1.o prog.o \
   build/x86_64-debug/lib/libqlibc.a -lgcc
```

```c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    const char *user = getenv("USER");

    printf("hello %s, from qlibc (%d argument(s))\n", user ? user : "world", argc - 1);
    return EXIT_SUCCESS;
}
```

Only static linking is supported.

## Testing

```sh
make test               # all suites
make test-string        # one suite, every case shown
make smoke              # standalone qlibc program
```

- **Unit tests** live in `test/unit/<suite>.c`, one suite per file, and are registered automatically. They use [utest](https://unsigend.github.io/util/utest/), which runs suites on threads, so the test binary links the host libc for `pthread`. With `USE_HOST_LIBC=1` (default) the cases are compiled and run against the host libc as a reference.
- **Smoke test** (`test/smoke/`) is linked against `crt1.o` and `libqlibc.a` only. It checks startup, `argv` / `envp`, stdio, `malloc`, `qsort` and the exit status, and is the test that exercises qlibc on its own.

CI runs the build, the smoke test and the unit tests for every architecture in debug and release.

## Make targets

| Target | Description |
|---|---|
| `make all` | Build `libqlibc.a` and `crt1.o` |
| `make static` | Build `libqlibc.a` |
| `make crt` | Build `crt1.o` |
| `make test` | Build and run all unit tests |
| `make test-<suite>` | Run one suite, e.g. `make test-string` |
| `make smoke` | Link a program against qlibc alone and run it |
| `make docker` | Open a shell in container `qlibc-<arch>`, or run `CMD="..."` in it |
| `make docker-clean` | Remove container and image `qlibc-<arch>` |
| `make clang` | Generate `compile_commands.json` (requires `bear`) |
| `make format` | Run `clang-format` over `src`, `include`, `arch` and `test` |
| `make line` | Count source and header lines |
| `make info` | Show the build configuration and flags |
| `make clean` | Remove `build/` |
| `make version` | Print the library version |

## Headers

### ISO C

| Header | Contents |
|---|---|
| [`assert.h`](include/assert.h) | `assert` |
| [`ctype.h`](include/ctype.h) | `isalpha`, `isdigit`, `isspace`, … `tolower`, `toupper` |
| [`errno.h`](include/errno.h) | `errno` and error codes |
| [`inttypes.h`](include/inttypes.h) | `PRI*` / `SCN*` macros, `imaxabs`, `imaxdiv`, `strtoimax`, `strtoumax` |
| [`limits.h`](include/limits.h) | Integer limits |
| [`stdalign.h`](include/stdalign.h) | `alignas`, `alignof` |
| [`stdarg.h`](include/stdarg.h) | `va_list`, `va_start`, `va_arg`, `va_end` |
| [`stdbool.h`](include/stdbool.h) | `bool`, `true`, `false` |
| [`stddef.h`](include/stddef.h) | `size_t`, `ptrdiff_t`, `NULL`, `offsetof` |
| [`stdint.h`](include/stdint.h) | Fixed-width integer types and limits |
| [`stdio.h`](include/stdio.h) | Buffered streams: `fopen`, `fread`, `fwrite`, `printf` and `scanf` families, `setvbuf` |
| [`stdlib.h`](include/stdlib.h) | `malloc` family, `strto*`, `atoi` family, `qsort`, `bsearch`, `getenv`, `exit`, `atexit`, `abort` |
| [`stdnoreturn.h`](include/stdnoreturn.h) | `noreturn` |
| [`string.h`](include/string.h) | `mem*`, `str*`, `strdup`, `strtok`, `strerror` |
| [`time.h`](include/time.h) | `clock_gettime`, `clock_getres`, `clock_settime`, `nanosleep`, `clock_nanosleep` |

### POSIX

| Header | Contents |
|---|---|
| [`fcntl.h`](include/fcntl.h) | `open`, `openat`, `creat`, `fcntl` |
| [`sched.h`](include/sched.h) | `sched_yield` |
| [`signal.h`](include/signal.h) | `sigaction`, `signal`, `sigprocmask`, `kill`, `raise`, signal sets |
| [`unistd.h`](include/unistd.h) | File, process and identity calls: `read`, `write`, `fork`, `execve`, `pipe`, `dup`, `getpid`, … |
| [`sys/ioctl.h`](include/sys/ioctl.h) | `ioctl` |
| [`sys/mman.h`](include/sys/mman.h) | `mmap`, `munmap`, `mprotect`, `mremap`, `msync` |
| [`sys/mount.h`](include/sys/mount.h) | `mount`, `umount`, `umount2` |
| [`sys/reboot.h`](include/sys/reboot.h) | `reboot` |
| [`sys/stat.h`](include/sys/stat.h) | `stat` family, `mkdir`, `mknod`, `mkfifo`, `chmod`, `umask` |
| [`sys/types.h`](include/sys/types.h) | `pid_t`, `off_t`, `ssize_t` and other POSIX types |
| [`sys/uio.h`](include/sys/uio.h) | `readv`, `writev`, `preadv`, `pwritev` |
| [`sys/wait.h`](include/sys/wait.h) | `wait`, `waitpid`, `W*` macros |

### Linux and system

| Header | Contents |
|---|---|
| [`elf.h`](include/elf.h) | ELF file format types and constants |
| [`syscall.h`](include/syscall.h) | `SYS_*` system call numbers |
| [`sys/syscall.h`](include/sys/syscall.h) | Same as `syscall.h` |
| [`feature.h`](include/feature.h) | Internal: C standard version and attribute macros |

### Extensions

Each `ext/` header declares a single family, for code that wants it without the full standard header. The `itoa` family exists only here.

| Header | Contents |
|---|---|
| [`ext/atoi.h`](include/ext/atoi.h) | `atoi`, `atol`, `atoll` |
| [`ext/env.h`](include/ext/env.h) | `setenv`, `unsetenv`, `putenv`, `clearenv` |
| [`ext/itoa.h`](include/ext/itoa.h) | `itoa`, `ltoa`, `lltoa`, `utoa`, `ultoa`, `ulltoa` (non-standard) |
| [`ext/malloc.h`](include/ext/malloc.h) | `malloc`, `calloc`, `realloc`, `free` |
| [`ext/printf.h`](include/ext/printf.h) | `sprintf`, `snprintf`, `vsprintf`, `vsnprintf` |
| [`ext/scanf.h`](include/ext/scanf.h) | `sscanf`, `vsscanf` |
| [`ext/strtol.h`](include/ext/strtol.h) | `strtol`, `strtoll`, `strtoul`, `strtoull` |

## Conventions

- **System calls** follow POSIX: on failure a wrapper returns `-1` (or `NULL` / `MAP_FAILED`) and sets `errno`.
- **Not thread-safe.** `errno` is a single process-wide variable and no function takes a lock. See the [roadmap](#roadmap).
- **Exit:** `exit` runs `atexit` handlers and destructors, then flushes every stdio stream. `_exit` does neither.
- **Names:** internal symbols use the reserved `__` prefix (`__qlibc_start_main`, `__syscall`); header guards are `_QLIBC_<NAME>_H_`.
- **Layout:** one public function per file under `src/<family>/`; architecture-specific code only in `arch/<arch>/`.
- **Style:** `clang-format` (LLVM base, Linux braces, 4 spaces). Run `make format` before committing.

## Project layout

```
arch/<arch>/        system call entry, crt1.S, architecture types
arch/generic/       shared bits/ headers and system call helpers
include/            public headers
src/<family>/       implementation, one function per file
test/unit/          unit test suites
test/smoke/         standalone link test
test/utest/         utest test framework, copied from util
mk/                 build configuration and toolchain
```

## Roadmap

- **ISO C:** `rand` / `srand`, calendar time (`time`, `struct tm`, `gmtime`, `localtime`, `mktime`, `strftime`), `setjmp` / `longjmp`.
- **POSIX threads:** `<pthread.h>` with create, join, detach, mutexes, condition variables, rwlocks, barriers and TLS keys.
- **Thread safety:** per-thread `errno`, per-stream stdio locks (`flockfile` / `funlockfile`), and `_r` / `_s` interfaces (`strtok_r`, `gmtime_r`, `strerror_r`).
- **Allocator:** per-CPU caches and arenas on top of thread identity.
- **Shared library:** a `libqlibc.so` once startup code moves out of the library.

## Contributing

Bug reports and pull requests are welcome. Before opening a pull request:

1. Add or update the cases in `test/unit/<suite>.c`.
2. Run `make format`, `make test` and `make smoke`, on macOS through `make docker`.
3. Keep architecture-specific changes inside `arch/<arch>/`.

## License

Copyright © 2025 - 2027 Yixiang Qiu.

Released under the [GNU General Public License v3.0 or later](LICENSE).
