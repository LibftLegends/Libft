.DEFAULT_GOAL := all

ifeq ($(OS),Windows_NT)
SHELL := C:/Progra~1/Git/usr/bin/bash.exe
.SHELLFLAGS := -lc
export SHELL
export LIBFT_POSIX_SHELL := 1
endif

MAKEFLAGS += -r
# BUILD_PLAN_MODE=1 is used by the stale-work planning wrapper.  Recipes emit
# machine-readable markers in that mode and concise status lines otherwise.
BUILD_PLAN_MODE ?= 0
BUILD_PROGRESS_ACTIVE ?= 0
BUILD_PROGRESS_SESSION_DIR ?=
# The graph uses GNU Make features available in 3.81. Output synchronization
# remains an optional command-line feature for newer Make installations.
LIBFT_SUPPORTED_MAKE_VERSION := $(filter 3.81 3.82 4.% 5.% 6.% 7.% 8.% 9.%,$(MAKE_VERSION))
ifeq ($(LIBFT_SUPPORTED_MAKE_VERSION),)
$(error GNU Make 3.81 or newer is required; found $(MAKE_VERSION))
endif
LIBFT_GLOBAL_GRAPH := 1
include mk/compiler_flags.mk
include mk/build_config.mk
ifneq ($(CAMPUS_BUILD_DIR),)
TARGET := $(CAMPUS_BUILD_DIR)/Libft/$(TARGET)
DEBUG_TARGET := $(CAMPUS_BUILD_DIR)/Libft/$(DEBUG_TARGET)
TEST_TARGET := $(CAMPUS_BUILD_DIR)/Libft/$(TEST_TARGET)
TEST_DEBUG_TARGET := $(CAMPUS_BUILD_DIR)/Libft/$(TEST_DEBUG_TARGET)
endif
LIBFT_ROOT_TARGET := $(TARGET)
LIBFT_ROOT_DEBUG_TARGET := $(DEBUG_TARGET)
LIBFT_ROOT_TEST_TARGET := $(TEST_TARGET)
LIBFT_ROOT_TEST_DEBUG_TARGET := $(TEST_DEBUG_TARGET)
include mk/global_graph.mk

TARGET := $(LIBFT_ROOT_TARGET)
DEBUG_TARGET := $(LIBFT_ROOT_DEBUG_TARGET)
TEST_TARGET := $(LIBFT_ROOT_TEST_TARGET)
TEST_DEBUG_TARGET := $(LIBFT_ROOT_TEST_DEBUG_TARGET)

LIBFT_GLOBAL_TARGET := $(TARGET)
LIBFT_GLOBAL_DEBUG_TARGET := $(DEBUG_TARGET)
LIBFT_GLOBAL_TEST_TARGET := $(TEST_TARGET)
LIBFT_GLOBAL_TEST_DEBUG_TARGET := $(TEST_DEBUG_TARGET)

