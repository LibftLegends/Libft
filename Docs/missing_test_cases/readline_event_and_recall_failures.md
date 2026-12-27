# ReadLine escape, history recall and completion checkpoints

[Scripted input results](readline_script_batch.md) cover RDU-04 through 11, RDU-21 through 27, RDN-11 through 14, RLEF-01 through 26 and four existing fixture repairs.

The [keypress handlers](../../Modules/ReadLine/readline_handle_keypress.cpp), [completion dispatcher](../../Modules/ReadLine/readline_tab_completion.cpp), [registered history tests](../../Test/Test/test_readline_history.cpp), and [completion tests](../../Test/Test/test_readline_completion.cpp) anchor this inventory. Use the [isolated read fixture](readline_native_session_followup.md) and [write capture](readline_rendering_and_edit_failures.md). Build state and history/candidate entries before injection, clean up only test-owned entries, and inspect live allocation slots before ending the controller.

## Escape reader and dispatch failure

Use an initialized two-byte output with distinct sentinel bytes. Each direct test targets a single read pattern. The state-handler cases supply valid editing state and track precise read requests.

| ID | Input to the target | Exact result |
|---|---|---|
| RLEF-01 | Direct `rl_read_escape_sequence`, both bytes returned in one request. | Success and exact two-byte suffix. The only request length is two. |
| RLEF-02 | Direct reader with one byte returned per request. | Success and exact two-byte suffix, request lengths two then one. |
| RLEF-03 | Direct reader, EOF on its first request. | `FT_ERR_INTERNAL` and both output sentinels unchanged. |
| RLEF-04 | Direct reader, one byte then EOF. | `FT_ERR_INTERNAL`; consumed first byte remains and second sentinel unchanged. |
| RLEF-05 | Direct reader, permanent read error before any byte. | `FT_ERR_INTERNAL` and both sentinels unchanged. |
| RLEF-06 | Direct reader, one byte then permanent read error. | `FT_ERR_INTERNAL`; consumed first byte remains and second sentinel unchanged. |
| RLEF-07 | `rl_handle_escape_sequence` with active completion, one consumed bracket and then EOF. | Return `FT_ERR_INTERNAL`, preserve line/cursor/history, release the lock, and clear the completion state and candidates as the handler does before reading. |
| RLEF-08 | Same dispatch through an injected permanent read error before any suffix byte. | Return `FT_ERR_INTERNAL` and the same cleanup assertions. No second read or alternate handler. |

## History recall and reverse search

For recall allocation cases, use a small heap buffer containing a distinct draft and a known valid history entry of 24 bytes. Allocate everything in advance. Arm the next realloc for this state's buffer. Observe the actual request and no pointer or text publication. A successful retry must display the intended entry and set its index. Reverse search snapshots the original short line first, so permit its duplication allocation and reject only the later resize.

| ID | Call / event | Expected result |
|---|---|---|
| RLEF-09 | Script up-arrow selecting a longer entry whose recall cannot grow the buffer. | Exact resize error, original buffer pointer, bytes, cursor and history index intact. |
| RLEF-10 | Script down-arrow selecting a longer saved entry from an older entry. Deny its resize. | Exact resize error with old index and line intact. Distinct from down-arrow clearing the live draft. |
| RLEF-11 | Reverse search finds a longer entry. Allow saved-draft allocation, deny matched-line resize. | Return resize error, original text, cursor and index preserved, temporary snapshot freed. |
| RLEF-12 | Direct reverse search with null state and valid prompt. | `FT_ERR_INVALID_ARGUMENT` and no input or allocation. |
| RLEF-13 | Direct reverse search with valid state and null prompt. | `FT_ERR_INVALID_ARGUMENT`; state and ownership unchanged. |
| RLEF-14 | Direct reverse search with a live state, active completion and snapshot duplication denied. | `FT_ERR_NO_MEMORY` before input or resetting completion. Preserve line, cursor, mode and existing candidates. |
| RLEF-15 | Reverse search permits snapshot allocation, then sees EOF before any query. | Return internal error, original draft and cursor unchanged, snapshot freed. |
| RLEF-16 | Reverse search applies a matched line, then a scripted permanent read error occurs. | Return internal error and restore original draft, byte cursor and prior history index. Currently the final index publication can keep the matched index after draft rollback. |
| RLEF-17 | Reverse search applies a matched line, then the Escape key is read. | Return success with original draft, byte cursor and prior history index restored, and release snapshot. |
| RLEF-18 | Reverse search applies a matched line, then Ctrl-G is read. | Same cancellation state through the independent cancel key value. |
| RLEF-19 | Reverse search matches after typing one character, then deletes that query character with Backspace, followed by Enter. | Restore original text, cursor and history index. Returning to the original draft must clear the match state. |
| RLEF-20 | Seed `alpha first`, `other`, `alpha last`. Invoke reverse search and script `a`, Ctrl-R and Enter. | Accept `alpha first`, with its index and cursor. The [README](../../Modules/ReadLine/README.md) describes stepping through earlier matches; the current reverse-search loop has no Ctrl-R continuation branch. |

## Completion front door and ranking failures

| ID | Call / event | Expected result |
|---|---|---|
| RLEF-21 | Direct tab handler with null state and valid prompt. | `FT_ERR_INVALID_ARGUMENT`, no provider or output. |
| RLEF-22 | Direct tab handler with valid state and null prompt. | `FT_ERR_INVALID_ARGUMENT`, preserve editing state. |
| RLEF-23 | Press Tab with cursor just after a space and no active completion. | Return success before preparing candidates; existing line and cursor unchanged, provider not invoked. |
| RLEF-24 | Press Tab with prefix `z`, only candidate `abc`, no active provider. | Success and one bell with no match published, text/cursor unchanged. |
| RLEF-25 | Let the tab handler prepare the candidate list, then fail the customization mutex acquisition on its first dynamic-count lookup. | Internal error before any line edit, index or completion mode publication. Discard old staging references according to their existing lifetimes. |
| RLEF-26 | Seed MAX_SUGGESTIONS distinct matching static candidates, and have the provider supply one extra matching dynamic candidate. | Return `FT_ERR_INTERNAL` at the merged match limit, existing line unchanged, no partially ranked result published. Clear registry entries and candidate ownership on fixture exit. |

## Existing-body fixture repairs

Four bodies overwrite a constructed `readline_state_t` with `ft_bzero`, including its nested `ft_file` owner. Use normal construction and explicit assignment of needed fields in `test_readline_state_insert_and_delete_text` (RLS-R01), `test_readline_tab_completion_supports_fuzzy_matches` (RLS-R02), `test_readline_custom_key_bindings_dispatch` (RLS-R03), and `test_readline_reverse_history_search_dispatches_ctrl_r_binding` (RLS-R04). The fuzzy completion body also takes a pointer-only backup of the static registry before clearing it. Preserve an owned snapshot or isolate that test in a child before restoring it. These are four existing-body corrections.

Count **26 ordinary cases**.
