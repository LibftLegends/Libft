# Spline staged ownership and teardown

[Math spline ownership draft registrations](math_spline_drafts.md) are awaiting compilation and execution. The original audit follows.

The [implementation](../../Modules/Math/math_polynomial.cpp), [existing spline owner tests](../../Test/Test/test_math_cubic_spline_lifecycle.cpp), and [vector implementation](../../Modules/Template/vector.hpp) govern this pass. [Existing owner cases](math_owners.md) own the first copy allocation failure, outer-source lock failures and mutex setup. [Spline build cases](math_polynomial_remaining.md) own initial construction and coefficient storage. This pass considers copying and moving an existing spline and destroying its owned resources.

## Staged allocation and nested lock failures

Build a live 16-knot linear spline from knots 0 through 15 and values `2*k+1`. Its existing storage has a heap buffer for each of the five arrays in order: x, a, b, c, d. The copy requests are 128, 128, 120, 128 and 120 bytes respectively. Confirm actual source capacities before enabling the [CMA controller](../../Test/Test/test_cma_failure_injection.cpp). Record each request index, size and prior successful requests. Use a fresh receiver unless the row specifies otherwise. For move allocation cases, enable only one source vector's synchronization before setup is complete so the implementation chooses the guarded-copy path. For nested lock cases, enable the parent and designated vector on the source, then select only the nested mutex with the [scoped lock fixture](cpp_big_number_arithmetic_locks.md). Record the real outer lock acquisition and release.

For each failure below, require exact returned error, receiver and all receiver vectors D, source and all five original arrays and mutex identities unchanged, and zero newly owned slots after rollback. Remove the fault and retry the same entry point, checking the result evaluates to 2 at 0.5. Read source state before retry resets moved-from data. The existing guarded move allocation test targets the first array and retains its registration.

| ID | Public operation | Exact failing checkpoint |
|---|---|---|
| MSOWN-01 | Copy initialize | Ordinary allocation 2 while staging a sample values. |
| MSOWN-02 | Copy initialize | Ordinary allocation 3 while staging b coefficients. |
| MSOWN-03 | Copy initialize | Ordinary allocation 4 while staging c coefficients. |
| MSOWN-04 | Copy initialize | Ordinary allocation 5 while staging d coefficients. |
| MSOWN-05 | Explicit guarded move | Ordinary allocation 2 while staging a sample values. |
| MSOWN-06 | Explicit guarded move | Ordinary allocation 3 while staging b coefficients. |
| MSOWN-07 | Explicit guarded move | Ordinary allocation 4 while staging c coefficients. |
| MSOWN-08 | Explicit guarded move | Ordinary allocation 5 while staging d coefficients. |
| MSOWN-09 | Guarded rvalue initialize | Ordinary allocation 1 while staging x knots. |
| MSOWN-10 | Guarded rvalue initialize | Ordinary allocation 2 while staging a sample values. |
| MSOWN-11 | Guarded rvalue initialize | Ordinary allocation 3 while staging b coefficients. |
| MSOWN-12 | Guarded rvalue initialize | Ordinary allocation 4 while staging c coefficients. |
| MSOWN-13 | Guarded rvalue initialize | Ordinary allocation 5 while staging d coefficients. |
| MSOWN-14 | Copy initialize | Nested source lock for x knots, after the previous 0 array copies. |
| MSOWN-15 | Copy initialize | Nested source lock for a sample values, after the previous 1 array copies. |
| MSOWN-16 | Copy initialize | Nested source lock for b coefficients, after the previous 2 array copies. |
| MSOWN-17 | Copy initialize | Nested source lock for c coefficients, after the previous 3 array copies. |
| MSOWN-18 | Copy initialize | Nested source lock for d coefficients, after the previous 4 array copies. |
| MSOWN-19 | Explicit guarded move | Nested source lock for x knots, after the previous 0 array copies. |
| MSOWN-20 | Explicit guarded move | Nested source lock for a sample values, after the previous 1 array copies. |
| MSOWN-21 | Explicit guarded move | Nested source lock for b coefficients, after the previous 2 array copies. |
| MSOWN-22 | Explicit guarded move | Nested source lock for c coefficients, after the previous 3 array copies. |
| MSOWN-23 | Explicit guarded move | Nested source lock for d coefficients, after the previous 4 array copies. |
| MSOWN-24 | Guarded rvalue initialize | Nested source lock for x knots, after the previous 0 array copies. |
| MSOWN-25 | Guarded rvalue initialize | Nested source lock for a sample values, after the previous 1 array copies. |
| MSOWN-26 | Guarded rvalue initialize | Nested source lock for b coefficients, after the previous 2 array copies. |
| MSOWN-27 | Guarded rvalue initialize | Nested source lock for c coefficients, after the previous 3 array copies. |
| MSOWN-28 | Guarded rvalue initialize | Nested source lock for d coefficients, after the previous 4 array copies. |

