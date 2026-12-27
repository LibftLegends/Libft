# ReadLine Unicode navigation follow-up inventory

[Scripted input results](readline_script_batch.md) cover RDU-04 through 11, RDU-21 through 27, RDN-11 through 14, RLEF-01 through 26 and four existing fixture repairs.

[26 Unicode helper cases verified](readline_unicode_batch.md) on Windows and Linux. The original audit is retained below.

Native-Windows static review of `readline_utf8.cpp` and `readline_handle_keypress.cpp` against the registered ReadLine `FT_TEST` bodies and existing ReadLine ledgers. No source or test files were changed, and no builds or tests were run. Event-path cases below should use the existing planned RDN scripted read fixture from `readline_native_session_followup.md`; do not depend on a real console or pipe bytes into an unsafe path.

## Distinct bounded cases

| ID | Status | One-test outcome and fixture | Evidence / boundary |
|---|---|---|---|
| RDU-01 | MISSING | Width of A, U+1100 Hangul choseong kiyeok, B is four columns. | Exercises the Hangul jamo range. Existing U+4E2D body covers the separate CJK range. |
| RDU-02 | MISSING | Width of A, U+1F600 grinning face, B is four columns. | Exercises the supplementary U+1F300–U+1F64F range. |
| RDU-03 | MISSING | Width of A, U+0085, B is two columns. | Valid UTF-8 reaches the decoded C1 control branch. The existing mixed line covers ASCII tab and DEL. |
| RDU-04 | MISSING | With line `"Ae\xCC\x81Z"`, cursor at byte 4, scripted escape bytes `[` then `D`, `rl_handle_escape_sequence` succeeds and leaves cursor at byte 1 (before the complete `e + U+0301` cluster). | Helper tests establish cluster boundaries; no body dispatches left-arrow through the event handler. Use the RDN one-byte read shim and assert final state only. |
| RDU-05 | MISSING | Same line, cursor at byte 1, scripted `[` then `C`: success and cursor becomes byte 4. | Distinct right-arrow integration branch; do not infer from direct `rl_utf8_find_next_grapheme` coverage. |
| RDU-06 | MISSING | With A, U+4E2D, B, cursor at byte 4, script one left arrow. | Cursor moves to byte 1 and display column 1. This covers two-column CJK cursor movement and the cursor byte/column distinction. |
| RDU-07 | MISSING | With history `old`, `new`, buffer `new`, cursor 3 and history index at the newest entry, script one down arrow. | Buffer becomes empty, position 0, and history index becomes `history_count`. |
| RDU-08 | MISSING | With two entries and `history_index == 0`, script up. Success leaves buffer, position, and index unchanged. | Explicit oldest-entry boundary no-op in `rl_handle_up_arrow`; existing recall only tests a successful up transition. |
| RDU-09 | MISSING | With two entries and `history_index == history_count`, script down. Success leaves an already-empty buffer, position 0 and index unchanged. | Explicit down boundary no-op after returning to the empty draft slot; distinct from RDU-07's actual transition from last entry to draft. |
| RDU-10 | MISSING | With completion mode active and scripted unknown escape `[`, `?`, handler succeeds, resets completion mode and leaves buffer/cursor/history unchanged. | Escape path resets completion before decoding; unknown CSI direction returns success without arrow action. Use scripted reads; assert mode reset and edit state. |
| RDU-11 | MISSING | With A, U+4E2D, B, cursor at byte 1, script one right arrow. | Cursor moves to byte 4 and display column 3. |
| RDU-12 | MISSING | Measure A, U+2329, B. | Four columns, special angle bracket width. |
| RDU-13 | MISSING | Measure A, U+AC00, B. | Four columns, Hangul syllable range. |
| RDU-14 | MISSING | Measure A, U+F900, B. | Four columns, CJK compatibility range. |
| RDU-15 | MISSING | Measure A, U+FE10, B. | Four columns, vertical punctuation range. |
| RDU-16 | MISSING | Measure A, U+FE30, B. | Four columns, compatibility presentation range. |
| RDU-17 | MISSING | Measure A, U+FF10, B. | Four columns, fullwidth forms range. |
| RDU-18 | MISSING | Measure A, U+FFE0, B. | Four columns, fullwidth symbol range. |
| RDU-19 | MISSING | Measure A, U+1F9D0, B. | Four columns, supplemental symbol and pictograph range. |
| RDU-20 | MISSING | Measure A, U+20000, B. | Four columns, CJK supplementary range. |
| RDU-21 | MISSING | Script left arrow at byte zero of a nonempty line. | Success and byte cursor/display column stay zero. No redraw. |
| RDU-22 | MISSING | Script right arrow at the end of a nonempty line. | Success and byte cursor/display column stay at end. No redraw. |
| RDU-23 | MISSING | Script a two-byte escape suffix with first byte different from `[` and no active completion. | Return success without arrow dispatch or redraw. Preserve text and cursor. |
| RDU-24 | MISSING | Script down arrow with an older history entry already selected and a newer saved entry available. | Copy the newer entry, update index and cursor, and render it. Distinct from advancing to the empty live line. |
| RDU-25 | MISSING | Script UTF-8 for U+00E9 followed by Enter at the `rl_readline` session boundary. | Return owned UTF-8 text with both bytes intact. Direct printable-handler tests pass both bytes separately. The current session dispatch ignores bytes outside ASCII. |
| RDU-26 | MISSING | Script UTF-8 for U+4E2D followed by Enter in a separate session. | Return the intact three-byte scalar, and record its two displayed columns. |
| RDU-27 | MISSING | Script e followed by UTF-8 for U+0301, then Backspace, then Enter. | Trace the complete combining cluster in the input redraw before Backspace. Accepted line is then empty after deleting that cluster. An empty line alone would also pass if the session ignored the combining mark. |
| RDU-28 | MISSING | Compute columns with null input and non-null output. | `FT_ERR_INTERNAL`, width sentinel unchanged. |
| RDU-29 | MISSING | Compute columns with a valid input string and null output. | `FT_ERR_INTERNAL`. |
| RDU-30 | MISSING | Update metrics on a null state. | `FT_ERR_INTERNAL` before buffer access. |
| RDU-31 | MISSING | Update metrics on a constructed state with no buffer. | `FT_ERR_INTERNAL`, preserve seeded metrics. |
| RDU-32 | MISSING | Find previous grapheme with null input buffer. | `FT_ERR_INTERNAL`, all outputs unchanged. |
| RDU-33 | MISSING | Find previous grapheme with null start-byte output. | `FT_ERR_INTERNAL`, other outputs unchanged. |
| RDU-34 | MISSING | Find previous grapheme with null end-byte output. | `FT_ERR_INTERNAL`, other outputs unchanged. |
| RDU-35 | MISSING | Find previous grapheme with null width output. | `FT_ERR_INTERNAL`, byte outputs unchanged. |
| RDU-36 | MISSING | Find next grapheme with null input buffer. | `FT_ERR_INTERNAL`, all outputs unchanged. |
| RDU-37 | MISSING | Find next grapheme with null start-byte output. | `FT_ERR_INTERNAL`, other outputs unchanged. |
| RDU-38 | MISSING | Find next grapheme with null end-byte output. | `FT_ERR_INTERNAL`, other outputs unchanged. |
| RDU-39 | MISSING | Find next grapheme with null width output. | `FT_ERR_INTERNAL`, byte outputs unchanged. |
| RDU-40 | MISSING | Find previous grapheme at byte zero of a nonempty line. | `FT_ERR_NOT_FOUND`, all outputs unchanged. |
| RDU-41 | MISSING | Find next grapheme at byte -1 in ASCII text `a`. | Clamp to start and return byte interval [0,1] and width 1. |

