# Compression container adapter follow-up

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

This supplement records adapter cases verified against the native Windows source. It adds only cases not already enumerated in `compression.md`. Malformed-input reproduction and source-contract holds are intentionally excluded.

## Verified additional cases

| ID | Status | One-test behavior / exact outcome | Evidence |
|---|---|---|---|
| CMP-CB01 | MISSING | Decompress a valid frame for zero output bytes through `ft_decompress_vector_to_string`; it succeeds and clears a pre-seeded initialized string. | `decompress_buffer` calls `cma_malloc(expected_size)` even when the encoded expected size is zero, then calls `uncompress` and requires `actual_size == expected_size`. The CMA contract test `test_cma_malloc_zero_size_allocates` confirms `cma_malloc(0)` returns a tracked nonnull pointer, so this is a valid success path. The current adapter tests only decode nonempty payloads. |
| CMP-CB02 | MISSING | Decompress the same valid zero-output frame through `ft_decompress_vector_to_vector`; it succeeds and leaves the initialized destination vector empty. | Separate public adapter and `compression_store_in_vector` zero-size branch (`clear`) from CMP-CB01. The vector round-trip currently uses nonempty data. This specifically exercises the zero-size allocation/decode followed by vector clearing. |
| CMP-CB03 | MISSING | With initialized, pre-seeded output, force `ft_compress_string_to_vector`'s destination `resize` allocation to fail after codec allocation succeeds; expect failure, unchanged destination contents, and successful retry. | `compression_store_in_vector` performs `resize` after `ft_compress` has allocated its frame. Begin a `test_cma_failure_controller`, configure `test_cma_failure_controller_fail_after(..., TEST_CMA_FAILURE_ALLOCATE, 1)` so the first frame allocation succeeds and the next allocation (vector reserve) fails. This is the string-input route into the shared vector store helper. |
| CMP-CB04 | MISSING | Apply the same isolated destination-resize failure and rollback/retry assertions to `ft_compress_vector_to_vector`. | This is the other public compression adapter into `compression_store_in_vector`; it first reads an initialized byte vector and allocates its compressed frame. Use valid nonempty input and fail the second allocation after installing the controller: frame allocation succeeds, output-vector reserve fails. |
| CMP-CB05 | MISSING | Apply the isolated destination-resize failure and rollback/retry assertions to `ft_decompress_vector_to_vector`. | This adapter allocates a decoded scratch buffer before `compression_store_in_vector`; install the controller after preparing input and seeded destination, allow the first allocation, then fail the vector reserve. This provides deterministic failure-site coverage distinct from the existing string-destination growth case CMP-OP03 and scratch failure CMP-AS01. |

## Allocation seam notes

`ft_vector::resize(new_size)` grows through `reserve_internal_unlocked`, which requests storage through `cma_malloc`. The [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) supplies a deterministic backend seam. Prepare vectors and strings first, and prove that the expected output exceeds the destination capacity. Then begin a controller and fail allocation after one successful call. The adapter's first allocation is its codec/scratch buffer and its next allocation is the destination vector reserve. Compression can shrink the first buffer, which the controller counts under reallocation rather than allocation. Assert two allocation attempts, zero retained allocations in the controller, and the original destination. End the controller before retrying.

## Scope reconciliation

The three resize cases resolve provisional CMP-OP02 in [the main ledger](compression.md). Empty-vector compression to a vector remains CMP-AM03. The existing nonempty string-to-vector, vector-to-string, vector-to-vector, and in-place success paths retain their existing accounting.

**Count.** Five ordinary cases.
