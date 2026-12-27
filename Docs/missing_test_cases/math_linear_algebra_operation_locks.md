# Math linear algebra operation lock failures

[Math single locks and transforms draft registrations](math_unary_drafts.md) are awaiting compilation and execution. The original audit follows.

[Math binary lock errors draft registrations](math_binary_drafts.md) are awaiting compilation and execution. The original audit follows.

The [vector sources](../../Modules/Math/math_linear_algebra_vector2.cpp), [vector3 methods](../../Modules/Math/math_linear_algebra_vector3.cpp), [vector4 methods](../../Modules/Math/math_linear_algebra_vector4.cpp), [matrix methods](../../Modules/Math/math_linear_algebra.cpp), and [quaternion methods](../../Modules/Math/math_linear_algebra_quaternion.cpp) define exact acquisition sites. Existing [recursive mutex tests](../../Test/Test/test_math_linear_algebra_recursive_mutex.cpp) exercise mutex recursion, and [lock order stress tests](../../Test/Test/test_math_linear_algebra_lock_order_stress.cpp) exercise successful operations. Those bodies do not inject selected lock failures. Existing lifecycle copy/move failures belong to [the owner inventory](math_owners.md).

Use the [address- and occurrence-selected mutex fixture](cpp_big_number_arithmetic_locks.md). Identify the target by real mutex pointer and enable synchronization at setup. Record actual acquisitions and releases. Clear any injection before calling getters to verify unchanged operands and exact retry output. Observe the error through a live operand before getters replace it. A by-value default failure object is UNINITIALISED, so check state using test-build fields, without calling guarded getters on it. Check scalar fallback zero and exact error separately.

## Address-ordered binary methods

Create two live synchronized operands in an array. Put the logical left operand at the higher address to exercise sorting. For an error on the first lock use `FT_ERR_INTERNAL` and verify the second is never attempted. For an error on the second use the same code and verify one real acquisition and matching release of the first. For contention, inject `FT_ERR_MUTEX_ALREADY_LOCKED` once on the upper lock. Verify release of the first, then correct reacquisition of both in order and one completed computation. Avoid asserting elapsed time. The existing stress bodies do not establish that the backoff branch ran.

Use vectors with logical left (1,2,2,4) and right (2,1,1,2), truncated to their dimensions. The dot results are 4, 6 and 14. For vector3 cross, expect (0,3,-3). For matrices use diagonal 2 and diagonal 3 and expect diagonal 6 and all off-diagonal entries zero. For quaternion add/multiply use (1,2,3,4) and (2,0,0,0), expecting (3,2,3,4) and (2,4,6,8), respectively. Compute vector sums/differences componentwise from the stated operands. Assert every component on successful retry.

| ID | Public method | Selected branch |
|---|---|---|
| MLK-01 | `vector2::add` | First lock fails and no second acquisition occurs. |
| MLK-02 | `vector2::add` | Second lock fails and the first lock releases. |
| MLK-03 | `vector2::add` | Second lock reports one contention error and the pair releases and retries. |
| MLK-04 | `vector2::subtract` | First lock fails and no second acquisition occurs. |
| MLK-05 | `vector2::subtract` | Second lock fails and the first lock releases. |
| MLK-06 | `vector2::subtract` | Second lock reports one contention error and the pair releases and retries. |
| MLK-07 | `vector2::dot` | First lock fails and no second acquisition occurs. |
| MLK-08 | `vector2::dot` | Second lock fails and the first lock releases. |
| MLK-09 | `vector2::dot` | Second lock reports one contention error and the pair releases and retries. |
| MLK-10 | `vector3::add` | First lock fails and no second acquisition occurs. |
| MLK-11 | `vector3::add` | Second lock fails and the first lock releases. |
| MLK-12 | `vector3::add` | Second lock reports one contention error and the pair releases and retries. |
| MLK-13 | `vector3::subtract` | First lock fails and no second acquisition occurs. |
| MLK-14 | `vector3::subtract` | Second lock fails and the first lock releases. |
| MLK-15 | `vector3::subtract` | Second lock reports one contention error and the pair releases and retries. |
| MLK-16 | `vector3::dot` | First lock fails and no second acquisition occurs. |
| MLK-17 | `vector3::dot` | Second lock fails and the first lock releases. |
| MLK-18 | `vector3::dot` | Second lock reports one contention error and the pair releases and retries. |
| MLK-19 | `vector3::cross` | First lock fails and no second acquisition occurs. |
| MLK-20 | `vector3::cross` | Second lock fails and the first lock releases. |
| MLK-21 | `vector3::cross` | Second lock reports one contention error and the pair releases and retries. |
| MLK-22 | `vector4::add` | First lock fails and no second acquisition occurs. |
| MLK-23 | `vector4::add` | Second lock fails and the first lock releases. |
| MLK-24 | `vector4::add` | Second lock reports one contention error and the pair releases and retries. |
| MLK-25 | `vector4::subtract` | First lock fails and no second acquisition occurs. |
| MLK-26 | `vector4::subtract` | Second lock fails and the first lock releases. |
| MLK-27 | `vector4::subtract` | Second lock reports one contention error and the pair releases and retries. |
| MLK-28 | `vector4::dot` | First lock fails and no second acquisition occurs. |
| MLK-29 | `vector4::dot` | Second lock fails and the first lock releases. |
| MLK-30 | `vector4::dot` | Second lock reports one contention error and the pair releases and retries. |
| MLK-31 | `matrix2::multiply` | First lock fails and no second acquisition occurs. |
| MLK-32 | `matrix2::multiply` | Second lock fails and the first lock releases. |
| MLK-33 | `matrix2::multiply` | Second lock reports one contention error and the pair releases and retries. |
| MLK-34 | `matrix3::multiply` | First lock fails and no second acquisition occurs. |
| MLK-35 | `matrix3::multiply` | Second lock fails and the first lock releases. |
| MLK-36 | `matrix3::multiply` | Second lock reports one contention error and the pair releases and retries. |
| MLK-37 | `matrix4::multiply` | First lock fails and no second acquisition occurs. |
| MLK-38 | `matrix4::multiply` | Second lock fails and the first lock releases. |
| MLK-39 | `matrix4::multiply` | Second lock reports one contention error and the pair releases and retries. |
| MLK-40 | `quaternion::add` | First lock fails and no second acquisition occurs. |
| MLK-41 | `quaternion::add` | Second lock fails and the first lock releases. |
| MLK-42 | `quaternion::add` | Second lock reports one contention error and the pair releases and retries. |
| MLK-43 | `quaternion::multiply` | First lock fails and no second acquisition occurs. |
| MLK-44 | `quaternion::multiply` | Second lock fails and the first lock releases. |
| MLK-45 | `quaternion::multiply` | Second lock reports one contention error and the pair releases and retries. |

