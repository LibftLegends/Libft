# Game behavior, events, dialogue, bridge, and hooks follow-up

Source-to-test-body inventory. Use the native child abort fixture with setup checked independently from the targeted call. Keep inactive receiver, argument, wrapper, and pointee cases separate. U and D indicate actual live default-constructed or explicitly destroyed objects.

## Existing bodies reconciled

- Behavior lifecycle coverage is extensive: action lifecycle/uninitialized/destroyed/initialize-twice batches; profile lifecycle and abort batches; behavior table lifecycle, copy/move and operations; tree uninitialized/destroyed/initialize-twice and uncovered cases; composite/selector/sequence lifecycle suites. Do not duplicate those suites’ direct receiver-state cases.
- Event and scheduler already have lifecycle, thread-safety, core behavior, and telemetry tests. Their public receiver guards are generally implemented; scheduler stateful operations are already covered by `test_game_event_scheduler_core.cpp` and lifecycle tests.
- Dialogue line/script/table have lifecycle, uninitialized, destroyed residual/additional, copy/move, getter/setter, and error tests. Table getters/fetch/register operations have direct coverage.
- Scripting bridge/context have lifecycle transitions, destroyed-state, boundary, and additional behavior bodies. Existing script semantics suites cover basic operations.
- Hook behavior appears in game integration/custom scripting tests; no dedicated hook catalog lifetime/argument-state matrix was found among the focused lifecycle filenames.

## Additional independent cases

The existing behavior table tests already prove both fresh and destroyed fetch destinations initialize successfully. Dialog line fetch calls the strict `copy_values` receiver, so it requires an initialized output. Script fetch has its own output initialization semantics. The event lifecycle body already asserts successful paired scheduling values, and the hook getters body already asserts an initialized empty vector on absent metadata. Neither is counted here.

