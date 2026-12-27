# Big Number arithmetic lock and unwind cases

[CPP_class number arithmetic locks draft registrations](cpp_class_number_arithmetic_locks_drafts.md) are awaiting compilation and execution. The original audit follows.

The [implementation](../../Modules/CPP_class/cpp_class_big_number.cpp) uses an address-ordered lock pair for binary arithmetic. [Existing mutex tests](../../Test/Test/test_big_number_mutex.cpp) cover relational operators and move failures. [Arithmetic tests](../../Test/Test/test_big_number_arithmetic.cpp) cover arithmetic results and allocation failures with unsynchronized operands. The prior [arithmetic ledger](cpp_big_number_arithmetic_followup.md) owns allocation checkpoints and the existing comparison fixture correction BNAR-C04.

Use two live synchronized operands in an array. Test first acquisition using the existing lock override. For the second acquisition and recursive stages, extend the test-only mutex fault seam to target a mutex address and occurrence for the calling thread, after native setup and before acquiring or changing recursion depth. Observe successful acquisition and release on just the selected mutexes. Build operands before arming, restore the seam before checking numeric inputs or retrying, and collect diagnostics and mutex ownership before any unrelated Big Number call. Use a single thread and no timing assumptions. For the second-acquisition rows, pass the higher-address mathematical left operand first. A trace must still show acquisition of the lower-address operand, rejection of the upper-address operand and release of the lower.

## Binary operations

For fault cases, use mathematical left operand 25 and right operand 7. Assert exact injected proxy and class error, zero result, unchanged operands and no held lock when the call returns. Retry the same expression with the expected value shown in each row. First-acquisition failure must not try the upper lock. An aliased call uses a separate live synchronized value of 7 and must record one acquisition and release.

| ID | Operation | Stage and expected retry or alias result |
|---|---|---|
| BNLK-01 | `left + right` | First acquisition fails. Retry yields 32. |
| BNLK-02 | `left + right` | Second acquisition fails and first releases. Retry yields 32. |
| BNLK-03 | `value + value` | One lock and release. Result 14. |
| BNLK-04 | `left - right` | First acquisition fails. Retry yields 18. |
| BNLK-05 | `left - right` | Second acquisition fails and first releases. Retry yields 18. |
| BNLK-06 | `value - value` | One lock and release. Canonical zero. |
| BNLK-07 | `left * right` | First acquisition fails. Retry yields 175. |
| BNLK-08 | `left * right` | Second acquisition fails and first releases. Retry yields 175. |
| BNLK-09 | `value * value` | One lock and release. Result 49. |
| BNLK-10 | `left / right` | First acquisition fails. Retry yields 3. |
| BNLK-11 | `left / right` | Second acquisition fails and first releases. Retry yields 3. |
| BNLK-12 | `value / value` | One lock and release. Result 1. |
| BNLK-13 | `left % right` | First acquisition fails. Retry yields 4. |
| BNLK-14 | `left % right` | Second acquisition fails and first releases. Retry yields 4. |
| BNLK-15 | `value % value` | One lock and release. Canonical zero. |

## Modular exponentiation

Use positive initialized values `2^3 % 7`. Keep exponent and modulus in array order with exponent first for BNLK-16 through BNLK-19. For each failure below, require initialized canonical zero with the exact class error, unchanged input values, no held input mutex when the call returns, and zero remaining tracked allocations after deleting the result. Retry the same operation and expect 1. Verify the selected call by mutex identity and occurrence, not simply the final error.

| ID | Stage | Expected trace |
|---|---|---|
| BNLK-16 | First exponent/modulus pair acquisition fails. | Only exponent acquisition attempted. Result object exists. No operand digit copy occurs. |
| BNLK-17 | Second exponent/modulus pair acquisition fails. | Real exponent acquisition, modulus failure, matching exponent release. No operand digit copy occurs. |
| BNLK-18 | Exponent copy fails on recursive exponent acquisition. | Both outer locks acquired. The second exponent attempt fails before increasing recursion depth. Both outer locks release, and no modulus copy occurs. |
| BNLK-19 | Modulus copy fails on recursive modulus acquisition. | Both outer locks acquired. Exponent copy acquires/releases its recursive level and produces tracked storage. The second modulus attempt fails. Both outer locks release and the exponent copy is freed. |
| BNLK-20 | Initial base reduction fails acquiring the base's mutex. | Leave exponent and modulus unsynchronized and enable only the base. Both copies and the initial result digit allocation succeed before the base lock is attempted. Their resources release when the result and local copies are disposed. |
| BNLK-21 | Share one synchronized value 3 as both exponent and modulus. | The outer aliased pair takes one lock. Exponent and modulus copies each take and release one recursive level on the same mutex. Verify three total acquisitions and three releases, zero held afterward, and result 2. |

Count **21 missing ordinary tests**. The production arithmetic paths discard the unlock status after computation. A release failure requires a repository-level policy for error reporting and ownership before an arithmetic test should freeze its behavior. Use real releases for observed unwind cases.
