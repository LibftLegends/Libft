# Math Big Number GCD and LCM arithmetic unwind

[Math big number wrappers draft registrations](math_big_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

The [GCD and LCM implementation](../../Modules/Math/math_big_number.cpp) invokes Big Number arithmetic and then copies the successful proxy into a retained intermediate or the result. Those are distinct allocation checkpoints. [Existing fixtures](../../Test/Test/test_math_big_number.cpp) and the [wrapper ledger](math_big_number_wrapper_followup.md) own result-object and operand-copy failures. This pass targets later allocations inside the Euclidean or quotient/product computation.

Use the [CMA controller](../../Test/Test/test_cma_failure_injection.cpp) on already initialized operands `12` and `8`, or `-12` and `8` for explicitly signed rows. The result object is ordinary allocation 1. The input digit copies are allocations 2 and 3. Subsequent requests in these fixtures are 16 bytes each because every number uses the minimum buffer capacity. Capture the ordinary allocator trace for a successful invocation under the same controller configuration, then verify the exact denied ordinal and no subsequent allocation. The stage ordering follows the [Big Number operand and proxy paths](../../Modules/CPP_class/cpp_class_big_number.cpp).

On failure, require an owning initialized zero result, exact `FT_ERR_NO_MEMORY` from the class diagnostic and from `error_out` for its overload, preserved operand storage and value, and no remaining tracked slots after deleting the result. Take the diagnostic before any digit access. Retry the same expression with the same overload and require value 4 for GCD or 24 for LCM, both nonnegative.

| ID | Public overload | Inputs | Ordinary allocation rejected | Exact stage |
|---|---|---|---|---|
| MBAR-01 | GCD with error_out | 12, 8 | 4 | First modulo proxy stores the remainder 4. |
| MBAR-02 | GCD with error_out | 12, 8 | 5 | Successful first modulo proxy is copied into the retained Euclidean remainder. |
| MBAR-03 | GCD with error_out | 12, 8 | 6 | Positive GCD is copied out after the next remainder is zero. |
| MBAR-04 | GCD with error_out | -12, 8 | 6 | Absolute GCD creates the intermediate proxy for zero minus the negative remainder. |
| MBAR-05 | GCD with error_out | -12, 8 | 7 | Successful absolute GCD proxy is copied out. |
| MBAR-06 | GCD without error_out | 12, 8 | 4 | First modulo proxy stores the remainder 4. |
| MBAR-07 | GCD without error_out | 12, 8 | 5 | Successful first modulo proxy is copied into the retained Euclidean remainder. |
| MBAR-08 | GCD without error_out | 12, 8 | 6 | Positive GCD is copied out after the next remainder is zero. |
| MBAR-09 | GCD without error_out | -12, 8 | 6 | Absolute GCD creates the intermediate proxy for zero minus the negative remainder. |
| MBAR-10 | GCD without error_out | -12, 8 | 7 | Successful absolute GCD proxy is copied out. |
| MBAR-11 | LCM with error_out | 12, 8 | 4 | First modulo proxy stores the remainder 4. |
| MBAR-12 | LCM with error_out | 12, 8 | 5 | Successful first modulo proxy is copied into the retained Euclidean remainder. |
| MBAR-13 | LCM with error_out | 12, 8 | 6 | Positive GCD is copied out after the next remainder is zero. |
| MBAR-14 | LCM with error_out | -12, 8 | 6 | Absolute GCD creates the intermediate proxy for zero minus the negative remainder. |
| MBAR-15 | LCM with error_out | -12, 8 | 7 | Successful absolute GCD proxy is copied out. |
| MBAR-16 | LCM with error_out | 12, 8 | 7 | Division of 12 by the retained GCD reserves the quotient proxy. |
| MBAR-17 | LCM with error_out | 12, 8 | 8 | Successful quotient proxy is copied into the retained quotient. |
| MBAR-18 | LCM with error_out | 12, 8 | 9 | Multiplication of 3 by 8 reserves the final product proxy. |
| MBAR-19 | LCM with error_out | 12, 8 | 10 | Successful product proxy is copied into the public owner. |
| MBAR-20 | LCM with error_out | -12, 8 | 10 | Quotient sign normalization creates the intermediate zero-minus-quotient proxy. |
| MBAR-21 | LCM without error_out | 12, 8 | 4 | First modulo proxy stores the remainder 4. |
| MBAR-22 | LCM without error_out | 12, 8 | 5 | Successful first modulo proxy is copied into the retained Euclidean remainder. |
| MBAR-23 | LCM without error_out | 12, 8 | 6 | Positive GCD is copied out after the next remainder is zero. |
| MBAR-24 | LCM without error_out | -12, 8 | 6 | Absolute GCD creates the intermediate proxy for zero minus the negative remainder. |
| MBAR-25 | LCM without error_out | -12, 8 | 7 | Successful absolute GCD proxy is copied out. |
| MBAR-26 | LCM without error_out | 12, 8 | 7 | Division of 12 by the retained GCD reserves the quotient proxy. |
| MBAR-27 | LCM without error_out | 12, 8 | 8 | Successful quotient proxy is copied into the retained quotient. |
| MBAR-28 | LCM without error_out | 12, 8 | 9 | Multiplication of 3 by 8 reserves the final product proxy. |
| MBAR-29 | LCM without error_out | 12, 8 | 10 | Successful product proxy is copied into the public owner. |
| MBAR-30 | LCM without error_out | -12, 8 | 10 | Quotient sign normalization creates the intermediate zero-minus-quotient proxy. |

The negative LCM route allocates abs-GCD storage at requests 6 and 7, then quotient storage at requests 8 and 9. Normalization uses one temporary allocation at 10 and reuses the saved quotient storage. The positive route has no normalization allocation. This separates failure in an arithmetic proxy from failure when publishing its successful value.

Count **30 ordinary cases**.
