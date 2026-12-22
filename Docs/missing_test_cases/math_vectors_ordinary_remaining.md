# Vector2, vector3, and vector4 ordinary coverage remaining

Native Windows source and registered-body inventory, 2026-12-07. Scope is ordinary public vector behavior: finite numeric inputs, method/component coverage, and method-specific argument shapes. Lifecycle rows already in `math_owners.md`, matrices, allocation failures, and lock injection are excluded. No source/tests/builds were changed or run.

An operation called inside a parity test is only covered for that specific fixture and asserted result. Lifecycle fixtures that happen to call a getter are noted only where useful; they do not count as a numeric boundary test.

## Missing ordinary cases

| ID | Status | One-test case and exact fixture/assertions | Existing registered-body boundary |
|---|---|---|---|
| VEC-ORD-01 | COVERED | `vector2` component getters. | The recursive lock test directly asserts x = 1 and y = 2 within its tolerance. |
| VEC-ORD-02 | COVERED | `vector4` component getters. | The successful copy body directly asserts x = 2, y = 4, z = 6 and w = 8. |
| VEC-ORD-03 | MISSING | `vector2::add` exact signed/component-wise result for e.g. `(1.5,-2)+(3,4.5) == (4.5,2.5)`. | `test_vector2_operation_parity_thread_safety_on_off` compares modes. The stress body asserts both components with positive-only inputs, so use the signed case to check cancellation. |
| VEC-ORD-04 | MISSING | `vector2::subtract` component order and mixed signs, e.g. `(1.5,-2)-(3,4.5)==(-1.5,-6.5)`. | No vector2 subtract body found. |
| VEC-ORD-05 | MISSING | `vector2::dot` mixed-sign non-orthogonal result, e.g. `(1.5,-2)·(3,4.5)=-4.5`. | No vector2 dot body found. |
| VEC-ORD-06 | MISSING | `vector2::length` Pythagorean result, e.g. `(3,4)` has length `5`. | Existing ordinary vector-length test covers denormal minimum and huge finite scales, not a regular non-axis Pythagorean fixture. |
| VEC-ORD-07 | MISSING | `vector2::normalize` ordinary non-axis signed input, e.g. `(3,-4)` yields `(0.6,-0.8)` and unit length. | No vector2 normalize body found. |
| VEC-ORD-08 | MISSING | `vector3::add` exact three-component result on distinct signed values, e.g. `(1,-2,3)+(4,5,-6)==(5,3,-3)`. | No vector3 add body found. |
| VEC-ORD-09 | MISSING | `vector3::subtract` exact component order and signed result, e.g. `(1,-2,3)-(4,5,-6)==(-3,-7,9)`. | No vector3 subtract body found. |
| VEC-ORD-10 | MISSING | `vector3::dot` non-orthogonal signed product, e.g. `(1,-2,3)·(4,5,-6)=-24`. | `test_vector3_dot` only checks orthogonal unit axes yield zero. |
| VEC-ORD-11 | MISSING | `vector3::cross` non-basis operands and orientation, e.g. `(1,2,3)×(4,5,6)==(-3,6,-3)`. | `test_vector3_cross` covers only `x × y = z`; no non-basis cancellation/order fixture. |
| VEC-ORD-12 | MISSING | `vector3::length` ordinary 3D Pythagorean result, e.g. `(2,3,6)` has length `7`. | Current extreme-scale test covers `(1e300,2e300,2e300)`, not ordinary exact-scale arithmetic. |
| VEC-ORD-13 | MISSING | `vector3::normalize` ordinary signed non-axis components, e.g. `(2,-3,6)` yields `(2/7,-3/7,6/7)` and unit length. | Current normalize bodies cover overflowing unscaled length and a near-zero rejection, not ordinary normalization. |
| VEC-ORD-14 | MISSING | `vector4::add` exact four-component result from distinct values, e.g. `(1,-2,3,-4)+(5,6,-7,8)==(6,4,-4,4)`. | No vector4 add body found. |
| VEC-ORD-15 | MISSING | `vector4::subtract` exact four-component order and signs, use the same operands as VEC-ORD-14 and expect (-4,-8,10,-12). | No vector4 subtract body found. |
| VEC-ORD-16 | MISSING | `vector4::dot` mixed signs and all four terms, e.g. `(1,-2,3,-4)·(5,6,-7,8)=-60`. | Existing parity body checks only one positive fixture and equality between safety modes; it does not assert an expected dot result. |
| VEC-ORD-17 | MISSING | `vector4::length` regular non-axis result, e.g. `(1,2,2,4)` has length `5`. | Extreme-scale length test has a wide two-component vector; no regular four-component length case. |
| VEC-ORD-18 | MISSING | `vector4::normalize` ordinary signed four-component input, e.g. `(1,-2,2,-4)` yields `(1/5,-2/5,2/5,-4/5)` and unit length. | Current normalize body checks large overflow-rescaling input only. |
| VEC-ORD-19a | MISSING | Call `vector2::add` with the same live synchronized (1,-2) on both sides. | Expect (2,-4) and one actual lock and release for the alias. |
| VEC-ORD-19b | MISSING | Call `vector2::subtract` with the same live synchronized (1,-2) on both sides. | Expect (0,0) and one actual lock and release for the alias. |
| VEC-ORD-19c | MISSING | Call `vector2::dot` with the same live synchronized (1,-2) on both sides. | Expect 5 and one actual lock and release for the alias. |
| VEC-ORD-20a | MISSING | Call `vector3::add` with the same live synchronized (1,-2,3) on both sides. | Expect (2,-4,6) and one actual lock and release for the alias. |
| VEC-ORD-20b | MISSING | Call `vector3::subtract` with the same live synchronized (1,-2,3) on both sides. | Expect (0,0,0) and one actual lock and release for the alias. |
| VEC-ORD-20c | MISSING | Call `vector3::dot` with the same live synchronized (1,-2,3) on both sides. | Expect 14 and one actual lock and release for the alias. |
| VEC-ORD-20d | MISSING | Call `vector3::cross` with the same live synchronized (1,-2,3) on both sides. | Expect (0,0,0) and one actual lock and release for the alias. |
| VEC-ORD-21a | MISSING | Call `vector4::add` with the same live synchronized (1,-2,3,-4) on both sides. | Expect (2,-4,6,-8) and one actual lock and release for the alias. |
| VEC-ORD-21b | MISSING | Call `vector4::subtract` with the same live synchronized (1,-2,3,-4) on both sides. | Expect (0,0,0,0) and one actual lock and release for the alias. |
| VEC-ORD-21c | COVERED | `vector4::dot` with the same synchronized operand. | The recursive mutex test asserts this value, then confirms the caller's prior recursion depth can be released normally. |
| VEC-ORD-22 | MISSING | Evaluate `vector3::cross` in the reverse order of VEC-ORD-11, (4,5,6) cross (1,2,3). | Expect (3,-6,3), including cancellation in all three non-basis components. |

