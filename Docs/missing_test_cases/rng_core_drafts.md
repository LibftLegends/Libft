# RNG core tests awaiting verification

23 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The two [legacy fallback tests](../../Test/Test/test_rng_random_seed.cpp) retain their registration names but now assert the exact two-draw result and engine position. They are excluded from the new count. RNG-32 is already tracked as CER-01.

| Checklist | Registration |
| --- | --- |
| [RCF-01](rng_core_followup.md) | [test_rng_core_scalar_range](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-20](rng.md) | [test_rng_core_numeric_null](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-21](rng.md) | [test_rng_core_text_null](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-22](rng.md) | [test_rng_core_sequence_null](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-23](rng.md) | [test_rng_core_reversed_range](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-24](rng.md) | [test_rng_core_integer_null](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-25](rng.md) | [test_rng_core_float_null](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-26a](rng.md) | [test_rng_core_integer_empty](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-26b](rng.md) | [test_rng_core_float_empty](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-27a](rng.md) | [test_rng_core_integer_locked](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-27b](rng.md) | [test_rng_core_float_locked](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-28](rng.md) | [test_rng_core_float_scalar_locked](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-29](rng.md) | [test_rng_core_exponential_zero](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-30](rng.md) | [test_rng_core_poisson_zero](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-31](rng.md) | [test_rng_core_null_fallback](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-35](rng.md) | [test_rng_core_get_random_element_empty](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-36](rng.md) | [test_rng_core_get_random_element_populated](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-37](rng.md) | [test_rng_core_pop_random_element_empty](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-38](rng.md) | [test_rng_core_pop_random_element_populated](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-45](rng.md) | [test_rng_core_weight_zero](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-45b](rng.md) | [test_rng_core_weight_negative](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-46](rng.md) | [test_rng_core_growth_retry](../../Test/Test/test_rng_core_boundaries.cpp) |
| [RNG-47](rng.md) | [test_rng_core_copy_retry](../../Test/Test/test_rng_core_boundaries.cpp) |
