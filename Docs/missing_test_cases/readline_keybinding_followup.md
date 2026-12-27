# ReadLine editing and keybinding follow-up

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

Native-Windows defensive inventory of the editing handlers, public cursor/state helpers, and custom keybinding registry. Compared source branches with exact `FT_TEST` bodies and `Libft/Docs/missing_test_cases/readline.md`. No source/tests were changed; no build or test was run.

## Distinct bounded outcomes to add

| ID | Status | One-test outcome and fixture | Evidence / notes |
|---|---|---|---|
| RDL-K01 | MISSING | `rl_handle_printable_char(nullptr, 'x', "> ")` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit null-state preflight in `readline_printeble_char.cpp`; current printable tests exercise malformed buffers and cursor positions only. |
| RDL-K02 | MISSING | `rl_handle_printable_char(valid_state, 'x', nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Independent null-prompt input to the same guard; keep separate from K01. Use a valid small stack buffer and do not install output hooks. |
| RDL-K03 | MISSING | `rl_handle_backspace(nullptr, "> ")` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit handler preflight in `readline_handle_keypress.cpp`; existing backspace body covers valid UTF-8 deletion only. |
| RDL-K04 | MISSING | `rl_handle_backspace(valid_state, nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Separate prompt guard. Use a valid state buffer; assert buffer and cursor remain unchanged. |
| RDL-K05 | MISSING | `rl_handle_escape_sequence(nullptr, "> ")` returns `FT_ERR_INVALID_ARGUMENT` without reading stdin. | Explicit early guard; no matching direct body. |
| RDL-K06 | MISSING | `rl_handle_escape_sequence(valid_state, nullptr)` returns `FT_ERR_INVALID_ARGUMENT` without reading stdin. | Separate prompt guard. The early validation means no stdin fixture is needed. |
| RDL-K07 | STRENGTHEN | `rl_state_insert_text` with a bounded cursor past the line end leaves that cursor unchanged on rejection. | `test_readline_insert_text_rebases_borrowed_text_after_growing` already sets position to 12, checks `FT_ERR_OUT_OF_RANGE`, and verifies unchanged text. Assert position remains 12 in the same body. |
| RDL-K08 | MISSING | `rl_state_insert_text` on a nonnull state with null buffer returns `FT_ERR_INTERNAL` and leaves cursor unchanged. | Explicit invalid storage preflight in the locked helper. Keep distinct from K07 (range rejection) and from the public null state/text cases RDL-M03/M04. Do not initialize a mutex; null-mutex state is supported by `rl_state_lock`'s no-mutex path. |
| RDL-K09 | MISSING | `rl_bind_key` of an already-bound key to a new callback while all 64 registry entries are occupied succeeds, replaces the callback, and does not increase occupancy; dispatch invokes only the replacement. | Source checks capacity only when inserting a new key, so existing-key update remains valid at capacity. Existing update test runs at low occupancy; RDL-M15 only proposes new-key full-table rejection. Fill using unique reserved keys, retain cleanup list, and unbind all test-owned keys after assertions. |

## Keybinding policy and fixture notes

`rl_dispatch_custom_key` validates only `key_handled`; it passes `state` and `prompt` through to a registered callback without null checks. Do not add a contract test expecting internal rejection for null state/prompt. The bounded registry has process-global state and no reset API. A full-capacity case must use a reserved, dynamically tracked list of keys and clean every successful registration even if an intermediate expectation fails. Avoid assuming a pristine registry: Ctrl-R is installed during ReadLine initialization and may persist, though current keybinding tests clean their explicit keys.

RDL-M17 in `readline.md` already specifies the non-success callback propagation and `key_handled == false` outcome. Keep that existing case; it is not a new follow-up. RDL-M15 remains independently useful for a *new* key rejected at capacity. RDL-K09 adds the distinct update-at-capacity branch.

## Coverage corrections and holds

- `test_readline_custom_key_bindings_update_and_remove_signed_keys` covers replacement of an existing binding, including signed keys, then checks callback context and removal. It does not cover replacement while the fixed table is full.
- `test_readline_utf8_navigation_preserves_combining_and_invalid_byte_boundaries` tests the grapheme boundary helpers, not the arrow-key handlers. Do not credit it as up/down/left/right integration coverage.
- `test_readline_state_insert_and_delete_text` verifies cursor position and upper-bound rejection, but does not assert the prior cursor after rejection; this correctly remains the existing strengthening item RDL-S02.
- `rl_state_set_cursor` and insert cursor positions are byte offsets. No documented policy says setters must reject offsets inside a multi-byte code point, so do not add such a conformance test absent a clarified contract.
- Direct arrow-key handling and unknown escape-sequence no-op behavior are held. `rl_handle_escape_sequence` reads two bytes through `rl_read_escape_sequence`; no deterministic ReadLine-specific read hook was found. Do not use real-console input as a normal unit fixture or claim helper-level grapheme coverage proves event dispatch.
- Null buffer handling for `rl_state_set_cursor` and `rl_state_delete_previous_grapheme` has no explicit public preflight and can reach string/grapheme helpers with invalid storage. Record as implementation robustness review only; do not make a test expectation from current undefined behavior.

Count **eight ordinary cases** and **one existing-body correction**.

