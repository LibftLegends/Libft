ifndef COMPILER_FLAGS_INCLUDED
COMPILER_FLAGS_INCLUDED := 1

OPT_LEVEL ?= 0
LIBFT_ROOT_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/..)
UNAME_S := $(shell uname -s 2>/dev/null)
LIBFT_TARGET_PLATFORM ?= $(UNAME_S)-$(shell uname -m 2>/dev/null)

ifeq ($(OPT_LEVEL),0)
    OPT_FLAGS = -O0 -g
    LINK_OPT_FLAGS =
else ifeq ($(OPT_LEVEL),1)
    ifeq ($(UNAME_S),Darwin)
        OPT_FLAGS = -O1 -flto -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,-dead_strip
    else
        OPT_FLAGS = -O1 -s -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,--gc-sections
    endif
else ifeq ($(OPT_LEVEL),2)
    ifeq ($(UNAME_S),Darwin)
        OPT_FLAGS = -O2 -flto -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,-dead_strip
    else
        OPT_FLAGS = -O2 -s -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,--gc-sections
    endif
else ifeq ($(OPT_LEVEL),3)
    ifeq ($(UNAME_S),Darwin)
        OPT_FLAGS = -O3 -flto -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,-dead_strip
    else
        OPT_FLAGS = -O3 -s -ffunction-sections -fdata-sections
        LINK_OPT_FLAGS = -Wl,--gc-sections
    endif
else
    $(error Unsupported OPT_LEVEL=$(OPT_LEVEL))
endif

# Probe in a unique directory under the build invocation's working directory.
# An explicit .exe suffix avoids a second output name on MinGW.
define LIBFT_LINK_PROBE
$(shell probe=$$(mktemp -d ./.libft-probe.XXXXXXXX) || exit 1; \
    trap 'rm -f "$$probe/check.exe"; rmdir "$$probe"' EXIT; \
    export TMPDIR="$$PWD/$$probe" TMP="$$PWD/$$probe" TEMP="$$PWD/$$probe"; \
    if printf 'int main(void){return 0;}\n' | $(CXX) -x c++ - -o "$$probe/check.exe" $(1) >/dev/null 2>&1; \
    then printf '1'; else printf '0'; fi)
endef

SANITIZERS ?=
SANITIZER_FLAGS :=
SANITIZER_SUFFIX :=
ifneq ($(strip $(SANITIZERS)),)
    SANITIZER_SELECTION := $(sort $(SANITIZERS))
    UNSUPPORTED_SANITIZERS := $(filter-out address undefined thread,$(SANITIZER_SELECTION))
    ifneq ($(UNSUPPORTED_SANITIZERS),)
        $(error Unsupported SANITIZERS: $(UNSUPPORTED_SANITIZERS))
    endif
    ifneq ($(filter address,$(SANITIZER_SELECTION)),)
        SANITIZER_FLAGS += -fsanitize=address
    endif
    ifneq ($(filter undefined,$(SANITIZER_SELECTION)),)
        SANITIZER_FLAGS += -fsanitize=undefined
    endif
    ifneq ($(filter thread,$(SANITIZER_SELECTION)),)
        SANITIZER_FLAGS += -fsanitize=thread -DLIBFT_THREAD_SANITIZER
    endif
    SANITIZER_FLAGS += -fno-omit-frame-pointer
    EMPTY :=
    SPACE := $(EMPTY) $(EMPTY)
    SANITIZER_SUFFIX := _san_$(subst $(SPACE),_,$(SANITIZER_SELECTION))

    LIBFT_SANITIZER_PROBE_RESULT := $(call LIBFT_LINK_PROBE,$(SANITIZER_FLAGS) -pthread)
    ifneq ($(LIBFT_SANITIZER_PROBE_RESULT),1)
        $(error Sanitizer toolchain unavailable for SANITIZERS=$(SANITIZER_SELECTION); compiler/linker runtime support is required)
    endif
endif

BUILD_OUTPUT_SUFFIX := _opt$(OPT_LEVEL)$(SANITIZER_SUFFIX)

COMPILE_FLAGS ?= -Wall -Werror -Wextra -std=c++17 -Wmissing-declarations \
                -Wshadow -Wformat=2 -Wundef \
                -Wfloat-equal -Wodr \
                -DLIBFT_INTERNAL_HEADERS \
                $(OPT_FLAGS) $(SANITIZER_FLAGS)

ifeq ($(LIBFT_DISABLE_OPENSSL),1)
    COMPILE_FLAGS += -DNETWORKING_HAS_OPENSSL=0
endif

ifeq ($(UNAME_S),Darwin)
    COMPILE_FLAGS += -Wno-format-nonliteral -Wno-tautological-compare
else
    COMPILE_FLAGS += -Wold-style-cast -Wconversion -Wuseless-cast \
        -Wzero-as-null-pointer-constant
    ifneq ($(findstring clang,$(CXX)),)
        COMPILE_FLAGS += -Wuninitialized
        COMPILE_FLAGS := $(filter-out -Wuseless-cast,$(COMPILE_FLAGS))
    else
        COMPILE_FLAGS += -Wmaybe-uninitialized
    endif
endif

endif
