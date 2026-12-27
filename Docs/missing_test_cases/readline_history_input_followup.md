# ReadLine history and input follow-up inventory

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

Native-Windows source-to-test review of ReadLine history storage, history input paths, and allocation gates, using exact `FT_TEST` registrations/bodies and `Libft/Docs/missing_test_cases/readline.md`. This is a follow-up inventory; it does not change source or tests. No builds, tests, WSL commands, or unsafe pointer reproductions were performed.

## Distinct bounded outcomes to add

| ID | Status | One-test outcome and fixture | Evidence / policy boundary |
|---|---|---|---|
| RDL-H01 | MISSING | Seed exactly `MAX_HISTORY` owned entries, call `rl_history_adopt_entry` with one separately owned entry, and assert count remains `MAX_HISTORY`, former slot 0 was freed/removed, former slots 1..end shifted in order, and the new entry is last. Restore the global history slots/count and free only entries still owned after the call. | `rl_history_adopt_entry` explicitly evicts the oldest entry at capacity. Current history/session tests do not fill to capacity or assert eviction. Test internal ownership helper with controlled CMA allocations; do not inspect/use the evicted pointer after free. This does not duplicate `rl_clear_history` reset or loader success.
| RDL-H02 | MISSING | With history below capacity and autosave disabled, set CMA allocation limit to fail the `adv_strdup` request, call `rl_update_history("new")`, reset the limit, and assert count and all prior entries are unchanged. | `rl_update_history` silently returns if duplication fails. No exact test body reaches this history-entry allocation failure; existing save JSON allocation failure targets serialization and existing insertion failures target line buffers. Keep autosave disabled so no backend write is conflated with the allocation checkpoint. Since the helper is internal and void, assert state only.
| RDL-H03 | HOLD | SQLite history load reports a verified read-step failure after successful setup. | SQLite loader clears history after prepare succeeds, then returns on later step failure. Existing round-trip covers success and configure-time failure. Decide the partial-load contract before adding a scoped adapter failure case. |

H01/H02 are safe bounded state assertions. H03 is listed as a candidate only; it is not counted until the partial-load contract is accepted.

## Allocation and backend gates reconciled

- Backend path configuration has two distinct allocation checkpoints on a first configuration: CMA allocation of a path-context object, then duplicated path. The current ledger's RDL-M28 covers replacement-path duplication with an already configured backend. It does not cover first-context allocation failure or prove failed initial configuration leaves the backend getter null. Recommend one separate bounded case, RDL-H04: after confirming a clean/unconfigured singleton can be established, cap allocations so context allocation fails, assert set-backend returns `FT_ERR_INTERNAL` and getter remains null, then reset and configure successfully. A fresh singleton is not available in the current process due to static global state, so this is held for an isolated process/fixture rather than counted under existing test order.
- JSON history load: `json_read_from_file == nullptr` maps to success before clearing existing history; missing, malformed, and parser-allocation failure may collapse to the same return. RDL-P02 already holds malformed-file policy. Do not invent a separate allocation-failure assertion until parser failure can be separated from malformed input and a public contract is selected.
- Plain history load: open failure is already RDL-M30. After open, `get_next_line == nullptr` is treated as EOF/success, and `rl_history_adopt_entry` takes ownership of returned line allocations. No ReadLine read-error seam is evidenced; do not claim a deterministic late-read or per-entry allocation result from the current `su_read` write hook.
- SQLite history load duplicates each row with `adv_strdup`; on duplicate failure, null is ignored by `rl_history_adopt_entry`, so loading can silently omit an entry and still succeed. This is separate from step-error partial mutation, but CMA's per-request cap cannot target a later row duplication while also permitting the SQLite operations without a focused allocator checkpoint. Candidate H-P03 remains held pending a targeted seam; do not add a brittle global-allocation-cap case.
- The successful session tests verify accepted input updates history and cancellation does not add a line; there is no deterministic way in existing fixtures to fail only the final `rl_update_history` duplication inside `rl_readline`. H02 should remain an internal helper state test, not be represented as session-history coverage.

## Exact existing-body coverage checked

- `test_readline_history_recall_resizes_buffer` covers successful recall and buffer growth; it does not test empty history, history capacity eviction, or allocation failure in storing an accepted line.
- `test_readline_reverse_history_search_dispatches_ctrl_r_binding` covers successful reverse search dispatch with piped input. It does not exercise `rl_readline` EOF/error cleanup after raw-mode activation; RDL-P01 remains provisional.
- `test_readline_plain_history_load_does_not_trigger_auto_save` and `test_readline_json_history_load_does_not_trigger_auto_save` cover successful loads, three entries including empty string, no load-triggered write, and subsequent manual update behavior. Missing plain file is separately RDL-M30. No malformed JSON, load allocation, or late read-error body was found.
- `test_readline_sqlite_history_round_trip_after_failed_reconfigure` verifies successful save/load and configuration rollback after a failed SQLite reconfigure, not SQLite load-step failure or allocation drop.
- `test_readline_plain_history_save_preserves_bytes_with_short_writes` covers short writes, hard write error status, and later retry. Existing ledger correctly excludes preservation of old bytes because plain save opens with `O_TRUNC`.
- History search tests cover UTF-8 valid/invalid stored entries and queries, direction, and not-found reset. Null/empty arguments are already RDL-M31–M33.
- `test_readline_initialize_state_allocation_failure` tests first mutex-object allocation failure status; RDL-M01/M02 account for native mutex initialization and initial buffer allocation separately. No additional history/input allocation gate is proven by that body.

## Policy holds

| ID | Status | Hold |
|---|---|---|
| RDL-P01 | RESOLVED IN FOLLOW-UP | [RDN-08/09](readline_native_session_followup.md) specify isolated Windows child fixtures for EOF and permanent error after raw activation. |
| RDL-P02 | PROVISIONAL | Malformed JSON load error-vs-empty-success and preservation semantics are undocumented; current parser-null path returns success without clearing prior in-memory history. |
| RDL-P03 | PROVISIONAL | Plain loader read/line-allocation failure after open is indistinguishable from EOF through `get_next_line == nullptr`; no read hook found. |
| RDL-P04 | PROVISIONAL | Getter before first backend selection cannot be isolated with current static singleton/reset API. A future separate-process test can safely assert null. |
| RDL-H-P02 | HOLD | SQLite step-error mutation semantics should not be elevated to contract without deciding whether partial loaded entries or rollback is intended. |
| RDL-H-P03 | HOLD | Per-row SQLite history duplication failure lacks a deterministic allocation checkpoint; global cap would fail unrelated SQLite/allocator requests first. |

## Scope and reconciliation

This document adds **two ordinary cases** (H01 and H02). The policy-dependent SQLite load candidate (H03) and first-backend configuration checkpoint (H04) remain held. Fixed global `MAX_HISTORY` eviction removes the oldest owned entry.

## Sources reviewed

- `Libft/Modules/ReadLine/readline.cpp`, `readline_utilities.cpp`, `readline_customization.cpp`, `readline_initialize.cpp`, `readline_raw_mode.cpp`, `readline_internal.hpp`, `readline.hpp`.
- Exact registered ReadLine tests across `Libft/Test/Test/test_readline*.cpp`, with history-focused review of `test_readline_history.cpp`, `test_readline_history_load.cpp`, `test_readline_history_save.cpp`, `test_readline_history_search.cpp`, `test_readline_session.cpp`, and `test_readline_raw_mode.cpp`.
- Baseline ledger `Libft/Docs/missing_test_cases/readline.md`.
