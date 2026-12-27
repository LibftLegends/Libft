# Math low-level public helper audit

[Math transform and interval boundaries draft registrations](math_transforms_drafts.md) are awaiting compilation and execution. The original audit follows.

Count-only audit of public non-lifecycle helpers declared by `Libft/Modules/Math/math.hpp`, `math_fft.hpp`, and `math_interval.hpp`, matched to actual source and `FT_TEST` bodies. This expands the Math helper slice of `tmp/libft_perf_review/missing-tests-count-math.md`. The focus is exact success, rejection, and documented boundary behavior.

No production, test, or build files were changed. No builds or tests were run. Native Windows source inspection only. `Libft/AGENTS.md`, the Math README, public headers, implementation files, and Math-prefixed test bodies were inspected.

## Counted source-backed gaps

Each row is one public API behavior suitable for one independently runnable `FT_TEST`. When a guard rejects a single invalid input-shape category, multiple representative malformed inputs may be asserted together in that one test. No hidden overflow, NaN propagation, or endpoint convention is inferred beyond the documented contract.

| ID | Status | One-test behavior | Contract and body evidence |
|---|---|---|---|
| MATH-FFT-01 | MISSING | `math_fft` rejects an empty real input with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires nonempty input. Dispatcher rejects zero length before output reserve/resize. `test_math_fft.cpp` has no empty-input assertion. |
| MATH-FFT-02 | MISSING | `math_fft` rejects a non-power-of-two input length with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires power-of-two lengths. Dispatcher checks `(length & (length - 1U)) != 0U` before output mutation. Existing transform lengths are 16 and 2. |
| MATH-FFT-03 | MISSING | `math_fft` rejects unequal real and imaginary input lengths with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires equal input lengths. Dispatcher checks the imaginary input length before output mutation. No body asserts mismatched input sizes. |
| MATH-FFT-04 | MISSING | `math_ifft` rejects an empty real input with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires nonempty input; inverse delegates to the dispatcher. No IFFT empty-input assertion found. |
| MATH-FFT-05 | MISSING | `math_ifft` rejects a non-power-of-two input length with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires power-of-two lengths; inverse delegates to the dispatcher. No IFFT non-power-of-two assertion found. |
| MATH-FFT-06 | MISSING | `math_ifft` rejects unequal real and imaginary input lengths with `FT_ERR_INVALID_ARGUMENT` and preserves preexisting output samples. | README requires equal input lengths; inverse delegates to the dispatcher. No IFFT mismatched-input assertion found. |
| MATH-FFT-07 | MISSING | `math_fft` with one real and one imaginary sample succeeds and returns the unchanged length-one complex value. | README permits any nonempty power-of-two size; one is the smallest valid size. The forward transform loop has no iterations at length one. Existing success inputs use lengths 2 and 16 only. |
| MATH-FFT-08 | MISSING | `math_ifft` with one real and one imaginary sample succeeds and returns the unchanged length-one complex value. | At length one, inverse scaling multiplies each sample by `1.0 / 1.0`, and no transform loop runs. Existing inverse successes use length 16 and length 2 only. |
| MATH-CONV-01 | MISSING | `math_convolution` rejects an empty first operand with `FT_ERR_INVALID_ARGUMENT` and preserves the prior result. | README requires nonempty vectors. Source checks `first_length == 0U` before workspace creation or result resize. No empty-first assertion found. |
| MATH-CONV-02 | MISSING | `math_convolution` rejects an empty second operand with `FT_ERR_INVALID_ARGUMENT` and preserves the prior result. | Same public nonempty-input contract, separately checks `second_length == 0U`; no empty-second assertion found. |
| MATH-CONV-03 | MISSING | `math_convolution` permits the result to alias the second operand and produces the full expected convolution. | README explicitly says result may alias either input. `test_math_convolution_matches_coefficients_and_supports_alias` aliases the first operand only; the second-input alias branch has no body assertion. |
| MATH-INT-01 | MISSING | `ft_interval_divide` rejects a denominator whose lower endpoint is exactly zero, such as `[0,1]`, with `FT_ERR_INVALID_ARGUMENT`. | README says division rejects intervals containing zero. Source includes the lower-endpoint comparison `right.lower <= 0.0`. Existing crossing test uses `[-1,1]`, not a zero lower endpoint. |
| MATH-INT-02 | MISSING | `ft_interval_divide` rejects a denominator whose upper endpoint is exactly zero, such as `[-1,0]`, with `FT_ERR_INVALID_ARGUMENT`. | Source includes the upper-endpoint comparison `right.upper >= 0.0`. Existing crossing test uses `[-1,1]`, not a zero upper endpoint. |
| MATH-INT-03 | MISSING | `ft_interval_divide` rejects an otherwise zero-excluding division whose endpoint arithmetic produces NaN (for example singleton positive infinity divided by singleton positive infinity). | README says interval operations reject undefined endpoint results; source routes the deterministic NaN quotient through `ft_interval_endpoint_bounds` and returns `FT_ERR_INVALID_ARGUMENT`. Existing `test_interval_handles_wide_geometry_and_indeterminate_inputs` exercises only multiplication’s `0 * infinity` failure. |

**Count for this audited helper slice: 14 MISSING.** These are new local candidates, not yet admitted to the parent’s accepted count. No PROVISIONAL row is included in that count.

## Explicitly excluded or unresolved candidates