| ID | Owner and entry point | Fixture | Required result |
|---|---|---|---|
| GBED-01 | `game_behavior_table::register_profile` | source in U | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-02 | `game_behavior_table::register_profile` | source in D | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-03 | `game_dialogue_table::register_line` | source in U | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-04 | `game_dialogue_table::register_line` | source in D | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-05 | `game_dialogue_table::register_script` | source in U | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-06 | `game_dialogue_table::register_script` | source in D | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-07 | `game_dialogue_line::copy_values` | source in U | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-08 | `game_dialogue_line::copy_values` | source in D | Require abort before allocation, receiver locking, or replacing earlier entries. |
| GBED-09 | `game_dialogue_table::fetch_line` | output in U | Use a known existing line. Require abort at the initialized-output boundary before lookup; this operation copies into a caller-prepared line. |
| GBED-10 | `game_event::get_schedule_values` | receiver in U | Require abort before updating either scalar output. |
| GBED-11 | `game_event_scheduler::schedule_event` | handle in U | An inactive handle must abort before queue access. Keep the initialized-empty handle case separate. |
| GBED-12 | `game_event_scheduler::schedule_event` | pointee in U | Use an initialized shared handle owning the inactive event. Require abort before cloning or enqueuing the handle. |
| GBED-13 | `game_dialogue_table::fetch_line` | output in D | Use a known existing line. Require abort at the initialized-output boundary before lookup; this operation copies into a caller-prepared line. |
| GBED-14 | `game_event::get_schedule_values` | receiver in D | Require abort before updating either scalar output. |
| GBED-15 | `game_event_scheduler::schedule_event` | handle in D | An inactive handle must abort before queue access. Keep the initialized-empty handle case separate. |
| GBED-16 | `game_event_scheduler::schedule_event` | pointee in D | Use an initialized shared handle owning the inactive event. Require abort before cloning or enqueuing the handle. |
| GBED-17 | `game_event_scheduler::schedule_event` | initialized null handle | Require `FT_ERR_GAME_GENERAL_ERROR` and unchanged queue and telemetry. |
| GBED-18 | `game_hooks::invoke_on_item_crafted` | character in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-19 | `game_hooks::invoke_on_item_crafted` | character in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-20 | `game_hooks::invoke_on_item_crafted` | item in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-21 | `game_hooks::invoke_on_item_crafted` | item in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-22 | `game_hooks::invoke_on_character_damaged` | character in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-23 | `game_hooks::invoke_on_character_damaged` | character in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-24 | `game_hooks::invoke_on_event_triggered` | world in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-25 | `game_hooks::invoke_on_event_triggered` | world in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-26 | `game_hooks::invoke_on_event_triggered` | event in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-27 | `game_hooks::invoke_on_event_triggered` | event in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-28 | `game_hooks::invoke_hook` | hook identifier in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-29 | `game_hooks::invoke_hook` | hook identifier in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-30 | `game_hooks::unregister_listener` | hook identifier in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-31 | `game_hooks::unregister_listener` | hook identifier in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-32 | `game_hooks::unregister_listener` | listener name in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-33 | `game_hooks::unregister_listener` | listener name in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-34 | `game_hooks::get_catalog_metadata_for` | hook identifier in U | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-35 | `game_hooks::get_catalog_metadata_for` | hook identifier in D | Use a fully initialized registry and valid remaining arguments. Require abort before locking, allocating or invoking callbacks. |
| GBED-36 | `game_hooks::register_listener` | metadata field hook_identifier in U | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-37 | `game_hooks::register_listener` | metadata field hook_identifier in D | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-38 | `game_hooks::register_listener` | metadata field listener_name in U | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-39 | `game_hooks::register_listener` | metadata field listener_name in D | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-40 | `game_hooks::register_listener` | metadata field description in U | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-41 | `game_hooks::register_listener` | metadata field description in D | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-42 | `game_hooks::register_listener` | metadata field argument_contract in U | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-43 | `game_hooks::register_listener` | metadata field argument_contract in D | Initialize every other string field and pass a usable callback. Require abort before metadata cloning or catalog changes. |
| GBED-44 | `game_hooks::invoke_hook` | initialized unmatched identifier | Seed the registry error with an ordinary prior failure, invoke a known absent hook, then check zero callbacks and success. Current miss path can leave a stale diagnostic. |
| GBED-45 | `game_script_bridge::execute` | script in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-46 | `game_script_bridge::execute` | script in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-47 | `game_script_bridge::execute` | state in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-48 | `game_script_bridge::execute` | state in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-49 | `game_script_bridge::execute_with_user_data` | script in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-50 | `game_script_bridge::execute_with_user_data` | script in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-51 | `game_script_bridge::execute_with_user_data` | non-null state in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-52 | `game_script_bridge::execute_with_user_data` | non-null state in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-53 | `game_script_bridge::execute_custom_with_user_data` | script in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-54 | `game_script_bridge::execute_custom_with_user_data` | script in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-55 | `game_script_bridge::execute_custom_with_user_data` | non-null state in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-56 | `game_script_bridge::execute_custom_with_user_data` | non-null state in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-57 | `game_script_bridge::register_function` | name in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-58 | `game_script_bridge::register_function` | name in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-59 | `game_script_bridge::remove_function` | name in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-60 | `game_script_bridge::remove_function` | name in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-61 | `game_script_context::initialize(state, world)` | non-null state in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-62 | `game_script_context::initialize(state, world)` | non-null state in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-63 | `game_script_context::initialize(state, world)` | world handle in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-64 | `game_script_context::initialize(state, world)` | world handle in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-65 | `game_script_context::set_state` | non-null state in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-66 | `game_script_context::set_state` | non-null state in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-67 | `game_script_context::set_world` | world handle in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-68 | `game_script_context::set_world` | world handle in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-69 | `game_script_context::set_variable` | key in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-70 | `game_script_context::set_variable` | key in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-71 | `game_script_context::set_variable` | value in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-72 | `game_script_context::set_variable` | value in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-73 | `game_script_context::get_variable` | key in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-74 | `game_script_context::get_variable` | key in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-75 | `game_script_context::remove_variable` | key in U | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-76 | `game_script_context::remove_variable` | key in D | Use a tiny ordinary script or an initialized sibling input, as applicable. Require abort before parsing, invoking or mutating state. Preserve any documented null opt-out. |
| GBED-77 | `game_behavior_profile::initialize(configured)` | actions in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-78 | `game_behavior_profile::initialize(configured)` | actions in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-79 | `game_behavior_profile::set_actions` | actions in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-80 | `game_behavior_profile::set_actions` | actions in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-81 | `game_dialogue_line::initialize(configured)` | speaker in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-82 | `game_dialogue_line::initialize(configured)` | speaker in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-83 | `game_dialogue_line::initialize(configured)` | text in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-84 | `game_dialogue_line::initialize(configured)` | text in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-85 | `game_dialogue_line::initialize(configured)` | next line IDs in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-86 | `game_dialogue_line::initialize(configured)` | next line IDs in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-87 | `game_dialogue_line::set_speaker` | speaker in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-88 | `game_dialogue_line::set_speaker` | speaker in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-89 | `game_dialogue_line::set_text` | text in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-90 | `game_dialogue_line::set_text` | text in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-91 | `game_dialogue_line::set_next_line_ids` | next line IDs in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-92 | `game_dialogue_line::set_next_line_ids` | next line IDs in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-93 | `game_dialogue_script::initialize(configured)` | title in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-94 | `game_dialogue_script::initialize(configured)` | title in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-95 | `game_dialogue_script::initialize(configured)` | summary in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-96 | `game_dialogue_script::initialize(configured)` | summary in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-97 | `game_dialogue_script::initialize(configured)` | lines in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-98 | `game_dialogue_script::initialize(configured)` | lines in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-99 | `game_dialogue_script::set_title` | title in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-100 | `game_dialogue_script::set_title` | title in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-101 | `game_dialogue_script::set_summary` | summary in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-102 | `game_dialogue_script::set_summary` | summary in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-103 | `game_dialogue_script::set_lines` | lines in U | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |
| GBED-104 | `game_dialogue_script::set_lines` | lines in D | Use active sibling arguments and ordinary data. Require abort before creating, clearing or replacing the owned values. |

## Existing registrations to correct

- Initialize the profile actions vector in `test_game_behavior_table_thread_safe_lifecycle` before the configured initializer. The new argument guard separately tests the inactive vector.
- Remove the duplicate ordinary initialization in `test_dialogue_table_register_line_retrieves_data` before its configured initialization. Keep the original text/speaker/next-line fixture.

**Count.** 104 missing cases, including 102 lifecycle or ownership cases, and two existing-body corrections.
