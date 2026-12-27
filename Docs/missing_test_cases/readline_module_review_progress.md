# ReadLine broader review progress

[All 214 accepted cases verified](readline_final_batch.md), including RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07. The original review follows.

[State, registry and history results](readline_state_batch.md) record 102 additional verified cases and the RDL-K07 correction. The original audit follows.

[Scripted input results](readline_script_batch.md) cover RDU-04 through 11, RDU-21 through 27, RDN-11 through 14, RLEF-01 through 26 and four existing fixture repairs.

[26 Unicode helper cases verified](readline_unicode_batch.md) on Windows and Linux. The original audit is retained below.

The broader source and registered-test review is complete for the families in the [build manifest](../../mk/modules/ReadLine.mk). The [public API baseline](readline.md) and follow-ups record test implementation work, existing fixture corrections and unresolved source or contract decisions.

| Family | Evidence and remaining review |
|---|---|
| Session, initialization, raw mode and state mutex | [Native session follow-up](readline_native_session_followup.md) covers fresh and retained ownership, activation failure, mode restoration and direct reads. [State and registry faults](readline_state_and_registry_faults.md) covers additional entry points and the direct state utilities. The Compatebility terminal adapter keeps its own cases. |
| Editing and keybindings | [Editing and keybinding](readline_keybinding_followup.md), [event and recall failures](readline_event_and_recall_failures.md), and [rendering](readline_rendering_and_edit_failures.md) cover dispatch, resize, redraw stages and resource ownership. |
| History and backend settings | [History and input](readline_history_input_followup.md) and [backend settings](readline_backend_remaining_followup.md) cover eviction, isolated initial backend state and allocation/setup failure. |
| Suggestions and completion | [Ranking and cycling](readline_completion_ranking_followup.md), [registry acquisition](readline_state_and_registry_faults.md), [event checkpoints](readline_event_and_recall_failures.md), and the [baseline](readline.md) cover rank, provider arguments, callback failure and capacity. |
| Terminal width and UTF-8 helpers | [Adapter width cases](compat_terminal_io.md) retain their accounting. [Unicode navigation](readline_unicode_navigation_followup.md) covers width ranges, byte/column movement and valid UTF-8 session input. |

The first checkpoint added **24 cases**, including **10 lifecycle**, and one existing-body correction. The final pass adds **149 cases**, including **11 lifecycle**, and four existing-body corrections, for **214 accepted ReadLine cases**.

| Follow-up | Implementation boundary |
|---|---|
| Terminal rendering and input | Propagate write failures, clear the previously drawn extent, and preserve valid multi-byte input across the session and editing handlers. [Rendering](readline_rendering_and_edit_failures.md) [Unicode input](readline_unicode_navigation_followup.md) |
| Registry and candidate ownership | Synchronize singleton initialization and keep candidate lifetimes coherent across lookup, use, replacement and teardown. Roll back candidates when a provider fails after partial registration. [Registry review](readline_state_and_registry_faults.md) |
| History and session contracts | Decide partial backend-load behavior, status for a dropped candidate row, encoding policy for malformed typed bytes, and raw-mode ownership for nested sessions. Reverse search should restore draft and index together on cancellation or failure and support the documented repeated Ctrl-R behavior. [Backends](readline_backend_remaining_followup.md) [Native session](readline_native_session_followup.md) [Recall](readline_event_and_recall_failures.md) |
| Test fixtures | Repair registered raw-storage overwrites, use isolated globals for registry and history cases, and verify exact native mode and terminal call order on Windows. [Fixture repairs](readline_event_and_recall_failures.md) [Native session](readline_native_session_followup.md) |