LIBFT_GLOBAL_RELEASE_ARCHIVE_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TARGET)" ] && ! sh mk/check_archive_members.sh "$(LIBFT_GLOBAL_TARGET)" --from-archives $(LIBFT_GLOBAL_RELEASE_ARCHIVES) >/dev/null 2>&1; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_DEBUG_ARCHIVE_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_DEBUG_TARGET)" ] && ! sh mk/check_archive_members.sh "$(LIBFT_GLOBAL_DEBUG_TARGET)" --from-archives $(LIBFT_GLOBAL_DEBUG_ARCHIVES) >/dev/null 2>&1; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_TEST_ARCHIVE_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TEST_TARGET)" ] && ! sh mk/check_archive_members.sh "$(LIBFT_GLOBAL_TEST_TARGET)" --from-archives $(LIBFT_GLOBAL_TEST_ARCHIVES) >/dev/null 2>&1; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_TEST_DEBUG_ARCHIVE_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TEST_DEBUG_TARGET)" ] && ! sh mk/check_archive_members.sh "$(LIBFT_GLOBAL_TEST_DEBUG_TARGET)" --from-archives $(LIBFT_GLOBAL_TEST_DEBUG_ARCHIVES) >/dev/null 2>&1; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_RELEASE_ARCHIVE_CONFIG_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TARGET)" ] && [ "$$(cat "$(LIBFT_GLOBAL_TARGET).config" 2>/dev/null)" != "$(LIBFT_GLOBAL_CONFIG)" ]; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_DEBUG_ARCHIVE_CONFIG_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_DEBUG_TARGET)" ] && [ "$$(cat "$(LIBFT_GLOBAL_DEBUG_TARGET).config" 2>/dev/null)" != "$(LIBFT_GLOBAL_CONFIG)" ]; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_TEST_ARCHIVE_CONFIG_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TEST_TARGET)" ] && [ "$$(cat "$(LIBFT_GLOBAL_TEST_TARGET).config" 2>/dev/null)" != "$(LIBFT_GLOBAL_CONFIG)" ]; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_GLOBAL_TEST_DEBUG_ARCHIVE_CONFIG_REPAIR := $(shell if [ -f "$(LIBFT_GLOBAL_TEST_DEBUG_TARGET)" ] && [ "$$(cat "$(LIBFT_GLOBAL_TEST_DEBUG_TARGET).config" 2>/dev/null)" != "$(LIBFT_GLOBAL_CONFIG)" ]; then printf '%s' LIBFT_GLOBAL_FORCE_ARCHIVE_REBUILD; fi)
LIBFT_LEGACY_OBJECT_ROOTS := $(wildcard Modules/*/objs_* Test/objs_*)

define LIBFT_GLOBAL_ARCHIVE_RULE
$(1): $(2) $(LIBFT_GLOBAL_ARCHIVE_CONFIG_INPUTS) $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/global_graph.mk $(LIBFT_GLOBAL_$(3)_ARCHIVE_REPAIR) $(LIBFT_GLOBAL_$(3)_ARCHIVE_CONFIG_REPAIR)
	@if [ "$$(BUILD_PLAN_MODE)" = "1" ]; then printf '%s\n' "__BUILD_PLAN__|archive|libft|Full_Libft|$(1)"; else printf '\033[1;35m[LIBFT] Archiving %s\033[0m\n' "$(1)"; fi
	@$(MKDIR) "$$(@D)"
	@$(RM) $$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		libtool -static -o "$$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)" $(2); \
	else \
		{ printf 'CREATE %s\n' "$$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)"; \
		  for lib in $(2); do printf 'ADDLIB %s\n' "$$$$lib"; done; \
		  printf 'SAVE\nEND\n'; } | $(AR) -M; \
	fi
	@mv $$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX) $$@
	@printf '%s\n' '$(LIBFT_GLOBAL_CONFIG)' > "$$@.config$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)"
	@mv "$$@.config$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)" "$$@.config"
	@if [ "$$(BUILD_PROGRESS_ACTIVE)" = "1" ]; then \
		sh mk/update_build_progress.sh "$$(BUILD_PROGRESS_SESSION_DIR)" archive libft Full_Libft "$(1)" || true; \
	else \
		printf '\033[1;35m[LIBFT] Archive ready: %s\033[0m\n' "$(1)"; \
	fi
endef

$(eval $(call LIBFT_GLOBAL_ARCHIVE_RULE,$(LIBFT_GLOBAL_TARGET),$(LIBFT_GLOBAL_RELEASE_ARCHIVES),RELEASE))
$(eval $(call LIBFT_GLOBAL_ARCHIVE_RULE,$(LIBFT_GLOBAL_DEBUG_TARGET),$(LIBFT_GLOBAL_DEBUG_ARCHIVES),DEBUG))
$(eval $(call LIBFT_GLOBAL_ARCHIVE_RULE,$(LIBFT_GLOBAL_TEST_TARGET),$(LIBFT_GLOBAL_TEST_ARCHIVES),TEST))
$(eval $(call LIBFT_GLOBAL_ARCHIVE_RULE,$(LIBFT_GLOBAL_TEST_DEBUG_TARGET),$(LIBFT_GLOBAL_TEST_DEBUG_ARCHIVES),TEST_DEBUG))
include mk/global_test_graph.mk
include mk/features.mk
include mk/visual_tester.mk
include mk/global_efficiency_graph.mk

ssh:
	printf '\033[1;35m[LIBFT GIT] Switching GitHub remote to SSH\033[0m\n'
	git remote set-url origin git@github.com:Adyem/Libft.git
	git remote -v

all: normal analytics

include $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/campus.mk

normal:
	@sh mk/run_build_with_progress.sh "$(MAKE)" internal-all

analytics:
	@$(MAKE) --no-print-directory FT_VOX_ANALYTICS=1 BUILD_OUTPUT_SUFFIX=_analytics \
		LIBFT_ARCHIVE_SUFFIX=_analytics TARGET=$(LIBFT_OUTPUT_PREFIX)build/archives/Full_Libft_analytics.a \
		DEBUG_TARGET=$(LIBFT_OUTPUT_PREFIX)build/archives/Full_Libft_analytics_debug.a \
		COMPILE_FLAGS="$(COMPILE_FLAGS) -DLIBFT_ENABLE_ANALYTICS=1" internal-all

analytics-debug:
	@$(MAKE) --no-print-directory FT_VOX_ANALYTICS=1 BUILD_OUTPUT_SUFFIX=_analytics \
		LIBFT_ARCHIVE_SUFFIX=_analytics TARGET=$(LIBFT_OUTPUT_PREFIX)build/archives/Full_Libft_analytics.a \
		DEBUG_TARGET=$(LIBFT_OUTPUT_PREFIX)build/archives/Full_Libft_analytics_debug.a \
		COMPILE_FLAGS="$(COMPILE_FLAGS) -DLIBFT_ENABLE_ANALYTICS=1" internal-debug

plan:
	@sh mk/print_build_plan.sh "$(MAKE)" internal-all

internal-all: $(LIBFT_GLOBAL_TARGET) $(LIBFT_GLOBAL_Template_TARGET)

global-all: $(LIBFT_GLOBAL_TARGET)

global-debug: $(LIBFT_GLOBAL_DEBUG_TARGET)

global-tests: $(LIBFT_GLOBAL_TEST_TARGET)

debug:
	@sh mk/run_build_with_progress.sh "$(MAKE)" internal-debug

internal-debug: $(LIBFT_GLOBAL_DEBUG_TARGET)

both: all debug

demo:
	printf '\033[1;35m[LIBFT BUILD] Building Demo module\033[0m\n'
	$(MAKE) -C Demo all -B $(SUBMAKE_OVERRIDES) OPT_LEVEL=$(DEMO_OPT_LEVEL)

template: $(LIBFT_GLOBAL_Template_TARGET)
	@printf '\033[1;35m[LIBFT BUILD] Template archive ready\033[0m\n'

tests:
	@sh mk/run_build_with_progress.sh "$(MAKE)" internal-tests
	@printf '\033[1;35m[LIBFT BUILD] Test executable ready (%s)\033[0m\n' "$(LIBFT_GLOBAL_TEST_EXECUTABLE)"

internal-tests: $(LIBFT_GLOBAL_TEST_EXECUTABLE)

test-executable: $(LIBFT_GLOBAL_TEST_EXECUTABLE)

run-tests: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

debug-tests: $(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE)

run-debug-tests: $(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE)
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE))

performance_benchmarks Efficiency:
	@sh mk/run_build_with_progress.sh "$(MAKE)" internal-performance
	@printf '\033[1;35m[LIBFT BUILD] Efficiency executable ready (%s)\033[0m\n' "$(LIBFT_GLOBAL_EFFICIENCY_EXECUTABLE)"

internal-performance: $(LIBFT_GLOBAL_EFFICIENCY_EXECUTABLE)

FUZZ_CXX ?= clang++
FUZZ_SANITIZER_FLAGS ?= -fsanitize=fuzzer,address,undefined
LIBFT_NETWORKING_FUZZ_EXECUTABLE := Test/networking_fuzz
LIBFT_CRYPTO_FUZZ_EXECUTABLE := Test/crypto_fuzz
LIBFT_CRYPTO_SHA_FUZZ_EXECUTABLE := Test/crypto_sha_fuzz
LIBFT_CRYPTO_AEAD_FUZZ_EXECUTABLE := Test/crypto_aead_fuzz
LIBFT_CRYPTO_X25519_FUZZ_EXECUTABLE := Test/crypto_x25519_fuzz
LIBFT_CRYPTO_HMAC_HKDF_FUZZ_EXECUTABLE := Test/crypto_hmac_hkdf_fuzz
LIBFT_CRYPTO_SESSION_FUZZ_EXECUTABLE := Test/crypto_session_fuzz
LIBFT_CRYPTO_X25519_MILLION_EXECUTABLE := Test/crypto_x25519_million
LIBFT_CRYPTO_TIMING_REVIEW_EXECUTABLE := Test/crypto_constant_time_review
LIBFT_NETWORKING_SIMULATOR_FUZZ_EXECUTABLE := Test/networking_simulator_fuzz
LIBFT_NETWORKING_NAT_FUZZ_EXECUTABLE := Test/networking_nat_fuzz
LIBFT_NETWORKING_HANDSHAKE_FUZZ_EXECUTABLE := Test/networking_handshake_fuzz
LIBFT_NETWORKING_REASSEMBLY_FUZZ_EXECUTABLE := Test/networking_reassembly_fuzz
LIBFT_NETWORKING_CODEC_FUZZ_EXECUTABLE := Test/networking_codec_fuzz
LIBFT_NETWORKING_ACK_STATE_FUZZ_EXECUTABLE := Test/networking_ack_state_fuzz
LIBFT_NETWORKING_ENCRYPTED_FUZZ_EXECUTABLE := Test/networking_encrypted_fuzz
LIBFT_NETWORKING_STATE_MACHINE_FUZZ_EXECUTABLE := Test/networking_state_machine_fuzz
FUZZ_COMPILE_FLAGS := $(filter-out -Wuseless-cast -Wmaybe-uninitialized,$(LIBFT_GLOBAL_TEST_CXX_FLAGS))
FUZZ_TEST_HOOK_SOURCES := Test/Test/networking_test_hooks.cpp \
	Test/Test/crypto_test_hooks.cpp
ifeq ($(OS),Windows_NT)
LIBFT_FUZZ_LINK_FLAGS := $(LINK_OPT_FLAGS) -lws2_32 -lgdi32 -lwinmm -ldbghelp -lopengl32
else
LIBFT_FUZZ_LINK_FLAGS := $(LIBFT_GLOBAL_TEST_LINK_FLAGS)
endif

networking-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)
	@printf '\033[1;35m[LIBFT][Fuzz] Ready: %s\033[0m\n' \
		"$(LIBFT_NETWORKING_FUZZ_EXECUTABLE)"

crypto-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_CRYPTO_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_FUZZ_EXECUTABLE) \
		Test/Fuzz/crypto_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)
	@printf '\033[1;35m[LIBFT][Fuzz] Ready: %s\033[0m\n' \
		"$(LIBFT_CRYPTO_FUZZ_EXECUTABLE)"

crypto-sha-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_sha_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_SHA_FUZZ_EXECUTABLE) Test/Fuzz/crypto_sha_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

crypto-aead-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_aead_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_AEAD_FUZZ_EXECUTABLE) Test/Fuzz/crypto_aead_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

crypto-x25519-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_x25519_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_X25519_FUZZ_EXECUTABLE) Test/Fuzz/crypto_x25519_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

crypto-hmac-hkdf-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_hmac_hkdf_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_HMAC_HKDF_FUZZ_EXECUTABLE) \
		Test/Fuzz/crypto_hmac_hkdf_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

crypto-session-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/crypto_session_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_CRYPTO_SESSION_FUZZ_EXECUTABLE) \
		Test/Fuzz/crypto_session_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-simulator-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_simulator_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_SIMULATOR_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_simulator_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-nat-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_nat_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_NAT_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_NAT_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_nat_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-handshake-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_handshake_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_HANDSHAKE_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_HANDSHAKE_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_handshake_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-reassembly-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_reassembly_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_REASSEMBLY_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_REASSEMBLY_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_reassembly_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-codec-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_codec_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_CODEC_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_codec_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-ack-state-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_ack_state_fuzz_target.cpp
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_ACK_STATE_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_ack_state_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-encrypted-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_encrypted_packet_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_ENCRYPTED_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_ENCRYPTED_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_encrypted_packet_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

networking-state-machine-fuzz: $(LIBFT_GLOBAL_TEST_TARGET) Test/Fuzz/networking_state_machine_fuzz_target.cpp
	@$(MKDIR) "$(dir $(LIBFT_NETWORKING_STATE_MACHINE_FUZZ_EXECUTABLE))"
	@$(FUZZ_CXX) $(FUZZ_COMPILE_FLAGS) -I. $(FUZZ_SANITIZER_FLAGS) \
		-o $(LIBFT_NETWORKING_STATE_MACHINE_FUZZ_EXECUTABLE) \
		Test/Fuzz/networking_state_machine_fuzz_target.cpp \
		$(FUZZ_TEST_HOOK_SOURCES) \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_FUZZ_LINK_FLAGS)

crypto-x25519-million: Modules/Crypto/crypto.a Modules/Basic/Basic.a \
		Test/Slow/crypto_x25519_million_runner.cpp
	@$(MKDIR) "$(dir $(LIBFT_CRYPTO_X25519_MILLION_EXECUTABLE))"
	@$(CXX) $(COMPILE_FLAGS) -I. -o $(LIBFT_CRYPTO_X25519_MILLION_EXECUTABLE) \
		Test/Slow/crypto_x25519_million_runner.cpp \
		Modules/Crypto/crypto.a Modules/Basic/Basic.a $(LINK_OPT_FLAGS)

crypto-timing-review: $(LIBFT_GLOBAL_Crypto_TARGET) \
		$(LIBFT_GLOBAL_Basic_TARGET) \
		Test/Slow/crypto_constant_time_review.cpp
	@$(CXX) $(COMPILE_FLAGS) -O2 -I. \
		-o $(LIBFT_CRYPTO_TIMING_REVIEW_EXECUTABLE) \
		Test/Slow/crypto_constant_time_review.cpp \
		$(LIBFT_GLOBAL_Crypto_TARGET) $(LIBFT_GLOBAL_Basic_TARGET) \
		$(LINK_OPT_FLAGS)
	@./$(LIBFT_CRYPTO_TIMING_REVIEW_EXECUTABLE)

terrain-persistence-tests crypto-tests networking-message-tests: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@filter=$$(awk '$$1 == "$@" { sub(/\r$$/, "", $$2); print $$2 }' Test/tools/focused-test-filters.txt); \
		if [ -z "$$filter" ]; then printf '%s\n' "No test filter defined for $@" >&2; exit 1; fi; \
		cd Test && FT_TEST_NAME_FILTER="$$filter" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

networking-reliability-matrix: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && LIBFT_NETWORKING_TRACE_COUNT=$(if $(LIBFT_NETWORKING_TRACE_COUNT),$(LIBFT_NETWORKING_TRACE_COUNT),1000) FT_TEST_NAME_FILTER="test_networking_reliable_delivery_seeded_impairment_trace_matrix" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

networking-netem-tests: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && FT_TEST_NAME_FILTER="test_networking_simulator_" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

networking-performance-baseline: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && LIBFT_NETWORKING_PERF_BASELINE=1 FT_TEST_NAME_FILTER="test_networking_message_performance_baseline" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

networking-namespace-netem-tests:
	@sh mk/run_linux_network_namespace_tests.sh

networking-soak: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && run_count=0; soak_seed=$$(date +%s); soak_end=$$(($$(date +%s) + $(if $(LIBFT_NETWORKING_SOAK_SECONDS),$(LIBFT_NETWORKING_SOAK_SECONDS),7200))); while [ $$(date +%s) -lt $$soak_end ]; do printf '%s\n' "networking soak iteration=$$run_count impairment_seed=$$soak_seed"; LIBFT_NETWORKING_SOAK_SEED=$$soak_seed FT_TEST_NAME_FILTER="test_networking_" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE)) || exit $$?; run_count=$$(($$run_count + 1)); soak_seed=$$(($$soak_seed + 1)); done; printf '%s\n' "networking soak completed: $$run_count suite passes"

LIBFT_GLOBAL_AGGREGATE_RELEASE_OBJECTS := $(foreach module_name,$(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES),$(LIBFT_GLOBAL_$(module_name)_RELEASE_OBJECTS))
LIBFT_ARCHIVE_INTEGRITY_TARGETS := $(foreach module_name,$(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES),archive-integrity-$(module_name)) archive-integrity-Full_Libft
LIBFT_ARCHIVE_MEMBER_CHECK_TARGETS := $(foreach module_name,$(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES),archive-members-$(module_name)) archive-members-Full_Libft
LIBFT_ARCHIVE_NOOP_STATE := $(LIBFT_GLOBAL_ROOT)/archive-noop-timestamps

define LIBFT_DEFINE_ARCHIVE_INTEGRITY_RULE
archive-integrity-$(1): $(2)
	@bash mk/check_archive_integrity.sh "$(2)" $(3)
endef

$(foreach module_name,$(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES),$(eval $(call LIBFT_DEFINE_ARCHIVE_INTEGRITY_RULE,$(module_name),$(LIBFT_GLOBAL_$(module_name)_TARGET),$(LIBFT_GLOBAL_$(module_name)_RELEASE_OBJECTS))))
$(eval $(call LIBFT_DEFINE_ARCHIVE_INTEGRITY_RULE,Full_Libft,$(LIBFT_GLOBAL_TARGET),--from-archives $(LIBFT_GLOBAL_RELEASE_ARCHIVES)))

define LIBFT_DEFINE_ARCHIVE_MEMBER_CHECK_RULE
archive-members-$(1): $(2)
	@sh mk/check_archive_integrity.sh "$(2)" $(3)
endef

$(foreach module_name,$(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES),$(eval $(call LIBFT_DEFINE_ARCHIVE_MEMBER_CHECK_RULE,$(module_name),$(LIBFT_GLOBAL_$(module_name)_TARGET),$(LIBFT_GLOBAL_$(module_name)_RELEASE_OBJECTS))))
$(eval $(call LIBFT_DEFINE_ARCHIVE_MEMBER_CHECK_RULE,Full_Libft,$(LIBFT_GLOBAL_TARGET),--from-archives $(LIBFT_GLOBAL_RELEASE_ARCHIVES)))

archive-members-check: $(LIBFT_ARCHIVE_MEMBER_CHECK_TARGETS)

crypto-review:
	@sh mk/check_crypto_review.sh
	@$(MAKE) --no-print-directory crypto-assembly-review

crypto-assembly-review:
	@mkdir -p build/crypto-review
	@printf 'CXX=%s\nCOMPILE_FLAGS=%s\n' '$(CXX)' '$(COMPILE_FLAGS)' \
		> build/crypto-review/compiler.txt
	@$(CXX) $(COMPILE_FLAGS) -I. -S Modules/Security/Crypto/security_crypto_aead.cpp \
		-o build/crypto-review/crypto_aead.s
	@$(CXX) $(COMPILE_FLAGS) -I. -S Modules/Security/Crypto/security_crypto_x25519.cpp \
		-o build/crypto-review/crypto_x25519.s
	@$(CXX) --version >> build/crypto-review/compiler.txt

archive-integrity: $(LIBFT_ARCHIVE_INTEGRITY_TARGETS) global-debug
	@sh mk/check_archive_no_test_symbols.sh $(LIBFT_GLOBAL_RELEASE_ARCHIVES) $(LIBFT_GLOBAL_TARGET)
	@sh mk/check_archive_no_test_symbols.sh $(LIBFT_GLOBAL_DEBUG_ARCHIVES) $(LIBFT_GLOBAL_DEBUG_TARGET)
	@sh mk/check_archive_no_analytics.sh "$(LIBFT_GLOBAL_TARGET)"
	@sh mk/check_networking_crypto_boundary.sh
	@sh mk/check_archive_rebuild.sh "$(LIBFT_GLOBAL_Basic_TARGET)" "$(LIBFT_GLOBAL_Basic_MANIFEST)" $(LIBFT_GLOBAL_Basic_RELEASE_OBJECTS)
	+$(MAKE) --no-print-directory global-all
	@sh mk/check_archive_noop.sh capture "$(LIBFT_ARCHIVE_NOOP_STATE)" $(LIBFT_GLOBAL_RELEASE_ARCHIVES) $(LIBFT_GLOBAL_TARGET)
	+$(MAKE) --no-print-directory global-all
	@sh mk/check_archive_noop.sh verify "$(LIBFT_ARCHIVE_NOOP_STATE)"
	@$(RM) "$(LIBFT_ARCHIVE_NOOP_STATE)"
	@printf '\033[1;35m[LIBFT BUILD] Archive integrity checks passed\033[0m\n'

incremental-build-tests:
	@LIBFT_INCREMENTAL_JOBS=$(if $(JOBS),$(JOBS),4) bash mk/test_incremental_build_graph.sh

agents-policy-scan:
	@sh mk/check_agents_policy.sh

ifeq ($(OS),Windows_NT)
LIBFT_COVERAGE_PYTHON ?= python
else
LIBFT_COVERAGE_PYTHON ?= python3
endif

test-coverage-manifest: $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@$(LIBFT_COVERAGE_PYTHON) -B Test/tools/test_coverage_manifest.py
	@$(LIBFT_COVERAGE_PYTHON) mk/check_test_coverage_manifest.py --executable "$<"

run_performance_benchmarks run_Efficiency: $(LIBFT_GLOBAL_EFFICIENCY_EXECUTABLE)
	@./$(LIBFT_GLOBAL_EFFICIENCY_EXECUTABLE)

.PHONY: ci-native-config
ci-native-config:
	@$(MKDIR) build
	@{ \
		printf 'Platform %s\nConfiguration %s\nCompiler ' '$(LIBFT_TARGET_PLATFORM)' '$(LIBFT_GLOBAL_CONFIG)'; \
		$(CXX) --version | head -n 1; \
		printf 'Compiler target '; $(CXX) -dumpmachine; \
		printf 'Test flags %s\n' '$(strip $(LIBFT_GLOBAL_TEST_CXX_FLAGS))'; \
		printf 'Test link flags %s\n' '$(strip $(LIBFT_GLOBAL_TEST_LINK_FLAGS))'; \
		printf 'Archive modules %s\n' '$(strip $(LIBFT_GLOBAL_ARCHIVE_MODULE_NAMES))'; \
		printf 'Test archive features %s\n' '$(words $(LIBFT_FEATURES))'; \
		$(foreach domain,$(LIBFT_DOMAIN_ROOTS),printf 'Features %s\n' '$(strip $($(domain)_FEATURES))';) \
		printf 'Selected test sources %s\n' '$(words $(LIBFT_GLOBAL_TEST_SOURCE_FILES))'; \
		printf 'Excluded test sources %s\n' '$(or $(filter-out $(LIBFT_GLOBAL_TEST_SOURCE_FILES),$(LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES)),none)'; \
	} > build/ci-native-config.txt

print-build-mode:
	printf "MAKEFLAGS=%s\n" "$(MAKEFLAGS)"
	printf "LIBFT_PARALLEL_JOBS=%s\n" "$(LIBFT_PARALLEL_JOBS)"
	printf "LIBFT_JOBSERVER=%s\n" "$(LIBFT_JOBSERVER)"
	printf "LIBFT_BATCH_OUTPUT=%s\n" "$(LIBFT_BATCH_OUTPUT)"

format:
	if ! command -v $(CLANG_FORMAT) >/dev/null 2>&1; then \
		echo "Error: clang-format not found."; \
		exit 1; \
	fi
	files="$$(git ls-files '*.cpp' '*.hpp' '*.ipp')"; \
	if [ -n "$$files" ]; then \
		printf '%s\n' "$$files" | tr '\n' '\0' | xargs -0 $(CLANG_FORMAT) --style=file -i; \
	else \
		echo "No source files to format."; \
	fi

sanitize-clean:
	$(MAKE) clean

asan: sanitize-clean
	$(MAKE) SANITIZERS=address all

asan-tests: sanitize-clean
	$(MAKE) SANITIZERS=address tests

run-asan-tests: asan-tests
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

ubsan: sanitize-clean
	$(MAKE) SANITIZERS=undefined all

ubsan-tests: sanitize-clean
	$(MAKE) SANITIZERS=undefined tests

run-ubsan-tests: ubsan-tests
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

tsan: sanitize-clean
	$(MAKE) SANITIZERS=thread all

tsan-tests: sanitize-clean
	$(MAKE) SANITIZERS=thread tests

run-tsan-tests: tsan-tests
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

asan-ubsan: sanitize-clean
	$(MAKE) SANITIZERS="address undefined" all

asan-ubsan-tests: sanitize-clean
	$(MAKE) SANITIZERS="address undefined" tests

run-asan-ubsan-tests: asan-ubsan-tests
	@cd Test && ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))

re:
	$(MAKE) fclean
	$(MAKE) all

re-tests:
	$(MAKE) fclean
	$(MAKE) all
	$(MAKE) tests


clean:
	@$(RMDIR) "$(LIBFT_GLOBAL_ROOT)"
	@for legacy_object_root in $(LIBFT_LEGACY_OBJECT_ROOTS); do $(RMDIR) "$$legacy_object_root"; done
	@$(RM) $(foreach unit,$(LIBFT_FEATURES),$($(unit)_OUTPUT)) \
		$(LIBFT_GLOBAL_AI_TARGET) $(LIBFT_GLOBAL_AI_DEBUG_TARGET) \
		$(LIBFT_GLOBAL_AI_TEST_ARCHIVE) $(LIBFT_GLOBAL_AI_TEST_DEBUG_ARCHIVE)
	@$(RM) $(LIBFT_GLOBAL_ALL_RELEASE_ARCHIVES) $(LIBFT_GLOBAL_ALL_DEBUG_ARCHIVES) \
		$(LIBFT_GLOBAL_TEST_ARCHIVES) $(LIBFT_GLOBAL_TARGET) \
		$(LIBFT_GLOBAL_DEBUG_TARGET) $(LIBFT_GLOBAL_TEST_TARGET) \
		$(LIBFT_GLOBAL_TEST_EXECUTABLE) $(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE) \
		Test/libft_test_objects.a Test/libft_test_debug_objects.a \
		$(LIBFT_GLOBAL_Template_TARGET) build/archives/Full_Libft_analytics.a \
		build/archives/Full_Libft_analytics_debug.a \
		$(wildcard Modules/*/*.a.config* Test/*.a.config* build/archives/Full_Libft*.a.config*)

fclean:
	@$(RMDIR) build/libft
	@for legacy_object_root in $(LIBFT_LEGACY_OBJECT_ROOTS); do $(RMDIR) "$$legacy_object_root"; done
	@$(RM) $(foreach unit,$(LIBFT_FEATURES),$($(unit)_OUTPUT)) \
		$(LIBFT_GLOBAL_AI_TARGET) $(LIBFT_GLOBAL_AI_DEBUG_TARGET) \
		$(LIBFT_GLOBAL_AI_TEST_ARCHIVE) $(LIBFT_GLOBAL_AI_TEST_DEBUG_ARCHIVE)
	@$(RM) $(LIBFT_GLOBAL_ALL_RELEASE_ARCHIVES) $(LIBFT_GLOBAL_ALL_DEBUG_ARCHIVES) \
		$(LIBFT_GLOBAL_TEST_ARCHIVES) $(LIBFT_GLOBAL_TARGET) \
		$(LIBFT_GLOBAL_DEBUG_TARGET) $(LIBFT_GLOBAL_TEST_TARGET) \
		$(LIBFT_GLOBAL_TEST_EXECUTABLE) $(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE) \
		$(LIBFT_GLOBAL_Template_TARGET) build/archives/Full_Libft_analytics.a \
		build/archives/Full_Libft_analytics_debug.a \
		$(wildcard Modules/*/*.a.config* Test/*.a.config* build/archives/Full_Libft*.a.config*)

.PHONY: all normal analytics analytics-debug plan internal-all internal-debug global-all global-debug global-tests debug both template demo re re-tests tests internal-tests test-executable run-tests debug-tests performance_benchmarks Efficiency internal-performance run_performance_benchmarks run_Efficiency archive-integrity archive-members-check crypto-review crypto-assembly-review crypto-timing-review incremental-build-tests agents-policy-scan test-coverage-manifest print-build-mode format sanitize-clean networking-fuzz crypto-fuzz crypto-sha-fuzz crypto-aead-fuzz crypto-x25519-fuzz crypto-hmac-hkdf-fuzz crypto-session-fuzz crypto-x25519-million networking-simulator-fuzz networking-nat-fuzz networking-handshake-fuzz networking-reassembly-fuzz networking-codec-fuzz networking-ack-state-fuzz networking-encrypted-fuzz networking-state-machine-fuzz terrain-persistence-tests crypto-tests networking-message-tests networking-netem-tests networking-performance-baseline networking-namespace-netem-tests networking-soak \
          run-debug-tests run-asan-tests run-ubsan-tests run-asan-ubsan-tests \
          run-tsan-tests asan asan-tests ubsan ubsan-tests tsan tsan-tests \
          asan-ubsan asan-ubsan-tests
