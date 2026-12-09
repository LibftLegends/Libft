# Raw-storage evidence index: remaining original files

Source-only test-evidence inventory. No tests/builds were run and no source/test code was edited. This expands the remaining files from [`test_abort_helper_windows_reliability.md`](test_abort_helper_windows_reliability.md)'s 16-file helper index: seven Game callback-wrapper sources, the economy-table tests, Big Number, and GPGR shader. It is separate from the bounded 112-registration low-level index. These are existing-registration evidence repairs, **not production API MISSING cases**.

## Fixture interpretation

The Game files define thin typed wrappers which call `test_expect_sigabrt_signal_uninitialised<TypeName>(operation)`. `test_internal.hpp` then supplies zero-filled aligned bytes, reinterprets them as the class, and calls the operation without constructing the class. The POSIX branch does this in a forked child; the Windows branch does it inside its signal/longjmp path. Thus each listed default/uninitialized behavior has an invalid object-lifetime fixture on both platforms. No-op expectations have the same problem as abort expectations: they do not prove behavior of a valid default-constructed object.

POSIX fork prevents a child abort from mutating parent state; it does not construct an object in the child. Windows longjmp also skips automatic nontrivial object destructors in callback frames. Game operation callbacks are generally trivial method calls, with explicit exceptions called out below. For an evidence repair, construct the class normally, establish its lifecycle state through real API calls, and keep it outside any Windows jump scope or use a child process. Do not treat any of these registrations as newly required production behavior solely because the fixture is invalid.

## Game typed-wrapper registrations

Each row is one existing FT_TEST evidence-repair task. Callback names and expected result are confirmed from the test bodies; result `1` means the wrapper expects SIGABRT, result `0` expects the operation not to abort.

### `game_goal` — `test_game_achievement_lifecycle_abort_additional.cpp`

The local `expect_sigabrt_on_uninitialised_object<T>` forwards to the generic helper.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_goal_move_self_uninitialised_is_noop` | `game_goal_move` → `value.move(value)` | 0 |
| `test_game_goal_enable_thread_safety_uninitialised_aborts` | `game_goal_enable` → `enable_thread_safety()` | 1 |
| `test_game_goal_disable_thread_safety_uninitialised_is_noop` | `game_goal_disable` → `disable_thread_safety()` | 0 |
| `test_game_goal_is_thread_safe_uninitialised_is_noop` | `game_goal_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_goal_get_target_uninitialised_aborts` | `game_goal_get_target` → `get_target()` | 1 |
| `test_game_goal_set_target_uninitialised_aborts` | `game_goal_set_target` → `set_target(1)` | 1 |
| `test_game_goal_get_progress_uninitialised_aborts` | `game_goal_get_progress` → `get_progress()` | 1 |
| `test_game_goal_get_error_uninitialised_aborts` | `game_goal_get_error` → `get_error()` | 1 |

### `game_achievement` — `test_game_achievement_lifecycle_abort_components.cpp`

The same typed wrapper forwards each callback to the generic raw-storage helper.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_achievement_move_self_uninitialised_is_noop` | `game_achievement_move` → `move(value)` | 0 |
| `test_game_achievement_enable_thread_safety_uninitialised_aborts` | `game_achievement_enable` → `enable_thread_safety()` | 1 |
| `test_game_achievement_disable_thread_safety_uninitialised_is_noop` | `game_achievement_disable` → `disable_thread_safety()` | 0 |
| `test_game_achievement_is_thread_safe_uninitialised_is_noop` | `game_achievement_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_achievement_get_id_uninitialised_aborts` | `game_achievement_get_id` → `get_id()` | 1 |
| `test_game_achievement_set_id_uninitialised_aborts` | `game_achievement_set_id` → `set_id(1)` | 1 |
| `test_game_achievement_get_goal_uninitialised_aborts` | `game_achievement_get_goal` → `get_goal(1)` | 1 |
| `test_game_achievement_get_error_uninitialised_aborts` | `game_achievement_get_error` → `get_error()` | 1 |
| `test_game_achievement_get_progress_uninitialised_aborts` | `game_achievement_get_progress` → `get_progress(1)` | 1 |
| `test_game_achievement_set_goal_uninitialised_aborts` | `game_achievement_set_goal` → `set_goal(1, 1)` | 1 |
| `test_game_achievement_set_progress_uninitialised_aborts` | `game_achievement_set_progress` → `set_progress(1, 1)` | 1 |
| `test_game_achievement_add_progress_uninitialised_aborts` | `game_achievement_add_progress` → `add_progress(1, 1)` | 1 |

