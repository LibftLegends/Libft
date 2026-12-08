# CardGame Replay, Resolution, Choices, and Script Bridge Follow-up

Bounded source and test-body inventory for four owners only: `card_game_resolution_stack`, `card_game_replay`, `card_game_choice_ledger`, and `card_game_script_bridge`. Reviewed `Libft/AGENTS.md`, their public headers and implementations, `Docs/missing_test_cases/cardgame.md`, the related lifecycle decisions in `dumb_cardgame_followup.md`, and the directly relevant FT_TEST bodies. The inventory includes the four direct owner test files plus choice snapshot and replay integration bodies in `test_card_game_snapshot_transaction.cpp`, `test_card_game_simulation.cpp`, and `test_card_game_draw_policy.cpp`. No code, tests, or rollups were changed or run.

Each row below is one missing FT_TEST outcome: one method, state, argument, or ordinary fault. Use ordinary local fixtures and deterministic CMA failure control. Do not rely on an external engine/service or mutate unsafe memory.

## Existing coverage credited

- `test_card_game_resolution_stack.cpp`: deferred priority/tie ordering, no deferred allocation in current-batch mode, LIFO/FIFO order, duplicate/admission/capacity outcomes, and a 1,024-entry configured capacity. `test_card_game_simulation_resolution_admission_transcript` separately exercises deferred entries carried across batches and empty pop.
- `test_card_game_replay.cpp`: full round-trip/player projection, private-view rejection, projection allocation failure preserving output, file round-trip, restore sizing/session validation, command reconstruction/replay, idempotency, invalid command-journal hashes, choice expiry replay, physical hand discard replay, draw replay/full-hand behavior, growth past initial capacity, and command-record import. `test_card_game_draw_required_discard_snapshot_delta_and_replay` and `test_card_game_multi_draw_count_survives_log_replay_and_retry` add current-version replay fields and state-hash comparisons.
- `test_card_game_choices.cpp`: unordered IDs and wire padding, pending counts and resolution, snapshot restore, owner/option behavior, player zero, transactional expiry defaults/failure, engine expiry, and transactional serialization. `test_card_game_choice_snapshot_failures_preserve_destination` covers CMA failure for both `get_snapshot` and `clone_snapshot`, including preservation of existing snapshot allocations.
- `test_card_game_script_bridge.cpp`: engine lifecycle, scripted draw/discard, typed host intents, unregister on destroy, invocation context, context wire storage and policy, match-owned RNG and RNG rollback, resolved-choice authorization, untyped arguments, negative unsigned intent, content-addressed manifests, manifest pointer/lifecycle, trusted catalogue loading and large programs, and sorted host schema hashing.
- Existing approved lifecycle cases `CARDGAME-L12a` and `CARDGAME-L13a` already cover repeated destroy for the resolution stack and replay. Do not duplicate those. `CG-LIFE-01` in `cardgame.md` covers `card_game_engine::move(engine)` self-move; it does not cover either move-enabled owner below.

## Independent cases

Use a native Windows child for aborts. U and D indicate actual default-constructed or explicitly destroyed live C++ objects. The replay file loader and deserializer intentionally initialize a destination, and player projection is an output producer. Use complete locally generated legacy files for supported reader versions and cooperative codec validation fixtures. User script validation cases here exercise ordinary local program errors and preserve previously installed programs.

