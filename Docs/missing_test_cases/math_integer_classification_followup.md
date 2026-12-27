# Math integer and classification helper follow-up

[Math integer classification draft registrations](math_integer_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-only inventory of the requested low-level integer, number-theory, floating-point classification, and swap helpers. This ledger checks exact `FT_TEST` bodies against current Math sources and the existing `math.md` / `math_owners.md` ledgers. No implementation, test, or build file was changed; no build or test was run. Inspection used native Windows PowerShell only.

## Counted source-backed gap

| ID | Status | Independently specified case | Fixture and expected result | Evidence |
|---|---|---|---|---|
| MATH-IC-01 | MISSING | `math_big_gcd(0, 0)` returns a successful owning big-number result representing zero. | Initialize two `ft_big_number` values at zero; call the `error_out` overload; assert non-null result, `FT_ERR_SUCCESS`, and `c_str() == "0"`; destroy/delete the returned result using the existing test helper. | `math_big_number.cpp::math_big_gcd_value` terminates when the second operand equals zero and stores the absolute first operand, so `(0,0)` yields zero. `test_math_big_number.cpp` has a left-zero/nonzero GCD case (`test_math_big_gcd_and_lcm_normalize_signed_results`) and large signed cases, but no both-zero case. The Math helper ledger covers scalar GCD zero/zero and big-number large/signed behavior but does not claim both-zero big GCD. |

**Count: 1 MISSING.** No PROVISIONAL rows are counted. No source-backed holds were identified within this requested helper slice.

## Reviewed coverage and exclusions

| Family | Disposition | Exact body/contract reconciliation |
|---|---|---|
| Scalar `math_gcd` / `math_lcm` | COVERED | `test_math_gcd.cpp` checks zero/zero, either single zero, sign normalization, and 32/64-bit signed minima. `test_math_lcm.cpp` checks either zero, negative inputs, reduce-before-multiply, overflow and signed minima. Existing `math.md` also records these as covered. |
| `math_big_gcd` / `math_big_lcm` | COVERED except MATH-IC-01 | `test_math_big_number.cpp` has large positive/negative operands, sign normalization, one-zero GCD, one-zero LCM, and allocation/copy failure retry for both APIs. The only counted omission is the both-zero GCD input. The both-zero LCM is excluded as duplicate of the already exercised zero-input return path (`math_big_lcm_value` returns success if either operand is zero). |
| `math_factorial` | COVERED | `test_math_factorial.cpp` asserts 0!, negative input, values at and beyond both signed-width representable limits, and recovery after invalid input. `long` forwarding overloads are platform-specific; the Windows build uses the fixed-width overloads. |
| `math_absdiff` | COVERED | `test_math_absdiff.cpp` has int symmetry, double precision, zero, extreme integer values and mixed-sign near-maximum values. `math.md` already accounts for integer overload boundaries. |
| `math_signbit`, `math_isnan`, `math_isinf`, NaN/infinity factories | COVERED | `test_math_signbit.cpp` asserts positive/negative finite values, both zero signs, positive/negative infinity, and the documented NaN result. `test_math_isnan.cpp` checks NaN and finite values. `test_math_infinity.cpp` checks both factories and rejects finite/NaN values from `math_isinf`; the factory tests assert positive/negative infinity classification. `test_math_nan.cpp` checks NaN from both `math_nan` and `math_indeterminate` and NaN arithmetic propagation. |
| `math_swap` | COVERED | `math_swap` accepts `int32_t*` only. `test_math_swap.cpp` asserts exchanged values, either null pointer as a no-op, and same-pointer no-op. |
| `math_validate_int` | EXCLUDED / shared owner | `math_validate_int` delegates directly to `ft_validate_int`; detailed parser and signed-boundary cases belong to Basic's existing `validate_int` ledgers/tests and must not be duplicated under Math. |

## Evidence scope

Inspected `Libft/Modules/Math/README.md`, `math.hpp`, `math_big_number.cpp`, scalar implementations for the requested functions, `Libft/Test/Test/test_math_{big_number,gcd,lcm,factorial,absdiff,infinity,isnan,nan,signbit,swap}.cpp`, and the existing `Libft/Docs/missing_test_cases/math.md` and `math_owners.md` ledgers. The Math README specifies initialized operands and owning-result semantics for big GCD/LCM; source inspection confirms the zero result path. This is a static test-inventory finding, not a runtime or security claim.
