# File stdio and descriptor failure follow-up

[Verified File cases and current results](file_implementation_batch.md) are recorded separately from this audit.

This static review covers [stdio ownership and descriptor writes](../../Modules/File/file_read_write.cpp) and the [direct stdio tests](../../Test/Test/test_file_io.cpp). It accepts 19 missing tests, including two lifecycle cases, and specifies four existing-body corrections. Seven accepted cases keep IDs from the [prior stdio inventory](file_stdio_path_helpers.md).

## Stdio read and output ownership

Use an ordinary temporary regular file and a scoped test seam around the designated stdio calls. Record each operation on the same live stream and its result, and close the real stream exactly once. Use real success calls before the fault except where a short read is the fixture. The descriptor hooks in System_utils do not intercept these operations.

| ID | Independent fixture and required outcome |
|---|---|
| FIO-06 | Fail the first seek to `SEEK_END`. Require `FT_ERR_IO`, no tell, rewind, or payload read, one close, and unchanged caller output. |
| FIO-07 | Allow the end seek, then fail `ftell`. Require `FT_ERR_IO`, no rewind or payload read, one close, and unchanged caller output. |
| FIO-08 | Allow end seek and tell, then fail the rewind to `SEEK_SET`. Require `FT_ERR_IO` before buffer allocation or payload read, one close, and unchanged output. |
| FIO-09 | Report a valid nonzero size during seek/tell, then make the payload read return a shorter prefix at EOF. Require `FT_ERR_IO`, no output replacement, one close, and release of the temporary read buffer. |
| FIO-10 | Read the entire payload successfully, then have the scoped close fixture close the real stream and report a close failure. Require `FT_ERR_IO`, retained output and release of the temporary buffer. This asserts wrapper handling of the observed status. |
| FSI-04 | Let reading and close succeed, then fail the recursive lock used to adopt the new buffer into an already initialized output string. Require the exact injected lock error, unchanged original pointer and contents, and release of the temporary buffer. Observe which mutex was targeted and clear the fault before checking output. |
| FSI-05 | Read a nonempty file into a fresh output string without previously calling its `initialize()`. Require successful initialization, exact owned contents and a trailing terminator. The current successful bodies start with initialized strings. |
| FSI-06 | Read a nonempty file into a previously destroyed output string. Require successful reinitialization and exact owned contents. The existing successful bodies do not exercise this receiver-state transition. |
| FSI-07 | First deny the temporary read buffer's allocation, then report a close error after the real close. Require `FT_ERR_NO_MEMORY` from allocation, unchanged caller output and both recorded failures in order. This isolates precedence with distinguishable status values. |
| FSI-12 | Allow seek and size detection, then return a read error with zero payload bytes. Verify the stdio fixture distinguishes a read error from EOF, and require `FT_ERR_IO`, one close, released temporary buffer and unchanged output. |

For FSI-04, track the specific output mutex or disable unrelated instrumentation that would acquire another mutex before adoption. Verify the temporary buffer is gone before ending the allocation fixture. The compatibility CRT may differ in its size-one `fgets` behavior, so the existing wrapper test inventory still needs a portable decision for that boundary.

## Stdio writes

| ID | Independent fixture and required outcome |
|---|---|
| FIO-18 | Report zero progress on the first write for a nonempty payload. Require `FT_ERR_IO`, exactly one write attempt and a closed stream. |
| FIO-19 | Write the entire payload, then report a close failure after closing the real stream. Require the `ft_fclose` failure result to be propagated. |
| FSI-01 | Complete only a positive prefix on the first write, then complete the remainder. Require the next request to start at the correct payload offset and the resulting file to contain each byte exactly once. |
| FSI-02 | Complete a positive prefix, then report zero progress. Require `FT_ERR_IO`, no further write attempt, one close and evidence of only the prefix on disk. This non-atomic wrapper can leave bytes already written. |
| FSI-03 | Report a write error through zero progress, then report a different close error at the scoped boundary. Require the write error as the final result and exactly one close attempt. |

## Descriptor writes

`file_write_all_to_descriptor` borrows the descriptor and calls `cmp_write` directly. Its negative-descriptor, null-data and zero-size cases are already accepted as FAPI-M05/M06/M25. Use a scoped compatibility write observer for short-progress sequences, without changing who owns the descriptor.

| ID | Independent fixture and required outcome |
|---|---|
| FSI-08 | Return positive partial progress at the first compatibility write, then complete the rest. Assert exact data pointer offsets, remaining lengths, and final file payload. Verify the caller can still use and close the descriptor. |
| FSI-09 | Have the compatibility operation return success with zero bytes written. Require `FT_ERR_IO` after that single attempt and unchanged contents. |
| FSI-10 | Write a nonempty payload through a still-live read-only descriptor in a native fixture. Require the exact error returned by the compatibility mapper, unchanged file contents, and a descriptor that remains valid until the caller closes it. This checks native error propagation through File's borrowed-descriptor wrapper. |
| FSI-11 | Return positive progress for a prefix, then an exact compatibility write error on the remainder. Require the error, two observed calls with the correct offsets, no spurious extra write, and a descriptor still owned by the caller. |

## Existing-body corrections

| Existing body | Evidence to add |
|---|---|
| `test_file_fclose_failure_sets_errno` | Replace the fixture that closes the descriptor underneath the live FILE. Use a scoped close fixture that observes exactly one close and synthesizes its failure status after releasing the real stream. Verify the EOF result. Assert errno only if the underlying call's contract supplies it. |
| `test_file_fgets_stream_error_sets_errno` | Use a live read-error fixture with an observable stdio error condition and release the stream on every exit. The current body checks null and returns without closing the FILE. |
| `test_file_fopen_invalid_mode_sets_errno` | Record the platform's invalid-mode result through a scoped CRT fixture. The body clears errno but never asserts it. If the Windows runtime invokes its invalid-parameter handler, restore the original handler after the call. |
| `test_file_fgets_edge_cases` | Split truncation, null destination, zero size and null stream into independently runnable registrations. For argument rejection, assert retained sentinel bytes or file position wherever the argument allows that observation. |

This review covers wrapper status handling. A controlled close error proves propagation through the specified wrapper, with native close-error mapping tracked in Compatebility. Atomic file staging has its own inventory and count.