## Existing-body reconciliation

- `test_readline_utf8_measures_cursor_and_full_line_together` exercises cursor offsets through ASCII, `e` plus combining acute, one CJK scalar, tab, DEL and an invalid byte; it checks aggregate width 6 and clamping. This is not a standalone control-width assertion, nor does it test supplementary emoji or fullwidth-space width.
- `test_readline_utf8_navigation_preserves_combining_and_invalid_byte_boundaries` checks next/previous helper offsets around a combining sequence and malformed byte. `test_readline_utf8_cursor_skips_ascii_prefix_without_crossing_combining_marks` checks ASCII/tab traversal, malformed leading byte, cluster offsets and cursor clamping. Neither invokes arrow key dispatch.
- `test_readline_utf8_backspace_removes_grapheme` checks deletion and cursor result through backspace. It does not cover left/right movement.
- `test_readline_history_recall_resizes_buffer` scripts only the up-arrow sequence and checks successful recall plus buffer growth. It does not assert history index boundaries or down-arrow draft clearing.
- Reverse-search Ctrl-R dispatch is its own custom binding path; it does not cover CSI arrow decoding.

## Fixture and contract notes

For event cases, use the [RDN scripted read fixture](readline_native_session_followup.md) at the file-read adapter. Assert requested lengths separately for one-byte key input and two-byte escape reads. Invoke arrow cases with a valid state and prompt. Preserve and restore every history pointer/count touched by the fixtures. When spelling byte literals in C++, split adjacent literals before appending hexadecimal text to a `\x` escape. Typed Unicode fixtures scope ordinary valid encoded input. Win32 console encoding selection and malformed input policy remain separate.

The width function sums code-point widths within a grapheme. The recommendations above intentionally use single code points and a combining sequence where the expected behavior is established. They do not assert terminal-dependent width for emoji ZWJ or variation-selector sequences.

## Sources reviewed

- `Libft/Modules/ReadLine/readline_utf8.cpp`, `readline_handle_keypress.cpp`, and `readline_internal.hpp`.
- Exact registered bodies in `test_readline_utf8.cpp`, `test_readline.cpp`, `test_readline_history.cpp`, and `test_readline_session.cpp`; registration-name census across all `test_readline*.cpp` files.
- `readline.md`, `readline_keybinding_followup.md`, `readline_history_input_followup.md`, and `readline_native_session_followup.md`.

Count **41 ordinary cases**.
