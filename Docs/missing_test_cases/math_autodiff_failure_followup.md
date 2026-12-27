# Math autodiff guard and failure checkpoints

[Math automatic differentiation failures draft registrations](math_ad_faults_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math automatic differentiation guards draft registrations](math_ad_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

The [implementation](../../Modules/Math/math_autodiff.cpp), [dual-number header](../../Modules/Math/ft_dual_number.hpp), [autodiff bodies](../../Test/Test/test_math_autodiff.cpp), and [dual-number bodies](../../Test/Test/test_math_dual_number_lifecycle.cpp) establish the covered routes. The [owner ledger](math_owners.md) owns lifecycle initialization, copy/move and mutex setup. The [ordinary follow-up](math_autodiff_remaining.md) owns successful formulas and null-argument validation.

## Gradient staging and callback failures

Use initialized inputs and a distinct initialized gradient containing sentinel 11. Use scalar output initialized to 20. For a small fixture, use point [3, 7] and callback `x[0] * x[0] + x[1]`; retry returns value 16 and gradient [6, 1]. Keep all callback counters and values outside the injection. In all failure rows preserve point, gradient length and samples, and the scalar sentinel. Verify tracked allocations after the API returns and before controller cleanup. For lock failures track the exact target and the acquisition occurrence with the [recursive lock fixture](cpp_big_number_arithmetic_locks.md). Clear any test hooks before retry and make ownership checks before side-effecting accessors.

For allocation rows, resize the point to 16 elements before activation, with zeros beyond the first two coordinates. The first request is the dual input vector's `16 * sizeof(ft_dual_number)` bytes. The next is 128 bytes for the pending partial derivatives. A successful callback in each coordinate iteration allocates exactly one owning dual result, immediately deleted by the routine. The final gradient resize requests 128 bytes. Count callback entries and record allocation request sizes at hook entry, including failures.

| ID | Stage | Exact result |
|---|---|---|
| MADF-01 | Permit dual input reserve, fail allocation 2 for the pending partials vector. | `FT_ERR_NO_MEMORY`. Callback never runs and dual input storage is released. |
| MADF-02 | Permit both working allocations and 16 callback result owners. Fail allocation 19 during final gradient resize. | `FT_ERR_NO_MEMORY`. Callback ran 16 times. All work storage returns to baseline and no prior output changes. |
| MADF-03 | Callback deliberately returns null on coordinate 2 after allocating and returning a valid result on coordinate 1. | `FT_ERR_NO_MEMORY`, two callbacks, zero retained allocations. The first partial remains unpublished. |
| MADF-04 | Synchronized point's outer lock fails at entry to input staging. | Exact lock error. No callback or partial publication. |
| MADF-05 | Outer point acquisition succeeds and the second lock attempt for `point.size()` fails. | Exact lock error, outer lock released, no resize or callback. |
| MADF-06 | Use the small point. Fail the third lock attempt on the point, during `point.begin()`, after size and dual input reserve succeed. | Exact lock error and outer lock released before any coordinate read or callback. |
| MADF-07 | Only the result vector is synchronized. Fail its outer lock at publication. | Exact lock error after two callbacks. Prior logical output and value unchanged. |
| MADF-08 | Outer result lock succeeds and the second result lock attempt for `gradient.resize()` fails. | Exact lock error, outer lock released, resize not applied. Prior logical output and value unchanged. |
| MADF-09 | Corrected checked publication returns a destination-access error after the result owner lock succeeds. | Return exact status and preserve prior gradient shape and samples, as required by the [README](../../Modules/Math/README.md). Current publication can resize prior to a failed access. Use a scoped error at the corrected checked publication step, before committing any change. |
| MADF-10 | Successful gradient call with `value == ft_nullptr`. | Return success and produce [6, 1]. A spy callback confirms two evaluations and correct alternating seeds. |
| MADF-11 | Return an owning dual result whose mutex fails on `read_result()` in the first gradient callback. | Exact lock error, output untouched and callback result disposed of. Have the callback enable its result mutex before arming the one-shot read fault. |
| MADF-12 | For univariate input, callback deliberately returns null. | `FT_ERR_NO_MEMORY`, existing value and derivative unchanged, one callback. |
| MADF-13 | Univariate callback returns an owning result with a selected read lock failure. | Exact lock error, existing scalars unchanged and callback result disposed of. |

The existing gradient failure body rejects allocation 1 at `dual_inputs.reserve` with its 32-coordinate input. Strengthen it to record the exact request, verify no callback runs, and retry the unchanged positive input shape with the cap cleared. This is one existing-body correction. The later allocation and callback checkpoints above retain distinct registrations.

## Scalar result ownership and error reporting

For allocation denial, use the CMA controller to reject the first ordinary request after fixture setup, verify the denied size is `sizeof(ft_dual_number)`, and restore the fault before retry. Capture the class diagnostic using a live reference before reading any values. Expect no unpublished result owner on a failed allocation.

| ID | Public operation | Expected failure |
|---|---|---|
| MADF-14 | `ft_dual_number::constant(2.5)` | Null and `FT_ERR_NO_MEMORY` from the class diagnostic. |
| MADF-15 | `ft_dual_number::variable(2.5)` | Null and `FT_ERR_NO_MEMORY`. |
| MADF-16 | Live input `apply_sin()` | Null and `FT_ERR_NO_MEMORY`, original value and derivative preserved. |
| MADF-17 | Live input `apply_cos()` | Null and `FT_ERR_NO_MEMORY`, original value and derivative preserved. |
| MADF-18 | Live input `apply_exp()` | Null and `FT_ERR_NO_MEMORY`, original value and derivative preserved. |
| MADF-19 | Positive live input `apply_log()` | Null and `FT_ERR_NO_MEMORY`, original value and derivative preserved. |
| MADF-20 | Convert a successful arithmetic proxy to `ft_dual_number *` | Null and `FT_ERR_NO_MEMORY`, original proxy remains valid. |
| MADF-21 | Convert a valid proxy whose test-visible nested value has a synchronized source lock failure | Allow the candidate allocation and fail nested copy acquisition. Method returns null and sets `FT_ERR_INITIALIZATION_FAILED` as its current public mapping. Verify candidate reclaimed and source preserved before retry. |
| MADF-22 | `value()` on synchronized input, inject the sole acquisition failure | Return zero and record exact lock error. Retry returns original nonzero value. |
| MADF-23 | `derivative()` on synchronized input, inject the sole acquisition failure | Return zero and record exact lock error. Retry returns original nonzero derivative. |

## Public lifecycle guards

U is a real default-constructed value. D is an initialized value followed by successful destroy. All nontarget objects are live. For a guard reached after the public function creates owners, use [the Windows child abort fixture](test_abort_helper_windows_reliability.md). The gradient output guards use a valid nonempty point and a valid callback so execution reaches output publication. Keep the existing copy/move lifecycle cases under their owner IDs.

| ID | Public function | Inactive operand or receiver |
|---|---|---|
| MADG-01 | `ft_dual_number::operator+` | receiver U |
| MADG-02 | `ft_dual_number::operator+` | receiver D |
| MADG-03 | `ft_dual_number::operator+` | right operand U |
| MADG-04 | `ft_dual_number::operator+` | right operand D |
| MADG-05 | `ft_dual_number::operator-` | receiver U |
| MADG-06 | `ft_dual_number::operator-` | receiver D |
| MADG-07 | `ft_dual_number::operator-` | right operand U |
| MADG-08 | `ft_dual_number::operator-` | right operand D |
| MADG-09 | `ft_dual_number::operator*` | receiver U |
| MADG-10 | `ft_dual_number::operator*` | receiver D |
| MADG-11 | `ft_dual_number::operator*` | right operand U |
| MADG-12 | `ft_dual_number::operator*` | right operand D |
| MADG-13 | `ft_dual_number::operator/` | receiver U |
| MADG-14 | `ft_dual_number::operator/` | receiver D |
| MADG-15 | `ft_dual_number::operator/` | right operand U |
| MADG-16 | `ft_dual_number::operator/` | right operand D |
| MADG-17 | `ft_dual_number::apply_sin` | receiver U |
| MADG-18 | `ft_dual_number::apply_sin` | receiver D |
| MADG-19 | `ft_dual_number::apply_cos` | receiver U |
| MADG-20 | `ft_dual_number::apply_cos` | receiver D |
| MADG-21 | `ft_dual_number::apply_exp` | receiver U |
| MADG-22 | `ft_dual_number::apply_exp` | receiver D |
| MADG-23 | `ft_dual_number::apply_log` | receiver U |
| MADG-24 | `ft_dual_number::apply_log` | receiver D |
| MADG-25 | `ft_dual_number::value` | receiver U |
| MADG-26 | `ft_dual_number::value` | receiver D |
| MADG-27 | `ft_dual_number::derivative` | receiver U |
| MADG-28 | `ft_dual_number::derivative` | receiver D |
| MADG-29 | `ft_dual_number::enable_thread_safety` | receiver U |
| MADG-30 | `ft_dual_number::enable_thread_safety` | receiver D |
| MADG-31 | `ft_dual_number::disable_thread_safety` | receiver U |
| MADG-32 | `ft_dual_number::disable_thread_safety` | receiver D |
| MADG-33 | `ft_dual_number::is_thread_safe` | receiver U |
| MADG-34 | `ft_dual_number::is_thread_safe` | receiver D |
| MADG-35 | `ft_dual_number::get_error` | receiver U |
| MADG-36 | `ft_dual_number::get_error_str` | receiver U |
| MADG-37 | `math_autodiff_gradient` | point U |
| MADG-38 | `math_autodiff_gradient` | point D |
| MADG-39 | `math_autodiff_gradient` | output gradient U |
| MADG-40 | `math_autodiff_gradient` | output gradient D |

Count **63 independent cases**, including 40 lifecycle, and one existing-body correction.
