# CrossProcess test census

**All cases on this page passed.** See the [CrossProcess results](cross_process_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The broader public review now has **23 missing cases** after adding 20. The [result follow-up](cross_process_result_followup.md) adds seven cases, the [public cleanup follow-up](cross_process_mapping_cleanup_followup.md) adds seven, and the [Windows integration follow-up](cross_process_windows_followup.md) adds six. Native helper tests remain accounted for in the [Compatibility ledger](compat_cross_process.md).

The reader currently clears its shared payload before publishing two caller output strings. The ownership cases require both strings to become publishable before consumption, so a failed local output step leaves the cooperative fixture record available. The cleanup cases distinguish that pre-consumption result from a failure reported after the record was consumed or written. Native Windows verification is pending.

Native Windows and POSIX source/test-body review, 2026-12-07. This is a docs-only census. No tests, builds, or process/network operations were run.

## Lifecycle / state — 1 MISSING

| ID | Status | Independent setup | Expected assertions / evidence |
|---|---|---|---|
| CP-WIN-01 | MISSING | In an ordinary fixture, a distinct owner thread holds the shared Windows mutex while a receiver thread calls `cp_receive_memory`; synchronize so ownership is established before receive, and keep it held until receive returns. The threads must differ because a Windows mutex is recursive for its owner. | Assert `cmp_map_system_error_to_ft(ETIMEDOUT)`, `result.consumed == FT_FALSE`, existing `result.shared_memory_name` and `result.payload` remain unchanged, and shared payload bytes remain uncleared. The Windows `test_cross_process_mutex_wait.cpp` bodies verify the exact timeout mapping only at the compatibility helper. The end-to-end timeout case in `test_cross_process_receive.cpp` is in the POSIX-only section, while the Windows integration body `test_cross_process_memory_windows_exact_buffer_and_retry` covers allocation failure, successful consumption, and injected unlock failure, but not lock timeout. `cp_receive_memory` sets `consumed` false before descriptor receipt, and clears/publishes data only after acquiring the mutex, so these assertions capture its unverified state/ownership boundary. |

Use the ordinary caller-owned Windows fixture: establish the mutex owner and descriptor before releasing the receiver thread to call `cp_receive_memory`; retain mutex ownership through the receive return, then inspect result state and mapped bytes before releasing it and cleaning up. This describes a future test setup only; none was executed during this review.

Historical CP-04 is covered by the POSIX end-to-end timeout body and is not an additional Windows MISSING row. Other CrossProcess parent cases remain as previously classified.

## Ordinary I/O — 2 MISSING

| ID | Status | Independent setup | Expected assertions / evidence |
|---|---|---|---|
| CP-06 | MISSING | On the supported POSIX stream-socket-pair fixture, send a nonempty prefix shorter than `CMP_CROSS_PROCESS_WIRE_SIZE`, close the sender, and call `cp_receive_descriptor` with a sentinel-filled destination. | Assert `cmp_map_system_error_to_ft(ECONNRESET)` and byte-for-byte unchanged destination. The POSIX receive loop reads until the fixed frame is complete; `read == 0` sets `ECONNRESET`, and decode is called only after the loop. Existing `test_cross_process_receive_memory_descriptor_disconnect` closes before sending any bytes and checks the zero-byte `cp_receive_memory` failure; it does not cover the partial-frame state or transactional descriptor output. `test_cross_process_descriptor_wire_decode_is_transactional` covers parser/decode rejection after a complete in-memory frame, not transport EOF. |
| CP-07 | MISSING | Pass an invalid descriptor value (`-1`) and a valid encodable message to `cp_send_descriptor`; on Windows initialize Winsock first. Do not close a connected peer, which could raise POSIX `SIGPIPE`. | Assert mapped native error (`cmp_map_system_error_to_ft(EBADF)` on POSIX; `cmp_map_system_error_to_ft(WSAENOTSOCK)` on Windows) and unchanged input message. The POSIX send loop calls `write`, which reports `EBADF`; Windows calls `send`, which reports `WSAENOTSOCK`. The source message is const. No direct CrossProcess `FT_TEST` covers this syscall path. Nearby `cmp_socket_send_all(-1, ...)` and error-mapping tests exercise different APIs/helpers, so they are not counted as coverage for `cp_send_descriptor`. |

These are safe deterministic test seams from the ordinary invalid descriptor and stream EOF behavior visible in source. No socket or program was run for this review. A peer-closed send is deliberately not proposed because its POSIX `SIGPIPE` behavior is not a safe in-process fixture. The existing Windows integration body covers payload allocation failure followed by retry, consumed payload publication, cleanup failure after consumption, and buffer clearing. The descriptor wire tests cover transactional decode and overlapping output; those parser/output cases do not cover the transport failures above. No lifecycle class is returned by value in the inspected CrossProcess API.

## Foundation baseline retirements

**None.** `foundation_baseline.md` has no CrossProcess entry or MISSING row corresponding to this module, so this census retires zero baseline MISSING cases. Its existing Basic, Errno, Advanced, Buffer, and GetNextLine rows remain unaffected.

Historical grouped reconciliation: CP-06 and CP-07 are each promoted as one-for-one atomic MISSING replacements for their historical grouped IDs (two parent retirements, two replacement cases, net zero against the historical grouped count). Their tests remain unimplemented; no parser or mapped-helper body was mistaken for transport coverage. CP-04 remains covered by the POSIX end-to-end timeout body; CP-WIN-01 is additive. Other CrossProcess parents remain unchanged.
