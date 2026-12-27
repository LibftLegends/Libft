# ReadLine public API and lifecycle ledger

[All 214 accepted cases verified](readline_final_batch.md), including RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07. The original review follows.

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

Count-only, native-Windows source-to-test audit of `Libft/Modules/ReadLine/readline.hpp`, the internal state and helper surface in `readline_internal.hpp`, and exact FT_TEST assertions across `Libft/Test/Test/test_readline*.cpp`. It maps explicit return statuses and ownership transitions, separates fixed-capacity registration behavior from allocator failures, and holds platform-sensitive raw-mode policy where no deterministic seam exists.

No source or test files were changed. No builds, tests, or WSL commands were run. All findings are defensive API/lifecycle expectations; no exploit-oriented scenario is included.

## Public declaration coverage map

| Public declaration | Exact current FT_TEST evidence | Status and uncovered independent behavior |
|---|---|---|
| `rl_clear_history()` | History tests call this as setup, but no body seeds known entries and then asserts cleared count/slots. | RDL-M36 direct reset assertion remains missing. |
| `rl_add_suggestion`, `rl_clear_suggestions` | `test_readline_suggestions_register_in_order_and_preserve_entries_on_failure` asserts null no-op, copy ownership, sorted order, duplicate no-op, allocation-failure preservation/retry, clear count and null slots. | Covered except fixed-capacity full no-op at RDL-M35. |
| `rl_bind_key`, `rl_unbind_key` | `test_readline_custom_key_bindings_dispatch` proves callback registration/dispatch/removal/no-match. `...update_and_remove_signed_keys` covers update, signed extrema and missing-key error. | Success/update/removal covered. Null callback and fixed 64-entry table full are RDL-M14/M15; no allocator branch exists for the fixed array. |
| `rl_state_insert_text` | `test_readline_state_insert_and_delete_text`, `test_readline_insert_text_accepts_borrowed_prefix_and_suffix`, `...rebases_borrowed_text_after_growing` cover insertion, borrowed aliases, allocation failure rollback/retry and invalid cursor. | RDL-M03–M05 cover null state, null text and empty text no-op separately. |
| `rl_state_delete_previous_grapheme` | `test_readline_state_insert_and_delete_text` deletes a grapheme and calls again at cursor zero, asserting success and result. | Valid and zero-position no-op covered; null state RDL-M06. |
| `rl_state_set_cursor` | `test_readline_state_insert_and_delete_text` proves setting zero and rejects `INT_MAX`. | Null state and negative index RDL-M07/M08; preserving old cursor after out-of-range is RDL-S02. |
| `rl_state_get_cursor`, `rl_state_get_buffer` | `test_readline_state_insert_and_delete_text` checks current cursor and borrowed buffer pointer. | Invalid state/output pointer guards are RDL-M09a/b and RDL-M10a/b. |
| `rl_state_refresh_display` | No exact direct call found in ReadLine test bodies. Printable-character tests capture redraw output through the system write hook, but do not call this helper. | Direct success/redraw and invalid arguments remain RDL-M12/M13a/b. |
| `rl_set_completion_callback` | `test_readline_completion_callbacks_registers` actually uses name `test_readline_completion_callbacks_register`; it registers a provider, invokes it, resets dynamic matches and unregisters with null. Session bodies also set/reset callbacks. | Registration and reset covered. |
| `rl_completion_add_candidate` | Completion callback body and session helpers add candidates; the completion tests assert dynamic count and retrieved content. | Null, allocation failure, and fixed candidate-capacity full are RDL-M18/M19/M34. |
| `rl_history_set_backend`, `rl_history_set_storage_path` | `test_readline_history_load.cpp` covers plain/JSON configuration; `test_readline_history_save.cpp` covers plain, JSON and SQLite config plus failed SQLite reconfigure followed by save/load through the old configuration. | Existing configure rollback is covered. Backend getter, invalid selection/location, CMA reconfigure failure and null storage path are RDL-M24–M29. |
| `rl_history_get_backend` | No exact test body calls the getter. | Configured-name observation is RDL-M24. Preconfiguration null observation is RDL-B01c in the [backend follow-up](readline_backend_remaining_followup.md), using a fresh child. |
| `rl_history_enable_auto_save` | `test_readline_history_respects_auto_save_toggle_and_manual_save`, load tests, and session tests assert enabled/disabled behavior. | Covered. |
| `rl_history_load` | Plain/JSON load tests check history entries and verify load does not autosave; SQLite round-trip checks successful reload. | Successful load covered. Deterministic plain missing-file error, old in-memory history preservation and retry are RDL-M30. Malformed JSON and late read/allocation semantics remain held, not counted. |
| `rl_history_save` | Plain and JSON round trips; short-write preservation; `fail_history_write` returns `-1`, body asserts `FT_ERR_INTERNAL`, then retries successfully. JSON allocation failure asserts old file bytes remain. | Error mapping/retry covered. Do not assert plain-file preservation: plain save opens with `O_TRUNC`, and no atomic-write contract is documented. This corrects FS-O-13's grouped claim. |
| `rl_history_search` | `test_readline_history_search_validates_utf8_and_preserves_direction` covers forward/backward search, invalid stored UTF-8 entry, invalid query UTF-8, and not-found index reset. | Null query, null output index and empty query are RDL-M31–M33. |
| `rl_readline` | Session bodies cover accepted edited input/history update, EOF cancellation, long-history navigation and completion-callback failure cleanup. | RDN-08/09 in the [native session follow-up](readline_native_session_followup.md) specify terminal restoration after input EOF and read failure. |

