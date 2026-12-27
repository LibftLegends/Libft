# ReadLine backend configuration and persistence follow-up

[All 214 accepted cases verified](readline_final_batch.md), including RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07. The original review follows.

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

Native-Windows source-to-body inventory of backend configuration and the history search/load/save seams in `readline_customization.cpp`. This file records bounded deterministic outcomes only. Existing cases in `readline.md` and `readline_history_input_followup.md` are not recounted. No tests, builds, WSL commands, corrupted-file fixtures, or unsafe paths were used.

## Additional bounded cases

| ID | Status | Concrete case | Evidence and constraints |
|---|---|---|---|
| RDL-B01a | MISSING | Call `rl_history_load()` without a configured backend in a fresh child. | Return `FT_ERR_INTERNAL`, prior in-memory history retained and no backend call. |
| RDL-B01b | MISSING | Call `rl_history_save()` without a configured backend in a fresh child. | Return `FT_ERR_INTERNAL` and no backend call. |
| RDL-B01c | MISSING | Call `rl_history_get_backend()` before backend setup in a fresh child. | Return null. Resolves provisional RDL-P04 with process isolation. |
| RDL-B02 | MISSING | First backend configure with native customization mutex allocation denied by the one-shot test flag. | Return `FT_ERR_INTERNAL`, no backend allocation or publication, then retry to select plain-text. Distinct from first key binding RLSF-25. |
| RDL-B03 | MISSING | First plain-text configure with the customization mutex already warmed through a getter. Deny the first ordinary allocation for the path context. | Observe exactly the context allocation failure. Return `FT_ERR_INTERNAL` and getter remains null. Retry in the same child. Resolves RDL-H04. |
| RDL-B04 | MISSING | First plain-text configure with warmed mutex. Allow path context and deny its following path duplication. | Return internal error without installing a backend. The selected candidate differs from the null existing backend, so rollback invokes the candidate shutdown and frees its context. Observe these tracked slots before controller cleanup. Retry normally. |
| RDL-B05 | ALIAS | Switch from plain-text to JSON with a null path. | RDL-M27 owns rejecting a valid backend with null location. Use this cross-backend fixture to assert retained backend and path. |
| RDL-B06 | MISSING | Configure SQLite at an ordinary temporary database path. Let `sqlite3_open` succeed, then report a chosen schema execution failure through a scoped SQLite call wrapper. | Return internal error. Confirm the valid opened candidate is closed, no context allocation follows the failed schema step, and an existing plain-text backend remains usable. Run when SQLite support is present. |
| RDL-B07 | MISSING | Switch from plain-text to SQLite using a valid database and successful schema setup. Fail only the context allocation after observed setup. | Return internal error, close the candidate connection, preserve existing backend/path, and retry successfully. Script one-shot CMA denial at the backend context checkpoint. Run when SQLite support is present. |
| RDL-B08 | MISSING | Deny the warmed customization lock during `rl_history_set_backend` with valid arguments. | Return internal error and preserve existing backend/path. No candidate open or allocation. |
| RDL-B09 | MISSING | Deny the warmed customization lock during `rl_history_get_backend` while a known backend is installed. | Null during the fault, same configured name after clearing it. |
| RDL-B10 | MISSING | Deny the warmed customization lock during `rl_history_set_storage_path` with a different valid path. | Internal error through the wrapper, preserving previous backend and path. |
| RDL-B11 | MISSING | Deny the warmed customization lock while enabling autosave from disabled. | Internal error, still disabled. Verify through a normal subsequent history update and an observed no-write path. |
| RDL-B12 | MISSING | Deny the warmed customization lock during `rl_history_load`. | Internal error, unchanged history, and no backend read/open. |
| RDL-B13 | MISSING | Deny the warmed customization lock during `rl_history_save`. | Internal error, unchanged file contents, and no backend write/open. |
| RDL-B14 | MISSING | Deny the warmed customization lock during `rl_history_notify_updated` with autosave enabled. | No save occurs and the autosave setting remains enabled. A following notification with the hook cleared saves normally. |

## Kept separate from policy-dependent partial loads

| ID | Status | Candidate | Why not counted |
|---|---|---|---|
| RDL-B-P01 | HOLD | Plain load whose `get_next_line` returns null after one or more lines due to a read error; determine return status and retained/partial history. | Loader uses null as EOF, and current ReadLine/System_utils seam does not separate late read error from EOF. Do not synthesize corrupted/truncated file as a read-error fixture. |
| RDL-B-P02 | HOLD | SQLite `sqlite3_step` error after one successful row; specify whether the old history is replaced by a prefix or restored. | Loader clears history after prepare, adopts rows incrementally, then returns internal on a later step failure. Existing successful round-trip does not define partial-load semantics. No fault injection hook is registered at this statement checkpoint. |
| RDL-B-P03 | HOLD | SQLite row-copy allocation failure after successful prepare/step; assert error or omission behavior. | `adv_strdup` returning null is passed to `rl_history_adopt_entry`, which ignores null, and loader may still return success. A global CMA cap can hit unrelated SQLite allocations first; no exact per-row allocation checkpoint exists. |
| RDL-B-P04 | HOLD | Malformed JSON load return/preservation semantics, including JSON parser allocation failure. | `json_read_from_file == nullptr` returns success before history is cleared. Parser failure and malformed input are not distinguished here, and current docs do not specify the policy; this remains RDL-P02 in the baseline. |

## Existing coverage reconciliation

- `test_readline_plain_history_load_does_not_trigger_auto_save` and `test_readline_json_history_load_does_not_trigger_auto_save` prove successful load of ordinary entries including an empty entry, no write caused by load, and later manual update behavior. They do not prove invalid/no-backend status or backend replacement rollback.
- `test_readline_history_respects_auto_save_toggle_and_manual_save` covers plain automatic save enabled/disabled and manual save. `test_readline_plain_history_save_preserves_bytes_with_short_writes` covers short writes, hard write status, and valid retry. Its old-byte check occurs only after retry and does not establish preservation across `O_TRUNC` failure.
- `test_readline_sqlite_history_round_trip_after_failed_reconfigure` covers missing-parent SQLite configure failure, old selected SQLite backend remaining usable for save/load, and round-trip. It does not exercise SQLite open success followed by a selected schema failure.
- `test_readline_history_search_validates_utf8_and_preserves_direction` covers valid forward/backward matches, malformed stored entry/query statuses, not-found, and output index reset. Null query/output and empty query are already enumerated in `readline.md` as RDL-M31–M33.
- Backend name/location guards and replacement-path duplication are already listed as RDL-M24–M29 in `readline.md`. RDL-B05 aliases the existing null-location case and preserves its accounting.
- Existing SQLite load partial-step and row-allocation semantics remain separate from plain/JSON malformed or late-read cases; none should be promoted to a fixed expected result without a contract or targeted seam.

## Sources reviewed

- `Libft/Modules/ReadLine/readline_customization.cpp`, `readline_internal.hpp`, `readline.hpp`.
- Exact registered FT_TEST bodies in `test_readline_history.cpp`, `test_readline_history_load.cpp`, `test_readline_history_save.cpp`, and `test_readline_history_search.cpp`.
- Ledgers `readline.md`, `readline_history_input_followup.md`, `readline_module_review_progress.md`.
- Fault seam declaration and consumer: `PThread/pthread_internal.hpp`, `PThread/pthread_recursive_mutex.cpp`; allocation controls: `CMA/CMA.hpp`.

Count **15 cases**, five lifecycle (RDL-B02/03/04/06/07) and ten ordinary. RDL-P04 and H04 were provisional and contribute no prior stable registrations.
