# RNG stream operation follow-up

[RNG samplers draft registrations](rng_sampler_drafts.md) are awaiting compilation and execution. The original audit follows.

Compare the initialized `rng_stream` operations in [RNG_stream.cpp](../../Modules/RNG/RNG_stream.cpp) with the direct assertions in [test_rng_stream.cpp](../../Test/Test/test_rng_stream.cpp). Every row below specifies one independently registered test. The [lifecycle matrix](rng_stream_lifecycle.md) continues to own initialization, copy/move, teardown and mutex failure cases.

Start each no-draw case with a newly seeded stream and an independent peer seeded identically. Check status and result first, then compare the next stream and peer draws. For a consuming call, compare the next draw to a reference advanced through the specified operations. Use a same-platform standard-library reference.

| ID | Single call or input | Required observation |
|---|---|---|
| RSO-01 | `reseed_from_string("")` | Success and the same next draw as a peer reseeded with `ft_random_seed("")`. The ordinary nonempty string and null error are covered. |
| RSO-02 | `dice_roll(0, 0)` | Success, result 0, and no draw. |
| RSO-03 | `dice_roll(0, 6)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-04 | `dice_roll(2, 0)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-05 | `dice_roll(-1, 6)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-06 | `dice_roll(2, -1)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-07 | `dice_roll(4, 1)` | Success, result 4, and no draw. |
| RSO-08 | `dice_roll(2, INT32_MAX)` | Choose a seed with first two reference rolls summing above `INT32_MAX`. Assert `FT_ERR_OUT_OF_RANGE`, result zero, and consume through the overflowing second roll. Establish the overflow precondition on the reference before invoking the stream. |
| RSO-09 | `random_float()` | Success, a draw in [0,1), and an exact match to the same-seed `std::uniform_real_distribution<float>` value and next draw. |
| RSO-10 | `random_exponential(0.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-11 | `random_exponential(-1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-12 | `random_exponential(quiet_NaN)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-13 | `random_exponential(+infinity)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-14 | `random_poisson(0.0)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-15 | `random_poisson(-1.0)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-16 | `random_poisson(+infinity)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-17 | `random_poisson(nextafter(16.0, 0.0))` | Match the uniform product reference and next draw immediately below the threshold. |
| RSO-18 | `random_poisson(16.0)` | Match the uniform product reference and next draw exactly at the threshold. |
| RSO-19 | `random_poisson(nextafter(16.0, +infinity))` | Match the large-rate `std::poisson_distribution<int64_t>` reference and next draw immediately above the threshold. |
| RSO-20 | `random_binomial(0, 0.4)` | Success, zero, and no draw. |
| RSO-21 | `random_binomial(3, 0.0)` | Success, zero, and no draw. |
| RSO-22 | `random_binomial(3, 1.0)` | Success, three, and no draw. |
| RSO-23 | `random_binomial(-1, 0.4)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-24 | `random_binomial(3, -0.1)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-25 | `random_binomial(3, 1.1)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-26 | `random_binomial(3, quiet_NaN)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-27 | `random_geometric(0.0)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-28 | `random_geometric(-0.1)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-29 | `random_geometric(1.1)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-30 | `random_geometric(1.0)` | Success, one, and no draw. |
| RSO-31 | `random_gamma(0.0f, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-32 | `random_gamma(-1.0f, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-33 | `random_gamma(2.0f, 0.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-34 | `random_gamma(2.0f, -1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-35 | `random_gamma(+infinity, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-36 | `random_gamma(2.0f, +infinity)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-37 | `random_beta(0.0f, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-38 | `random_beta(-1.0f, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-39 | `random_beta(1.0f, 0.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-40 | `random_beta(1.0f, -1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-41 | `random_beta(quiet_NaN, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-42 | `random_beta(+infinity, 1.0f)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-43 | `random_beta(1.0f, quiet_NaN)` | `FT_ERR_INVALID_ARGUMENT`, result 0, and no draw. |
| RSO-44 | `random_beta(2.0f, 3.0f)` | Success and a finite result in [0,1]. Existing exact-reference comparisons use another parameter pair. |
| RSO-45 | `random_chi_squared(4.0f)` | Success and a finite nonnegative result. Existing exact-reference comparisons use another shape. |
| RSO-46 | `random_poisson(128.0)` with a scripted sampler result of `int64_t(INT32_MAX) + 1`. | Return `FT_ERR_OUT_OF_RANGE` and zero result. Prove that the owned mutex was released, using an enabled stream plus the scoped sampler result seam. |
| RSO-47 | `random_beta(2.0f, 2.0f)` with both gamma draws scripted to `FLT_MAX`. | Success and exactly 0.5. The float sum overflows and loses the ratio. This targets the stream implementation separately from RGSAMP-21. |

For the two product Poisson cases use `math_exp(-rate)` to compute the stopping threshold. Sampled overflow needs the scoped result seam from the global sampler review applied to the stream delegate. Keep that separate from the existing large-rate input rejection.

The current stream exponential and binomial preflights allow NaN past their ordered comparisons, and exponential also accepts an infinite rate. Their explicit status values should agree with the invalid parameter guards for each function.

**47 ordinary registrations.** The previous 12 candidate rows grouped independent inputs. This ledger gives each input its own ID before intake.
