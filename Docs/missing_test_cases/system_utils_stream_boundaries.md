# System_utils descriptor stream cases

[Verified cases and platform coverage](system_utils_implementation_batch.md#descriptor-streams-and-resource-tracers) are recorded separately from this original audit.

Reviewed the [System_utils contract](../../Modules/System_utils/README.md), [stream implementation](../../Modules/System_utils/System_utils_file_stream.cpp), [native descriptor implementation](../../Modules/Compatebility/Compatebility_file_io.cpp), and the actual bodies in [stream tests](../../Test/Test/test_system_utils_file_stream.cpp), [additional tests](../../Test/Test/test_system_utils_additional_coverage.cpp), and [file utility tests](../../Test/Test/test_system_utils_file_utils.cpp). Each ID denotes one test registration. Current bodies cover ordinary open/read/write/close, negative descriptor close, null and size-zero guards, open allocation and mutex creation failures, and large seeks on the Windows CRT descriptor path.

Use unique temporary files. Marked-closed cases use a still-allocated wrapper. Restore its flag before final cleanup. For operations that destroy the stream on unexpected success, check the return before touching the pointer again. Lock-error cases require an actual stream mutex and the test-only `pt_mutex_lock_override_error_code` set to `FT_ERR_SYS_MUTEX_LOCK_FAILED`. Restore hooks before assertions or cleanup.

## State and ownership

| Case | Action | Fixture and assertion |
| --- | --- | --- |
| SFS-L01 | Native invalid-descriptor close failure | Open a real stream, close its descriptor independently, then call su_fclose without an intervening open. Expect -1, closed false and the nonnegative descriptor number retained. Follow the isolated cleanup below. |
| SFS-L02 | Close on live wrapper marked closed | Set closed true before calling. It returns -1 and leaves the descriptor and mutex intact. |
| SFS-L03 | Read on live wrapper marked closed | Returns zero, preserving a sentinel buffer and the previously recorded offset. |
| SFS-L04 | Write on live wrapper marked closed | Returns zero, preserving the offset and bytes of the writable file. |
| SFS-L05 | Seek on live wrapper marked closed | A valid different SEEK_SET position returns -1 and preserves the original offset. |
| SFS-L06 | Tell on live wrapper marked closed | Returns -1 for a real descriptor. After restoring the flag it reports the original offset. |
| SFS-L07 | Close on mutex lock failure | With an opened stream and injected pt_mutex lock error, returns -1 and keeps the original descriptor usable. Restore the hook and close normally. |
| SFS-L08 | Prepare safety twice | Second call returns zero and preserves the exact mutex pointer. |
| SFS-L09 | Teardown with no mutex | A real su_file fixture keeps its null mutex, descriptor and closed flag. |

## Locking and validation

| Case | Action | Fixture and assertion |
| --- | --- | --- |
| SFS-M01 | Read on mutex lock failure | Returns zero and preserves the sentinel buffer and readable file offset. |
| SFS-M02 | Write on mutex lock failure | Returns zero and preserves the offset and bytes of the writable file. |
| SFS-M03 | Seek on mutex lock failure | Returns -1 and preserves the original offset. |
| SFS-M04 | Tell on mutex lock failure | Returns -1. After removing the override, the original offset is still reported. |
| SFS-M05 | Direct lock on mutex lock failure | Returns -1 and clears the previously true acquired flag. Restore the override and verify the mutex can be acquired. |
| SFS-M06 | Lock with null stream | Returns -1 and leaves the nonnull output sentinel unchanged. |
| SFS-M07 | Lock with null output | Returns -1 against a live initialized stream and permits a subsequent valid lock. |
| SFS-M08 | Lock without installed mutex | Succeeds on a real su_file value and sets the acquired flag true through the null-mutex bypass. |
| SFS-M09 | Unlock with false acquired flag | Acquire a real stream mutex, call su_file_unlock with false and confirm the current thread still owns it before normal cleanup. |
| SFS-M10 | Prepare safety for null stream | Returns -1 before allocation. |

## Element and descriptor I/O

| Case | Action | Fixture and assertion |
| --- | --- | --- |
| SFS-O01 | Read with zero count | With positive element size, returns zero without changing the sentinel buffer or the readable file's position. |
| SFS-O02 | Write with zero count | With positive element size, returns zero without changing file bytes or position. |
| SFS-O03 | Read complete multi-byte elements | Read two elements of size two from a four-byte file. It returns two and copies all four bytes exactly. |
| SFS-O04 | Read through partial final element | Read three elements of size two from a five-byte file into at least six bytes. It returns two complete elements, copies five bytes and preserves the sixth sentinel. |
| SFS-O05 | Read at immediate EOF | Read into a nonempty sentinel buffer from a verified empty file and assert zero with all bytes unchanged. |
| SFS-O06 | Read on write-only file | Use an actual O_WRONLY file and a valid open stream. A nonzero read returns zero and leaves the sentinel buffer unchanged. |
| SFS-O07 | Write complete multi-byte elements | Write two elements of size two. It returns two and the reopened file contains the exact four bytes. |
| SFS-O08 | Write fails after some native progress | Have the write hook pass exactly two bytes through to the real cmp_write on its first call and return -1 with errno EIO on its next call. Request two elements of size two. Assert two callback attempts, zero returned elements, and a persisted two-byte prefix after restoring the hook and closing. SU-G01a fails before any write. |
| SFS-O09 | Seek relative to current position | In a four-byte file with position one, seek by one using SEEK_CUR, then assert the next read returns byte index two. |
| SFS-O10 | Seek relative to end | Seek by -1 with SEEK_END on a four-byte file and assert the next read returns the final byte. |
| SFS-O11 | Seek before start of file | After positioning at one, call SEEK_SET with -1, assert -1 and verify the original position is unchanged. |
| SFS-O12 | Open flags-only overload on missing file | Use a path verified absent under an existing temporary directory with O_RDONLY. The two-argument overload returns null. |
| SFS-O13 | Open flags-and-mode overload on missing file without creation | Use the same absent-path conditions and O_RDONLY with a mode argument. The three-argument overload returns null. |

## Existing registrations to strengthen

- **SFS-S01.** The current `test_su_file_prepare_thread_safety_initializes_mutex` calls teardown. Assert that the public mutex field becomes null afterwards.
- **SFS-S02.** `test_su_fread_overflow_sets_ft_erange` limits the request using `size_t` maximum, even though multiplication uses the 64-bit `ft_size_t`. Pass the `ft_size_t` maximum and count two against a live readable fixture. Assert zero, unchanged sentinel bytes and unchanged position.
- **SFS-S03.** `test_su_fwrite_overflow_sets_ft_erange` has the same width issue. Use the `ft_size_t` maximum on a live writable fixture. Keep a rejecting, counting write hook as a backstop, then assert zero and no forwarded write.

## Historical SU-G01 disposition

The descriptor owner has no buffered flush branch. The historical flush row is inapplicable to this owner. Buffered CRT `FILE*` operations belong to the separate File and Errno paths. `SU-G01a` continues to cover write failure before progress. The negative-descriptor preflight test remains a strengthening task under `SU-G01c-S01` in the [stream and tracer review](system_utils_stream_tracer.md).

SFS-L01 covers the native error on a nonnegative descriptor the fixture already closed. The lower-level `test_cmp_close_translates_errno` arranges that same failure condition and Windows also has `test_cmp_close_untracked_fd_sets_ft_invalid_handle`. Isolate the fixture and avoid descriptor allocation between the close calls. On expected -1, capture wrapper state, attach a separately opened valid descriptor and close the fixture once. Native runtime validation still needs to check the configured CRT returns a status. An I/O error closing an otherwise valid descriptor remains a separate provisional failure-injection question whose ownership outcome needs definition.

## Count

32 individual missing cases, including nine lifecycle/ownership checks and 23 other cases. SFS-L01 replaces the historical residual SU-G01 entry. Three existing registrations need stronger assertions.