## Policy holds: source-visible, contract not established

These are not counted as ordinary missing tests until the public contract chooses expected behavior. `math_vector_norm.hpp` contains the implementation rules, but those rules alone do not establish supported API semantics.

| Candidate | Source behavior / hold reason |
|---|---|
| Exact-zero normalization for vector2/vector3/vector4 | `math_vector_normalize` returns false for length `<=1e-7`; result is default-uninitialized, while source `get_error()` is set to success. Current `test_vector_normalize_retains_near_zero_policy` locks near-zero `(1e-8,0,0)` only. Whether exact zero is same documented policy is not described in Math README. |
| Threshold edge and dimension-specific norm | The implementation threshold is `1e-7`; tests only use `1e-8`. Exact threshold, just-above threshold, and threshold rounding semantics are undocumented. |
| NaN and infinity across `length` / `normalize` | Length returns NaN for NaN squared norm; an infinite maximum component returns infinity. Normalize rescales an infinite squared sum only when component scale is finite, then rejects `length <= threshold`; NaN/infinity results follow IEEE operations. No Math README contract states required propagation or result lifecycle for these inputs. |
| Overflow/underflow for `add`, `subtract`, `dot`, and `cross` | Ordinary IEEE arithmetic can overflow, underflow, or generate NaN. No public promises specify saturation, finiteness, or error updates for these results; avoid inventing expected behavior. |

## Public surface inventory

Header/source reconciliation: `vector2` declares getters x/y, add, subtract, dot, length, normalize; `vector3` adds z, `get_components`, and cross; `vector4` adds z/w but no bulk getter or cross. Thus no runtime test case is proposed for cross on vector2/vector4 or bulk-component getters on vector2/vector4: those are absent declarations, not undocumented callable methods. The ordinary runtime suite should cover the methods each header actually exposes. `get_components` for vector3 has a body (`test_vector3_get_components_transfers_a_single_locked_snapshot`) that asserts a successful locked snapshot; ordinary component transfer is covered, while its lock-failure behavior is outside this scope.

## Source and body inventory

Compared `vector2.hpp`, `vector3.hpp`, `vector4.hpp`; corresponding `math_linear_algebra_vector{2,3,4}.cpp`; `Math/README.md`; `test_math_linear_algebra.cpp`; `test_math_linear_algebra_thread_safety_parity.cpp`; and recursive-mutex/lifecycle test bodies for cross-prefix use. Existing relevant ordinary tests are `test_vector3_dot`, `test_vector3_cross`, `test_vector3_get_components_transfers_a_single_locked_snapshot`, `test_vector_lengths_handle_extreme_finite_scales`, `test_vectors_normalize_when_unscaled_length_overflows`, `test_vector_normalize_retains_near_zero_policy`, and the three vector operation-parity tests. Numeric tests were not run.

Count **26 missing ordinary cases**. Three proposals are already covered by exact existing assertions.
