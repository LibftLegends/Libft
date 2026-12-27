# Encoding allocation fixture reconciliation

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The [source](../../Modules/Encoding/encoding.cpp) uses one ordinary CMA allocation for each listed call. The [current test controller](../../Test/Test/test_cma_failure_injection.hpp) can fail the next ordinary allocation and report operation counts and live slots. These recipes tighten ten already accepted cases. They add no new registrations.

| Existing ID | Valid nonempty call | Intended allocation size in bytes |
|---|---|---:|
| EN-M03a | Allocate padded Base64 for the byte `'f'`. | 5 |
| EN-M03b | Allocate unpadded Base64url for the byte `'f'`. | 3 |
| EN-M10a | Allocate a Base64 decode result for `"Zg=="`. | 4 |
| EN-M10b | Allocate a Base64url decode result for `"-_8="`. | 4 |
| EN-M16 | Allocate Base32 for the byte `'f'`. | 9 |
| EN-M18 | Allocate a Base32 decode result for `"MY======"`. | 6 |
| EN-M28 | Allocate lower-case hex for the byte `'f'`. | 3 |
| EN-M34 | Allocate a hex decode result for `"66"`. | 2 |
| EN-M37 | Allocate a percent-encoded result for the byte `' '`. | 4 |
| EN-M40 | Allocate a percent-decoded result for `"%20"`. | 4 |

Prepare input, result sentinels and the installed controller before arming `TEST_CMA_FAILURE_ALLOCATE`. Capture differences in all attempt counters and live slots immediately after the call. Require exactly one ordinary attempt, zero reallocating or aligned attempts, no live result, null return, and `FT_ERR_NO_MEMORY` in Encoding TLS. For a decoder, initialize its decoded size to a nonzero sentinel and require zero after the failure while the controller is still active.

The existing controller counts attempts and exposes sizes for live allocations. It does not record the requested size of a failed callback. For exact size evidence, record the request at callback entry in preallocated fixture state before delegating to the controller's callback. A successful retry can also cross-check the returned slot size. Capture the retry bytes and free the result before ending the active backend. A global allocation limit by itself cannot establish which stage failed. Likewise, a zero-live-slot assertion after controller teardown cannot establish that production code performed cleanup.

For malformed-data rollback tests where an allocation is expected to succeed, leave injection disabled. Assert that the observer saw the intended result allocation, the status is the decoder validation error, and the result allocation is gone before cleanup. Keep caller-buffer paths separate and confirm they attempt no allocation.