## Publication and teardown

For the guarded move commit case, validate source readiness before any of the five arrays is cleared. The current code ignores `clear()` errors and can report success without a coherent source reset. Reuse an existing checked lock scope or stage a no-fail commit. The tests below check reported errors at that corrected precommit step before mutating any source array.

Use the [release-then-report seam](cpp_data_buffer_diagnostics_followup.md) for teardown, after real native release. Populate heap storage for all arrays, select the indicated mutex, and observe call order and live allocations before controller teardown. The direct disable test keeps the live spline and coefficient vectors. Explicit destroy and failed replacement must leave the receiver and its five vectors D. Collect the first error at the public return and verify subsequent resources were released. Keep any I source untouched until receiver teardown succeeds.

| ID | Public operation | Exact checkpoint and required result |
|---|---|---|
| MSOWN-29 | Explicit guarded move | Report source-commit lock failure for x knots before clearing any vector. Source stays intact and receiver staging is discarded. |
| MSOWN-30 | Explicit guarded move | Report source-commit lock failure for a sample values before clearing any vector. Source stays intact and receiver staging is discarded. |
| MSOWN-31 | Explicit guarded move | Report source-commit lock failure for b coefficients before clearing any vector. Source stays intact and receiver staging is discarded. |
| MSOWN-32 | Explicit guarded move | Report source-commit lock failure for c coefficients before clearing any vector. Source stays intact and receiver staging is discarded. |
| MSOWN-33 | Explicit guarded move | Report source-commit lock failure for d coefficients before clearing any vector. Source stays intact and receiver staging is discarded. |
| MSOWN-34 | Copy initialize into I | Receiver's outer mutex reports a teardown error after release. Abort transfer and still release all five previous receiver arrays. |
| MSOWN-35 | Explicit move into I | Receiver's outer mutex reports a teardown error after release. Abort transfer and still release all five previous receiver arrays. |
| MSOWN-36 | Rvalue initialize into I | Receiver's outer mutex reports a teardown error after release. Abort transfer and still release all five previous receiver arrays. |
| MSOWN-37 | Direct disable | Outer spline mutex reports an error after release. Return it, preserve owner and coefficient values, and allow re-enable. |
| MSOWN-38 | Destroy | Nested release of x knots reports an error. Return it and observe all five arrays releasing in order. |
| MSOWN-39 | Destroy | Nested release of a sample values reports an error. Return it and observe all five arrays releasing in order. |
| MSOWN-40 | Destroy | Nested release of b coefficients reports an error. Return it and observe all five arrays releasing in order. |
| MSOWN-41 | Destroy | Nested release of c coefficients reports an error. Return it and observe all five arrays releasing in order. |
| MSOWN-42 | Destroy | Nested release of d coefficients reports an error. Return it and observe all five arrays releasing in order. |
| MSOWN-43 | Destroy | Outer release and first nested release report distinct errors. Return the outer error and observe all nested arrays releasing. |
| MSOWN-44 | Evaluate | Fail outer spline lock on a live populated spline. Return zero, preserve inputs and retry to 2 at x = 0.5. |
| MSOWN-45 | Evaluate | Let outer spline acquisition succeed and fail the nested knot vector lock. Return zero, trace outer release and retry to 2. |

The old guarded-move failure body can verify the exact first vector allocation and the receiver's five D states, then retry with the same source. Count one existing-body correction. Cases requiring safe handling of unchecked later spline evaluation access remain source work. Validate lock-returning getters before taking a span or reading coefficients, and retain the access lock while consuming the data. No unchecked-access fixture is proposed.

Count **45 missing cases**, 43 lifecycle and two ordinary, plus one existing-body correction.
