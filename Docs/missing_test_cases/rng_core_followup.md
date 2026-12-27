# RNG core follow-up audit

[RNG core draft registrations](rng_core_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows, documentation-only review of public RNG entropy and scalar/bounded generation. Compared direct `FT_TEST` assertions in the RNG test sources with `rng.md`, `rng_stream_lifecycle.md`, and `rng_deck_loot_lifecycle.md`. No tests, source, builds, or WSL were used.

## Distinct verified missing registration

| ID | Public behavior | Concrete fixture and assertions | Evidence |
| --- | --- | --- | --- |
| RCF-01 | `ft_random_int()` returns a value in the inclusive `[0, INT32_MAX]` range. | Seed the global engine with a fixed seed; collect a modest fixed batch (for example 64 calls); assert every value is `>= 0` and `<= INT32_MAX`. Keep this as a range-only contract check; deterministic reproducibility is already covered. | `Modules/RNG/RNG_random_int.cpp` constructs `std::uniform_int_distribution<int32_t>(0, numeric_limits<int32_t>::max())`. `test_rng_random_int_reproducible` compares seeded sequences but makes no range assertion. Existing vector tests compare against a bounded scalar distribution on a nonnegative range, but do not assert the scalar API's range contract directly. |

## Unresolved contracts (not counted)

| Candidate | Why it remains unresolved |
| --- | --- |
| `ft_random_seed(nullptr)` entropy success, quality, and repeat uniqueness | The implementation delegates to `std::random_device` and a uniform distribution. Existing seed tests verify deterministic string hashing only. No public contract specifies provider failure behavior, minimum entropy, or uniqueness; a non-repeat assertion would be flaky and would not establish entropy quality. |
| `ft_random_int()` fallback after global mutex lock/unlock failure | Source falls back to `std::random_device` when locking or unlocking fails. There is no deterministic seam for this provider or contract for fallback status/quality. Decide whether fallback should only be checked for range, or whether the API should expose/report the lock failure, before adding a registration. |

## Overlap and correction notes

- Do not add a new float range row: `test_rng_random_float_reproducible` directly checks both seeded sequences against `[0,1)`.
- Do not add float global-lock-failure coverage here: existing `rng.md` RNG-28 already names that distinct sentinel case.
- Do not repeat vector invalid-input, zero-count, untouched-output, lock-failure, or seeded bounded-sampling cases; `rng.md` RNG-20 and RNG-23–27 already inventory them.
- Do not repeat `ft_random_exponential(lambda<=0)` from RNG-29, entropy wrapper/UUID cases RNG-17–19, or any stream lifecycle coverage.

## Count

One distinct verified missing registration: RCF-01. Two entropy/fallback contract questions are documented separately and are not included in the count.
