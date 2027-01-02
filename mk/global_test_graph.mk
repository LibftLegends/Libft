# The test executable is part of the root GNU Make graph.  This fragment is
# included only by the standalone Libft root Makefile; it deliberately does
# not define public clean or test targets.

LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES := \
	Test/main.cpp $(wildcard Test/Test/*.cpp) $(wildcard Test/API/*.cpp)
LIBFT_GLOBAL_TEST_OBJECT_DIRECTORIES := $(sort $(patsubst %/,%,$(patsubst Test/%,%,\
	$(dir $(filter-out Test/main.cpp,$(LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES))))))
LIBFT_GLOBAL_TEST_SOURCE_FILES := $(LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES)
LIBFT_GLOBAL_TEST_CONFIG_INPUTS := mk/test/dependencies.mk mk/global_test_graph.mk
LIBFT_GLOBAL_TEST_OBJECT_ROOT := $(LIBFT_GLOBAL_TEST_ROOT)
LIBFT_GLOBAL_TEST_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/%.o,$(LIBFT_GLOBAL_TEST_SOURCE_FILES))
LIBFT_GLOBAL_TEST_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_OBJECTS:.o=.d)
LIBFT_GLOBAL_TEST_DEBUG_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_DEBUG_ROOT)/%.o,$(LIBFT_GLOBAL_TEST_SOURCE_FILES))
LIBFT_GLOBAL_TEST_DEBUG_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_DEBUG_OBJECTS:.o=.d)

ifeq ($(OS),Windows_NT)
LIBFT_GLOBAL_TEST_EXECUTABLE := Test/libft_tests.exe
LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE := Test/libft_tests_debug.exe
else
LIBFT_GLOBAL_TEST_EXECUTABLE := Test/libft_tests
LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE := Test/libft_tests_debug
endif

LIBFT_GLOBAL_TEST_CXX_FLAGS := $(COMPILE_FLAGS) -Wno-missing-declarations \
	-DLIBFT_TEST_BUILD \
	-DTEST_MODULE=\"Libft\" -DGAME_USE_VOXEL_REGION_BACKEND=1 -pthread
LIBFT_TEST_SODIUM_CFLAGS := $(shell pkg-config --cflags libsodium 2>/dev/null)
LIBFT_TEST_SODIUM_LIBS := $(shell pkg-config --libs libsodium 2>/dev/null)
ifneq ($(strip $(LIBFT_TEST_SODIUM_LIBS)),)
LIBFT_GLOBAL_TEST_CXX_FLAGS += -DLIBFT_TEST_HAVE_SODIUM=1 $(LIBFT_TEST_SODIUM_CFLAGS)
endif
LIBFT_GLOBAL_TEST_DEBUG_CXX_FLAGS := $(LIBFT_GLOBAL_TEST_CXX_FLAGS) -DDEBUG=1

include mk/test/dependencies.mk

# The legacy dependency fragment was written for Test/Makefile, where source
# names are relative to Test/.  The global graph uses repository-relative
# paths, so apply the optional OpenSSL filter with the correct paths here.
ifneq ($(and $(HAS_OPENSSL_HEADERS),$(HAS_OPENSSL_LIBS)),1)
LIBFT_GLOBAL_TEST_SOURCE_FILES := $(filter-out \
	Test/Test/test_api_tls_diagnostics.cpp \
	Test/Test/test_encryption_aead.cpp \
	Test/Test/test_encryption_aead_copy_move.cpp \
	Test/Test/test_encryption_hash_algorithms.cpp, \
	$(LIBFT_GLOBAL_TEST_SOURCE_FILES))
endif

LIBFT_GLOBAL_TEST_EXCLUDED_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/%.o,\
	$(filter-out $(LIBFT_GLOBAL_TEST_SOURCE_FILES),$(LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES)))
LIBFT_GLOBAL_TEST_DEBUG_EXCLUDED_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_DEBUG_ROOT)/%.o,\
	$(filter-out $(LIBFT_GLOBAL_TEST_SOURCE_FILES),$(LIBFT_GLOBAL_TEST_DISCOVERED_SOURCE_FILES)))

# Recompute the object families after optional-source filtering.  Keeping the
# old expansion here would leave the executable depending on objects for
# sources for which no compile rule was generated.
LIBFT_GLOBAL_TEST_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/%.o,$(LIBFT_GLOBAL_TEST_SOURCE_FILES))
LIBFT_GLOBAL_TEST_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_OBJECTS:.o=.d)
LIBFT_GLOBAL_TEST_DEBUG_OBJECTS := $(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_DEBUG_ROOT)/%.o,$(LIBFT_GLOBAL_TEST_SOURCE_FILES))
LIBFT_GLOBAL_TEST_DEBUG_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_DEBUG_OBJECTS:.o=.d)

ifeq ($(OS),Windows_NT)
LIBFT_GLOBAL_TEST_LINK_FLAGS := $(LINK_OPT_FLAGS) -Wl,--allow-multiple-definition -lz -lws2_32 \
	-lgdi32 -lwinmm -ldbghelp -lopengl32 $(OPENSSL_LIBS) $(SQLITE_LIBS)
else ifeq ($(UNAME_S),Darwin)
LIBFT_GLOBAL_TEST_LINK_FLAGS := $(LINK_OPT_FLAGS) -lz -framework Cocoa -framework OpenGL -framework CoreGraphics \
	-framework QuartzCore -framework AudioToolbox -lobjc -lpthread \
	$(OPENSSL_LIBS) $(SQLITE_LIBS)
else
LIBFT_GLOBAL_TEST_LINK_FLAGS := $(LINK_OPT_FLAGS) -Wl,--allow-multiple-definition -rdynamic \
	-rdynamic -lz -ldl $(OPENSSL_LIBS) $(SQLITE_LIBS) $(X11_LIBS) \
	$(XEXT_LIBS) $(XI_LIBS) $(GL_LIBS) $(ASOUND_LIBS) -pthread
endif
LIBFT_GLOBAL_TEST_LINK_FLAGS += $(LIBFT_TEST_SODIUM_LIBS)

ifeq ($(UNAME_S),Darwin)
LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_START :=
LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_END :=
else
LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_START := -Wl,--start-group
LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_END := -Wl,--end-group
endif

LIBFT_GLOBAL_TEST_DIRECTORIES := $(sort $(patsubst %/,%,$(dir \
	$(LIBFT_GLOBAL_TEST_OBJECTS) $(LIBFT_GLOBAL_TEST_DEBUG_OBJECTS))))

$(LIBFT_GLOBAL_TEST_DIRECTORIES):
	@$(MKDIR) "$@"

define LIBFT_GLOBAL_DEFINE_TEST_OBJECT
$(1): $(2) $(LIBFT_GLOBAL_TEST_CONFIG_INPUTS) | $(patsubst %/,%,$(dir $(1)))
	@if [ "$$(BUILD_PLAN_MODE)" = "1" ]; then printf '%s\n' "__BUILD_PLAN__|compile|libft|Test|$$<"; fi
	@$$(CXX) $$(LIBFT_GLOBAL_TEST_CXX_FLAGS) -MMD -MP -MF $$(@:.o=.d) -MT $$@ -c $$< -o $$@
	@sh $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/normalize_make_depfile.sh "$$(@:.o=.d)"
$(call LIBFT_GLOBAL_COMPILE_PROGRESS_RECIPE,Test)
endef

define LIBFT_GLOBAL_DEFINE_TEST_DEBUG_OBJECT
$(1): $(2) $(LIBFT_GLOBAL_TEST_CONFIG_INPUTS) | $(patsubst %/,%,$(dir $(1)))
	@if [ "$$(BUILD_PLAN_MODE)" = "1" ]; then printf '%s\n' "__BUILD_PLAN__|compile|libft|TestDebug|$$<"; fi
	@$$(CXX) $$(LIBFT_GLOBAL_TEST_DEBUG_CXX_FLAGS) -MMD -MP -MF $$(@:.o=.d) -MT $$@ -c $$< -o $$@
	@sh $(LIBFT_GLOBAL_GRAPH_PREFIX)mk/normalize_make_depfile.sh "$$(@:.o=.d)"
$(call LIBFT_GLOBAL_COMPILE_PROGRESS_RECIPE,TestDebug)
endef

$(foreach source_file,$(LIBFT_GLOBAL_TEST_SOURCE_FILES),$(eval $(call LIBFT_GLOBAL_DEFINE_TEST_OBJECT,$(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/%.o,$(source_file)),$(source_file))))
$(foreach source_file,$(LIBFT_GLOBAL_TEST_SOURCE_FILES),$(eval $(call LIBFT_GLOBAL_DEFINE_TEST_DEBUG_OBJECT,$(patsubst %.cpp,$(LIBFT_GLOBAL_TEST_DEBUG_ROOT)/%.o,$(source_file)),$(source_file))))

# Sanitizers can satisfy operator new before the archive is searched.
# Fault-injection fixtures require both new and cma_malloc to use the same
# backend. Link the instrumented overloads directly in sanitizer testers.
ifneq ($(strip $(SANITIZERS)),)
LIBFT_TEST_ALLOCATOR = $(filter %/memory_cma_global_overloads.o,$(LIBFT_GLOBAL_CMA_TEST_CPP_OBJECTS))
LIBFT_TEST_DEBUG_ALLOCATOR = $(filter %/memory_cma_global_overloads.o,$(LIBFT_GLOBAL_CMA_TEST_DEBUG_CPP_OBJECTS))
endif

LIBFT_TEST_RESPONSE_FILE = $(if $(CAMPUS_BUILD_DIR),$(CAMPUS_BUILD_DIR)/$(notdir $@),$(dir $@)build/$(notdir $@)).rsp

$(LIBFT_GLOBAL_TEST_EXECUTABLE): $(LIBFT_GLOBAL_TEST_OBJECTS) \
		$(LIBFT_GLOBAL_TEST_TARGET) mk/global_test_graph.mk
	@if [ "$(BUILD_PLAN_MODE)" = "1" ]; then printf '%s\n' "__BUILD_PLAN__|link|libft|Test|$@"; else printf '\033[1;35m[LIBFT][Test] Linking %s\033[0m\n' "$@"; fi
	@$(MKDIR) "$(dir $@)"
	@sh mk/write_object_response_file.sh "$(LIBFT_TEST_RESPONSE_FILE)" "$(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/Test" "Test" $(LIBFT_GLOBAL_TEST_OBJECT_DIRECTORIES) -- $(LIBFT_GLOBAL_TEST_EXCLUDED_OBJECTS)
	@printf '%s\n' "$(LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_START) $(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_END)" >> "$(LIBFT_TEST_RESPONSE_FILE)"
	@$(CXX) $(LIBFT_GLOBAL_TEST_CXX_FLAGS) -o $@ $(LIBFT_TEST_ALLOCATOR) @$(LIBFT_TEST_RESPONSE_FILE) \
		$(LIBFT_GLOBAL_TEST_LINK_FLAGS)
	@$(RM) $(LIBFT_TEST_RESPONSE_FILE)
	@printf '\033[1;35m[LIBFT][Test] Link ready: %s\033[0m\n' "$@"

$(LIBFT_GLOBAL_TEST_DEBUG_EXECUTABLE): $(LIBFT_GLOBAL_TEST_DEBUG_OBJECTS) \
		$(LIBFT_GLOBAL_TEST_DEBUG_TARGET) mk/global_test_graph.mk
	@if [ "$(BUILD_PLAN_MODE)" = "1" ]; then printf '%s\n' "__BUILD_PLAN__|link|libft|TestDebug|$@"; else printf '\033[1;35m[LIBFT][TestDebug] Linking %s\033[0m\n' "$@"; fi
	@$(MKDIR) "$(dir $@)"
	@sh mk/write_object_response_file.sh "$(LIBFT_TEST_RESPONSE_FILE)" "$(LIBFT_GLOBAL_TEST_DEBUG_ROOT)/Test" "Test" $(LIBFT_GLOBAL_TEST_OBJECT_DIRECTORIES) -- $(LIBFT_GLOBAL_TEST_DEBUG_EXCLUDED_OBJECTS)
	@printf '%s\n' "$(LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_START) $(LIBFT_GLOBAL_TEST_DEBUG_TARGET) $(LIBFT_GLOBAL_TEST_ARCHIVE_GROUP_END)" >> "$(LIBFT_TEST_RESPONSE_FILE)"
	@$(CXX) $(LIBFT_GLOBAL_TEST_DEBUG_CXX_FLAGS) -o $@ $(LIBFT_TEST_DEBUG_ALLOCATOR) @$(LIBFT_TEST_RESPONSE_FILE) \
		$(LIBFT_GLOBAL_TEST_LINK_FLAGS)
	@$(RM) $(LIBFT_TEST_RESPONSE_FILE)
	@printf '\033[1;35m[LIBFT][TestDebug] Link ready: %s\033[0m\n' "$@"

LIBFT_GLOBAL_TEST_ACTIVE_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_DEPENDENCIES)
ifneq ($(filter debug-tests run-debug-tests,$(MAKECMDGOALS)),)
    LIBFT_GLOBAL_TEST_ACTIVE_DEPENDENCIES := $(LIBFT_GLOBAL_TEST_DEBUG_DEPENDENCIES)
endif
-include $(wildcard $(LIBFT_GLOBAL_TEST_ACTIVE_DEPENDENCIES))

# Production diagnostics are compiled out of the aggregate test archive.
LIBFT_ERRNO_CHILD := $(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/errno_child$(suffix $(LIBFT_GLOBAL_TEST_EXECUTABLE))
.PHONY: test-errno-diagnostics
test-errno-diagnostics: $(LIBFT_GLOBAL_TARGET)
	@$(MKDIR) "$(dir $(LIBFT_ERRNO_CHILD))"
	@$(CXX) $(COMPILE_FLAGS) -DLIBFT_INTERNAL_HEADERS Test/tools/test_errno_child.cpp \
		$(LIBFT_GLOBAL_TARGET) $(LIBFT_GLOBAL_TEST_LINK_FLAGS) -o "$(LIBFT_ERRNO_CHILD)"
	@python3 Test/tools/test_errno_diagnostics.py "$(LIBFT_ERRNO_CHILD)"

# A broken allocator TLS destructor must not strand the shared runner.
LIBFT_CMA_EXIT_TEST := $(LIBFT_GLOBAL_TEST_OBJECT_ROOT)/cma_thread_exit$(suffix $(LIBFT_GLOBAL_TEST_EXECUTABLE))
.PHONY: test-cma-thread-exit
test-cma-thread-exit: $(LIBFT_GLOBAL_TEST_TARGET)
	@$(MKDIR) "$(dir $(LIBFT_CMA_EXIT_TEST))"
	@$(CXX) $(LIBFT_GLOBAL_TEST_CXX_FLAGS) Test/main.cpp Test/tools/test_cma_thread_exit.cpp \
		$(LIBFT_GLOBAL_TEST_TARGET) $(LIBFT_GLOBAL_TEST_LINK_FLAGS) -o "$(LIBFT_CMA_EXIT_TEST)"
	@FT_TEST_HIDE_SUCCESSFUL=1 python3 -c 'import subprocess, sys; subprocess.run([sys.argv[1]], check=True, timeout=15)' "$(LIBFT_CMA_EXIT_TEST)"
