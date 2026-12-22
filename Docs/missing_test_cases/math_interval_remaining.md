# Math interval arithmetic: remaining test inventory

Static Windows source and assertion-body review of `Math/math_interval.hpp`, `math_interval.cpp`, `test_math_interval.cpp`, the Math helper ledger, and `Math/README.md`. No source/tests changed and no build or test was run. MATH-INT-01–03 in [`math.md`](math.md) are excluded as already admitted cases.

## Distinct finite behavior candidates

Each row describes one independently runnable `FT_TEST` with exact setup and assertions. These are source-backed arithmetic behaviors absent from the current bodies. Because the README documents interval operations only at a high level, the assertions below are limited to ordinary finite inputs and directly evident closed-bound arithmetic.

| ID | Status | Exact fixture and expected assertions | Existing-body gap |
|---|---|---|---|
| MATH-INT-R01 | MISSING | `ft_interval_create(2.5, 2.5)` returns success with both endpoints `2.5`. | Direct creation currently tests a non-degenerate range and reversed bounds. The wide-geometry test constructs a singleton but checks only its midpoint. |
| MATH-INT-R02 | MISSING | `ft_interval_from_measurement(3.0, 0.25)` returns success with bounds `2.75` and `3.25`. | Measurement construction is used indirectly in linear propagation; no body checks the constructor’s own returned interval. |
| MATH-INT-R03 | MISSING | For `[2,5] - [1,3]`, `ft_interval_subtract` returns success with `[ -1, 4 ]`. | No direct subtraction assertion exists. The expected lower is `2-3`; upper is `5-1`. |
| MATH-INT-R04 | MISSING | `ft_interval_propagate_linear` with one component `[2,4]`, sensitivity `-2`, count `1`, returns success with `[-8,-4]`. | Current linear propagation includes a negative coefficient, but only in a two-component fixture; this isolates endpoint reversal for a single component. |
| MATH-INT-R05 | MISSING | `ft_interval_widen([2,4], 0.0)` returns success and preserves `[2,4]`. | Existing widening only checks positive expansion. |
| MATH-INT-R06 | MISSING | `ft_interval_contains([2,4], 2)` returns 1. | Existing membership checks exercise interior and exterior points. |
| MATH-INT-R07 | MISSING | `ft_interval_contains([2,4], 4)` returns 1. | Independently verifies the inclusive upper comparison. |
| MATH-INT-R08 | MISSING | `ft_interval_get_error` on a successful interval returns `FT_ERR_SUCCESS`. | Existing test bodies inspect the public error field directly. |
| MATH-INT-R09 | MISSING | `ft_interval_get_error` on `ft_interval_create(3,-1)` returns `FT_ERR_INVALID_ARGUMENT`. | Uses the existing reversed-bounds error without assuming additional invalid-input policy. |
| MATH-INT-R10 | MISSING | `ft_interval_get_error_str` on a successful interval returns the project message for `FT_ERR_SUCCESS`. | Compare to `ft_strerror(FT_ERR_SUCCESS)`. No interval string getter assertion exists. |
| MATH-INT-R11 | MISSING | `ft_interval_get_error_str` on the reversed-bounds result returns the project message for `FT_ERR_INVALID_ARGUMENT`. | Verify error formatting through the interval public API. |

## Policy holds: do not count as missing behavior yet

| Candidate | Source observation | Why unresolved |
|---|---|---|
| NaN/reversed bounds at `ft_interval_create`; NaN or negative absolute error in measurement/widen | Creation’s `!(lower <= upper)` rejects unordered/reversed bounds; measurement and widen reject values failing `absolute_error >= 0.0`. | README does not define these invalid-input categories or required error representation. `math.md` already marks NaN bounds and negative absolute error provisional. |
| NaN sensitivities or non-finite sensitivity propagation | Sensitivity sign dispatch uses `sensitivity >= 0.0`; NaN falls into the negative branch, and resulting NaN sums are rejected by final `ft_interval_create`. | No documented finite/NaN policy for `ft_interval_propagate_linear`. |
| Infinite endpoint arithmetic in create/add/subtract/widen/propagate; overflow from finite endpoints | These functions pass calculated endpoints through `ft_interval_create`; ordering can accept infinities, while NaN/reversed outputs fail. | README’s explicit undefined-endpoint rule is tied to multiplication/division. It does not settle overflow, infinity acceptance, or all-operation NaN behavior. |
| Existing error interval passed into add/subtract/multiply/divide/widen/propagate; conflicting errors | Operations return an encountered operand/component error; binary helper gives left error precedence. Widen returns the input error unchanged. | Public field exists, but exact propagation and precedence are expressly excluded in `math.md` pending contract. |
| `ft_interval_contains` on an error interval; midpoint/radius on an error interval | Contains returns false; midpoint/radius return `0.0`. | No public documentation defines these fallback values. |
| Null pointer to `ft_interval_get_error` / `ft_interval_get_error_str` | Null get-error returns `FT_ERR_INVALID_ARGUMENT`; get-error-string delegates to `ft_strerror` for that code. | `math.md` already marks null error-query pointer behavior provisional; no explicit public interval contract establishes this guard. |
| Zero components and null arrays in `ft_interval_propagate_linear` | Null pointers are rejected even when count is zero; non-null pointers with zero count produce `[0,0]`. | Empty-input and pointer requirements are not documented. |
| Divide singleton denominator at either exact zero endpoint | Inclusive divisor check rejects it. | Already represented by MATH-INT-01 and MATH-INT-02; intentionally excluded here. |
| NaN quotient from singleton `+inf / +inf`; NaN product from `0 * inf` | Endpoint helper rejects NaN; test body already covers the multiplication case. | NaN quotient case is already represented by MATH-INT-03. No additional NaN operation should be inferred without contract. |

## Test-body reconciliation

Current `test_math_interval.cpp` bodies cover: valid and reversed creation; one ordinary addition; multiplication across mixed signs; a denominator crossing zero; two-component measurement-based linear propagation with positive and negative sensitivities; interior/outside geometry; positive widening; signed and subnormal division; and a wide-geometry / `0 * infinity` indeterminate product. No direct successful subtraction, direct successful measurement-constructor, singleton creation, zero widening, endpoint containment, or null error-query assertion appears in that file.

Count **11 ordinary cases**.
