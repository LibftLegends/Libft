# Compression stream source and test review

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

Reviewed [stream implementation](../../Modules/Compression/Compression_stream.cpp), [stream tests](../../Test/Test/test_compression_stream.cpp), [stream hooks](../../Modules/Compression/compression_stream_test_hooks.hpp), and the [System_utils write hook](../../Modules/System_utils/System_utils_file_io.cpp). Use small valid inputs, record the exact selected stage, and restore hooks before assertions or unrelated I/O. Run process-global hook cases in isolation. For inflate input, use a small zlib stream without the four-byte Libft buffer header. Verify the stream leaves caller-owned descriptors open. Use allocation tracking around the stream call for owned buffer cleanup.

## Stream operations

| ID | Independent test and oracle |
|---|---|
| CSF-01 | Deflate with a valid input descriptor and negative output descriptor rejects before any input read or allocation. The current two-negative-descriptor body reaches only the input predicate. |
| CSF-02 | Inflate with a valid input descriptor and negative output descriptor rejects before allocations. The current two-negative-descriptor body reaches only the input predicate. |
| CSF-03 | Deflate read hook returns negative on a real input descriptor. Confirm one hook call, no process call, failure, and both buffers released. The current test supplies a pipe's write end to the native read; keep its distinct native integration coverage. |
| CSF-04 | Inject `Z_NEED_DICT` at the inflate process hook after successful initialization with valid input. Require failure, one process call, and no output. |
| CSF-05 | Inject `Z_MEM_ERROR` at the inflate process hook after successful initialization. The existing `Z_MEM_ERROR` fixture targets init; verify process reach, no output, and cleanup here. |
| CSF-06 | Inject `Z_VERSION_ERROR` at the inflate process hook after successful initialization. Require failure and verify the exact hook fired. |
| CSF-07 | Deflate with one successful short native write, then normal writes. Use the existing `su_set_write_syscall_hook`; record the remainder size and first byte offset. Collect accepted bytes and independently decode them to the original input. |
| CSF-08 | Inflate with one successful short native write. Capture the prefix and subsequent suffix; require the full original bytes without duplication or loss. |
| CSF-09 | Deflate after one native write interruption. Hook returns `-1` with `EINTR` first, then accepts the same buffer and count. Require success and decode the captured output. This observes the composed `su_write` and stream contract. |
| CSF-10 | Inflate after one native write interruption. Confirm the same buffer region is retried and output is emitted once. |
| CSF-11 | Deflate when the native write hook returns zero for a positive request. Require failure and no successful output event. Existing stream write failure uses a read-only pipe endpoint; it does not select zero progress. |
| CSF-12 | Inflate when the native write hook returns zero for a positive request. Require failure and no successful output event. |
| CSF-13 | Deflate when a succeeding partial native write is followed by a hard write error. Verify exact committed prefix and failure on the remaining request; no success or ownership transfer. |
| CSF-14 | Inflate when a succeeding partial native write is followed by a hard write error. Verify only the committed prefix of the expected payload and stream failure. |
| CSF-15 | Explicit options snapshot fails before deflate allocation. Initialize options and enable safety, inject the recursive-lock failure, and require status 1 before the deflate-init hook is reached. |
| CSF-16 | Explicit options snapshot fails before inflate allocation. Initialize options and enable safety, inject the recursive-lock failure, and require status 1 before the inflate-init hook is reached. |
| CSF-17 | Deflate progress callback fails only on its first positive written-byte count. Require confirmed output commit, failure, and cleanup. CMP-OM18 selects the earlier read-progress event with written count zero. |
| CSF-18 | Inflate progress callback fails only on its first positive written-byte count. Require confirmed output commit, failure, and cleanup. CMP-OM20 selects the earlier read-progress event. |
| CSF-19 | Deflate cancel callback requests cancellation once bytes were read and before the first codec call. Require zero written bytes and no codec process-hook call. CMP-OM19 selects cancellation before input read. |
| CSF-20 | Inflate cancel callback requests cancellation once bytes were read and before the first codec call. Require zero written bytes and no codec process-hook call. CMP-OM21 selects cancellation before input read. |
| CSF-21 | Deflate cancel callback requests cancellation once written bytes are positive. Require failure and compare committed bytes with the callback's written total. |
| CSF-22 | Inflate cancel callback requests cancellation once written bytes are positive. Require failure and compare committed bytes with the callback's written total. |

For short-write/error cases the test hook must either capture accepted fixture bytes or write those bytes to the selected descriptor. A fabricated success count with no output cannot prove preservation. Set `errno = EIO` for the hard-error arm and check the recorded call sequence. The write syscall hook observes retries inside `su_write`, so it cannot prove the outer Compression loop retried directly. The outer loop currently consults ambient `errno` after the wrapper's failure, even though `su_write` already owns retry policy. Review that error boundary during implementation using the typed System_utils result. Progress and cancel cases must establish their preceding call sequence so an earlier failure cannot make the final status assertion pass.

## Existing fixture corrections

- CSF-S01 updates the compress invalid-descriptor body to pass a valid output descriptor with a negative input descriptor. CSF-01 separately tests the negative output arm.
- CSF-S02 makes the equivalent inflate input-guard correction in its own existing body. CSF-02 covers negative output.
- The legacy CMP-MS02 note describes the current test as an injected read failure. Correct that evidence to a native failure and keep its existing retry task. CSF-03 is the independent scoped hook test.

**Count.** 22 ordinary cases and two existing-body corrections.
