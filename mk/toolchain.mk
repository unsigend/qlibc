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

R := $(if $(filter .,$(ROOT)),,$(ROOT)/)

CROSS_COMPILE ?=
ifeq ($(origin CC),default)
    CC := $(CROSS_COMPILE)gcc
endif
ifeq ($(origin AR),default)
    AR := $(CROSS_COMPILE)ar
endif
PYTHON ?= python3

TRIPLE := $(shell $(CC) -dumpmachine 2>/dev/null)
ifndef ARCH
    ARCH := $(firstword $(subst -, ,$(TRIPLE)))
    ARCH := $(patsubst arm64,aarch64,$(patsubst i%86,i386,$(ARCH)))
endif

SUPPORTED_ARCH := i386 x86_64 aarch64
ifeq ($(filter $(ARCH),$(SUPPORTED_ARCH)),)
    $(error unsupported ARCH '$(ARCH)', valid: $(SUPPORTED_ARCH))
endif

ifneq ($(findstring darwin,$(TRIPLE)),)
    TOOLCHAIN_ERROR := $(CC) targets $(TRIPLE), not Linux: run make docker, \
                       or pass CROSS_COMPILE=<arch>-linux-gnu-
endif

INCDIR  := $(R)include
ARCHDIR := $(R)arch

ifeq ($(ARCH),i386)
    CFLAGS_ARCH := -m32
endif

ifeq ($(DEBUG),1)
    MODE       := debug
    CFLAGS_OPT := -O0 -g
else
    MODE       := release
    CFLAGS_OPT := -O2
endif

CFLAGS_FREESTANDING := -ffreestanding -fno-builtin -nostdinc -fno-stack-protector

CFLAGS_WARN := -Wall -Wextra -Werror
CFLAGS_WARN += -Wstrict-prototypes
CFLAGS_WARN += -Wmissing-prototypes
CFLAGS_WARN += -Wno-implicit-fallthrough

CFLAGS_INC := -I $(ARCHDIR)/$(ARCH) -I $(INCDIR) -I $(ARCHDIR)/generic

CFLAGS  := -std=$(STD_C) $(CFLAGS_WARN) $(CFLAGS_FREESTANDING) \
           $(CFLAGS_OPT) $(CFLAGS_ARCH) $(CFLAGS_INC)
ARFLAGS := rcs

LDFLAGS_QLIBC := $(CFLAGS_ARCH) -static -nostdlib
LDLIBS_QLIBC  := -lgcc

BUILDDIR   := $(R)build/$(ARCH)-$(MODE)
LIBDIR     := $(BUILDDIR)/lib
STATIC_LIB := $(LIBDIR)/lib$(LIB_NAME).a
CRT_SRCS   := $(sort $(wildcard $(ARCHDIR)/$(ARCH)/crt/*.S))
CRT_OBJS   := $(patsubst %.S,$(LIBDIR)/%.o,$(notdir $(CRT_SRCS)))
