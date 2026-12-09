# Quaternion ordinary behavior follow-up

Static inventory of the ordinary finite-value behavior of `quaternion`, reconciled against [`quaternion.hpp`](../../Modules/Math/quaternion.hpp), [`math_linear_algebra_quaternion.cpp`](../../Modules/Math/math_linear_algebra_quaternion.cpp), registered `FT_TEST` bodies, and [`math_quaternion_guards.md`](math_quaternion_guards.md). Lifecycle/state guards and allocation/lock injection are excluded. No source/tests/builds were changed or run.

## Existing registered behavior evidence

The registered bodies in [`test_quaternion.cpp`](../../Test/Test/test_quaternion.cpp) currently assert: componentwise `add` with `(1,2,3,4) + (0.5,-1,2,-0.5) = (1.5,1,5,3.5)` (`test_quaternion_add`); Hamilton product `(1,2,3,4) * (5,6,7,8) = (-60,12,30,24)` (`test_quaternion_multiply`); conjugation of `(1,-2,3,-4)` (`test_quaternion_conjugate`); and unit length after normalizing `(1,2,3,4)` (`test_quaternion_normalize`). The cross-file body `test_quaternion_operation_parity_thread_safety_on_off` in `test_math_linear_algebra_thread_safety_parity.cpp` compares normalized components with mutex mode off/on. None of these bodies checks getters as a group, `length()`'s returned value, identity/inverse relations, self operands, zero/tiny input normalization, or non-finite behavior. The separate guard ledger owns invalid-state cases and the existing destroyed-normalize fixture repair.

## Distinct finite behavior candidates

Each row is one independently asserted behavior case. Suggested component tuples are exact, and expected values use component order `(w,x,y,z)`.

| ID | Ordinary behavior case | Suggested fixture and assertions | Status / rationale |
|---|---|---|---|
| QO-01 | Four component getters expose the stored values | Read the four distinct components after a successful copy. | COVERED by `test_quaternion_initialize_copy_success` with expected `(2,3,4,5)`. |
| QO-02 | Length returns the Euclidean norm | Construct `(1,2,2,4)` and assert `length() == 5` within tolerance. | MISSING. Current normalization test computes a norm from getters but never calls `length()`. |
| QO-03 | Length handles large finite components without intermediate-square overflow | Construct `(1e200,0,0,0)` and assert finite result approximately `1e200`. | MISSING. Shared `math_vector_length` explicitly rescales overflowed squared sums. |
| QO-04 | Length handles nonzero subnormal-scale finite components | Assert the single-axis length at `denorm_min()`. | COVERED by `test_quaternion_length_and_normalize_handle_extreme_scales`. |
| QO-05 | Add accepts self as both operands and doubles each component | Construct `(1,-2,3,-4)`, enable synchronization, call `value.add(value)`, assert `(2,-4,6,-8)` and observe one matching acquisition and release. | MISSING. `lock_pair` has a distinct same-object lock path. |
| QO-06 | Multiply by the identity on the right | Construct `(1,-2,3,-4)` and identity `(1,0,0,0)`; assert `value.multiply(identity)` equals the input tuple. | MISSING. Existing multiplication has only one general tuple example. |
| QO-07 | Multiply by the identity on the left | Use the same values and assert `identity.multiply(value)` equals the input tuple. | MISSING. Hamilton multiplication is order-sensitive; the right-identity assertion does not exercise this operand ordering. |
| QO-08 | Conjugate twice restores the original finite tuple | Construct `(1,-2,3,-4)`, conjugate twice, assert `(1,-2,3,-4)`. | MISSING. Existing conjugate test checks only one conjugation. |
| QO-09 | Normalize a regular finite tuple to expected direction | Keep the existing `(1,2,3,4)` fixture and assert each component equals the corresponding input divided by `sqrt(30)` within tolerance. | STRENGTHEN. Existing body checks only resulting norm. |
| QO-10 | Normalize a finite tuple containing very large components | The extreme-scale test normalizes `(1e308,-1e308,1e308,-1e308)` to `(0.5,-0.5,0.5,-0.5)`. | COVERED by the actual component assertions. |
| QO-11 | Normalize a small finite tuple above the rejection threshold | Construct `(0,1e-6,0,0)`, normalize, assert `(0,1,0,0)` within tolerance. | MISSING. Exercises a small valid ordinary norm. |
| QO-12 | Multiply a quaternion by itself | Use synchronized `(1,2,3,4)` and assert its Hamilton square is `(-28,4,6,8)` with one acquisition and release. | MISSING. Distinct operands in existing Hamilton-product assertions leave this alias branch open. |

## Policy holds / unresolved expectations

| Candidate | Source behavior | Why it is held |
|---|---|---|
| Zero or length-at/below-`1e-7` normalization | `math_vector_normalize` returns false; `quaternion::normalize()` then returns `quaternion()`, whose default constructor leaves it lifecycle-uninitialized. | The ordinary API has no documented zero/near-zero fallback contract, and the returned value cannot be read with getters without triggering the lifecycle guard. Do not prescribe identity, zero, or an error result without deciding the contract. |
| NaN or infinity in components / arithmetic | The component constructor and `initialize(w,x,y,z)` accept values without finite checks; operations use ordinary IEEE arithmetic, while length and normalization have special shared-helper branches. | No finite-input precondition or non-finite propagation contract was found in the Math README. Establish desired semantics before writing expected-value tests; do not treat incidental IEEE outcomes as a policy. |
| Constructor argument rejection | No argument validation exists for component inputs. | No rejected finite argument exists at this API; invalid-state/lifecycle behavior belongs to the separate lifecycle and guard inventories. |

Allocation/lock failure, optional thread-safety accessors, lifecycle state, and abort-fixture portability remain outside this ordinary behavior inventory. They are tracked separately and are not additional rows here.

Count **eight missing ordinary cases** and **one existing-body correction**.
