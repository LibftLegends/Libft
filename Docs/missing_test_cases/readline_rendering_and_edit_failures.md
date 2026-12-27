# ReadLine rendering and edit failure cases

[All 214 accepted cases verified](readline_final_batch.md), including RLR-01 through 29, RDN-01 through 10 and RDL-B06/B07. The original review follows.

The [terminal utility](../../Modules/ReadLine/readline_utilities.cpp), [keypress handlers](../../Modules/ReadLine/readline_handle_keypress.cpp), [completion](../../Modules/ReadLine/readline_tab_completion.cpp), [printable handler](../../Modules/ReadLine/readline_printeble_char.cpp), and [direct refresh](../../Modules/ReadLine/readline_customization.cpp) use the same terminal output primitives. The [existing printable body](../../Test/Test/test_readline_printable_char.cpp) already captures terminal bytes. It checks successful insertion and memory failure before output. The [Compatebility terminal review](compat_terminal_io.md) owns native width queries. The [scripted session fixture](readline_native_session_followup.md) owns input and mode changes.

Use the existing System_utils stdout write hook in an isolated child. Capture writes by descriptor and payload and inject one permanent terminal write failure at the selected emitted fragment. Assert the fixture consumed the selected fault and observe whether any later writes occurred. Script a width of 80, except in wrapped cases. For cursor-reposition cases use a valid line containing text after the logical cursor. For failed edit redraw preserve the already committed edit and logical cursor, and return a non-success status to let the caller decide whether to retry or close the session. A choice fails to redraw after text commit; retain the current match index until redraw succeeds. Clear failures before a history entry is copied should preserve the original line and index. Reset hooks before querying state or performing teardown.

The current rendering functions ignore several negative `pf_printf` results. Treat the cases specifying `FT_ERR_INTERNAL` below as regressions for a corrected output-status path. Continue to separate output failures from input memory/validation errors. The isolated fixture entirely controls output and does not change the user's terminal.

## Terminal writer boundaries

| ID | Call / event | Expected behavior |
|---|---|---|
| RLR-01 | `rl_clear_line_columns(ft_nullptr, 0)`. | `FT_ERR_INVALID_ARGUMENT`, zero output calls. Existing null-prompt direct body calls `rl_clear_line`. |
| RLR-02 | Clear a one-row line at scripted width 80. | At prompt width 2 and text width 3, capture carriage return, one ANSI row erase, then carriage return. |
| RLR-03 | Clear a wrapped line at scripted width 4. | At prompt width 2 and text width 7, capture three ANSI row erases and two cursor-up sequences between the boundary carriage returns. |
| RLR-04 | Fail the initial carriage return in `rl_clear_line_columns`. | Return `FT_ERR_INTERNAL` and do not attempt row erase. |
| RLR-05 | Permit initial carriage return, fail the first row erase. | Return `FT_ERR_INTERNAL` without attempting later rows. |
| RLR-06 | In a wrapped clear, fail first cursor-up after a successful row erase. | Return `FT_ERR_INTERNAL` without advancing to another erase. |
| RLR-07 | Fail final carriage return after successful row clearing. | Return `FT_ERR_INTERNAL`; trace shows all prior erases completed. |
| RLR-08 | Call `rl_clear_line` and fail the delegated first erase write. | Exact internal failure returned by the public helper. |

## Edit and redraw failure

| ID | Call | Output checkpoint and required result |
|---|---|---|
| RLR-09 | `rl_state_refresh_display`. | Clear-stage write fails. Return internal error without printing payload. |
| RLR-10 | `rl_state_refresh_display`. | After clear succeeds, fail prompt/text emission. Return internal error and do not emit cursor reposition. |
| RLR-11 | `rl_state_refresh_display`. | After prompt and text succeed, fail cursor-left emission. Return internal error without changing the editor cursor. |
| RLR-12 | `rl_handle_printable_char`. | Terminal clear fails after ASCII insertion. Return internal error with edit committed. |
| RLR-13 | `rl_handle_printable_char`. | Updated text emission fails after successful clear. Return internal error with edit committed. |
| RLR-14 | `rl_handle_printable_char`. | Cursor reposition fails after successful updated text. Return internal error and retain the correct post-insertion byte cursor. |
| RLR-15 | `rl_handle_backspace`. | Terminal clear fails after deleting the complete prior grapheme. Return internal error with logical deletion committed. |
| RLR-16 | `rl_handle_backspace`. | Updated text emission fails after successful clear. Return internal error with logical deletion committed. |
| RLR-17 | `rl_handle_backspace`. | Cursor reposition fails with text remaining after the logical cursor. Return internal error with deletion and byte cursor retained. |
| RLR-18 | `rl_handle_tab_completion`. | Terminal clear fails after selecting the current candidate. Return internal error, keep committed logical text and leave the match index unchanged. |
| RLR-19 | `rl_handle_tab_completion`. | Completed line emission fails after successful clear. Return internal error without advancing the match index. |
| RLR-20 | `rl_handle_tab_completion`. | Reposition fails after completed text emission. Return internal error without advancing the match index. |
| RLR-21 | Left-arrow dispatch through `rl_handle_escape_sequence`. | Clear-stage failure after moving one grapheme left. Return internal error and preserve new byte cursor. |
| RLR-22 | Right-arrow dispatch through `rl_handle_escape_sequence`. | Clear-stage failure after moving one grapheme right. Return internal error and preserve new byte cursor. |
| RLR-23 | Up-arrow history recall. | Old-line clear fails before copying an older entry. Return internal error and preserve line and index. |
| RLR-24 | Down-arrow beyond newest history entry. | Old-line clear fails before resetting to blank. Return internal error and preserve line and index. |
| RLR-25 | Down-arrow toward a newer saved history entry. | Old-line clear fails before copying the newer entry. Return internal error and preserve line and index. |
| RLR-26 | Invoke reverse history search and fail the initial redraw clear stage. | Return internal error, original line and byte cursor unchanged, snapshot freed and no input consumed. |

## Preserve the old row count during shrinking redraw

Use scripted width 4 and prompt `> `. The old line occupies seven display columns and leaves three terminal rows to erase. The new logical line occupies just five columns, so recomputing erase extent from the new line would erase only two terminal rows. Assert three ANSI row erases before drawing, then assert correct new text, cursor and metrics. The source currently updates metrics before erasing.

| ID | Public route and exact fixture | Expected output and state |
|---|---|---|
| RLR-27 | Refresh a changed buffer of five ASCII letters with previously drawn width seven. | Erase all three old rows and publish the five-column metric. |
| RLR-28 | Backspace a two-column grapheme at the end of five ASCII letters. | Erase all three old rows and leave the five ASCII letters, with cursor at byte 5. |
| RLR-29 | Cycle from a seven-letter completion to a three-letter candidate using live cached candidates and unchanged word start. | Erase all three old rows even though completed width is now three. Keep the new candidate text, cursor and cycling state. |

Count **29 ordinary cases**.