| Candidate | Disposition | Why it is not counted here |
|---|---|---|
| `math_validate_int(const char *)` | Excluded / shared owner | `math_validate_int` is a one-line wrapper around `ft_validate_int` from Basic. Basic parser coverage owns the shared sign/digit/range semantics; do not duplicate that case under Math. |
| Roll parser and dice sampler | Excluded / shared RNG and parser scope | `math_eval` and `math_roll` have grammar, rejection, precedence, dice and overflow assertions. Random result/distribution behavior belongs to RNG coverage, not a second Math registration. |
| `math_gcd`/`math_lcm`, including signed minima and overflow | COVERED | `test_math_gcd.cpp` and `test_math_lcm.cpp` directly cover negatives, zero, signed minimum, overflow/saturation and reduce-before-multiply. |
| Factorial int32/int64 widths | COVERED | `test_math_factorial.cpp` covers zero, negatives, exact representable bounds, overflow and recovery for both widths. Header’s platform-only `long` forwarding overload is not compiled on Windows and is not an independent Windows case. |
| `math_abs`, `math_absdiff`, `math_average` overload boundaries | COVERED | Bodies in `test_math_abs.cpp`, `test_math_absdiff.cpp`, and `test_math_average.cpp` cover signed minima, large deltas, opposite-sign extremes, integer truncation and floating midpoint overflow/underflow. Platform `long` forwarding overloads are Apple-only and excluded from this Windows audit. |
| `ft_mean`, `ft_median`, `ft_mode`, variance/stddev and geometric/harmonic means | COVERED for documented semantics | `test_math_statistics.cpp` covers positive, empty-array return values, invalid geometric/harmonic inputs, tie/epsilon ordering, NaN barriers and signed zero order. No null-pointer behavior is documented, so it is not proposed. |
| Quadratic `a == 0`, `a == b == 0` and root multiplicity convention | PROVISIONAL / contract gap | `test_math_polynomial.cpp` covers two real roots and extreme discriminant scaling, including invalid underflow-scale coefficients. The README does not define whether degenerate equations are invalid, linearized, or have no roots; source-only behavior is not promoted into a contract. |
| Cubic spline duplicate/non-increasing knots | PROVISIONAL / input contract gap | `math_polynomial.cpp` validates knot count and increasing x values, but the README does not specify the exact invalid-knot error/output contract. Existing spline cases cover successful interpolation, nonuniform cubic reproduction, clamping, move and allocation failure. |
| `math_autodiff_gradient` empty point vector | PROVISIONAL / output-shape contract gap | Existing tests cover aliasing point/gradient and callback/allocation error output preservation. The README does not define the expected empty-gradient shape or error. |
| Interval negative absolute error, NaN bounds, null error-query pointer | PROVISIONAL / undocumented inputs | Implementations reject or normalize some of these inputs, but the public README does not establish a stable contract for each. The counted interval cases above are grounded in explicit documented behavior. |
| Interval propagated-error code and invalid interval input combinations | Excluded pending contract | `_error_code` is public and operations propagate it in source, but expected precedence/output formatting across multiple erroneous operands is not described or tested. No missing behavior asserted. |
| Linear algebra lifecycle duplicate destroy/self-move | Separate lifecycle scope | Prior Math lifecycle rows `MATH-01`–`MATH-06` concern `ft_dual_number`, `ft_cubic_spline`, and vectors/matrices/quaternion. They are intentionally not folded into this low-level helper count. Any global intake must reconcile those separately against current bodies and the authoritative `Libft/AGENTS.md` lifecycle rules. |

## Existing test-body inventory used for scope

- Scalar/numeric helper bodies: `test_math_abs.cpp`, `test_math_absdiff.cpp`, `test_math_acos.cpp`, `test_math_angle_conversion.cpp`, `test_math_average.cpp`, `test_math_clamp.cpp`, `test_math_exp.cpp`, `test_math_fabs.cpp`, `test_math_factorial.cpp`, `test_math_fmod.cpp`, `test_math_gcd.cpp`, `test_math_infinity.cpp`, `test_math_isnan.cpp`, `test_math_lcm.cpp`, `test_math_log.cpp`, `test_math_min_max.cpp`, `test_math_nan.cpp`, `test_math_pow.cpp`, `test_math_signbit.cpp`, `test_math_sqrt.cpp`, and `test_math_trig.cpp`.
- Other helper bodies: `test_math_statistics.cpp`, `test_math_polynomial.cpp`, `test_math_fft.cpp`, `test_math_interval.cpp`, and `test_math_autodiff.cpp`.
- Roll/parser bodies: `test_math_eval.cpp`, `test_math_roll.cpp`, `test_math_roll_validate.cpp`, `test_math_roll_validate_utils.cpp`, and `test_math_roll_utilities.cpp`.
- Big-number GCD/LCM methods have dedicated bodies in `test_math_big_number.cpp`; they are distinct from scalar overloads but no untested public overload gap was confirmed in this pass.

## Source contracts referenced

- `Math/README.md`: FFT and inverse FFT require equally sized, nonempty power-of-two vectors; outputs must differ; output may alias input. Convolution requires nonempty real vectors and permits result aliasing either input. Interval division rejects intervals containing zero; interval multiplication/division reject undefined endpoint results.
- `Math/math_fft.cpp`: invalid input shape checked before output mutation; convolution checks either empty input before workspace creation and result resize.
- `Math/math_interval.cpp`: divisor zero-range test is inclusive; undefined NaN endpoint results return an invalid-argument interval.
- `Math/math_validate_int.cpp`: delegates directly to `ft_validate_int`; this justifies owner deduplication.
