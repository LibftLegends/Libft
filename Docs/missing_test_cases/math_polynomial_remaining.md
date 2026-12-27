# Math polynomial and spline remaining cases

[Math polynomial and spline guards draft registrations](math_polynomial_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows source/test inventory of the ordinary public polynomial, Bezier, spline-build/evaluation, and integration APIs declared in `ft_cubic_spline.hpp`. This is a local candidate sheet; it does not modify the parent Math ledgers. Each MISSING row is one independently registered outcome. Lifecycle owner cases already counted in `math_owners.md` are excluded. No tests or builds were run.

## Source-backed candidates

| ID | Status | One-test outcome | Evidence and test shape |
|---|---|---|---|
| POLY-R-01 | MISSING | `math_polynomial_evaluate` on an initialized empty coefficient vector returns `FT_ERR_INVALID_ARGUMENT` and writes `0.0` to the result. | `math_polynomial_coefficients` rejects count zero; no empty-polynomial test exists. |
| POLY-R-02 | MISSING | Newton root search with `max_iterations == 0` returns `FT_ERR_INVALID_ARGUMENT` and zeroes the root output. | Use coefficients of `x^2 - 2` and valid positive tolerance. Public guard runs before accessing the vector. |
| POLY-R-03 | MISSING | Newton iteration that cannot converge within its positive iteration limit returns `FT_ERR_INVALID_OPERATION` and exposes the final iterate. | Use coefficients [-2, 0, 1], guess 1, tolerance `1e-9` and limit one. The final iterate is exactly 1.5. Existing tests cover ordinary convergence and a stationary root. |
| POLY-R-04 | MISSING | A quadratic with a negative real discriminant returns `FT_ERR_INVALID_ARGUMENT` and zeros both roots. | `math_polynomial_solve_quadratic` initializes outputs to zero before the invalid-discriminant path. Current quadratic bodies cover two roots and extreme scaling, not no-real-root output. |
| POLY-R-05 | MISSING | Lagrange interpolation with unequal nonempty x/y lengths returns `FT_ERR_INVALID_ARGUMENT` and zeroes the result. | `math_lagrange_locked` checks count equality; current duplicate-knot and aliased-input test does not cover mismatched lengths. |
| POLY-R-06 | MISSING | Scalar Bezier evaluation with `t = -0.25` returns `FT_ERR_INVALID_ARGUMENT` and zeroes its result. | Parameter guard precedes vector access. Current scalar test covers `t = 0.5`. |
| POLY-R-07 | MISSING | A two-knot spline built from knots [0, 2] and values [1, 5] evaluates its single linear segment at `x = 0.5` as 2. | `math_spline_build_coefficients` has a dedicated `segments == 1` path. Existing spline success cases use four or five knots. |
| POLY-R-08 | MISSING | Trapezoidal integration over distinct finite bounds with zero subdivisions returns `FT_ERR_INVALID_ARGUMENT` and zeroes result. | `math_integrate_trapezoidal` has an explicit zero-subdivision guard. Existing integration tests use positive subdivisions. |
| POLY-R-09 | MISSING | Simpson integration reaches ten refinements and returns the last estimate and `FT_ERR_INVALID_OPERATION`. | Integrate `1e6 * x^4` on [0,1] with tolerance `1e-9`. Assert 1,025 callback evaluations and last estimate `200000 + 1e6 * 2 / (15 * 1024^4)` within `1e-8`. The two last estimates differ by about `1.82e-6`. |
| POLY-R-10 | MISSING | Trapezoidal integration returns `FT_ERR_INVALID_OPERATION` and zeros output for a NaN interior sample. | Use bounds 0 and 1, two subdivisions, and a callback returning NaN only at 0.5. Existing NaN case uses the left endpoint. |
| POLY-R-11 | MISSING | Simpson integration returns `FT_ERR_INVALID_OPERATION` and zeros output for a NaN interior sample. | Use bounds 0 and 1, positive tolerance, and a callback returning NaN only at 0.5. Both endpoints succeed. |
| POLY-R-12 | MISSING | Newton search rejects zero tolerance and zeroes its root output. | Use a live polynomial, finite guess, and positive iteration limit. |
| POLY-R-13 | MISSING | Newton search rejects NaN tolerance and zeroes its root output. | Use a live polynomial, finite guess, and positive iteration limit to isolate the unordered comparison. |
| POLY-R-14 | MISSING | A three-knot spline uses its dedicated two-segment solver. | Use knots [0,1,2], values [0,1,0] and evaluate at 0.5. Expect exactly 0.6875. |
| POLY-R-15 | MISSING | Trapezoidal integration preserves reversed orientation. | Integrate `x` over [1,0] using two subdivisions. Expect success and exactly -0.5. The reversed-orientation body currently calls Simpson only. |
| POLY-R-16 | MISSING | Vector2 Bezier rejects an out-of-range parameter and preserves an existing result. | Use known live control points, `t = -0.25`, and result initialized to (11,13). Assert `FT_ERR_INVALID_ARGUMENT` and both components unchanged. |
| POLY-R-A1 | MISSING | Scalar Bezier fails its temporary vector allocation. | Use 16 populated controls and fail the first ordinary 128-byte request after setup. Assert `FT_ERR_NO_MEMORY`, zero scalar result and unchanged controls, then retry. |
| POLY-R-A2 | MISSING | Spline build fails allocation 2, the first knot vector copy. | Allow owner allocation, reject the 512-byte knot copy, confirm null and prior owner released. |
| POLY-R-A3 | MISSING | Spline build fails allocation 1, the owner object. | Confirm no knot copy was attempted and return is null. |
| POLY-R-A4 | MISSING | Spline build fails allocation 3, the sample value vector copy. | After the owner and knot allocation succeed, reject the 512-byte sample copy. Confirm both prior allocations are reclaimed. |
| POLY-R-A5 | MISSING | Spline build fails allocation 4, first-order coefficient storage. | Reject 504-byte request and release the owner and both copied vectors. |
| POLY-R-A6 | MISSING | Spline build fails allocation 5, second-order coefficient storage. | Reject the 512-byte request and release earlier data and first-order coefficients. |
| POLY-R-A7 | MISSING | Spline build fails allocation 6, third-order coefficient storage. | Reject the 504-byte request and release all earlier storage. |

Use the CMA controller's one-shot ordinary denial for A2–A7, driving 64 knots with `x[k]=k` and `y[k]=2*k+1`. Build inputs before injection, capture the failing allocation size and index through the hook, check the exact prior allocations were reclaimed, and retry the same fixture after clearing the fault. Each failure returns null. A successful retry evaluates at 0.5 to 2.

## Policy holds (not counted)

| Candidate | Why it remains unresolved |
|---|---|
| Quadratic degenerate coefficients (`a == 0`, `a == b == 0`) and repeated-root ordering | `math.md` already records this as PROVISIONAL: the Math README does not define whether degenerate equations are linearized, invalid, or have a particular root convention. Do not duplicate or promote it here. |
| Empty/mismatched spline inputs, non-increasing knots, and spline-build failure result semantics | Source returns null, but the README does not state the accepted shape/order constraints or distinguish failure causes. Existing `math_owners.md` rows are lifecycle-only and do not resolve this construction contract. |
| Empty Lagrange inputs and duplicate-knot threshold | Basic x/y pairing requires equal lengths, covered by POLY-R-05. Empty input and the precise near-duplicate threshold remain separate policy questions. |
| Bezier parameter endpoints, empty controls, NaN parameter, and vector2 result preservation on errors | The source has exact guards, but the README does not define the parameter domain or empty-control behavior. Current vector2 failure test confirms preservation for one allocation error only. |
| Newton zero-derivative failure versus a stationary root; non-finite coefficients/guess | Source distinguishes residual-with-small-derivative success from failure. POLY-R-03 specifies a bounded finite configuration with nonzero derivative. Exceptional numeric inputs remain open. |
| Integration null callbacks, non-finite bounds, equal-bound precedence, and NaN/infinite tolerances | Exact branches exist, but the README gives no validation/error contract for these inputs. The existing NaN endpoint body establishes an observed implementation behavior, not a broader published callback contract. |
| Spline invalid numerical pivots and non-finite samples | Internal guards return null, but no public numeric-domain contract or expected invalid-sample policy is stated. |

## Existing coverage reconciliation

`test_math_polynomial.cpp` already covers a Newton success and stationary root, ordinary quadratic roots and extreme coefficient scaling, parabola Lagrange interpolation, aliased Lagrange vectors plus duplicate knots, scalar Bezier midpoint, vector2 Bezier two-axis values plus allocation failure, spline cubic reproduction/clamping plus workspace allocation failure, trapezoid and Simpson successes, reversed Simpson orientation/sample reuse, NaN endpoint errors, and result preservation for vector2 Bezier allocation failure.

The spline lifecycle bodies cover copy/move setup, thread-safety toggles, successful heap-storage transfer, and a guarded move copy failure. `math_owners.md` separately counts lifecycle state/lock/allocation gaps; none are repeated here. Other Math ledgers (`math.md`, `math_scalar_public_followup.md`, and `math_module_review_progress.md`) contain no additional ordinary polynomial/spline test bodies that close the candidates listed above.

## Existing-body corrections

The spline workspace failure body uses a 512-byte allocation cap. On Windows x64, the spline object's five embedded vectors alone exceed 512 bytes, so this cap can reject the owner before the workspace request. Replace the cap with one-shot denial of allocation 7 in the same 64-knot configuration. Observe the 1,536-byte workspace request after the owner, x, a, b, c and d allocations. Confirm cleanup and successful retry. For the existing Vector2 Bezier failure body, confirm the denied exact coordinate workspace request `26 * sizeof(double)` and that both result components stay at their earlier values. These are **two existing-body corrections**.

Count **23 missing ordinary cases**.

## Public lifecycle guards

Use normally constructed inactive operands. U is default-constructed and D follows checked initialize and destroy. Keep other arguments valid, including positive Newton tolerance and iteration count, Bezier parameter 0.5, and two matching populated spline inputs when they are not the targeted vector. Use real distinct vectors with disabled synchronization. Each row asserts abort from the indicated argument or owner. For operations that create scoped owners before reaching the guard, use the [Windows child fixture](test_abort_helper_windows_reliability.md).

| ID | Public function | Inactive object |
|---|---|---|
| POLY-G-01 | `math_polynomial_evaluate` | coefficients, U |
| POLY-G-02 | `math_polynomial_evaluate` | coefficients, D |
| POLY-G-03 | `math_polynomial_find_root_newton` | coefficients, U |
| POLY-G-04 | `math_polynomial_find_root_newton` | coefficients, D |
| POLY-G-05 | `math_polynomial_lagrange_interpolate` | x values, U |
| POLY-G-06 | `math_polynomial_lagrange_interpolate` | x values, D |
| POLY-G-07 | `math_polynomial_lagrange_interpolate` | y values, U |
| POLY-G-08 | `math_polynomial_lagrange_interpolate` | y values, D |
| POLY-G-09 | `math_bezier_evaluate` | control points, U |
| POLY-G-10 | `math_bezier_evaluate` | control points, D |
| POLY-G-11 | `math_bezier_evaluate_vector2` | control points, U |
| POLY-G-12 | `math_bezier_evaluate_vector2` | control points, D |
| POLY-G-13 | `ft_cubic_spline_build` | knots, U |
| POLY-G-14 | `ft_cubic_spline_build` | knots, D |
| POLY-G-15 | `ft_cubic_spline_build` | sample values, U |
| POLY-G-16 | `ft_cubic_spline_build` | sample values, D |
| POLY-G-17 | `ft_cubic_spline_evaluate` | spline, U |
| POLY-G-18 | `ft_cubic_spline_evaluate` | spline, D |
| POLY-G-19 | `ft_cubic_spline::enable_thread_safety` | spline, U |
| POLY-G-20 | `ft_cubic_spline::enable_thread_safety` | spline, D |
| POLY-G-21 | `ft_cubic_spline::disable_thread_safety` | spline, U |
| POLY-G-22 | `ft_cubic_spline::disable_thread_safety` | spline, D |
| POLY-G-23 | `ft_cubic_spline::is_thread_safe` | spline, U |
| POLY-G-24 | `ft_cubic_spline::is_thread_safe` | spline, D |

Combined count **47 cases**, 23 ordinary and 24 lifecycle, plus the two existing-body corrections above.
