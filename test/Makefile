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

# Invoked from the root Makefile: make test, make test-<suite>, make smoke.

ROOT := ..

include $(ROOT)/mk/config.mk
include $(ROOT)/mk/toolchain.mk

UNIT_DIR := $(BUILDDIR)/test-$(if $(filter 1,$(USE_HOST_LIBC)),host,qlibc)
UNIT_BIN := $(UNIT_DIR)/qlibc-test
SUITES_H := $(UNIT_DIR)/gen/suites.h

UNIT_SRCS := $(sort $(wildcard unit/*.c)) utest/utest.c
UNIT_OBJS := $(UNIT_SRCS:%=$(UNIT_DIR)/obj/%.o)
SUITES    := $(basename $(notdir $(filter-out unit/main.c,$(wildcard unit/*.c))))

SMOKE_DIR  := $(BUILDDIR)/smoke
SMOKE_BIN  := $(SMOKE_DIR)/smoke
SMOKE_OBJS := $(patsubst smoke/%,$(SMOKE_DIR)/%.o,$(sort $(wildcard smoke/*.c)))

-include $(UNIT_OBJS:.o=.d) $(SMOKE_OBJS:.o=.d)

UNIT_CFLAGS  := -std=$(STD_C) -pthread $(CFLAGS_OPT) $(CFLAGS_ARCH) \
                -Wall -Wextra -Wno-format -fno-builtin -I utest -I $(dir $(SUITES_H))
UNIT_LDFLAGS := -pthread $(CFLAGS_ARCH)

ifeq ($(USE_HOST_LIBC),1)
    UNIT_CFLAGS += -D_POSIX_C_SOURCE=200809L
else
    UNIT_CFLAGS += $(CFLAGS_INC)
    UNIT_LIBS   := $(STATIC_LIB)
endif

SUITES_LIST := $(foreach s,$(SUITES),QLIBC_SUITE($(s)))
ifneq ($(SUITES_LIST),$(strip $(shell cat $(SUITES_H) 2>/dev/null)))
    $(shell mkdir -p $(dir $(SUITES_H)) && \
            printf '%s\n' $(foreach s,$(SUITES_LIST),'$(s)') > $(SUITES_H))
endif

.PHONY: unit unit-build smoke

unit: unit-build
	@echo "  RUN   $(UNIT_BIN:$(R)%=%) $(SUITE)"
	@$(UNIT_BIN) $(SUITE)

unit-build: $(UNIT_BIN)

smoke: $(SMOKE_BIN)
	@echo "  RUN   $(SMOKE_BIN:$(R)%=%)"
	@env -i QLIBC_SMOKE=ok $(SMOKE_BIN) a b

$(UNIT_BIN): $(UNIT_OBJS) $(UNIT_LIBS)
	@$(CC) $(UNIT_LDFLAGS) -o $@ $(UNIT_OBJS) $(UNIT_LIBS)
	@echo "  LD    $(@:$(R)%=%)"

$(SMOKE_BIN): $(CRT_OBJS) $(SMOKE_OBJS) $(STATIC_LIB)
	@$(CC) $(LDFLAGS_QLIBC) -o $@ $(CRT_OBJS) $(SMOKE_OBJS) $(STATIC_LIB) $(LDLIBS_QLIBC)
	@echo "  LD    $(@:$(R)%=%)"

$(UNIT_DIR)/obj/unit/main.c.o: $(SUITES_H)

$(UNIT_DIR)/obj/%.c.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(UNIT_CFLAGS) -MMD -MP -c $< -o $@
	@echo "  CC    test/$<"

$(SMOKE_DIR)/%.c.o: smoke/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -MMD -MP -c $< -o $@
	@echo "  CC    test/$<"