### `game_behavior_profile` — `test_game_behavior_profile_lifecycle_abort_additional.cpp`

The local typed helper is a thin generic-helper forwarder.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_behavior_profile_move_self_uninitialised_is_noop` | `profile_move` → `move(value)` | 0 |
| `test_game_behavior_profile_enable_thread_safety_uninitialised_aborts` | `profile_enable` → `enable_thread_safety()` | 1 |
| `test_game_behavior_profile_disable_thread_safety_uninitialised_is_noop` | `profile_disable` → `disable_thread_safety()` | 0 |
| `test_game_behavior_profile_is_thread_safe_uninitialised_is_noop` | `profile_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_behavior_profile_get_id_uninitialised_aborts` | `profile_get_id` → `get_id()` | 1 |
| `test_game_behavior_profile_set_id_uninitialised_aborts` | `profile_set_id` → `set_id(1)` | 1 |
| `test_game_behavior_profile_get_aggression_uninitialised_aborts` | `profile_get_aggression` → `get_aggression()` | 1 |
| `test_game_behavior_profile_set_aggression_uninitialised_aborts` | `profile_set_aggression` → `set_aggression(1.0)` | 1 |
| `test_game_behavior_profile_get_caution_uninitialised_aborts` | `profile_get_caution` → `get_caution()` | 1 |
| `test_game_behavior_profile_set_caution_uninitialised_aborts` | `profile_set_caution` → `set_caution(1.0)` | 1 |
| `test_game_behavior_profile_get_actions_uninitialised_aborts` | `profile_get_actions` → `get_actions()` | 1 |
| `test_game_behavior_profile_get_error_uninitialised_aborts` | `profile_get_error` → `get_error()` | 1 |

### `game_behavior_table` — `test_game_behavior_table_lifecycle_abort_additional.cpp`

The local typed helper forwards to the generic raw-storage helper.

| Existing registration | Callback | Expected result / Windows-specific cleanup |
|---|---|---|
| `test_game_behavior_table_move_self_uninitialised_is_noop` | `table_move` → `move(value)` | 0 |
| `test_game_behavior_table_enable_thread_safety_uninitialised_aborts` | `table_enable` → `enable_thread_safety()` | 1 |
| `test_game_behavior_table_disable_thread_safety_uninitialised_is_noop` | `table_disable` → `disable_thread_safety()` | 0 |
| `test_game_behavior_table_is_thread_safe_uninitialised_is_noop` | `table_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_behavior_table_get_profiles_uninitialised_aborts` | `table_get_profiles` → `get_profiles()` | 1 |
| `test_game_behavior_table_set_profiles_uninitialised_aborts` | `table_set_profiles` → `set_profiles(value.get_profiles())` | 1 |
| `test_game_behavior_table_get_error_uninitialised_aborts` | `table_get_error` → `get_error()` | 1 |
| `test_game_behavior_table_get_error_str_uninitialised_aborts` | `table_get_error_str` → `get_error_str()` | 1 |
| `test_game_behavior_table_lock_uninitialised_aborts` | `table_lock` → `lock(&lock_acquired)` | 1 |
| `test_game_behavior_table_unlock_uninitialised_aborts` | `table_unlock` → `unlock(FT_FALSE)` | 1 |
| `test_game_behavior_table_register_profile_uninitialised_aborts` | `table_register_profile` → `register_profile(profile)` | 1; callback-local `game_behavior_profile` destructor is skipped by Windows longjmp if abort is caught. |
| `test_game_behavior_table_fetch_profile_uninitialised_aborts` | `table_fetch_profile` → `fetch_profile(1, profile)` | 1; callback-local `game_behavior_profile` destructor is skipped by Windows longjmp if abort is caught. |

### `game_buff` — `test_game_buff_lifecycle_abort_additional.cpp`

The local typed helper forwards to the generic raw-storage helper.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_buff_move_self_uninitialised_is_noop` | `game_buff_move` → `move(value)` | 0 |
| `test_game_buff_enable_thread_safety_uninitialised_aborts` | `game_buff_enable` → `enable_thread_safety()` | 1 |
| `test_game_buff_disable_thread_safety_uninitialised_is_noop` | `game_buff_disable` → `disable_thread_safety()` | 0 |
| `test_game_buff_is_thread_safe_uninitialised_is_noop` | `game_buff_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_buff_get_id_uninitialised_aborts` | `game_buff_get_id` → `get_id()` | 1 |
| `test_game_buff_set_id_uninitialised_aborts` | `game_buff_set_id` → `set_id(1)` | 1 |
| `test_game_buff_get_duration_uninitialised_aborts` | `game_buff_get_duration` → `get_duration()` | 1 |
| `test_game_buff_set_duration_uninitialised_aborts` | `game_buff_set_duration` → `set_duration(1)` | 1 |
| `test_game_buff_add_duration_uninitialised_aborts` | `game_buff_add_duration` → `add_duration(1)` | 1 |
| `test_game_buff_sub_duration_uninitialised_aborts` | `game_buff_sub_duration` → `sub_duration(1)` | 1 |
| `test_game_buff_get_modifier1_uninitialised_aborts` | `game_buff_get_modifier1` → `get_modifier1()` | 1 |
| `test_game_buff_set_modifier1_uninitialised_aborts` | `game_buff_set_modifier1` → `set_modifier1(1.0)` | 1 |
| `test_game_buff_add_modifier1_uninitialised_aborts` | `game_buff_add_modifier1` → `add_modifier1(1.0)` | 1 |
| `test_game_buff_sub_modifier1_uninitialised_aborts` | `game_buff_sub_modifier1` → `sub_modifier1(1.0)` | 1 |
| `test_game_buff_get_modifier2_uninitialised_aborts` | `game_buff_get_modifier2` → `get_modifier2()` | 1 |
| `test_game_buff_set_modifier2_uninitialised_aborts` | `game_buff_set_modifier2` → `set_modifier2(1.0)` | 1 |
| `test_game_buff_add_modifier2_uninitialised_aborts` | `game_buff_add_modifier2` → `add_modifier2(1.0)` | 1 |
| `test_game_buff_sub_modifier2_uninitialised_aborts` | `game_buff_sub_modifier2` → `sub_modifier2(1.0)` | 1 |
| `test_game_buff_get_modifier3_uninitialised_aborts` | `game_buff_get_modifier3` → `get_modifier3()` | 1 |
| `test_game_buff_get_error_uninitialised_aborts` | `game_buff_get_error` → `get_error()` | 1 |

