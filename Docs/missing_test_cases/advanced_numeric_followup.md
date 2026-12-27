# Advanced numeric conversion follow-up

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

Static review of the native Windows workspace. This sheet covers direct `adv_atoi` input cases not asserted by an existing Advanced test body. Each ID is one input and one independently observable result. No source, tests, or builds were changed or run.

`test_adv_atoi_parses_number` checks a positive value. `test_adv_atoi_accepts_explicit_sign` checks `+42`. `test_adv_atoi_rejects_invalid_input` checks malformed text, leading whitespace, and null. `test_adv_atoi_allocation_failure` checks a valid value whose result allocation is denied. These bodies do not check negative input, zero, signed limits, or range rejection. The `ft_atoi` wraparound test does not cover `adv_atoi`, which validates the complete input with `ft_validate_int` before calling `ft_atoi`.

| ID | Input and required assertions |
|---|---|
| AN-01 | Call `adv_atoi("-42")`. Assert a nonnull pointer, value `-42`, then free it with `cma_free`. |
| AN-02 | Call `adv_atoi("0")`. Assert a nonnull pointer, value `0`, then free it with `cma_free`. |
| AN-03 | Call `adv_atoi("-2147483648")`. Assert a nonnull pointer, value `std::numeric_limits<int32_t>::min()`, then free it with `cma_free`. |
| AN-04 | Call `adv_atoi("2147483647")`. Assert a nonnull pointer, value `std::numeric_limits<int32_t>::max()`, then free it with `cma_free`. |
| AN-05 | Call `adv_atoi("-2147483649")`. Assert a null result and no allocation attempt. |
| AN-06 | Call `adv_atoi("2147483648")`. Assert a null result and no allocation attempt. |

For AN-05 and AN-06, use `test_cma_failure_controller` around the call and assert the allocation attempt count remains unchanged. This distinguishes range rejection in `ft_validate_int` from a later allocation failure.

The existing allocation-failure body is correctly aimed at the result allocation. `cma_set_alloc_limit(1)` is a maximum request-size cap, not a fail-the-Nth-allocation hook. For valid input `"99"`, `adv_atoi` passes validation and requests `sizeof(int32_t)` from `cma_malloc`, which exceeds the cap. A focused strengthening can clear `g_cma_malloc_failure_for_test` before the call, then assert null and record `size == sizeof(int32_t)`, `allocation_limit == 1`, and `error == FT_ERR_NO_MEMORY` before resetting the cap. This records the intended failed request.

New missing registrations: **6**. Existing-body correction: **1**. The correction removes `adv_atoi` bounds from the covered claim in `advanced_core.md`; the current `ft_atoi` wraparound test covers a different API and behavior.
