# Math regression batch

[Reconciled 83 earlier cases](math_reconciliation.md). The additional lock-count assertions await verification.

90 new registrations in ten test sources. The counts include strengthened checks and separate lock helper tests.

| Test files in Test/Test | Count | Inventory |
|---|---:|---|
| test_math_vector2_arithmetic.cpp, test_math_vector3_arithmetic.cpp, test_math_vector4_arithmetic.cpp | 30 | [VEC-ORD-03–18, 19a–c, 20a–d, 21a–b, 22](math_vectors_ordinary_remaining.md), vector4 self-dot and three lock-depth checks |
| test_math_quaternion_arithmetic.cpp | 10 | [QO-02/03/05–09/11/12](math_quaternion_ordinary_remaining.md) and lock depth |
| test_math_matrix2_arithmetic.cpp, test_math_matrix3_arithmetic.cpp, test_math_matrix4_arithmetic.cpp | 15 | [MM-01–08, 10–16](math_matrices_ordinary_remaining.md) |
| test_math_interval_boundaries.cpp | 11 | [MATH-INT-R01–11](math_interval_remaining.md) |
| test_math_polynomial_boundaries.cpp | 16 | [POLY-R-01–16](math_polynomial_remaining.md) |
| test_math_polynomial_rollback.cpp | 8 | [POLY-R-A1–A7](math_polynomial_remaining.md) and spline workspace denial with retry |

Matrix products and inverses check each stored entry using [test_math_matrix_entries.hpp](../../Test/Test/test_math_matrix_entries.hpp). Synchronized self-operations check numeric results and zero remaining mutex depth. Each type also exercises lock_pair directly and checks that depth goes from zero to one and back to zero. Counting acquisitions inside each public operation remains open for VEC-ORD-19–21 and QO-05/12.

The allocation tests record the failed request size and attempt number and count live slots before controller cleanup. A successful retry checks that the inputs can still be used.

## Focused Windows run

185/185 passed under MinGW C++17 with warnings treated as errors. This includes the new tests, existing linear algebra tests for arithmetic, recursive mutexes, thread safety parity and idempotency, both allocation failure files, interval and polynomial tests, and the CMA controller test. The runner rebuilt the linear algebra, interval and polynomial sources and used the Windows test archive for other dependencies alongside current CMA, errno and runner objects. The full Libft suite and other platforms remain unverified.
