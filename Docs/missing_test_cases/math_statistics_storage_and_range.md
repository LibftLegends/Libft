# Math statistics storage and finite-range cases

[Math statistics draft registrations](math_statistics_drafts.md) are awaiting compilation and execution. The original audit follows.

This audit covers [statistics implementation](../../Modules/Math/math_statistics.cpp), [registered test bodies](../../Test/Test/test_math_statistics.cpp), and the [prior scalar inventory](math_scalar_public_followup.md). The earlier unsorted 33-element cases remain separate. Each row is an independent registration.

## Input copy and selection

For allocator assertions, build arrays and their snapshots before enabling the [CMA controller](../../Test/Test/test_cma_failure_injection.cpp). Link the project's [throwing allocation replacements](../../Modules/CMA/cma_global_overloads.cpp) as in the normal test target. Observe the actual requested size at hook entry before claiming that a standard container reached the denial. Catch `std::bad_alloc` outside the target public call. Its signature allows an exception, and there is no public numeric or status sentinel for this failure. Check the original array is unchanged and no live slots remain before controller cleanup. Preserve the existing published API if changing storage later by explicitly deciding what failed scratch allocation should do.

| ID | Public function and input | Expected result |
|---|---|---|
| MSTS-01 | Median, 33 distinct descending finite numbers from 33 to 1. Fail the first request for the copied storage. | Observe attempted allocation for 33 doubles and `std::bad_alloc`. Clear injection and retry for 17. |
| MSTS-02 | Mode, 33 descending finite samples obtained by appending two additional 7s to descending 30 through 0. Fail the first input-copy request. | Observe attempted allocation for 33 doubles and `std::bad_alloc`. Retry for 7. |
| MSTS-03 | Median, the descending sequence from 32 to 1. Arm the first ordinary allocation. | Inline path, zero attempts, result 16.5 and unchanged input. |
| MSTS-04 | Mode, descending sequence 29 through 0 with two additional 7s. Arm the first ordinary allocation. | Inline path, zero attempts, result 7 and unchanged input. |
| MSTS-05 | Median, ascending sequence 1 through 33. Arm the first ordinary allocation. | Already-ordered path, zero attempts and result 17. |
| MSTS-06 | Mode, sorted 33-element input with three 7s and other samples unique. Arm the first ordinary allocation. | Already-ordered path, zero attempts and result 7. |
| MSTS-07 | Median, descending sequence 34 through 1. | Heap copy and even-length selection return 17.5, preserve original order and release scratch. Existing heap-counted median has odd size. |
| MSTS-08 | Median, two leading zeros in order negative zero then positive zero, followed by sixteen negative integers and fifteen positive integers. | Unordered finite input triggers stable ordering over the 33-element copy. Result is negative zero, verified by sign bit. Original sample ordering and zero signs remain intact. Existing signed-zero body uses small storage. |

Scratch allocation inside platform standard-library stable sort is implementation-dependent. The regular inputs for MSTS-01/02 are sized to make the earlier copy observable. Unspecified platform-specific sort scratch behavior remains a portability check.

## Finite range

Use the finite `std::numeric_limits<double>::max()` value as M. The expected results below are representable. Existing statistics bodies cover ordinary finite values and signed zero, while these fixtures distinguish avoidable intermediate overflow from genuinely out-of-range results.

| ID | Operation | Exact result and source finding |
|---|---|---|
| MSTS-09 | Median of ordered [M, M]. | M. Current even-middle averaging adds the two finite endpoints before dividing. |
| MSTS-10 | Median of unsorted [M, -3, M, M]. | M. The even selection path finds two middle values equal to M and uses the same potentially overflowing averaging step. |
| MSTS-11 | Mean of [M, M]. | M. A finite mean must survive sum overflow when the average is representable. |
| MSTS-12 | Population variance of [M, M]. | Exactly zero. Identical samples have no deviation, including when their unscaled sum cannot be represented. |
| MSTS-13 | Standard deviation of [M, M]. | Exactly zero. The public wrapper must preserve the identical-sample invariant after the variance computation is corrected. |

Count **13 ordinary cases**.
