# Math matrix ordinary-method coverage: remaining cases

Static Windows workspace audit of `matrix2`, `matrix3`, and `matrix4` ordinary public methods. Compared `matrix2.hpp`, `matrix3.hpp`, `matrix4.hpp`, the implementations in `math_linear_algebra.cpp`, and registered `FT_TEST` bodies in `test_math_linear_algebra*.cpp`. Existing ledger context: `math.md`, `math_module_review_progress.md`, `math_owners.md`, and `math_quaternion_guards.md`. Each MISSING row is one independently asserted finite-value behavior with a concrete fixture. Lifecycle, allocation/lock injection, vectors, and quaternion are excluded. No source/tests/builds were changed or run.

## Accepted ordinary cases

| ID | Status | Method and missing behavior | Suggested concrete fixture / assertions | Existing body evidence |
|---|---|---|---|---|
| MM-01 | MISSING | `matrix2::transform`: general non-identity row-major mapping. | Matrix `(2,3; 5,7)`, vector `(11,13)`; assert `(61,146)`. | `test_matrix2_operations` transforms only after multiplying by an inverse to obtain identity. |
| MM-02 | MISSING | `matrix3::transform`: general non-identity row-major mapping. | Matrix rows `(2,3,5)`, `(7,11,13)`, `(17,19,23)`, vector `(1,2,3)`; assert `(23,68,124)`. | `test_matrix3_operations` transforms only the product expected to be identity. |
| MM-03 | MISSING | `matrix2::multiply`: independent general product. | `A=(1,2;3,4)`, `B=(5,6;7,8)`; assert `A*B=(19,22;43,50)`. | `test_matrix2_operations` checks only `A * inverse(A)` through a transformed vector. |
| MM-04 | MISSING | `matrix3::multiply`: independent general product. | `A` rows `(1,2,3),(4,5,6),(7,8,10)` and `B` rows `(2,0,1),(3,1,0),(4,2,1)`; assert `A*B` rows `(20,8,4),(47,17,10),(78,28,17)`. | `test_matrix3_operations` checks only a matrix multiplied by its inverse via identity-transform assertions. |
| MM-05 | MISSING | `matrix2::invert`: exact inverse values, independently of product cancellation. | Matrix `(4,7;2,6)`; assert inverse `(0.6,-0.7;-0.2,0.4)` within tolerance and successful state. | `test_matrix2_operations` only checks the matrix/inverse product applied to one vector. |
| MM-06 | MISSING | `matrix3::invert`: exact adjugate result for a nonsingular matrix. | Existing fixture matrix rows `(1,2,3),(0,1,4),(5,6,0)` has determinant 1; assert inverse rows `(-24,18,5),(20,-15,-4),(-5,4,1)`. | `test_matrix3_operations` checks only the multiplied identity acting on one vector. |
| MM-07 | MISSING | `matrix4::transform`: homogeneous `w` is used in each row, rather than assuming point `w=1`. | Matrix rows `(1,2,0,3),(0,1,4,5),(2,0,1,6),(1,1,1,2)`, vector `(2,3,4,2)`; assert `(14,29,20,13)`. | Identity transform uses `w=1`; translation/order and rotations also use `w=1`. |
| MM-08 | MISSING | `matrix4::invert`: correctness when row swaps are required at multiple pivots. | Use matrix rows `(0,1,0,0),(0,0,1,0),(1,0,0,0),(0,0,0,1)`; assert inverse is its transpose/permutation inverse by reading test-visible matrix entries. | `test_matrix4_inverse_pivots_and_round_trips_dense_points` requires an initial pivot and checks only a round trip on one point. |
| MM-10 | MISSING | `matrix4::make_translation`: homogeneous vector direction (`w=0`) remains untranslated. | Translation `(5,7,11)` applied to `(1,2,3,0)` should yield `(1,2,3,0)`. | Current translation use transforms only point vectors with `w=1`. |
| MM-11 | MISSING | `matrix4::make_scale`: non-unit `w` is preserved while xyz scale. | Scale `(2,3,4)` applied to `(1,2,3,2)` should yield `(2,6,12,2)`. | Current scale is used in matrix multiplication ordering with point `w=1`; no direct scale transform assertion. |
| MM-12 | MISSING | `matrix4::make_rotation_x`: rotation preserves the homogeneous coordinate. | Apply quarter turn to `(0,1,0,2)`; assert `(0,0,1,2)`. | `test_matrix4_rotation_factories_preserve_axis_orientation` checks xyz signs with `w=1`, but does not assert result `w`. |
| MM-13 | MISSING | `matrix4::make_rotation_y`: rotation preserves the homogeneous coordinate. | Apply quarter turn to `(0,0,1,2)`; assert `(1,0,0,2)`. | Same existing rotation body checks xyz only with `w=1`. |
| MM-14 | MISSING | `matrix4::make_rotation_z`: rotation preserves the homogeneous coordinate. | Apply quarter turn to `(1,0,0,2)`; assert `(0,1,0,2)`. | Same existing rotation body checks xyz only with `w=1`. |

| MM-15 | MISSING | `matrix2::multiply`: reverse operand order for MM-03. | With the same A and B, assert `B*A=(23,34;31,46)`. | Order-sensitive ordinary product, independent of the forward operation. |
| MM-16 | MISSING | `matrix3::multiply`: reverse operand order for MM-04. | With the same A and B, assert `B*A=(9,12,16;7,11,15;19,26,34)`. | Order-sensitive ordinary product, independent of the forward operation. |

## Separate policy holds

These are not included in the accepted MISSING count because the source defines outcomes but the public contract/policy is not established by reviewed docs. Resolve the policy first, then promote the exact finite fixtures to ordinary cases if required.

| ID | Hold | Source behavior and fixture that isolates it |
|---|---|---|
| MM-H01 | Near-singular inverse cutoff and boundary convention across dimensions. | `matrix2::invert` returns uninitialized when `fabs(det) < 1e-6`; `matrix3::invert` uses `<= 1e-6`; `matrix4` rejects pivot magnitude `< 1e-6`. Decide expected threshold, equality, and whether such results should set a non-success error before adding boundary tests. Candidate diagonal determinants/pivots just below, equal to, and just above `1e-6`. |
| MM-H02 | Non-finite matrix/vector arithmetic policy. | Methods are ordinary `double` arithmetic and factories accept any `double`; no reviewed contract states whether NaN/infinity inputs should propagate, be rejected, or set an error. Hold NaN/infinity cases until contract review. |

## Scope notes

- The source and test body audit was limited to matrix2/3/4 ordinary operations and matrix4 factories. Existing exact bodies considered include `test_matrix2_operations`, `test_matrix3_operations`, `test_matrix4_identity_transform`, `test_matrix4_multiply_preserves_transform_order`, `test_matrix4_inverse_pivots_and_round_trips_dense_points`, `test_matrix4_inverse_keeps_singular_result_policy`, `test_matrix4_rotation_factories_preserve_axis_orientation`, and the transform snapshot failure body (the injected lock failure is excluded from this ordinary ledger).
- Lifecycle cases, lock/allocation injection, and lock-order/concurrency cases remain owned by the other Math ledgers and are not repeated here.

Count **15 ordinary cases**. Assert matrix coefficients through test-visible fields when no public accessor is available. Use a floating-point tolerance for trigonometric components that should be zero.