## State and internal lifecycle evidence

`s_readline_state` is a manually managed struct, not an `ft_class` lifecycle object: it has no `_initialised_state`, `destroy()`, or public deallocator. Its default constructor nulls the buffer/mutex and zeros indexes; its destructor does no cleanup. `rl_initialize_state` installs a recursive mutex, activates raw mode when available, allocates/initializes the buffer and binds Ctrl-R. `rl_readline` frees state on error, but returns the successful buffer allocation to the caller after tearing down the mutex. Tests manually free the returned line and call `rl_state_teardown_thread_safety` for stack state.

| ID | Status | One-test behavior / exact status | Source and body evidence |
|---|---|---|---|
| RDL-M01 | MISSING | `rl_initialize_state` returns `FT_ERR_NO_MEMORY` if its recursive mutex's native initialization fails; state has no published mutex/buffer and retry succeeds. | `rl_state_prepare_thread_safety` allocates the mutex object before native initialize. `pt_recursive_mutex_fail_native_allocation_for_test` is a thread-local exact fixture consumed by `pt_recursive_mutex::initialize`; no ReadLine test uses it. This fails before raw-mode calls. |
| RDL-M02 | MISSING | With initialized mutex/native storage already present, set the per-request CMA cap to `INITIAL_BUFFER_SIZE - 1` (1023); call `rl_initialize_state` and assert `FT_ERR_NO_MEMORY`, null buffer, retained mutex, then retry after reset. | `INITIAL_BUFFER_SIZE` is 1024 and cap applies per request. Prebuild mutex/storage before limiting so those requests cannot fail first; the fresh buffer request is exactly 1024. Use redirected non-TTY input to avoid native activation, or if a real console activates raw mode, verify `rl_initialize_state`'s failure path disables the mode it activated. Manually teardown the retained mutex. `rl_readline` native restoration is separately specified by RDN-08/09. |
| RDL-S01 | STRENGTHEN | In `test_readline_initialize_state_allocation_failure`, assert `state.mutex == nullptr` and `state.buffer == nullptr` after the object-allocation error; then retry after reset and prove initialization/cleanup succeeds. | Existing body asserts only `FT_ERR_NO_MEMORY`; source returns before publishing the candidate mutex. Same failure, no new independent case. |
| RDL-M03 | MISSING | `rl_state_insert_text(nullptr, "x")` returns `FT_ERR_INTERNAL`. | Explicit null-state guard; current insertion tests always supply a state. |
| RDL-M04 | MISSING | `rl_state_insert_text(valid_state, nullptr)` returns `FT_ERR_INTERNAL`. | Separate null-text input at same public guard; no matching call. |
| RDL-M05 | MISSING | Empty insertion text returns success without changing buffer or cursor. | Explicit `text[0] == '\0'` fast path; no empty insertion assertion. |
| RDL-M06 | MISSING | `rl_state_delete_previous_grapheme(nullptr)` returns `FT_ERR_INTERNAL`. | Explicit null-state branch; valid and zero-cursor paths are covered. |
| RDL-M07 | MISSING | `rl_state_set_cursor(nullptr, 0)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit state guard; current test passes a valid state. |
| RDL-M08 | MISSING | Negative cursor position returns `FT_ERR_OUT_OF_RANGE` without changing the existing cursor. | Explicit negative guard is separate from the covered upper-bound case. |
| RDL-S02 | STRENGTHEN | After the existing `INT_MAX` set-cursor rejection, assert the cursor remains at its prior valid position. | Same out-of-range behavior is already invoked in `test_readline_state_insert_and_delete_text`, but only the error code is checked. |
| RDL-M09a | MISSING | `rl_state_get_cursor(nullptr, &sentinel)` returns `FT_ERR_INTERNAL` and leaves the sentinel unchanged. | Null-state preflight; no matching call. Separate independent FT_TEST. |
| RDL-M09b | MISSING | `rl_state_get_cursor(valid_state, nullptr)` returns `FT_ERR_INTERNAL`. | Null-output preflight; no matching call. Separate independent FT_TEST. |
| RDL-M10a | MISSING | `rl_state_get_buffer(nullptr, &sentinel)` returns `FT_ERR_INTERNAL` and leaves the sentinel unchanged. | Null-state preflight; no matching call. Separate independent FT_TEST. |
| RDL-M10b | MISSING | `rl_state_get_buffer(valid_state, nullptr)` returns `FT_ERR_INTERNAL`. | Null-output preflight; no matching call. Separate independent FT_TEST. |
| RDL-M11 | MISSING | With initialized state mutex, injected recursive-lock failure makes `rl_state_get_cursor` return `FT_ERR_INTERNAL` and leaves output sentinel unchanged. | `rl_state_lock` propagates lock failure; operation maps it to internal. Use `pt_recursive_mutex_lock_override_error_code` only around the call, reset before assertions. No ReadLine test uses this seam. |
| RDL-M12 | MISSING | Direct `rl_state_refresh_display` with a valid line/prompt returns success and emits the expected prompt/buffer redraw. | Public declaration has no exact call. Use existing `su_set_write_syscall_hook` capture style; do not infer direct coverage from printable-character redraw. |
| RDL-M13a | MISSING | `rl_state_refresh_display(nullptr, "prompt")` returns `FT_ERR_INTERNAL`. | Null-state guard; no direct body. Separate independent FT_TEST. |
| RDL-M13b | MISSING | `rl_state_refresh_display(valid_state, nullptr)` returns `FT_ERR_INTERNAL`. | Null-prompt guard; no direct body. Separate independent FT_TEST. |

## Registries, completion and history state

| ID | Status | One-test behavior / exact status | Source and body evidence |
|---|---|---|---|
| RDL-M14 | MISSING | `rl_bind_key(key, nullptr, context)` returns `FT_ERR_INTERNAL` and leaves an existing binding unchanged. | Explicit callback preflight; current tests use nonnull callbacks only. |
| RDL-M15 | MISSING | A new key binding when the fixed 64-entry array is full returns `FT_ERR_INTERNAL`, and prior entries remain dispatchable. | `readline_customization.cpp` has `RL_MAX_KEY_BINDINGS 64`, static `g_key_bindings[64]`, and no table allocation. Use reserved unique test keys outside all existing test keys (`rg` found only `x`, -500, 500, signed extrema, and Ctrl-R); attempt until the first full result, then unbind every successfully added reserved key before any assertion, even if a later expected result is wrong. |
| RDL-M16 | MISSING | `rl_dispatch_custom_key(..., key_handled=nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit output-pointer guard; no direct null-output test. |
| RDL-M17 | MISSING | A registered callback returning a non-success status propagates that exact status and leaves `key_handled` false. | Source returns callback result before setting handled. Current dispatch callbacks return success. |
| RDL-M18 | MISSING | `rl_completion_add_candidate(nullptr)` returns `FT_ERR_INTERNAL` without changing dynamic count. | Explicit null guard; successful candidate additions are exercised by callbacks. |
| RDL-M19 | MISSING | Candidate duplication allocation failure returns `FT_ERR_INTERNAL`, preserves the dynamic list, and retry adds one candidate. | `adv_strdup` failure branch; current CMA failure tests exercise static suggestions and completion line resize, not this dynamic registration site. |
| RDL-M20 | MISSING | `rl_completion_get_dynamic_count(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit output guard; all current calls provide storage. |
| RDL-M21a | MISSING | Negative index to `rl_completion_get_dynamic_match` returns null while a valid index still returns the candidate. | Negative lower-bound guard; existing body checks only index 0 success. Separate independent FT_TEST. |
| RDL-M21b | MISSING | Past-end index to `rl_completion_get_dynamic_match` returns null while a valid index still returns the candidate. | Upper-bound guard; existing body checks only index 0 success. Separate independent FT_TEST. |
| RDL-M22a | MISSING | `rl_completion_prepare_candidates(nullptr, "prefix")` returns `FT_ERR_INTERNAL`. | Null-buffer preflight; no direct invalid-input body. Separate independent FT_TEST. |
| RDL-M22b | MISSING | `rl_completion_prepare_candidates("buffer", nullptr)` returns `FT_ERR_INTERNAL`. | Null-prefix preflight; no direct invalid-input body. Separate independent FT_TEST. |
| RDL-M23 | MISSING | Direct `rl_completion_prepare_candidates` maps a non-success provider callback to `FT_ERR_INTERNAL` and leaves dynamic count cleared. | Session failure body proves `rl_readline` returns null and releases candidates, but does not assert this internal helper's exact status. |
| RDL-M24 | MISSING | After explicitly selecting a valid history backend, `rl_history_get_backend` returns that backend's static name. | Public getter has no exact test call; configured result is deterministic even if earlier tests have selected a backend. |
| RDL-M25 | MISSING | `rl_history_set_backend(nullptr, path)` returns `FT_ERR_INTERNAL` and leaves existing backend usable. | Null backend-name guard in `rl_history_find_backend`; no direct invalid selection body. |
| RDL-M26 | MISSING | `rl_history_set_backend("unknown", path)` returns `FT_ERR_INTERNAL` and leaves existing backend usable. | Separate catalog miss after scanning supported backends; no direct unknown-name test. |
| RDL-M27 | MISSING | Valid backend with null location returns `FT_ERR_INTERNAL` without replacing current configuration. | Backend configure path rejects null location; no direct body. |
| RDL-M28 | MISSING | CMA failure while changing an already configured backend path returns `FT_ERR_INTERNAL`, preserves prior path/configuration, and retry selects the new path. | `rl_history_assign_path` duplicates the requested path before freeing the current one. Existing SQLite reconfigure failure covers an OS/configure failure and recovery, not this allocation checkpoint. |
| RDL-M29 | MISSING | `rl_history_set_storage_path(nullptr)` returns `FT_ERR_INTERNAL` and preserves the active path. | Public plain-text wrapper delegates to `rl_history_set_backend`; no direct null-path call. Keep separate from RDL-M27 because the public wrapper contract is distinct. |
| RDL-M30 | MISSING | Plain-text load of a configured missing file returns `FT_ERR_INTERNAL`, retains prior in-memory history, then replaces it after the file is created and retry succeeds. | Plain loader opens before calling `rl_clear_history`; no ReadLine body tests this deterministic failure/retry. |
| RDL-M31 | MISSING | `rl_history_search(nullptr, start, direction, &index)` returns `FT_ERR_INVALID_ARGUMENT` and preserves the index sentinel. | Null query guard occurs before `*match_index = -1`; no null-query body. |
| RDL-M32 | MISSING | `rl_history_search(valid_query, start, direction, nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Distinct null output guard; no body. |
| RDL-M33 | MISSING | Empty history query returns `FT_ERR_INVALID_ARGUMENT` and sets output index to -1. | Explicit empty-query guard after output initialization; current invalid query body uses malformed UTF-8 instead. |
| RDL-M34 | MISSING | `rl_completion_add_candidate` at `MAX_SUGGESTIONS` returns `FT_ERR_INTERNAL`, preserves count and existing candidates, and succeeds after reset. | Fixed-capacity dynamic-candidate guard; no body fills the dynamic table. |
| RDL-M35 | MISSING | `rl_add_suggestion` at `MAX_SUGGESTIONS` leaves count and registered suggestions unchanged. | Void API logs and returns at its fixed-capacity guard; current suggestion test covers allocation failure, not full capacity. |
| RDL-M36 | MISSING | After seeding history, `rl_clear_history` leaves `history_count == 0` and all former slots null. | Existing bodies use clear as setup but do not assert reset immediately after known seeded entries. |

## Held behavior and native seams

| ID | Status | Candidate / source-only observation | Why held |
|---|---|---|---|
| RDL-P01 | RESOLVED IN FOLLOW-UP | `rl_readline` read EOF/error after raw mode activates; restore native console mode and release resources. | [RDN-08/09](readline_native_session_followup.md) define two independent cases using a scoped native adapter seam and child-process isolation. |
| RDL-P02 | PROVISIONAL | Malformed JSON history load: whether parse failure returns error or treats file as empty-success and preserves existing history. | Current `rl_history_json_load` maps `json_read_from_file == nullptr` to success before clearing history. The public README does not define malformed-file policy; do not count a rejection test until policy is clarified. |
| RDL-P03 | PROVISIONAL | Plain history read/allocation failure after the file opens: exact error and partial-history outcome. | `get_next_line == nullptr` is treated as end-of-file and the loader returns success; no ReadLine read hook exists in the inspected System_utils API. No safe deterministic failing-read seam found. |
| RDL-P04 | RESOLVED IN FOLLOW-UP | `rl_history_get_backend` returns null before any backend configuration. | [RDL-B01c](readline_backend_remaining_followup.md) supplies a fresh child. RDL-M24 covers the configured name. |
| RDL-X01 | EXCLUDED FROM COUNT | Preserve old plain-text history file contents after a hard write failure. | `rl_history_plain_save` opens with `O_TRUNC` and writes directly; no atomic preservation contract exists. Existing test verifies `FT_ERR_INTERNAL`, then a valid retry, but does not inspect bytes between failure and retry. Do not count an old-file-preservation test from the former grouped claim. |

## Historic File-ledger lineage and deduplication

| Historic ID | Reconciliation |
|---|---|
| FS-L-08 | COVERED for null state, first mutex-object CMA failure, fresh successful initialization and state fields (`test_readline_initialize_state_null_pointer`, `...allocation_failure`, `...success`). RDL-M01 is a distinct native mutex-initialize failure; RDL-M02 is the later fresh buffer-allocation checkpoint; RDL-S01 strengthens post-failure state/retry. |
| FS-L-09 | COVERED by `test_readline_session_releases_candidates_on_failed_completion_callback` and `test_readline_session_returns_edited_line_and_releases_cancelled_completion`; no duplicate cleanup row added. |
| FS-L-10 | Replaced 1:1 by RDL-M30: plain missing-file open failure, unchanged old in-memory history, and later valid retry. Net lifecycle missing count 0. Successful plain/JSON load and no-autosave are already covered; malformed JSON and late read failure remain provisional RDL-P02/P03. |
| FS-L-11 | RDL-P01 is specified by RDN-08/09, with native failure injection and mode-restoration assertions. |
| FS-O-10 | COVERED by printable-character resize failure preserving buffer pointer/content/size/cursor. |
| FS-O-11 | COVERED for `INT_MAX` out-of-range status; cursor-preservation postcondition is only STRENGTHEN RDL-S02. |
| FS-O-12 | COVERED by long-prefix rejection and completion resize-failure/retry bodies. |
| FS-O-13 | Retired as covered for hard-write `FT_ERR_INTERNAL` and later successful retry in `test_readline_plain_history_save_preserves_bytes_with_short_writes`. Historical MISSING count net -1. Retire the old-file-preservation subclaim as unsupported by the non-atomic `O_TRUNC` writer (RDL-X01); no additional missing test. |
| FS-O-14 | Retire the historical provisional allocator premise: key registration uses a fixed 64-element array and insertion `ft_memmove`; no CMA table allocation is reachable. RDL-M14/M15 replace it with exact null-callback and full-capacity outcomes. The first-use global mutex can itself fail, but no supported reset guarantees a fresh singleton for an isolated registration test; keep that separate setup seam out of the count. |

## Count summary

- **MISSING: 41 cases** (RDL-M01–M36 plus the five independently split variants M09b, M10b, M13b, M21b and M22b).
- **PROVISIONAL: 2 cases** (RDL-P02/P03). RDN-08/09 and RDL-B01c specify RDL-P01 and RDL-P04 respectively.
- **STRENGTHEN: 2 existing bodies** (RDL-S01/S02).
- **EXCLUDED: 1 source-contract concern** (RDL-X01).
- Lifecycle subset: **3 missing** (RDL-M01, M02, M30); RDL-M30 replaces historic FS-L-10 1:1, while M01/M02 add two new lifecycle cases, so lifecycle net is **+2**. Across the ledger, 41 counted cases minus the retired FS-L-10 alias and covered FS-O-13 row yields **+39 net** against the historical MISSING baseline.
- Fixed-capacity key, suggestion, and dynamic-candidate registration rows are separate from CMA allocator failures. FS-O-13's hard-write status/retry is covered and its old-byte-preservation clause is excluded rather than counted as a new failure scenario.

## Evidence reviewed

- Public/internal declarations and README: `Libft/Modules/ReadLine/readline.hpp`, `readline_internal.hpp`, `README.md`.
- Source: `readline.cpp`, `readline_initialize.cpp`, `readline_state.cpp`, `readline_thread_safety.cpp`, `readline_customization.cpp`, `readline_raw_mode.cpp`, `readline_handle_keypress.cpp`, `readline_tab_completion.cpp`, `readline_printeble_char.cpp`, `readline_suggestions.cpp`, `readline_utilities.cpp`, `readline_utf8.cpp`, and `Compatebility/Compatebility_readline.cpp`.
- Exact bodies: every `Libft/Test/Test/test_readline*.cpp` FT_TEST body; whole-tree search for public ReadLine function symbols confirmed no additional ReadLine-prefixed test bodies outside these files.
- Historic rollup: `Libft/Docs/missing_test_case_count.md` FS-L-08–11 and FS-O-10–14.