### `game_data_catalog` — `test_game_data_catalog_lifecycle_abort_additional.cpp`

The local typed helper forwards to the generic raw-storage helper.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_data_catalog_move_uninitialised_aborts` | `catalog_move` → `move(value)` | 1 |
| `test_game_data_catalog_enable_thread_safety_uninitialised_is_noop` | `catalog_enable` → `enable_thread_safety()` | 0 |
| `test_game_data_catalog_disable_thread_safety_uninitialised_is_noop` | `catalog_disable` → `disable_thread_safety()` | 0 |
| `test_game_data_catalog_is_thread_safe_uninitialised_is_noop` | `catalog_is_thread_safe` → `is_thread_safe()` | 0 |
| `test_game_data_catalog_get_items_uninitialised_aborts` | `catalog_get_items` → `get_items()` | 1 |
| `test_game_data_catalog_get_error_uninitialised_aborts` | `catalog_get_error` → `get_error()` | 1 |

### `game_dialogue_line` — `test_game_dialogue_experience_lifecycle_abort_additional.cpp`

The local typed helper forwards to the generic raw-storage helper.

| Existing registration | Callback | Expected result |
|---|---|---|
| `test_game_dialogue_line_move_self_uninitialised_is_noop` | `line_move` → `move(value)` | 0 |
| `test_game_dialogue_line_get_id_uninitialised_aborts` | `line_get_id` → `get_line_id()` | 1 |
| `test_game_dialogue_line_set_id_uninitialised_aborts` | `line_set_id` → `set_line_id(1)` | 1 |
| `test_game_dialogue_line_get_next_ids_uninitialised_aborts` | `line_get_next` → `get_next_line_ids()` | 1 |
| `test_game_dialogue_line_enable_thread_safety_uninitialised_aborts` | `line_enable` → `enable_thread_safety()` | 1 |
| `test_game_dialogue_line_disable_thread_safety_uninitialised_is_noop` | `line_disable` → `disable_thread_safety()` | 0 |
| `test_game_dialogue_line_is_thread_safe_uninitialised_aborts` | `line_is_thread_safe` → `is_thread_safe()` | 1 |
| `test_game_dialogue_line_get_error_uninitialised_aborts` | `line_get_error` → `get_error()` | 1 |
| `test_game_dialogue_line_set_next_ids_uninitialised_aborts` | `line_set_next` → `set_next_line_ids(value.get_next_line_ids())` | 1 |
| `test_game_dialogue_line_is_initialised_uninitialised_is_noop` | `line_is_initialised` → `is_initialised()` | 0 |

### `game_economy_table` — `test_game_economy_table.cpp`

`expect_sigabrt_on_uninitialised_table` forwards to the generic helper, then destroys two static constructed `game_price_definition` fixtures after the helper returns. The operation callbacks use those globals rather than owning automatic definitions:

| Existing registration | Callback / concrete operation | Expected result / cleanup |
|---|---|---|
| `test_economy_register_price_uninitialised_aborts` | `uninitialised_table_register_price_operation`: initialize static register definition with `(10, 3, 500, 300, 800)`, call `table.register_price_definition(...)` | 1; helper return is followed by static fixture cleanup. |
| `test_economy_fetch_price_uninitialised_aborts` | `uninitialised_table_fetch_price_operation`: initialize static fetch definition, call `table.fetch_price_definition(10, ...)` | 1; helper return is followed by static fixture cleanup. |

The table receiver is still unconstructed raw storage on both platforms. Its paired definition fixtures are real static objects and are cleaned by the wrapper after recovery; do not infer that the table itself is safe.

## Big Number

`test_big_number_data_access_aborts_when_uninitialised` is one FT_TEST with four independent direct calls to the generic helper; each callback signature is a separate subrow of this single evidence-repair registration:

| Callback | Operation | Expected result |
|---|---|---|
| `big_number_assign_uninitialised` | `assign("1")` | 1 |
| `big_number_append_uninitialised` | `append("1")` | 1 |
| `big_number_c_str_uninitialised` | `c_str()` | 1 |
| `big_number_size_uninitialised` | `size()` | 1 |

These are raw-storage receivers on both platforms. `test_big_number_default_destroy_is_safe` is separate and uses an ordinary constructed object, so it is not included here.

## GPGR shader

`test_gpgr_shader_uninitialised_access_aborts` is one FT_TEST with two direct generic-helper invocations:

| Callback | Operation | Expected result |
|---|---|---|
| `gpgr_shader_use_uninitialised` | `use()` on helper-provided `ft_gpu_shader &` | 1 |
| `gpgr_shader_uniform_uninitialised` | `uniform("u_model")` on helper-provided `ft_gpu_shader &` | 1 |

Both use unconstructed bytes on either platform. In addition, `test_gpgr_shader_lifecycle_source_guards_abort` is one distinct Windows cleanup repair: its first callback, `gpgr_shader_initialize_already_initialised`, uses a global pointer to the FT_TEST-owned live shader and owns no callback local; its second callback, `gpgr_shader_move_uninitialised_source`, constructs a local destination shader then calls `destination_shader.move(*global_source)`. If the expected abort is caught by Windows longjmp, that destination destructor is skipped. POSIX abort is child-isolated. This is a Windows owner-scope replay item, not an additional raw-storage registration; it must not be counted as an API MISSING behavior.

The separate `test_gpgr_shader_destroyed_access_aborts` callbacks also use a global pointer to the FT_TEST-owned constructed/destroyed shader and have no nontrivial callback-local owners. They do not appear in the raw-storage count; the parent test remains responsible for destruction and pointer reset.

## Conservative additive count

- Game wrapper source registrations: **82** — game goal 8, game achievement 12, behavior profile 12, behavior table 12, buff 20, data catalog 6, dialogue line 10, economy table 2. Each registration uses the raw-storage helper once; some include multiple helper operation rows only where explicitly listed.
- Big Number generic-helper registrations: **1** FT_TEST, containing four callback subrows.
- GPGR raw-helper registrations: **1** FT_TEST, containing two callback subrows.
- Generic-helper repair tasks in this supplement: **84** existing FT_TEST registrations.
- Additional unique Windows owner-scope replay task in this supplement: **1** (`test_gpgr_shader_lifecycle_source_guards_abort`); its two callback outcomes are subrows of one registration.
- **Additive unique fixture-review tasks: 85**, relative to the prior 112, for a combined bounded review total of **197**. None are new production MISSING tests; no API or global coverage totals change. Existing per-file behavior contracts and expectations still need normal source/contract review when fixtures are repaired.
