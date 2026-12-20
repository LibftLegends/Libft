# Math scalar and statistics public follow-up

The [third implementation batch](lifecycle_implementation_batch_2000.md#math_scalar_public_followup-2) lists 2 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Source-only inventory of scalar/transcendental helpers and public statistics functions declared in `Libft/Modules/Math/math.hpp`. Compared implementations with current `FT_TEST` bodies and the existing `Libft/Docs/missing_test_cases/math.md` ledger. Native Windows source inspection only; no code, tests, or builds changed or run. The review is defensive and records test coverage gaps, not exploitability claims.

## Counted missing cases

| ID | Status | One-test behavior / fixture and expected result | Evidence |
|---|---|---|---|
| MATH-STAT-FU-01 | MISSING | `ft_median` on an unsorted array of 33 finite distinct values returns the expected middle value and leaves all input elements unchanged. Example fixture: values `33, 1, 32, 2, ..., 17`; result `17`. | `math_statistics.cpp` switches from the local 32-element buffer to `std::vector` when `array_size > 32`, then uses `std::nth_element`. Existing `test_math_statistics.cpp` fixtures have at most 8 items, so the heap-copy branch has no direct body coverage. |
| MATH-STAT-FU-02 | MISSING | `ft_mode` on an unsorted 33-element finite array returns the expected most frequent value and leaves input unchanged. Example fixture: `0..30, 7, 7`; result `7`. | `ft_mode` uses the same `>32` heap-copy threshold and sorts the copy before counting runs. Existing mode fixtures are at most 6 items. The current input-preservation test also has only 6 items. |

**Count: 2 MISSING.**

## Holds and exclusions

| Candidate | Disposition | Reason |
|---|---|---|
| Empty/negative-length `ft_median`, `ft_variance`, and `ft_stddev` return values | HOLD — contract not explicit | The source returns `0.0` for nonpositive lengths, and the current tests do not assert this for these three functions. The Math README describes basic statistics but does not state empty-input behavior. Keep out of the missing count until the API contract is explicit. |
| `ft_mean` / `ft_mode` / geometric and harmonic mean nonpositive-size cases | COVERED in bodies | `test_math_statistics.cpp` asserts zero-size and negative-size behavior for mean, mode, geometric mean, and harmonic mean. The prior `math.md` ledger summarized these as documented semantics; the exact public README text does not independently state the empty-array convention. |
| Other scalar APIs in this slice | NO CONFIRMED GAP | Existing tests cover integer absolute-value minima, floating absolute-value NaN/infinity/signed zero, fmod invalid and subnormal paths, min/max ordinary/equality/infinity cases, average extremes, clamp bounds, sqrt exponent limits and denormal input, pow negative/`INT_MIN` exponents, exp nonfinite/range, log invalid/nonfinite/subnormal inputs, acos endpoints/tolerance/domain, trig large/nonfinite inputs and tangent pole, and angle-conversion overflow/signed zero. These were checked against actual bodies rather than inferred from test filenames. |

