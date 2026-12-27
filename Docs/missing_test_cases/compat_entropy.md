# Compatebility native entropy

See the [native entropy results](compat_entropy_batch.md) for all 18 passing cases and the close-on-exec fix. The findings below describe the original review.

This slice adds **18 ordinary MISSING cases** and no historical MISSING retirements. The native-call tests are distinct from the existing public-wrapper override tests. No production code, test code, or build configuration changed.

The [platform implementations](../../Modules/Compatebility/Compatebility_rng.cpp) were matched to the [public RNG wrapper](../../Modules/RNG/RNG_secure_bytes.cpp), [Crypto wrapper](../../Modules/Crypto/crypto_random.cpp), and [secure-bytes tests](../../Test/Test/test_rng_secure_bytes.cpp).

## Argument contract

| ID | Test and assertion |
|---|---|
| CER-01 | Call `rng_secure_bytes` with a null buffer and zero length. Assert invalid argument. This combination reaches the compatibility check on both backends. It resolves the provisional RNG-32 row. |

Existing tests cover null with positive length and Windows length beyond the native count limit. The public fallback helper intentionally has its own zero-length behavior.

## Windows native calls

Give each simulated DLL discovery outcome a fresh process. The production resolver caches its result in a function-local static. Scope any controller to the entropy calls, capture the buffer and length forwarded, and seed a synthetic result so the assertion proves the selected branch. The current legacy hooks select the legacy path before DLL discovery. The release hook reports an error only after a successful release.

| ID | Test and assertion |
|---|---|
| CER-02 | Resolve the modern generator and return success. Assert the requested count and flags reach it and legacy acquisition is skipped. |
| CER-03 | Pass exactly `UINT32_MAX` with a non-null placeholder to a modern generator shim that records the count and does not dereference the buffer. Assert the count is forwarded without narrowing or rejection. |
| CER-04 | Fail to load the system DLL. Assert the legacy path generates the requested bytes with a successfully acquired and released provider. |
| CER-05 | Load the DLL and fail symbol resolution. Assert the acquired module reference is freed once before legacy acquisition. |
| CER-06 | Resolve the modern generator and have it return a failure status. Assert legacy acquisition and successful generation follow. |
| CER-07 | Fail native legacy acquisition with a known nonzero last error. Assert the mapped error and that no generation or release is attempted. |
| CER-08 | Fail native legacy acquisition with zero last error. Assert the invalid-argument fallback. |
| CER-09 | Fail native legacy generation after acquisition. Give release a distinct last error and assert that the original generation error survives and the acquired provider is released once. |
| CER-10 | Fail native legacy release after successful generation. Assert the mapped release error reaches the RNG caller. |

The Windows output-wipe test belongs to Crypto. The RNG wrapper forwards status and has no wipe operation. The existing RNG-17b correction stays in RNG and should confirm the RNG return status separately from Crypto wiping. The current guarded success body reaches the platform via Crypto and does not identify which Windows generator ran.

## POSIX native calls

Use scripted native results with a fixture-owned fake descriptor and deterministic output. Record native call count, arguments, offsets, and release attempts. Keep these cases source-reviewed until a native POSIX run is available.

| ID | Test and assertion |
|---|---|
| CER-11 | Make the native entropy-device open fail. Assert its mapped errno and zero read or close calls. |
| CER-12 | Script a positive read smaller than the requested remainder, with no configured test read cap. Assert the next native read advances by the returned length, and assert the resulting bytes and neighboring output bytes. |
| CER-13 | Script native read returning `EINTR` after a positive partial read. Assert the retry uses the same remaining range and offset. |
| CER-14 | Script a native non-EINTR read error after a positive partial read. Give cleanup a distinct errno and assert the read status and errno survive, with one close attempt. |
| CER-15 | Make the native read return zero and let native close succeed. Assert incomplete-read status, one close, and no retry. |
| CER-16 | Make native read return zero and native close fail. Assert the close error takes precedence on this path and close is attempted once. |
| CER-17 | Fill the request successfully, then fail native close. Assert its error reaches the caller and no further read occurs. |
| CER-18 | Execute the entropy-device open through a recording shim. Assert close-on-exec is requested atomically, on platforms that support it. This requires a production correction before the test will pass. |

The existing open and read hooks return or continue before the native operations. The short-read helper changes the amount requested, and the close override runs after native close. These hooks test public status propagation, while the cases above verify the actual failure branches and cleanup. For CER-18, the source opens the entropy device with only `O_RDONLY`. It should acquire the descriptor with close-on-exec to keep it out of an executing child during the read window.