## Single acquisition and transform staging

For vector scalar/getter/norm calls use the logical left vector above. For quaternion getters, conjugation, norm and normalization use (1,2,2,4), which has norm 5. For matrix inversion use diagonal 2 and check diagonal 0.5. For transform, use diagonal 2 and the vector fixture above. Verify the exact operation error before retry.

For a failed source snapshot, assert the source vector and matrix diagnostics both reflect the lock error. For a failed matrix acquisition, keep both operands synchronized and select the matrix lock by identity, proving the source snapshot lock acquired and was released first. In that case the vector diagnostic is success and the matrix diagnostic is the injected error.

| ID | Public method | Selected branch |
|---|---|---|
| MLK-46 | `vector2::get_x` | Sole lock fails and getter returns zero. |
| MLK-47 | `vector2::get_y` | Sole lock fails and getter returns zero. |
| MLK-48 | `vector2::length` | Sole lock fails and length returns zero. |
| MLK-49 | `vector2::normalize` | Sole lock fails and returns an uninitialised result. |
| MLK-50 | `vector3::get_x` | Sole lock fails and getter returns zero. |
| MLK-51 | `vector3::get_y` | Sole lock fails and getter returns zero. |
| MLK-52 | `vector3::get_z` | Sole lock fails and getter returns zero. |
| MLK-53 | `vector3::length` | Sole lock fails and length returns zero. |
| MLK-54 | `vector3::normalize` | Sole lock fails and returns an uninitialised result. |
| MLK-55 | `vector4::get_y` | Sole lock fails and getter returns zero. |
| MLK-56 | `vector4::get_z` | Sole lock fails and getter returns zero. |
| MLK-57 | `vector4::get_w` | Sole lock fails and getter returns zero. |
| MLK-58 | `vector4::length` | Sole lock fails and length returns zero. |
| MLK-59 | `vector4::normalize` | Sole lock fails and returns an uninitialised result. |
| MLK-60 | `vector3::get_components` | Sole lock fails. Return exact status and keep all three output sentinels. |
| MLK-61 | `quaternion::get_w` | Sole lock fails and getter returns zero. |
| MLK-62 | `quaternion::get_x` | Sole lock fails and getter returns zero. |
| MLK-63 | `quaternion::get_y` | Sole lock fails and getter returns zero. |
| MLK-64 | `quaternion::get_z` | Sole lock fails and getter returns zero. |
| MLK-65 | `quaternion::conjugate` | Sole lock fails. Result is zero for length and uninitialised for conjugate or normalize. |
| MLK-66 | `quaternion::length` | Sole lock fails. Result is zero for length and uninitialised for conjugate or normalize. |
| MLK-67 | `quaternion::normalize` | Sole lock fails. Result is zero for length and uninitialised for conjugate or normalize. |
| MLK-68 | `matrix2::invert` | Sole lock fails and returns an uninitialised result. |
| MLK-69 | `matrix2::transform` | Vector snapshot lock fails and no matrix lock is attempted. |
| MLK-70 | `matrix2::transform` | Matrix lock fails after the vector snapshot has released its lock. |
| MLK-71 | `matrix3::invert` | Sole lock fails and returns an uninitialised result. |
| MLK-72 | `matrix3::transform` | Vector snapshot lock fails and no matrix lock is attempted. |
| MLK-73 | `matrix3::transform` | Matrix lock fails after the vector snapshot has released its lock. |
| MLK-74 | `matrix4::invert` | Sole lock fails and returns an uninitialised result. |
| MLK-75 | `matrix4::transform` | Matrix lock fails after the vector snapshot has released its lock. |

## Existing-body corrections

- `test_matrix4_transform_propagates_vector_snapshot_failure` already verifies matrix error, uninitialised result and retry. Also check the vector diagnostic and use an observed matrix mutex to prove the matrix operation did not start after the snapshot failed.
- `test_vector4_value_constructor_preserves_last_error` invokes the failed `get_x()` as setup. Assert that call's zero fallback immediately and retry without injection after the constructor/destructor TLS assertions, preserving its registration.

Count **75 individual ordinary cases** and **two existing-body corrections**. The previously documented successful lock alias cases can use the same trace fixture to assert one acquisition, with their existing IDs retained.
