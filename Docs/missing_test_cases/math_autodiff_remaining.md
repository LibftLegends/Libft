# Math autodiff remaining ordinary cases

[Math automatic differentiation results draft registrations](math_ad_results_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows source and test-body inventory for `math_autodiff.cpp`, `ft_dual_number.hpp`, and Math tests. This is separate from the owner lifecycle inventory in [math_owners.md](math_owners.md) and the Math helper ledger in [math.md](math.md). No source/tests/builds were changed or run.

Each MISSING row is one independently registerable outcome. Fixtures below are suggestions that use live initialized values and assertions on the proxy/result; avoid adding lifecycle variants already inventoried in `math_owners.md`.

## Accepted ordinary outcome candidates

| ID | Status | One-test outcome | Exact fixture and body evidence |
|---|---|---|---|
| MATH-AD-01 | MISSING | `ft_dual_number::constant(x)` returns a live value `x` with derivative zero. | `constant(2.5)`, assert non-null, value `2.5`, derivative `0`; delete result. No factory assertion in `test_math_dual_number_lifecycle.cpp` or `test_math_autodiff.cpp`. |
| MATH-AD-02 | MISSING | `ft_dual_number::variable(x)` returns a live value `x` with derivative one. | `variable(2.5)`, assert non-null, value `2.5`, derivative `1`; delete result. |
| MATH-AD-03 | MISSING | Addition computes value and derivative sums. | Initialize `(2,3)` and `(5,7)`; convert `left + right` to pointer; assert `(7,10)`, delete. Current tests use addition inside a callback but do not assert its result directly. |
| MATH-AD-04 | MISSING | Subtraction computes value and derivative differences. | Initialize `(5,7)` and `(2,3)`; assert `left - right` produces `(3,4)`. No direct subtraction assertion found. |
| MATH-AD-05 | MISSING | Multiplication applies the product rule. | Initialize `(2,3)` and `(5,7)`; assert `left * right` produces `(10,29)`. Callback coverage uses square multiplication but observes only the aggregate gradient. |
| MATH-AD-06 | MISSING | Division by a finite nonzero denominator computes quotient and quotient derivative. | Initialize `(6,4)` and `(2,1)`; assert `left / right` produces `(3,0.5)`. Existing division tests cover divide-by-zero and extreme derivative scales, not this ordinary finite formula. |
| MATH-AD-07 | MISSING | Division rejects a denominator at the inclusive epsilon boundary `abs(value) == 1e-12`. | Use denominator `(1e-12,0)` and assert proxy error `FT_ERR_DIVIDE_BY_ZERO`; implementation uses `<= DENOMINATOR_EPSILON`. Existing zero-denominator case does not pin the threshold boundary. |
| MATH-AD-08 | MISSING | `apply_sin()` returns `sin(x)` and `cos(x) * x'`. | Use `(0.5,2)`, assert successful result value/derivative against `std::sin(0.5)` and `2*std::cos(0.5)`. |
| MATH-AD-09 | MISSING | `apply_cos()` returns `cos(x)` and `-sin(x) * x'`. | Use `(0.5,2)`, assert successful result value/derivative against `std::cos(0.5)` and `-2*std::sin(0.5)`. |
| MATH-AD-10 | MISSING | `apply_exp()` returns `exp(x)` and `exp(x) * x'` for a finite input. | Use `(1,2)`, assert value `e` and derivative `2e`. |
| MATH-AD-11 | MISSING | `apply_log()` succeeds for a positive input and returns `log(x)` and `x'/x`. | Use `(2,3)`, assert success, value `log(2)`, derivative `1.5`. Existing invalid-log tests assert propagated failure, not successful log output. |
| MATH-AD-12 | MISSING | `math_autodiff_univariate` seeds derivative one and publishes a successful callback's value and derivative. | Callback computes `input * input` and returns a heap result; call at `3`, assert success/value `9`/derivative `6`. Existing univariate case covers only callback result error and output preservation. |
| MATH-AD-13 | MISSING | `math_autodiff_univariate` rejects a null callback while preserving output scalars. | Call with null function and sentinel value/derivative pointers; assert `FT_ERR_INVALID_ARGUMENT` and unchanged sentinels. No null-input assertion found. |
| MATH-AD-14 | MISSING | `math_autodiff_univariate` rejects a null value output pointer. | Valid callback, non-null derivative pointer, null value pointer; assert invalid argument. Source groups this with null callback/derivative validation; no body covers it. |
| MATH-AD-15 | MISSING | `math_autodiff_univariate` rejects a null derivative output pointer. | Valid callback, non-null value pointer, null derivative pointer; assert invalid argument. |
| MATH-AD-16 | MISSING | `math_autodiff_gradient` rejects a null callback and preserves gradient/value outputs. | Initialized point/gradient with sentinels; call null function; assert invalid argument and unchanged outputs. Existing gradient tests cover callback result and allocation failures, not null function. |

The three univariate null-argument rows use separate registrations. For AD-14 and AD-15, verify the remaining non-null output retains its sentinel and the valid callback is never invoked. AD-07 verifies the precise current division threshold.

## Already covered / excluded from these candidates

- `math_autodiff_gradient` point/output alias success is covered by `test_math_autodiff_gradient_accepts_same_input_and_output_vector`.
- Gradient callback-result error and allocation failure preserve prior outputs in `test_math_autodiff_gradient_keeps_outputs_on_callback_and_allocation_errors`.
- Univariate callback math-error propagation and scalar output preservation are covered by `test_math_autodiff_univariate_propagates_result_error`.
- Divide-by-zero proxy error is covered by `test_math_dual_number_proxy_chain_propagates_error`; extreme quotient scales are covered by `test_math_dual_number_quotient_handles_extreme_derivative_scales`.
- Existing lifecycle, move-lock and thread-safety cases belong to `math_owners.md`; do not duplicate them here.
- `math_autodiff_gradient` empty point behavior remains PROVISIONAL as recorded in `math.md`: the Math README does not define whether an empty point yields an empty gradient or an error.
- Finite overflow/underflow and NaN/infinity propagation for sin/cos/exp/log and arithmetic are not included: no documented contract in the reviewed README establishes the expected outcomes. Unary `log(0)` is also not promoted separately from the already-covered negative-log failure without a documented boundary contract.

## Review scope

`test_math_autodiff.cpp` contains three tests, covering gradient aliasing, univariate result-error propagation, and gradient callback/allocation output preservation. `test_math_dual_number_lifecycle.cpp` contains direct lifecycle/thread-safety tests, a divide-by-zero proxy chain, extreme quotient derivatives, math-error transfer, and a move lock failure. This ledger adds **16 ordinary cases**.
