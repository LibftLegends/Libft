# Compatebility cross-process wrappers

**All cases on this page passed.** See the [CrossProcess results](cross_process_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

This slice adds **25 ordinary MISSING cases** and **two existing-body corrections**. The cases cover internal free functions and resource bookkeeping. The public CrossProcess count and historical MISSING rows keep their existing totals.

The [wire codec](../../Modules/Compatebility/Compatebility_cross_process_wire.cpp), [Windows backend](../../Modules/Compatebility/Compatebility_cross_process_windows.cpp), and [POSIX backend](../../Modules/Compatebility/Compatebility_cross_process_posix.cpp) were matched to the [wire validation](../../Test/Test/test_cross_process_validation.cpp), [Windows mapping](../../Test/Test/test_cross_process_memory_windows.cpp), [Windows mutex wait](../../Test/Test/test_cross_process_mutex_wait.cpp), [public receive](../../Test/Test/test_cross_process_receive.cpp), and [public write](../../Test/Test/test_cross_process_write.cpp) bodies.

## Wire codec

Each row is one test. Use a valid zero-initialized descriptor with a terminated fixture name before changing the single field or boundary under test. Compare destination fields or bytes against initialized snapshots.

| ID | Test and assertion |
|---|---|
| CXP-01 | Encode with a null output and a full advertised capacity. Assert invalid argument. |
| CXP-02 | Encode with a buffer one byte short. Assert invalid argument and no writes to the buffer. |
| CXP-03 | Encode a descriptor with an unterminated name into a full sentinel-filled buffer. Assert invalid argument and unchanged bytes. The existing public writer rejection exercises a different path. |
| CXP-04 | Decode with null input and the exact declared length. Assert invalid argument and unchanged destination. |
| CXP-05 | Decode a valid frame in a buffer one byte longer than the fixed frame size. Assert invalid argument and unchanged destination. The existing length loop covers lengths below the fixed size. |
| CXP-06 | Decode a frame produced by the codec with only its protocol version changed to an unsupported version. Assert invalid argument and unchanged destination. |
| CXP-07 | Decode a frame produced by the codec with only the reserved header field set to a nonzero value. Assert invalid argument and unchanged destination. |

The existing codec bodies cover round trip, valid-frame overlap, short decode lengths, invalid magic, and missing name termination. **CXP-S01** strengthens the wrong-magic check by changing only magic in a known-good frame. The current zeroed frame has independent reasons to be rejected.

## Descriptor transfer

Use scripted native return values and an in-memory capture of the call arguments. For multiple calls, check their count, order, and requested tail sizes. Complete-frame comparisons use valid descriptors and inspect the caller's data only. POSIX rows remain source-reviewed until a native POSIX run is available.

| ID | Test and assertion |
|---|---|
| CXP-08 | Script two positive send results that together cover one frame. Assert the second call starts at the first unsent byte and that the captured bytes reconstruct the original frame. |
| CXP-09 | Script a zero-progress send for a valid descriptor. Assert mapped `ECONNRESET` and no further calls. |
| CXP-10 | Script POSIX write returning `EINTR` after a positive partial write. Assert the retry uses the same unsent suffix and completes the frame. |
| CXP-11 | Script two positive receives that complete one frame. Assert the receive arguments advance correctly and the final decoded fields match the fixture descriptor. |
| CXP-12 | Script POSIX read returning `EINTR` after a positive partial read. Assert the retry uses the same destination suffix and the eventual decoded fields match the fixture. |
| CXP-13 | Script a Windows receive error after a positive partial receive. Assert the exact Winsock error mapping and unchanged destination. The POSIX prefix-plus-EOF case remains CP-06. |

Public descriptor transfer directly delegates to these wrappers. Keep the invalid-descriptor send under CP-07, and keep the public Windows receive timeout under CP-WIN-01. [CrossProcess coverage](cross_process.md)

## Mapping and mutex operations

Use a fixture-owned mapping and mutex or an isolated native-call shim. Record releases of each acquired resource by identity. Inject status at the native call whose failure is under review and verify the preceding calls succeeded. The existing post-release override reports an error after the real unlock succeeds, so it cannot establish native unlock-failure coverage.

| ID | Test and assertion |
|---|---|
| CXP-14 | Simulate successful Windows mapping open followed by failed view creation. Assert mapping error, one close of the acquired handle, and unchanged caller output. |
| CXP-15 | Simulate successful Windows view creation followed by a failed region query. Assert mapped invalid argument and one unmap of the acquired view. |
| CXP-16 | Simulate a successful Windows region query with a region shorter than requested. Assert mapped invalid argument and one unmap of the acquired view. |
| CXP-17 | Fail POSIX `fstat` after a successful shared-memory open. Assert the saved error is mapped, the acquired descriptor is closed exactly once, and mapping is not attempted. |
| CXP-18 | Fail POSIX `mmap` after a successful open and size check. Assert the original mapping error survives descriptor close and no view is published. |
| CXP-19 | Simulate successful POSIX ordinary-file fallback after shared-memory open fails. Assert the fallback descriptor is the one checked, used for the view, and closed. |
| CXP-20 | Close an existing view with all bookkeeping fields populated. Assert native unmap uses the stored view, then assert all four fields are cleared. |
| CXP-21 | Fail native unmap of an otherwise valid caller-owned view. Assert mapped failure and intact bookkeeping for retry. |
| CXP-22 | Fail the Windows wait call for a fixture-owned mutex. Assert the native wait error is mapped and no acquired mutex is published. |
| CXP-23 | On the Linux busy-mutex path, fail the deadline clock call. Assert the clock error is mapped and timed lock is not called. |
| CXP-24 | Force Linux owner recovery's consistency call to fail on a shim-owned mutex. Assert the just-acquired lock is released and no ownership is published. |
| CXP-25 | Fail the native unlock of a held fixture-owned mutex. Assert the native error is mapped and state remains available for retry. |

**CXP-S02** strengthens the existing POSIX shorter-backing test by verifying that the descriptor reached the native size check and that descriptor ownership was released. The current status and errno can also come from other mapping preflight branches. Windows timeout and abandonment already have direct bodies. POSIX mutex timeout and owner recovery have public integration bodies. The same outcomes are not counted again here.

The Windows mapping-open and mutex-lock helpers assume some output pointers are present where the respective POSIX helpers explicitly reject null. Both variants of close and unlock also assume valid state pointers. The current public callers always supply these objects. Resolve the internal argument contract before counting null-state regressions. Review the Windows mutex representation and owner lifetime contract before specifying additional native coverage. Failed view release during open rollback and invalid or unexpected status on an already-open mapping remain separate ownership questions.
