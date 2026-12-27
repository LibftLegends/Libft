# GetNextLine module review

[All 18 file wrapper cases](get_next_line_wrapper_batch.md) passed on Windows and Linux.

[Seven read failure cases](get_next_line_read_batch.md) passed on Windows and Linux.

[13 cache, read and join cases plus two support tests](get_next_line_cache_batch.md) passed on Windows and Linux. The support tests are separate from the production count.

[29 additional file and descriptor cases](get_next_line_file_batch.md) passed on Windows and Linux. The report includes the fix for GNL-FOWN-P01 and FND-09l5.

[29 stream cases](get_next_line_stream_batch.md) passed on Windows and Linux, including FND-10h1 and FND-10h2. Earlier findings below describe the audit baseline.

This pass adds 11 ordinary and seven lifecycle test cases. The [build manifest](../../mk/modules/GetNextLine.mk) lists three compiled sources and two public headers. The inventory and native fixture requirements below come from static review.

## Exact allocation cases

Use the allocator observer to distinguish the failing operation, pointer, request size, and ownership state. Arm the fault for the targeted call only. Account for map and stream setup before counting line-buffer requests. Reset and destroy any fixture-owned cached entries before ending the allocator controller, whose end routine frees outstanding slots.

| ID | Independent failure or fallback | Evidence to require |
|---|---|---|
| GNR-01 | Insert the first stream for an uncached descriptor and fail the stream map's insertion allocation. | Allow stream creation and initialization. Verify the failure took place in stream insertion, the new stream was destroyed and freed, no read was attempted, and the borrowed descriptor survived. The existing map-cap test arms its limit from the leftover allocator, which runs after stream insertion. |
| GNR-02 | Fail the chunk allocation for a live descriptor after stream acquisition. | Verify the targeted request equals the supplied read size and the native read call count stays zero. Require a null line and explicit clearing of the fixture's cache entry. |
| GNR-03 | Fail the initial combined-line allocation after the first successful descriptor read. | For a fresh stream and first chunk of eight nonzero text bytes, deny the nine-byte allocation for accumulated text and its terminator. Verify chunk allocation and reading succeeded first. Require null and release of the chunk and any partial line state. |
| GNR-04 | Fail the preferred geometric growth and allow the smaller fallback. | Arrange two eight-byte reads with a newline ending the second chunk. The first combined capacity is nine, so the next append asks for 18 bytes then falls back to 17. Deny only the 18-byte reallocation and verify the exact sequence, returned line and normal cleanup. Existing cap-based failures do not assert successful fallback. |
| GNR-05 | Deny final output allocation after reading a complete newline-terminated line. | Allow reading and combination. Fail the exact line-length-plus-one allocation before copying the result, check the null return and combined-buffer release, then observe cache ownership and confirm cleanup releases any retained leftover. |
| GNR-06 | Deny final output allocation for the final unterminated line. | Allow accumulation and EOF detection, fail final output allocation, and require release of the combined buffer. Verify there is no leftover allocation or insertion on this call. |

The [existing allocation evidence review](get_next_line_existing_allocation_evidence.md) specifies how to repair the cap-based bodies already intended to cover combined-growth failure. A successful retry of the geometric growth at the smaller size is distinct from failure of both requests.

## Stream state and read inputs

| ID | Independent setup | Required outcome |
|---|---|---|
| GNR-L01 | Call `enable_thread_safety()` on a freshly constructed stream. | Require the uninitialized lifecycle abort naming the method, with native Windows-compatible abort evidence. |
| GNR-L02 | Call `disable_thread_safety()` on a freshly constructed stream. | Require the uninitialized lifecycle abort naming the method before the null-mutex no-op is considered. |
| GNR-L03 | Call `is_thread_safe()` on a freshly constructed stream. | Require the uninitialized lifecycle abort naming the query. |
| GNR-L04 | Call `enable_thread_safety()` on an initialized stream with an already enabled mutex. | Require success, same mutex retained, no second allocation, and usability after the call. |
| GNR-L05 | Move a live configured source to a previously destroyed destination. | Require the destination to become initialized and readable, with its source configuration transferred. Confirm the moved-from object stays initialized and empty. The earlier destination-state case starts with a fresh object. |
| GNL-FOWN-P01 | Destroy a stream owning a FILE. Have a scoped close fixture close the actual handle and report a mapped I/O failure to the wrapper. | Require one close attempt, the exact cleanup error, no remaining owned source and DESTROYED state. The [lifecycle contract](../../AGENTS.md#lifecycle-contract-authoritative) requires destroy to return the first cleanup error. The current FILE cleanup ignores the close result. |
| FND-09l5 | Move an initialized source into a destination owning a FILE. Make destination cleanup report a close failure as in GNL-FOWN-P01. | Require the destination cleanup error, a DESTROYED empty destination, and unchanged source configuration and ownership. Verify the source is still readable after clearing the fault. The move path already checks the result of destroy. |
| GNR-07 | Pass a null buffer with nonzero read size to an initialized callback-backed stream. | Require `-1`, no callback and no lock held. The existing invalid-argument test passes a valid buffer and zero size. |
| GNR-08 | Pass a max size outside the signed result range to an initialized callback-backed stream. | Require `-1` before invoking the callback. Use a counting callback that never touches the buffer so the validation fixture can observe accidental dispatch without unsafe memory access. |
| GNR-09 | Read from an initialized, seekable descriptor positioned at EOF. | Require zero bytes, unchanged destination sentinel and a still-open borrowed descriptor after cleanup. The repeated EOF C API case tests a different entrypoint. |
| GNR-10 | Read from a borrowed FILE at EOF with its stdio error flag clear. | Require zero, no write, and preservation of the caller's FILE after stream destruction. |
| GNR-11 | Make the borrowed FILE read report a CRT I/O error. | Use a scoped stdio fault fixture that yields zero bytes and an error flag. Require `-1`, unchanged destination sentinel, released mutex and continued caller ownership of the FILE. |

## Module review cross-reference

| Build source or header | Reviewed behavior |
|---|---|
| `get_next_line.cpp` | [Descriptor-cache cases](get_next_line_cache_followup.md), [C API baseline](get_next_line_c_api.md), [existing allocation evidence](get_next_line_existing_allocation_evidence.md), and [precise allocation cases](#exact-allocation-cases) |
| `get_next_line_stream.cpp` and `gnl_stream.hpp` | [Stream lifecycle](get_next_line.md), [move follow-up](get_next_line_stream_followup.md), [FILE ownership](get_next_line_file_ownership.md), [nested mutex allocation](get_next_line_thread_safety_failure.md), and [stream state and inputs](#stream-state-and-read-inputs) |
| `get_next_line_stream_helpers.cpp` and `get_next_line.hpp` | [Path open, read and close](get_next_line_file_wrapper_followup.md), [C API baseline](get_next_line_c_api.md), [test-only cache teardown](get_next_line_cache_followup.md#test-support-teardown) |

Text input containing embedded NUL, interrupted read policy, failed map erasure ownership, distinct FILE aliases sharing a descriptor, and mutex teardown failure remain held. Source fixes, standalone test bodies, and native Windows verification remain pending.
