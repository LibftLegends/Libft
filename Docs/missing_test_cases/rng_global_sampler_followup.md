# Global RNG sampler edge cases

[RNG samplers draft registrations](rng_sampler_drafts.md) are awaiting compilation and execution. The original audit follows.

This pass compares the public global samplers with the assertions in `test_rng_core.cpp`, `test_rng_stream.cpp`, `test_rng_dice_roll.cpp`, and the [earlier RNG inventory](rng.md). Valid mixed seeded sequences, positive-distribution means, geometric and Poisson loops across a 64-draw boundary, and common gamma-family parameters already have direct evidence.

Preseed the global engine and capture a reference before touching an injection hook. For a rejected or simulated failed call, capture the result, restore the hook, and compare the next draw to the untouched reference. For a consumed call, advance a same-platform reference by exactly the operations specified in the case. Restore global engine, seeded flag and optional mutex state on every fixture exit.

| ID | Single call or condition | Required observation and fixture |
|---|---|---|
| RGSAMP-01 | `ft_random_exponential(-1.0f)` | Zero sentinel, no seeded draw consumed. Use exact zero for the earlier RNG-29 row. |
| RGSAMP-02 | `ft_random_exponential(quiet_NaN)` | Zero invalid-rate sentinel, no seeded draw consumed. A sampler rate must be finite and positive. The current comparison admits NaN and consumes a draw. |
| RGSAMP-03 | `ft_random_exponential(+infinity)` | Zero invalid-rate sentinel, no seeded draw consumed. The present division may return zero while still advancing the engine. |
| RGSAMP-04 | `ft_random_binomial(3, quiet_NaN)` | `FT_ERR_INVALID_ARGUMENT` and unchanged seeded sequence. The existing negative and greater-than-one checks miss NaN. |
| RGSAMP-05 | `ft_random_binomial(1, 0.4)` | Exactly one uniform real draw. Compare the result to that draw's threshold comparison and then compare the next seeded draw. |
| RGSAMP-06 | `ft_random_poisson(-1.0)` | `FT_ERR_INVALID_ARGUMENT` and unchanged sequence. Keep RNG-30 as the exact zero case. |
| RGSAMP-07 | `ft_random_poisson(16.0)` | Match the product reference and next draw at the inclusive algorithm boundary. Compute the stopping threshold with the same Math exponential that the sampler uses. |
| RGSAMP-08 | `ft_random_poisson(nextafter(16.0, +infinity))` | Match `std::poisson_distribution<int64_t>` and the next draw at the first representable large-rate input. Use the same standard library as the module binary. |
| RGSAMP-09 | `ft_random_poisson(128.0)` under injected global mutex lock failure | Return the injected status, preserve the seeded sequence, and never invoke the distribution. Apply the regular mutex hook after initialization. |
| RGSAMP-10 | `ft_random_poisson(128.0)` with its distribution returning `int64_t(INT32_MAX) + 1` | `FT_ERR_OUT_OF_RANGE` and release the acquired mutex. Use a scoped large-Poisson sampler seam to reach the result guard without guessing implementation-dependent seeds. |
| RGSAMP-11 | `ft_random_gamma(0.0f, 1.0f)` | Zero and no seeded draw consumed. |
| RGSAMP-12 | `ft_random_gamma(2.0f, 0.0f)` | Zero and no seeded draw consumed. |
| RGSAMP-13 | `ft_random_gamma(2.0f, 1.0f)` under injected global mutex lock failure | Zero and no seeded draw consumed. |
| RGSAMP-14 | `ft_random_beta(0.0f, 1.0f)` | Zero and no seeded draw consumed. |
| RGSAMP-15 | `ft_random_beta(1.0f, 0.0f)` | Zero and no seeded draw consumed. |
| RGSAMP-16 | `ft_random_beta(2.0f, 3.0f)` under injected global mutex lock failure | Zero and no seeded draw consumed. This targets beta's acquisition before its two gamma samples. |
| RGSAMP-17 | `ft_random_chi_squared(-2.0f)` | Zero and no seeded draw consumed through the gamma delegate. |
| RGSAMP-18 | `ft_random_chi_squared(4.0f)` under injected global mutex lock failure | Zero and no seeded draw consumed through the chi-squared entry point. |
| RGSAMP-19 | `ft_random_normal()` with a successful scripted uniform pair `{0.0f, 0.0f}` | Finite output approximately `sqrt(-2 * log(1e-10))` with relative tolerance `1e-5`. Require one two-element request. The seam controls the uniforms while retaining the production transform. |
| RGSAMP-20 | `ft_random_exponential(2.0f)` with scripted zero uniform | Finite output approximately `-log(1e-10) / 2` with relative tolerance `1e-5`, using exactly one draw. |
| RGSAMP-21 | `ft_random_beta(2.0f, 2.0f)` with both gamma samples scripted to `FLT_MAX` | Exactly 0.5 from equal finite positive samples. The present float addition overflows and collapses the ratio to zero. Use a scoped sample-pair seam. |

## Cases awaiting implementation or contract decisions

| ID | Source behavior to reconcile |
|---|---|
| RGSAMP-H01 | Product Poisson currently substitutes a zero uniform on lock failure, potentially reporting an ordinary result. Specify status parity with the large-rate route before asserting the injected status. |
| RGSAMP-H02 | Geometric similarly treats lock rejection as an immediate successful trial. Specify failure status without conflating it with a genuine zero uniform. |
| RGSAMP-H03 | Global binomial with one trial uses the scalar float sentinel as a genuine uniform. Specify failure behavior through the counting API. |
| RGSAMP-H04 | Batched global binomial retries through scalar draws after vector failure. Define whether recovery upon a transient error or an explicit error on persistent failure is required. |
| RGSAMP-H05 | Global normal falls back to two scalar draws on vector failure. A persistent mutex failure can turn two sentinels into a normal-looking finite sample. Specify a status/sentinel contract before making this a regression assertion. |
| RGSAMP-H06 | Exponential treats a scalar float failure as a real zero uniform. Define the status/sentinel contract independently of the genuine-zero clamp in RGSAMP-20. |
| RGSAMP-H07 | The shared counting helper returns zero after exhausting `INT32_MAX` draws. A bounded script or explicit counter seam is needed to verify the Poisson out-of-range result in one case. |
| RGSAMP-H08 | The geometric attempt-limit result is a separate caller outcome and requires the same bounded seam. |
| RGSAMP-H09 | Dice falls back to `ft_random_int` after batch lock failure. Prove the fallback route with a provider seam before asserting exact consumption for this case. |

Strengthen `test_rng_random_normal` and `test_rng_random_exponential` by checking their calculated means are finite. The current pair of ordered comparisons accepts NaN. Keep these two changes alongside the six existing distribution corrections documented separately.

**21 ordinary cases and two existing-body corrections.** RNG-29 and RNG-30 retain their accepted IDs as separate exact-zero cases. Held rows remain outside the accepted count.
