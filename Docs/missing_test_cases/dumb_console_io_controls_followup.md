# DUMB console, file I/O, and controls follow-up

[DUMB console, controls and files draft registrations](dumb_io_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and actual FT_TEST body inventory for the DUMB public console, file I/O, and controls functions. Reconciled with `dumb.md`, `dumb_cardgame_followup.md`, and the Compatibility terminal/file-I/O/controls ledgers. Existing test files are discovered through the global `Test/Test/*.cpp` graph; `test_dumb_console_read_line.cpp`, `test_dumb_io_file.cpp`, and `test_dumb_controls_mouse_delta.cpp` are the relevant direct bodies. Compatibility ledgers cover native platform adapters and are not counted as coverage for these DUMB wrapper functions. No source, tests, builds, or rollups were changed or run.

## Missing ordinary cases

| ID | Status | One independent test case and assertion | Reconciliation / evidence |
|---|---|---|---|
| DCC-01 | MISSING | `ft_read_line(nullptr, positive_size)` returns `FT_ERR_INVALID_ARGUMENT` without consuming staged input. | Current console bodies test successful owned lines, oversized-line preservation, and EOF, but neither null buffer nor non-consumption on invalid input. The test-local `get_next_line` stub provides a deterministic staged line. |
| DCC-02 | MISSING | `ft_read_line(valid_buffer, 0)` returns `FT_ERR_INVALID_ARGUMENT` without consuming staged input. | Separate explicit size guard in `dumb_console.cpp`; no zero-capacity assertion exists. |
| DCC-03 | MISSING | `ft_print_char('x')` writes exactly `x` to `std::cout`. | None of the console bodies assert print output. Redirect `std::cout` to a local stream buffer and restore it before assertions. |
| DCC-04 | MISSING | `ft_print_string("abc")` writes exactly `abc`, without a newline. | Same direct output fixture; public function's output differs from `ft_print_line`. |
| DCC-05 | MISSING | `ft_print_line("abc")` writes exactly `abc` followed by a newline and flushes once. | Observe both the byte sequence and stream-buffer sync call, then restore the buffer. |
| DCC-06 | COVERED | `ft_read_line` accepts a maximum payload that fits after removing the line terminator, accepts an empty line, rejects an oversized line without changing the existing buffer, then reports EOF. | `test_dumb_console_reads_owned_line_under_allocation_limit` and `test_dumb_console_oversized_line_preserves_output` cover the success, empty, preservation, and EOF outcomes using the source-included reader stub. |
| DCC-07 | MISSING | `ft_read_file(nullptr, &buffer, &size)` returns `FT_ERR_INVALID_ARGUMENT`. | `test_dumb_io_read_file_preserves_binary_and_empty_files` covers success only. Source validates all required pointers before output reset; use sentinels and assert they remain unchanged. |
| DCC-08 | MISSING | `ft_read_file(valid_path, nullptr, &size)` returns `FT_ERR_INVALID_ARGUMENT`. | Separate required output-pointer guard; assert the other sentinel remains unchanged. |
| DCC-09 | MISSING | `ft_read_file(valid_path, &buffer, nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Separate required output-size guard; assert buffer sentinel remains unchanged. |
| DCC-10 | MISSING | `ft_read_file(nonexistent_path, &buffer, &size)` returns the mapped file-not-found status and resets outputs to null/zero. | File read/open error path is not covered by the DUMB test body. Use a unique process-specific absent filename in the registered test directory. Compatibility's `cmp_open` failures are a different lower-level API. |
| DCC-11 | MISSING | `ft_read_file(nonempty_fixture, &buffer, &size)` with the next CMA allocation denied returns `FT_ERR_NO_MEMORY` and outputs remain null/zero. | The file body tests ordinary binary and empty content only. CMA limit is a deterministic seam for the single allocation after size discovery; restore it and remove the fixture. |
| DCC-12 | COVERED | `ft_write_file` writes binary bytes and creates/truncates an empty file; the matching reader preserves embedded NUL and exact size. | `test_dumb_io_read_file_preserves_binary_and_empty_files` checks both nonempty binary and empty-file round trips. |
| DCC-13 | MISSING | `ft_write_file(nullptr, valid_buffer, positive_size)` returns `FT_ERR_INVALID_ARGUMENT`. | No direct invalid-argument assertion for DUMB file writing. |
| DCC-14 | MISSING | `ft_write_file(valid_path, nullptr, positive_size)` returns `FT_ERR_INVALID_ARGUMENT`. | Separate buffer guard; do not infer coverage from compatibility write adapter tests. |
| DCC-15 | MISSING | `ft_write_file(path_in_missing_directory, valid_buffer, positive_size)` returns the mapped open error. | The wrapper's own `fopen("wb")` failure path has no DUMB test; use a unique missing parent path and assert the ordinary mapped not-found result. |
| DCC-16 | HOLD | Check the below-zero guard in `ft_dumb_control_is_down` if the typed input later permits negative values. | The non-fixed enum has nonnegative enumerators. A cast of a negative value would be outside its range. |
| DCC-17 | HOLD | Check the below-zero guard in `ft_dumb_control_was_pressed` if the typed input later permits negative values. | The existing declared count sentinel is the valid boundary fixture tracked in the baseline. |
| DCC-18 | MISSING | Starting with QWERTY, set AZERTY and assert the getter reports AZERTY. | No direct setter/getter test found. Restore the captured initial layout. |
| DCC-19 | HOLD | Check keyboard layout fallback for a value other than the two declared layout values if the typed input is expanded. | Neither an out-of-range cast nor an invalid representation is needed for the current two-value contract. |
| DCC-20 | MISSING | Starting with capture enabled, disable capture and assert the getter reports false. | No direct capture state setter/getter body found. Restore the captured initial flag. |
| DCC-21 | COVERED | Polling updates down/pressed edge state and refreshes mouse delta, including return to zero. | `test_dumb_controls_pressed_tracks_down_transitions`, `test_dumb_controls_mouse_delta_is_refreshed_on_each_poll`, and `...mouse_delta_can_return_to_zero_after_motion` include `dumb_controls.cpp` with deterministic platform-function replacements. |
| DCC-22 | MISSING | Starting with AZERTY, set QWERTY and verify the getter reports QWERTY. | Covers the public branch that assigns QWERTY. Restore the captured initial layout. |
| DCC-23 | MISSING | Starting with capture disabled, enable capture and verify the getter reports true. | Restore the captured initial flag. |
| DCC-24 | MISSING | Load a binary fixture after the stream-size adapter fails once and the seek/tell fallback succeeds. | Observe both fallback seeks and verify the whole file is returned from its beginning. |
| DCC-25 | MISSING | Fail the fallback seek to the end of a successfully opened file. | Observe the stream-size failure first, then one close, `FT_ERR_IO` and null/zero output. |
| DCC-26 | MISSING | Fail the fallback tell query after a successful seek to end. | Assert `FT_ERR_IO`, no rewind or allocation, and one close. |
| DCC-27 | MISSING | Fail the fallback rewind after a successful seek to end and size query. | Assert `FT_ERR_IO`, no allocation, and one close. |
| DCC-28 | MISSING | Return a positive short read after the advertised file size has been validated and the buffer allocated. | Assert `FT_ERR_IO`, null/zero output, released allocation, and one close. |
| DCC-29 | MISSING | Return a positive short write in `ft_write_file` with a nonempty binary fixture. | Assert `FT_ERR_IO` and one close after the short count. The direct wrapper may already have truncated the file. |
| DCC-30 | MISSING | Report a close failure after the full nonempty write succeeds. | Assert `FT_ERR_IO` after observing the write and one real close of the fixture. |
| DCC-31 | MISSING | Report a close failure when creating an empty file. | Assert `FT_ERR_IO`, zero write attempts and a single close. |

## Scope decisions and counts

**Count.** 25 additional ordinary cases, three covered references and three held enum cases. The native file failures use a stream-scoped test fixture analogous to [the WAV loader](dumb_wav_followup.md). The [Compatibility control review](compat_controls.md) owns the lower-level platform polling and capture work.

The [DUMB file wrapper](../../Modules/DUMB/dumb_io.cpp) currently discards the read-side close result. Returning data versus reporting read-only close failure remains a separate contract question. The console wrapper also maps a null underlying reader result directly to EOF. Distinguishing an underlying I/O or allocation error requires a reader result contract and stays open here.
