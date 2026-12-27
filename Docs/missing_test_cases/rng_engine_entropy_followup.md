# RNG engine ownership and entropy publication

[RNG engine and wrappers draft registrations](rng_provider_drafts.md) are awaiting compilation and execution. The original audit follows.

The [earlier RNG audit](rng.md) covers secure adapter errors, basic seed hashing, and existing fallback bodies. The [compatibility entropy audit](compat_entropy.md) owns native acquisition, generation, cleanup and interrupted-read faults. This page checks global engine state, public RNG wrappers, and output publication around those operations.

## Global engine ownership and seeding

| ID | Independent fixture | Required outcome |
|---|---|---|
| RGE-L01 | Start with safety disabled and fail the wrapper allocation in `rng_enable_random_engine_thread_safety`. | `FT_ERR_NO_MEMORY`, one attempted `sizeof(pt_mutex)` allocation, no live slot and no published mutex. Clear injection and verify an ordinary enable/disable cycle. |
| RGE-L02 | Start with safety disabled, allow the wrapper allocation and set `pt_mutex_fail_native_allocation_for_test` immediately before enabling. | `FT_ERR_NO_MEMORY`, consumed native-allocation flag, no remaining live CMA wrapper slot before controller cleanup, and a successful retry. The native hook does not itself fail the outer allocation. |
| RGE-L03 | Enable safety on an engine with an existing mutex. After the first enable, arm a one-shot CMA allocation failure and call enable again. | Success and zero new allocation attempts. Clear injection and verify the originally installed lock remains usable. |
| RGE-L04 | Disable safety again after a normal enable/disable cycle. | Success with no outstanding allocation and no published mutex. |
| RGE-01 | Preseed with one known value, then inject the regular mutex lock error only during `ft_seed_random_engine` with another seed. | After clearing the hook, seeded state stays true and the next draw matches the original engine, whose state was preserved. |
| RGE-02 | Set the seeded flag false with the mutex installed. Inject regular mutex lock failure during `ft_seed_random_engine_with_entropy`. | Seeded flag stays false and engine state is untouched. Check the internal engine snapshot before using public draws, because an ordinary public draw would retry seeding. |
| RGE-03 | Use a scoped entropy provider seam to throw an exception after the global seed mutex has been acquired. | Preserve the exception contract, do not mark the engine seeded, and prove the same mutex can be acquired on retry after restoring the seam. |

Use the CMA controller's attempt and live-slot snapshots before ending it. For RGE-L02, confirm initialization reached the one-shot internal hook. Capture state before hook cleanup and restore both the engine snapshot and seeded flag before any assertion that can exit early.

## Public entropy wrappers

| ID | Single wrapper call | Required observation and fixture |
|---|---|---|
| RGE-04 | `rng_secure_uint32` with scripted successful OS bytes `01 23 45 67` | `0x67452301`, success, fallback flag zero and neighboring words unchanged. This asserts publication and byte order beyond the existing success status body. |
| RGE-05 | `rng_secure_uint64` with scripted successful OS bytes `01 23 45 67 89 ab cd ef` | `0xefcdab8967452301`, success, fallback flag zero and neighboring words unchanged. |
| RGE-06 | `rng_secure_uint64(nullptr, &fallback_used)` with a nonzero flag sentinel | Invalid argument and flag reset to zero. The existing null case omits the flag argument. |
| RGE-07 | `rng_secure_bytes_with_fallback` for exactly five bytes with scripted successful OS fill | Publish the known five bytes, preserve the surrounding sentinels, set flag to zero, and record no fallback-provider call. |
| RGE-08 | `rng_secure_bytes_with_fallback` for exactly five bytes after forced OS acquire failure with two scripted fallback words | Publish four little-endian bytes of the first word and just the low byte of the second, preserve both guards, set flag to one, and return success. |
| RGE-09 | `rng_secure_bytes_with_fallback` after forced OS acquire failure and a scripted exception before the first fallback byte | Return `FT_ERR_INTERNAL`, keep flag zero and preserve the seeded buffer. The fixture isolates provider failure before either source has written. |
| RGE-10 | `rng_secure_bytes_with_fallback` for five bytes with OS acquire failure and a fallback exception after the first word | Return `FT_ERR_INTERNAL`, keep flag zero and preserve both guards. Record that the second word was requested. In-buffer failure contents remain an open raw-byte contract. |
| RGE-11 | `rng_secure_uint32` with OS acquire failure and a scripted fallback exception | Return `FT_ERR_INTERNAL`, keep flag zero and preserve the caller's integer. |
| RGE-12 | `rng_secure_uint64` with OS acquire failure and a fallback exception after the first of two words | Return `FT_ERR_INTERNAL`, keep flag zero and preserve the caller's integer despite a partial temporary buffer. |

Script exact bytes through a scoped test-only secure-provider seam and fallback word or exception through a separate provider seam. The OS acquisition hook remains appropriate for forcing an early failure. A nonzero-value or uniqueness check does not prove publication or provider selection.

## Existing-body corrections and remaining decisions

- Strengthen `test_ft_seed_random_engine_with_entropy_skips_when_seeded` by checking the next seeded draw and restoring the original engine and seeded flag. Checking the flag alone would accept reseeding.
- Strengthen `test_ft_generate_uuid_success_sets_errno_success` with guards outside exactly 37 writable bytes. An exact scripted-byte UUID layout can share its existing format test if the provider seam is available.
- The byte wrapper's contract after partial output failure is a separate decision from the typed wrappers' commit-on-success behavior. Preserve this distinction in tests. `rng_seed_value`'s legacy two-random-word fallback also needs a controlled provider across both layers before its behavior can be specified.
- The global safety switch is intended for setup and teardown. Disabling while the mutex is busy calls delete even when mutex destruction reports busy. Define what the global engine must retain and how callers recover before testing this with a scoped teardown seam. Do not execute a real teardown of a locked mutex.
- `rng_unlock_random_engine_mutex` currently discards the inner unlock status. Its callers' apparent unlock-error branches have no path through this helper. Establish the status propagation policy before adding tests.
- The README says `ft_random_seed` seeds the global engine. The implementation only derives and returns a value. The actual engine seeding functions are internal. Resolve the documentation mismatch with the intended contract.

**16 missing registrations, four lifecycle and 12 ordinary, plus two existing-body corrections.**
