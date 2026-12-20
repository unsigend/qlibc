# qlibc - A light-weight and portable C standard library
# Copyright (C) 2025-2027 Yixiang Qiu
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

ROOT      := .
SCRIPTDIR := scripts

include mk/config.mk
include mk/toolchain.mk

OBJDIR := $(BUILDDIR)/obj
DEPDIR := $(BUILDDIR)/dep

SRCS := $(sort $(shell find src arch/$(ARCH) arch/generic \
                       \( -name '*.c' -o -name '*.S' \) -not -path 'arch/*/crt/*'))
OBJS := $(SRCS:%=$(OBJDIR)/%.o)
DEPS := $(SRCS:%=$(DEPDIR)/%.d) $(CRT_OBJS:$(LIBDIR)/%=$(DEPDIR)/crt/%.d)

-include $(DEPS)

CLANG_FORMAT ?= $(firstword $(shell command -v clang-format) \
                  $(wildcard /opt/homebrew/opt/llvm/bin/clang-format /usr/local/opt/llvm/bin/clang-format) \
                  $(shell xcrun --find clang-format 2>/dev/null))

DOCKER_NAME     := $(DOCKER_PREFIX)-$(ARCH)
DOCKER_PLATFORM := linux/$(if $(filter aarch64,$(ARCH)),arm64,amd64)

$(OBJDIR)/%.c.o: %.c | toolchain
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*)
	@$(CC) $(CFLAGS) -MMD -MP -MF $(DEPDIR)/$*.c.d -MT $@ -c $< -o $@
	@echo "  CC    $<"

$(OBJDIR)/%.S.o: %.S | toolchain
	@mkdir -p $(dir $@) $(dir $(DEPDIR)/$*)
	@$(CC) $(CFLAGS) -MMD -MP -MF $(DEPDIR)/$*.S.d -MT $@ -c $< -o $@
	@echo "  AS    $<"

$(LIBDIR)/%.o: arch/$(ARCH)/crt/%.S | toolchain
	@mkdir -p $(dir $@) $(DEPDIR)/crt
	@$(CC) $(CFLAGS) -MMD -MP -MF $(DEPDIR)/crt/$*.o.d -MT $@ -c $< -o $@
	@echo "  AS    $<"

.PHONY: all static crt test test-build smoke line clang format docker docker-image \
        docker-clean clean info version help toolchain
.DEFAULT_GOAL := help

all: static crt

$(STATIC_LIB): $(OBJS)
	@mkdir -p $(dir $@)
	@rm -f $@
	@$(AR) $(ARFLAGS) $@ $(OBJS)
	@echo "  AR    $@"

static: $(STATIC_LIB)

crt: $(CRT_OBJS)

test: static
	@$(MAKE) --no-print-directory -C test unit

test-%: static
	@$(MAKE) --no-print-directory -C test unit SUITE=$*

test-build: static
	@$(MAKE) --no-print-directory -C test unit-build

smoke: static crt
	@$(MAKE) --no-print-directory -C test smoke

toolchain:
	$(if $(TOOLCHAIN_ERROR),$(error $(TOOLCHAIN_ERROR)))

line:
	@$(PYTHON) $(SCRIPTDIR)/linecount.py

clang:
	@$(MAKE) --no-print-directory clean
	@bear -- $(MAKE) --no-print-directory all test-build

format:
	$(if $(CLANG_FORMAT),,$(error clang-format not found: install it (brew install clang-format) or pass CLANG_FORMAT=<path>))
	@git ls-files -- '*.[ch]' ':!test/utest/*' | xargs $(CLANG_FORMAT) -i
	@echo "  FMT   src include arch test"

docker-image:
	@docker image inspect $(DOCKER_NAME) >/dev/null 2>&1 || \
		docker build --platform $(DOCKER_PLATFORM) -t $(DOCKER_NAME) \
			--build-arg UID=$$(id -u) --build-arg GID=$$(id -g) - < Dockerfile

docker: docker-image
	@if ! docker container inspect $(DOCKER_NAME) >/dev/null 2>&1; then \
		docker run -d --name $(DOCKER_NAME) --hostname $(DOCKER_NAME) \
			--platform $(DOCKER_PLATFORM) -e ARCH=$(ARCH) \
			--cap-add=SYS_PTRACE --security-opt seccomp=unconfined \
			-v "$(CURDIR)":/qlibc -w /qlibc $(DOCKER_NAME) sleep infinity >/dev/null; \
	elif [ "$$(docker container inspect -f '{{.State.Running}}' $(DOCKER_NAME))" != true ]; then \
		docker start $(DOCKER_NAME) >/dev/null; \
	fi
	@docker exec $(if $(CMD),,-it) $(DOCKER_NAME) $(if $(CMD),bash -c '$(value CMD)',bash)

docker-clean:
	@docker rm -f $(DOCKER_NAME) >/dev/null 2>&1 || true
	@docker rmi $(DOCKER_NAME) >/dev/null 2>&1 || true
	@echo "  RM    $(DOCKER_NAME)"

clean:
	@rm -rf build

info:
	@echo "$(LIB_NAME) v$(VERSION)"
	@echo "  arch       $(ARCH)"
	@echo "  target     $(TRIPLE)"
	@echo "  cc         $(CC)"
	@echo "  mode       $(MODE)"
	@echo "  host libc  $(if $(filter 1,$(USE_HOST_LIBC)),on,off)"
	@echo "  output     $(BUILDDIR)"
	@echo "  CFLAGS     $(CFLAGS)"

version:
	@echo "$(LIB_NAME) v$(VERSION)"

help:
	@echo "$(LIB_NAME) - A light-weight and portable C standard library v$(VERSION)"
	@echo "Copyright (C) 2025-2027 Yixiang Qiu"
	@echo ""
	@echo "USAGE:"
	@echo "    make all                 - build lib$(LIB_NAME).a and crt1.o"
	@echo "    make static              - build lib$(LIB_NAME).a"
	@echo "    make crt                 - build crt1.o"
	@echo "    make ARCH=i386 <target>  - build for x86_64, i386 or aarch64 (now $(ARCH))"
	@echo "    make DEBUG=0 <target>    - build with -O2 instead of -O0 -g"
	@echo "    make test                - build and run all unit tests"
	@echo "    make test-<suite>        - run one suite's unit tests (e.g. make test-string)"
	@echo "    make smoke               - link a program against qlibc alone and run it"
	@echo "    make docker              - open a shell in container $(DOCKER_PREFIX)-<arch>"
	@echo "    make docker CMD=\"...\"    - run a command in container $(DOCKER_PREFIX)-<arch>"
	@echo "    make docker-clean        - remove container and image $(DOCKER_PREFIX)-<arch>"
	@echo ""
	@echo "    make clean               - clean the build directory"
	@echo "    make help                - show this help message"
	@echo "    make info                - show the build configuration"
	@echo "    make clang               - generate compile_commands.json"
	@echo "    make format              - run clang-format over src, include, arch and test"
	@echo "    make line                - count source and header lines"
	@echo "    make version             - show the version of the library"
	@echo ""
