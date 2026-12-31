# Domain feature archives reuse the normal object graph. The selected
# archive contains its dependency closure, so consumers only link one .a.
LIBFT_FEATURES := $(foreach parent,$(LIBFT_DOMAIN_ROOTS),$($(parent)_FEATURES))
LIBFT_FEATURE_RUNTIME := Basic CMA CPP_class Compatebility Errno PThread Printf Sink System_utils Time
LIBFT_FEATURE_OUTPUT := $(LIBFT_OUTPUT_PREFIX)build/features

# Keep the ancestry for actionable cycle errors. Sorting removes diamonds.
libft_closure = $(if $(filter $(1),$(2)),$(error Circular feature dependency: $(2) $(1)),$(if $(filter $(1),$(LIBFT_FEATURES)),$(sort $(1) $(foreach child,$($(1)_DEPENDS),$(call libft_closure,$(child),$(2) $(1)))),$(error Unknown feature $(1) required by $(2))))
libft_feature_objects = $(addprefix $(LIBFT_GLOBAL_RELEASE_ROOT)/Modules/$(1)/,$(patsubst %.cpp,%.o,$($(1)_SOURCES)))

define LIBFT_FEATURE_RULE
$(1)_CLOSURE := $(call libft_closure,$(1),)
$(1)_OBJECTS := $$(foreach unit,$$($(1)_CLOSURE),$$(call libft_feature_objects,$$(unit)))
$(1)_SUPPORT := $$(sort $(LIBFT_FEATURE_RUNTIME) $$(foreach unit,$$($(1)_CLOSURE),$$($$(unit)_LIBS)))
$(1)_ARCHIVES := $$(foreach lib,$$($(1)_SUPPORT),$$(LIBFT_GLOBAL_$$(lib)_TARGET))
$(1)_OUTPUT := $(LIBFT_FEATURE_OUTPUT)/$(1)$(LIBFT_GLOBAL_ARCHIVE_SUFFIX).a
.PHONY: $(1)
$(1): $$($(1)_OUTPUT)
$$($(1)_OUTPUT): $$($(1)_OBJECTS) $$($(1)_ARCHIVES) mk/features.mk $$(foreach parent,$(LIBFT_DOMAIN_ROOTS),mk/modules/$$(parent).mk)
	@$$(MKDIR) $$(dir $$@)
	@$$(RM) $$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)
	@if [ "$(UNAME_S)" = "Darwin" ]; then \
		libtool -static -o "$$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)" $$($(1)_OBJECTS) $$($(1)_ARCHIVES); \
	else \
	{ printf 'CREATE %s\n' "$$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX)"; \
	   printf 'ADDMOD %s\n' $$($(1)_OBJECTS); \
	   printf 'ADDLIB %s\n' $$($(1)_ARCHIVES); \
	   printf 'SAVE\nEND\n'; } | $$(AR) -M; \
	fi
	@$$(LIBFT_GLOBAL_MV) $$@$(LIBFT_GLOBAL_ARCHIVE_TEMP_SUFFIX) $$@
	@printf 'Feature archive %s [%s]\n' "$$@" "$$($(1)_CLOSURE)"
endef

$(foreach unit,$(LIBFT_FEATURES),$(eval $(call LIBFT_FEATURE_RULE,$(unit))))
$(foreach unit,$(LIBFT_FEATURES),$(if $(filter-out $(LIBFT_GROUPED_MODULES),$($(unit)_SUPPORT)),$(error Invalid foundation dependency for $(unit))))
.PHONY: $(LIBFT_DOMAIN_ROOTS)
$(foreach parent,$(LIBFT_DOMAIN_ROOTS),$(eval $(parent): $(LIBFT_GLOBAL_$(parent)_TARGET)))

# Use the same registered tests and fixtures as the full suite.
libft_feature_comma := ,
libft_feature_space := $(subst ,, )
Game_TESTS := test_game_
CardGame_TESTS := test_card_game_
Voxel_TESTS := test_voxel_
AI_TESTS := test_ai_
Engine_TESTS := test_engine_
Development_TESTS := test_development_
Physics_TESTS := test_physics_
Audio_TESTS := test_audio_
Graphics_TESTS := test_graphics_
UI_TESTS := test_ui_
Input_TESTS := test_input_
Multiplayer_TESTS := test_multiplayer_
define LIBFT_FEATURE_TEST
.PHONY: test-$(subst /,-,$(1))
test-$(subst /,-,$(1)): $(LIBFT_GLOBAL_TEST_EXECUTABLE)
	@cd Test && FT_TEST_HIDE_SUCCESSFUL=1 FT_TEST_NAME_FILTER="$($(1)_TESTS)$(subst $(libft_feature_space),,$(foreach unit,$($(1)_FEATURES),$(libft_feature_comma)$($(unit)_TESTS)))" ./$(notdir $(LIBFT_GLOBAL_TEST_EXECUTABLE))
endef
$(foreach unit,$(LIBFT_FEATURES) $(LIBFT_DOMAIN_ROOTS),$(eval $(call LIBFT_FEATURE_TEST,$(unit))))