| ID | Owner | Exact fixture and required assertion |
|---|---|---|
| CRS-01 | `card_game_resolution_stack` | `initialize`: capacity zero returns `FT_ERR_INVALID_ARGUMENT`; receiver remains retryable. |
| CRS-02 | `card_game_resolution_stack` | `initialize`: capacity above `FT_CARD_GAME_MAX_RESOLUTION_ENTRIES` returns `FT_ERR_INVALID_ARGUMENT`. |
| CRS-03 | `card_game_resolution_stack` | `initialize`: invalid order enum returns `FT_ERR_INVALID_ARGUMENT`. |
| CRS-04 | `card_game_resolution_stack` | `initialize`: invalid admission enum returns `FT_ERR_INVALID_ARGUMENT`. |
| CRS-05 | `card_game_resolution_stack` | `initialize`: fail the entries CMA allocation; assert `FT_ERR_NO_MEMORY`, null storage, and successful retry. |
| CRS-06 | `card_game_resolution_stack` | `initialize(OPEN_DEFERRED)`: fail the deferred-buffer allocation; assert entries buffer cleanup and successful retry. |
| CRS-07 | `card_game_resolution_stack` | `push`: zero entry ID is rejected without appending. |
| CRS-08 | `card_game_resolution_stack` | `push`: `UINT32_MAX` effect ID is rejected without appending. |
| CRS-09 | `card_game_resolution_stack` | `clear` on populated/deferred state resets counts and resolution state and permits reusing a formerly live entry ID. |
| CRS-10 | `card_game_resolution_stack` | `begin_resolution` twice returns `FT_ERR_INVALID_STATE` and leaves the first batch active. |
| CRS-11 | `card_game_resolution_stack` | `end_resolution` before begin returns `FT_ERR_INVALID_STATE`. |
| CRS-12 | `card_game_resolution_stack` | `pop_next(nullptr)` returns `FT_ERR_INVALID_ARGUMENT` and preserves the queued entry. |
| CRS-13 | `card_game_resolution_stack` | Distinct-source `move` transfers config and entries, clears/destroys the source, and replaces a populated destination. |
| CRS-14 | `card_game_resolution_stack` | Self `move` succeeds without changing contents, order, counts, or resolution state. |
| CRP-01 | `card_game_replay` | `initialize`: invalid visibility enum is rejected. |
| CRP-02 | `card_game_replay` | `initialize`: CMA allocation failure returns `FT_ERR_NO_MEMORY` and permits retry. |
| CRP-03 | `card_game_replay` | `append`: sequence zero is rejected. |
| CRP-05 | `card_game_replay` | `append`: private payload size above the fixed private-byte limit is rejected. |
| CRP-06 | `card_game_replay` | Draw event with draw count zero is rejected. |
| CRP-07 | `card_game_replay` | Draw event with draw count above maximum is rejected. |
| CRP-08 | `card_game_replay` | Draw event with required-discard count above maximum is rejected. |
| CRP-09 | `card_game_replay` | Non-draw/non-effect event with nonzero draw count is rejected. |
| CRP-10 | `card_game_replay` | Non-draw/non-effect event with nonzero required-discard count is rejected. |
| CRP-11 | `card_game_replay` | Play-effect event missing card ID is rejected. |
| CRP-12 | `card_game_replay` | Play-effect event missing source instance ID is rejected. |
| CRP-13 | `card_game_replay` | Play-effect event missing target instance is rejected. |
| CRP-14 | `card_game_replay` | Play-effect event missing destination zone ID is rejected. |
| CRP-15 | `card_game_replay` | Choose-option event missing choice ID is rejected. |
| CRP-16 | `card_game_replay` | Choose-option event missing option ID is rejected. |
| CRP-17 | `card_game_replay` | Non-play event with nonzero source instance ID is rejected. |
| CRP-18 | `card_game_replay` | Event type that does not carry host time with nonzero authoritative epoch is rejected. |
| CRP-19 | `card_game_replay` | Resolve-expired event with non-server actor is rejected. |
| CRP-20 | `card_game_replay` | Resolve-expired event with result count above maximum is rejected. |
| CRP-21 | `card_game_replay` | Non-expiry event with nonzero result value is rejected. |
| CRP-23 | `card_game_replay` | Event-array growth allocation failure returns no-memory and preserves existing events for retry. |
| CRP-24 | `card_game_replay` | `append_command_record` with rules hash different from header is rejected. |
| CRP-25 | `card_game_replay` | `set_result` with zero outcome is rejected and leaves result absent. |
| CRP-26 | `card_game_replay` | `get_result` before result is set returns not-found and preserves output sentinel. |
| CRP-27 | `card_game_replay` | `get_result(nullptr)` returns argument error. |
| CRP-28 | `card_game_replay` | `get_header(nullptr)` returns argument error. |
| CRP-29 | `card_game_replay` | `get_event` with null output returns argument error. |
| CRP-30 | `card_game_replay` | `get_event(event_count())` returns out-of-range and preserves output sentinel. |
| CRP-31 | `card_game_replay` | `project_player_view` with viewer ID zero is rejected. |
| CRP-32 | `card_game_replay` | `project_player_view` with source as output is rejected without changing source. |
| CRP-33 | `card_game_replay` | `project_player_view` from an already player-view replay is rejected. |
| CRP-34 | `card_game_replay` | `serialized_size(nullptr)` returns argument error. |
| CRP-35 | `card_game_replay` | `serialize(nullptr, ...)` returns argument error. |
| CRP-36 | `card_game_replay` | `serialize(..., nullptr)` size output returns argument error. |
| CRP-37 | `card_game_replay` | `serialize` with capacity one byte below exact size returns full and preserves size sentinel. |
| CRP-38 | `card_game_replay` | `save_file(nullptr)` returns argument error. |
| CRP-40 | `card_game_replay` | `deserialize` checksum mismatch is rejected and preserves an initialized destination replay. |
| CRP-41 | `card_game_replay` | `deserialize` wrong magic is rejected. |
| CRP-42 | `card_game_replay` | `deserialize` unsupported version is rejected. |
| CRP-43 | `card_game_replay` | `deserialize` event count/encoded-length mismatch is rejected. |
| CRP-44 | `card_game_replay` | `deserialize` invalid has-result flag is rejected. |
| CRP-45 | `card_game_replay` | `replay_into` refuses a player-view replay. |
| CRP-46 | `card_game_replay` | `replay_into` on an empty full-information replay succeeds without changing engine state. |
| CRP-47 | `card_game_replay` | `replay_into` record-array allocation failure returns no-memory without changing engine state. |
| CRP-48 | `card_game_replay` | Valid minimal replay-v1 fixture reads with documented later-field defaults. |
| CRP-49 | `card_game_replay` | Valid minimal replay-v2 fixture reads with documented later-field defaults. |
| CRP-50 | `card_game_replay` | Valid minimal replay-v3 fixture reads with documented later-field defaults. |
| CRP-51 | `card_game_replay` | Valid minimal replay-v4 fixture reads with documented later-field defaults. |
| CRP-52 | `card_game_replay` | Valid minimal replay-v5 fixture reads with documented later-field defaults. |
| CRP-53 | `card_game_replay` | Valid minimal replay-v6 fixture reads with documented later-field defaults. |
| CRP-54 | `card_game_replay` | Valid minimal replay-v7 fixture reads with documented later-field defaults. |
| CRP-55 | `card_game_replay` | Valid minimal replay-v8 fixture reads with documented later-field defaults. |
| CRP-56 | `card_game_replay` | Valid minimal replay-v9 fixture reads with documented later-field defaults. |
| CRP-57 | `card_game_replay` | Valid minimal replay-v10 fixture reads with documented later-field defaults. |
| CRP-58 | `card_game_replay` | Valid minimal replay-v11 fixture reads with documented later-field defaults. |
| CCH-01 | `card_game_choice_ledger` | `initialize` twice returns already-initialized and retains existing choices. |
| CCH-02 | `card_game_choice_ledger` | `destroy` on default/uninitialized ledger returns success. |
| CCH-03 | `card_game_choice_ledger` | `open` with invalid kind is rejected. |
| CCH-04 | `card_game_choice_ledger` | `open` with null choice-ID output is rejected without append. |
| CCH-05 | `card_game_choice_ledger` | `open` at maximum choice count returns full. |
| CCH-06 | `card_game_choice_ledger` | `open` when next ID is exhausted/reserved returns full. |
| CCH-07 | `card_game_choice_ledger` | `add_option` for unknown choice ID returns not-found. |
| CCH-08 | `card_game_choice_ledger` | `add_option` with option ID zero is rejected. |
| CCH-09 | `card_game_choice_ledger` | `add_option` on resolved choice returns full and leaves options unchanged. |
| CCH-10 | `card_game_choice_ledger` | `add_option` at option maximum returns full. |
| CCH-11 | `card_game_choice_ledger` | `choose` at or beyond nonzero deadline returns timeout and leaves choice pending. |
| CCH-12 | `card_game_choice_ledger` | `choose` for unknown choice ID returns not-found. |
| CCH-13 | `card_game_choice_ledger` | `choose` with option ID zero is rejected and leaves choice pending. |
| CCH-14 | `card_game_choice_ledger` | `resolve_expired` with null optional count output still resolves defaults. |
| CCH-15 | `card_game_choice_ledger` | `resolve_all_pending_to_default(nullptr)` returns argument error. |
| CCH-16 | `card_game_choice_ledger` | `resolve_all_pending_to_default` with no pending choices writes zero. |
| CCH-17 | `card_game_choice_ledger` | `query_pending_for_player` for a player with no pending choices clears old output. |
| CCH-20 | `card_game_choice_ledger` | `matches_snapshot` returns false for next-ID mismatch. |
| CCH-22 | `card_game_choice_ledger` | `snapshots_equal` returns false for different snapshots. |
| CCH-24 | `card_game_choice_ledger` | `release_snapshot(nullptr)` returns argument error. |
| CCH-26 | `card_game_choice_ledger` | `clone_snapshot` rejects next ID zero. |
| CCH-27 | `card_game_choice_ledger` | `clone_snapshot` rejects nonempty null choices. |
| CCH-28 | `card_game_choice_ledger` | `clone_snapshot` with destination aliasing source succeeds as a no-op. |
| CCH-29 | `card_game_choice_ledger` | `get` with null output returns argument error. |
| CCH-30 | `card_game_choice_ledger` | `get(0)` returns invalid argument. |
| CCH-31 | `card_game_choice_ledger` | `get` for unknown nonzero ID returns not-found. |
| CCH-32 | `card_game_choice_ledger` | `serialize` with output capacity below exact size returns out-of-range and preserves size sentinel. |
| CCH-33 | `card_game_choice_ledger` | `serialize(nullptr,...)` returns argument error. |
| CCH-34 | `card_game_choice_ledger` | `serialize(...,nullptr)` size output returns argument error. |
| CCH-35 | `card_game_choice_ledger` | `deserialize` wrong magic is rejected. |
| CCH-36 | `card_game_choice_ledger` | `deserialize` unsupported version is rejected. |
| CCH-37 | `card_game_choice_ledger` | `deserialize` count above maximum is rejected. |
| CCH-38 | `card_game_choice_ledger` | `deserialize` incorrect exact encoded length is rejected. |
| CCH-39 | `card_game_choice_ledger` | `deserialize` invalid choice kind is rejected. |
| CCH-40 | `card_game_choice_ledger` | `deserialize` option count above maximum is rejected. |
| CCH-41 | `card_game_choice_ledger` | `deserialize` resolved flag above `FT_TRUE` is rejected. |
| CCH-42 | `card_game_choice_ledger` | `deserialize` zero choice ID is rejected. |
| CCH-43 | `card_game_choice_ledger` | `deserialize` unresolved choice with nonzero selected ID is rejected. |
| CCH-44 | `card_game_choice_ledger` | `deserialize` resolved choice with zero selected ID is rejected. |
| CCH-45 | `card_game_choice_ledger` | `deserialize` zero option ID is rejected. |
| CCH-46 | `card_game_choice_ledger` | `deserialize` default option not present in options is rejected. |
| CCH-47 | `card_game_choice_ledger` | `deserialize` selected option not present in options is rejected. |
| CCH-48 | `card_game_choice_ledger` | `deserialize` duplicate option IDs are rejected. |
| CCH-49 | `card_game_choice_ledger` | `deserialize` duplicate choice IDs are rejected. |
| CCH-50 | `card_game_choice_ledger` | `apply_snapshot` count above maximum is rejected. |
| CCH-51 | `card_game_choice_ledger` | `apply_snapshot` next ID zero is rejected. |
| CCH-52 | `card_game_choice_ledger` | `apply_snapshot` nonempty null choices is rejected. |
| CCH-53 | `card_game_choice_ledger` | `apply_snapshot` zero choice ID is rejected. |
| CCH-54 | `card_game_choice_ledger` | `apply_snapshot` invalid kind is rejected. |
| CCH-55 | `card_game_choice_ledger` | `apply_snapshot` option count above maximum is rejected. |
| CCH-56 | `card_game_choice_ledger` | `apply_snapshot` resolved flag above `FT_TRUE` is rejected. |
| CCH-57 | `card_game_choice_ledger` | `apply_snapshot` zero option ID is rejected. |
| CCH-58 | `card_game_choice_ledger` | `apply_snapshot` duplicate option IDs are rejected. |
| CCH-59 | `card_game_choice_ledger` | `apply_snapshot` resolved choice with zero selected option is rejected. |
| CCH-60 | `card_game_choice_ledger` | `apply_snapshot` selected option absent from choices is rejected. |
| CCH-61 | `card_game_choice_ledger` | `move` self-alias succeeds without changing pending choices. |
| CSB-01 | `card_game_script_bridge` | `register_script_effect` null source is rejected. |
| CSB-02 | `card_game_script_bridge` | `register_script_effect` event type zero is rejected. |
| CSB-03 | `card_game_script_bridge` | `register_script_effect` null effect-ID output is rejected. |
| CSB-04 | `card_game_script_bridge` | Malformed source compile failure leaves effect count and engine callback registry unchanged. |
| CSB-05 | `card_game_script_bridge` | CMA allocation failure for a new script program leaves count/registry unchanged and allows retry. |
| CSB-06 | `card_game_script_bridge` | `set_operation_limit(0)` returns out-of-range. |
| CSB-07 | `card_game_script_bridge` | `set_operation_limit` above maximum returns out-of-range. |
| CSB-08 | `card_game_script_bridge` | `register_context_key(0)` is rejected. |
| CSB-09 | `card_game_script_bridge` | Duplicate context key is rejected. |
| CSB-10 | `card_game_script_bridge` | Decreasing context key is rejected. |
| CSB-11 | `card_game_script_bridge` | Context-key capacity returns full. |
| CSB-12 | `card_game_script_bridge` | `set_context_value` key zero is rejected. |
| CSB-13 | `card_game_script_bridge` | `clear_context_value` key zero is rejected. |
| CSB-14 | `card_game_script_bridge` | `clear_context_value` unregistered key returns not-found. |
| CSB-15 | `card_game_script_bridge` | Empty `serialize_script_catalog` produces canonical empty catalogue bytes. |
| CSB-16 | `card_game_script_bridge` | Catalogue output allocation failure preserves the caller's existing vector. |
| CSB-18 | `card_game_script_bridge` | `load_script_catalog` unsupported version is rejected. |
| CSB-21 | `card_game_script_bridge` | `load_script_catalog` zero program size is rejected. |
| CSB-22 | `card_game_script_bridge` | `load_script_catalog` truncated record/program is rejected and leaves no registration. |
| CSB-25 | `card_game_script_bridge` | `serialize_context_values` with no keys emits canonical empty context bytes. |
| CSB-26 | `card_game_script_bridge` | `restore_context_values(nullptr,...)` is rejected. |
| CSB-27 | `card_game_script_bridge` | Context restore wrong magic is rejected. |
| CSB-28 | `card_game_script_bridge` | Context restore unsupported version is rejected. |
| CSB-29 | `card_game_script_bridge` | Context restore count different from registered schema is rejected. |
| CSB-30 | `card_game_script_bridge` | Context restore incorrect exact length is rejected. |
| CSB-31 | `card_game_script_bridge` | Context restore checksum mismatch is rejected. |
| CSB-32 | `card_game_script_bridge` | Context restore key ID/order mismatch is rejected. |
| CSB-33 | `card_game_script_bridge` | Context restore `is_set` greater than one is rejected. |
| CSB-34 | `card_game_script_bridge` | Context restore nonzero value with unset flag is rejected. |
| CSB-35 | `card_game_script_bridge` | Context restore failure preserves previously set values. |
| CSB-36 | `card_game_script_bridge` | `get_registered_context_keys` allocation failure preserves prior output vector. |
| CSB-37 | `card_game_script_bridge` | `get_registered_effect_count(nullptr)` returns argument error. |
| CSB-38 | `card_game_script_bridge` | Script `context_value` for unknown key returns not-found. |
| CSB-39 | `card_game_script_bridge` | Script `context_value` for registered but unset key returns invalid-state. |
| CSB-40 | `card_game_script_bridge` | Script `choice_selected_id` for unknown choice returns not-found. |
| CSB-41 | `card_game_script_bridge` | Script `choice_selected_id` for unresolved choice returns invalid-state. |
| CSB-42 | `card_game_script_bridge` | `random_bounded(0)` script call returns invalid argument. |
| CSB-43 | `card_game_script_bridge` | `random_bounded` script bound above `UINT32_MAX` returns invalid argument. |
| CRP-04a | `card_game_replay` | append rejects a locally supplied command enum zero. Preserve any prepared outputs and live owner state on failure. |
| CRP-04b | `card_game_replay` | append rejects an unsupported command enum above the supported range. Preserve any prepared outputs and live owner state on failure. |
| CRP-22a | `card_game_replay` | append rejects the same sequence and preserves prior event. Preserve any prepared outputs and live owner state on failure. |
| CRP-22b | `card_game_replay` | append rejects a decreasing sequence and preserves prior event. Preserve any prepared outputs and live owner state on failure. |
| CRP-39a | `card_game_replay` | deserialize rejects a file with wrong format marker. Preserve any prepared outputs and live owner state on failure. |
| CRP-39b | `card_game_replay` | deserialize rejects an unsupported format revision. Preserve any prepared outputs and live owner state on failure. |
| CRP-39c | `card_game_replay` | deserialize rejects an incomplete fixed-length local record. Preserve any prepared outputs and live owner state on failure. |
| CRP-39d | `card_game_replay` | deserialize rejects a result flag outside its valid values. Preserve any prepared outputs and live owner state on failure. |
| CCH-18a | `card_game_choice_ledger` | matches_snapshot rejects unequal count. Preserve any prepared outputs and live owner state on failure. |
| CCH-18b | `card_game_choice_ledger` | matches_snapshot rejects unequal next ID. Preserve any prepared outputs and live owner state on failure. |
| CCH-18c | `card_game_choice_ledger` | matches_snapshot rejects an unequal stored choice. Preserve any prepared outputs and live owner state on failure. |
| CCH-19a | `card_game_choice_ledger` | snapshots_equal returns false for distinct snapshots. Preserve any prepared outputs and live owner state on failure. |
| CCH-19b | `card_game_choice_ledger` | snapshots_equal returns false for a nonempty snapshot with null choices storage. Preserve any prepared outputs and live owner state on failure. |
| CCH-21a | `card_game_choice_ledger` | clone_snapshot rejects invalid count. Preserve any prepared outputs and live owner state on failure. |
| CCH-21b | `card_game_choice_ledger` | clone_snapshot rejects zero next ID. Preserve any prepared outputs and live owner state on failure. |
| CCH-21c | `card_game_choice_ledger` | clone_snapshot rejects null source storage for nonempty input. Preserve any prepared outputs and live owner state on failure. |
| CCH-21d | `card_game_choice_ledger` | clone_snapshot self-alias succeeds without modification. Preserve any prepared outputs and live owner state on failure. |
| CCH-23a | `card_game_choice_ledger` | get with zero ID returns invalid argument. Preserve any prepared outputs and live owner state on failure. |
| CCH-23b | `card_game_choice_ledger` | get with unknown nonzero ID returns not found. Preserve any prepared outputs and live owner state on failure. |
| CCH-25a | `card_game_choice_ledger` | serialize rejects null data output. Preserve any prepared outputs and live owner state on failure. |
| CCH-25b | `card_game_choice_ledger` | serialize rejects null size output. Preserve any prepared outputs and live owner state on failure. |
| CSB-17a | `card_game_script_bridge` | load_script_catalog rejects a wrong format marker. Preserve any prepared outputs and live owner state on failure. |
| CSB-17b | `card_game_script_bridge` | load_script_catalog rejects an unsupported format revision. Preserve any prepared outputs and live owner state on failure. |
| CSB-17c | `card_game_script_bridge` | load_script_catalog rejects checksum failure. Preserve any prepared outputs and live owner state on failure. |
| CSB-17d | `card_game_script_bridge` | load_script_catalog rejects mismatched trusted manifest. Preserve any prepared outputs and live owner state on failure. |
| CSB-19a | `card_game_script_bridge` | restore_context_values rejects null bytes. Preserve any prepared outputs and live owner state on failure. |
| CSB-19b | `card_game_script_bridge` | restore_context_values rejects a wrong format marker. Preserve any prepared outputs and live owner state on failure. |
| CSB-19c | `card_game_script_bridge` | restore_context_values rejects unsupported version. Preserve any prepared outputs and live owner state on failure. |
| CSB-19d | `card_game_script_bridge` | restore_context_values rejects schema count mismatch. Preserve any prepared outputs and live owner state on failure. |
| CSB-19e | `card_game_script_bridge` | restore_context_values rejects incomplete size. Preserve any prepared outputs and live owner state on failure. |
| CSB-19f | `card_game_script_bridge` | restore_context_values rejects failed checksum. Preserve any prepared outputs and live owner state on failure. |
| CSB-20a | `card_game_script_bridge` | restore_context_values rejects a mismatched key. Preserve any prepared outputs and live owner state on failure. |
| CSB-20b | `card_game_script_bridge` | restore_context_values rejects an invalid presence flag. Preserve any prepared outputs and live owner state on failure. |
| CSB-20c | `card_game_script_bridge` | restore_context_values rejects a nonzero value marked unset. Preserve any prepared outputs and live owner state on failure. |
| CSB-23a | `card_game_script_bridge` | context_value reports not found for an unregistered key. Preserve any prepared outputs and live owner state on failure. |
| CSB-23b | `card_game_script_bridge` | context_value reports invalid state for an unset registered key. Preserve any prepared outputs and live owner state on failure. |
| CSB-24a | `card_game_script_bridge` | choice_selected_id reports not found for an unknown choice. Preserve any prepared outputs and live owner state on failure. |
| CSB-24b | `card_game_script_bridge` | choice_selected_id reports invalid state for an unresolved choice. Preserve any prepared outputs and live owner state on failure. |
| CRP-V01 | `card_game_replay` | Load an ordinary valid replay fixture written in version 1. Check version-specific defaults, event order and supported result fields. |
| CRP-V02 | `card_game_replay` | Load an ordinary valid replay fixture written in version 2. Check version-specific defaults, event order and supported result fields. |
| CRP-V03 | `card_game_replay` | Load an ordinary valid replay fixture written in version 3. Check version-specific defaults, event order and supported result fields. |
| CRP-V04 | `card_game_replay` | Load an ordinary valid replay fixture written in version 4. Check version-specific defaults, event order and supported result fields. |
| CRP-V05 | `card_game_replay` | Load an ordinary valid replay fixture written in version 5. Check version-specific defaults, event order and supported result fields. |
| CRP-V06 | `card_game_replay` | Load an ordinary valid replay fixture written in version 6. Check version-specific defaults, event order and supported result fields. |
| CRP-V07 | `card_game_replay` | Load an ordinary valid replay fixture written in version 7. Check version-specific defaults, event order and supported result fields. |
| CRP-V08 | `card_game_replay` | Load an ordinary valid replay fixture written in version 8. Check version-specific defaults, event order and supported result fields. |
| CRP-V09 | `card_game_replay` | Load an ordinary valid replay fixture written in version 9. Check version-specific defaults, event order and supported result fields. |
| CRP-V10 | `card_game_replay` | Load an ordinary valid replay fixture written in version 10. Check version-specific defaults, event order and supported result fields. |
| CRP-V11 | `card_game_replay` | Load an ordinary valid replay fixture written in version 11. Check version-specific defaults, event order and supported result fields. |
| CRP-P01 | `card_game_replay` | save_file rejects a null path before opening any file. |
| CRP-P02 | `card_game_replay` | load_file rejects a null path and preserves the replay. |
| CRP-P03 | `card_game_replay` | replay_into denies projecting a player-view replay into a live engine. |
| CRP-P04 | `card_game_replay` | replay_into with a valid empty replay succeeds and leaves the engine unchanged. |
| CRP-P05 | `card_game_replay` | replay_into fails the exact record staging allocation and preserves the live engine. |
| CGRO-101U | `card_game_resolution_stack` | clear: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-101D | `card_game_resolution_stack` | clear: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-102U | `card_game_resolution_stack` | push: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-102D | `card_game_resolution_stack` | push: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-103U | `card_game_resolution_stack` | begin_resolution: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-103D | `card_game_resolution_stack` | begin_resolution: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-104U | `card_game_resolution_stack` | end_resolution: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-104D | `card_game_resolution_stack` | end_resolution: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-105U | `card_game_resolution_stack` | pop_next: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-105D | `card_game_resolution_stack` | pop_next: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-106U | `card_game_resolution_stack` | size: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-106D | `card_game_resolution_stack` | size: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-107U | `card_game_resolution_stack` | deferred_size: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-107D | `card_game_resolution_stack` | deferred_size: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-108U | `card_game_resolution_stack` | is_resolving: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-108D | `card_game_resolution_stack` | is_resolving: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-1-I | `card_game_resolution_stack` | Duplicate initialize on a live owner calls the lifecycle abort helper before replacing state. |
| CGRO-1-U | `card_game_resolution_stack` | Destroy on a fresh owner succeeds and preserves U. |
| CGRO-201U | `card_game_replay` | append: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-201D | `card_game_replay` | append: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-202U | `card_game_replay` | append_command_record: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-202D | `card_game_replay` | append_command_record: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-203U | `card_game_replay` | set_result: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-203D | `card_game_replay` | set_result: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-204U | `card_game_replay` | get_result: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-204D | `card_game_replay` | get_result: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-205U | `card_game_replay` | get_header: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-205D | `card_game_replay` | get_header: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-206U | `card_game_replay` | get_event: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-206D | `card_game_replay` | get_event: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-207U | `card_game_replay` | project_player_view: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-207D | `card_game_replay` | project_player_view: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-208U | `card_game_replay` | serialize: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-208D | `card_game_replay` | serialize: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-209U | `card_game_replay` | serialized_size: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-209D | `card_game_replay` | serialized_size: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-210U | `card_game_replay` | save_file: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-210D | `card_game_replay` | save_file: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-211U | `card_game_replay` | replay_into: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-211D | `card_game_replay` | replay_into: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-212U | `card_game_replay` | event_count: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-212D | `card_game_replay` | event_count: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-2-I | `card_game_replay` | Duplicate initialize on a live owner calls the lifecycle abort helper before replacing state. |
| CGRO-2-U | `card_game_replay` | Destroy on a fresh owner succeeds and preserves U. |
| CGRO-301U | `card_game_choice_ledger` | get_snapshot: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-301D | `card_game_choice_ledger` | get_snapshot: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-302U | `card_game_choice_ledger` | apply_snapshot: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-302D | `card_game_choice_ledger` | apply_snapshot: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-303U | `card_game_choice_ledger` | append_state_hash: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-303D | `card_game_choice_ledger` | append_state_hash: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-304U | `card_game_choice_ledger` | matches_snapshot: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-304D | `card_game_choice_ledger` | matches_snapshot: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-305U | `card_game_choice_ledger` | open: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-305D | `card_game_choice_ledger` | open: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-306U | `card_game_choice_ledger` | add_option: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-306D | `card_game_choice_ledger` | add_option: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-307U | `card_game_choice_ledger` | choose: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-307D | `card_game_choice_ledger` | choose: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-308U | `card_game_choice_ledger` | resolve_expired: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-308D | `card_game_choice_ledger` | resolve_expired: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-309U | `card_game_choice_ledger` | resolve_all_pending_to_default: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-309D | `card_game_choice_ledger` | resolve_all_pending_to_default: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-310U | `card_game_choice_ledger` | get: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-310D | `card_game_choice_ledger` | get: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-311U | `card_game_choice_ledger` | query_pending_for_player: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-311D | `card_game_choice_ledger` | query_pending_for_player: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-312U | `card_game_choice_ledger` | pending_count_for_player: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-312D | `card_game_choice_ledger` | pending_count_for_player: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-313U | `card_game_choice_ledger` | pending_count: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-313D | `card_game_choice_ledger` | pending_count: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-314U | `card_game_choice_ledger` | serialize: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-314D | `card_game_choice_ledger` | serialize: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-315U | `card_game_choice_ledger` | deserialize: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-315D | `card_game_choice_ledger` | deserialize: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-316U | `card_game_choice_ledger` | size: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-316D | `card_game_choice_ledger` | size: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-3-I | `card_game_choice_ledger` | Duplicate initialize on a live owner calls the lifecycle abort helper before replacing state. |
| CGRO-3-U | `card_game_choice_ledger` | Destroy on a fresh owner succeeds and preserves U. |
| CGRO-3-D | `card_game_choice_ledger` | After successful initialization and destruction, repeated destroy succeeds, stays D and releases no additional resources. |
| CGRO-401U | `card_game_script_bridge` | register_script_effect: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-401D | `card_game_script_bridge` | register_script_effect: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-402U | `card_game_script_bridge` | set_policy_manifest_hash: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-402D | `card_game_script_bridge` | set_policy_manifest_hash: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-403U | `card_game_script_bridge` | serialize_script_catalog: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-403D | `card_game_script_bridge` | serialize_script_catalog: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-404U | `card_game_script_bridge` | load_script_catalog: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-404D | `card_game_script_bridge` | load_script_catalog: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-405U | `card_game_script_bridge` | set_operation_limit: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-405D | `card_game_script_bridge` | set_operation_limit: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-406U | `card_game_script_bridge` | register_context_key: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-406D | `card_game_script_bridge` | register_context_key: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-407U | `card_game_script_bridge` | set_context_value: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-407D | `card_game_script_bridge` | set_context_value: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-408U | `card_game_script_bridge` | clear_context_value: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-408D | `card_game_script_bridge` | clear_context_value: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-409U | `card_game_script_bridge` | serialize_context_values: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-409D | `card_game_script_bridge` | serialize_context_values: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-410U | `card_game_script_bridge` | restore_context_values: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-410D | `card_game_script_bridge` | restore_context_values: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-411U | `card_game_script_bridge` | get_registered_context_keys: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-411D | `card_game_script_bridge` | get_registered_context_keys: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-412U | `card_game_script_bridge` | get_registered_effect_count: invoke with receiver U and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-412D | `card_game_script_bridge` | get_registered_effect_count: invoke with receiver D and valid supporting values. Require native child lifecycle abort before performing work. |
| CGRO-4-I | `card_game_script_bridge` | Duplicate initialize on a live owner calls the lifecycle abort helper before replacing state. |
| CGRO-4-U | `card_game_script_bridge` | Destroy on a fresh owner succeeds and preserves U. |
| CGRO-4-D | `card_game_script_bridge` | After successful initialization and destruction, repeated destroy succeeds, stays D and releases no additional resources. |
| CGRO-M1U | `card_game_resolution_stack` | Move from distinct U source into active destination. Require lifecycle abort before cleanup. |
| CGRO-M1UD | `card_game_resolution_stack` | Move from destroyed source into U destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-M1DD | `card_game_resolution_stack` | Move from destroyed source into D destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-M1ID | `card_game_resolution_stack` | Move from destroyed source into I destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-M2U | `card_game_choice_ledger` | Move from distinct U source into active destination. Require lifecycle abort before cleanup. |
| CGRO-M2UD | `card_game_choice_ledger` | Move from destroyed source into U destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-M2DD | `card_game_choice_ledger` | Move from destroyed source into D destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-M2ID | `card_game_choice_ledger` | Move from destroyed source into I destination. Require successful D propagation with old destination cleaned, if live. |
| CGRO-MS | `card_game_choice_ledger` | Self-move with an active pending choice succeeds and preserves data. |
| CGRO-MD | `card_game_choice_ledger` | Move active choice ledger into explicitly destroyed destination. Preserve pending choice and mark source D. |
| CGRO-EU | `card_game_script_bridge` | Initialize a fresh script bridge with engine in U. Require argument abort before registering effects or initializing internal scripting state. |
| CGRO-PU | `card_game_replay` | Replay a valid full-information session into an engine in U. Require argument abort before preparing records even for an empty session. |
| CGRO-ED | `card_game_script_bridge` | Initialize a fresh script bridge with engine in D. Require argument abort before registering effects or initializing internal scripting state. |
| CGRO-PD | `card_game_replay` | Replay a valid full-information session into an engine in D. Require argument abort before preparing records even for an empty session. |
| CGRO-LD | `card_game_replay` | Load a valid private local replay file into a destroyed destination and verify initialized event records. |
| CGRO-DD | `card_game_replay` | Deserialize the current valid replay encoding into a destroyed destination and verify initialized event records. |
| CGRO-VD | `card_game_replay` | Project a valid full-information replay into an explicitly destroyed output and verify the initialized player view. |
| CGRO-HU | `card_game_script_bridge` | `get_manifest_hash` with U receiver and valid output requires lifecycle abort before reading or publishing the manifest. |
| CGRO-HD | `card_game_script_bridge` | `get_manifest_hash` with D receiver and valid output requires lifecycle abort before reading or publishing the manifest. |

## Existing registrations to correct

- Split and update the bridge-initialization argument probe currently in `test_card_game_script_bridge_checks_engine_lifecycle`. Its inactive engine return assertion moves to CGRO-EU. Preserve the existing safe teardown sequence for an attached, still-live engine after its explicit destruction.
- Update `test_card_game_script_bridge_manifest_lifecycle_and_pointer` so the U and D receiver checks run as independent child abort probes, while retaining the ordinary null output check. Count the existing registration once under modifications and the additional independent probes under additions during the registration split.

**Count.** 342 missing test cases including 133 lifecycle or ownership cases and 209 ordinary regression cases. Two existing registrations need corrections. CARDGAME-L12a and CARDGAME-L13a stay canonical for the repeated-destroy rows. Scope covers the four owners and their related public bridge and replay boundaries.

