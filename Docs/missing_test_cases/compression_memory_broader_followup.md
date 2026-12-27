# Compression zlib memory API broader follow-up

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

Source-to-test review of `Compression_zlib.cpp` public memory entry points against exact `FT_TEST` bodies in `test_compression.cpp` and `test_compression_memory.cpp`, with the existing compression ledger used to avoid double-counting. This is a case inventory only; no source changes, builds, or tests were made.

## Direct buffer API cases

These nine independently runnable cases retain their existing CMP-MM01–MM09 entries in [the main ledger](compression.md). The additional native codec and shrink stages are listed below.

| ID | Case | Defensive fixture and expected result |
|---|---|---|
| CMP-MM01 | Null compression input | Pass `nullptr`, size 1, and a valid size pointer initialized to a sentinel. Expect null and output size 0. |
| CMP-MM02 | Compression allocation failure | Use a small nonempty input and a sentinel size. Set CMA's allocation limit below `compressBound(input_size) + sizeof(uint32_t)`. Expect null and size 0; reset the limit in cleanup. |
| CMP-MM03 | Empty compression round trip | Pass the address of a real byte with input length 0. Expect a nonnull frame, then decode it and verify a nonnull result of length 0. |
| CMP-MM04 | Null decompression size pointer | Pass a valid frame and null output-size pointer. Expect null. There is no output value to assert because the pointer is absent. |
| CMP-MM05 | Null decompression input | Pass null input, a four-byte length, and a sentinel output size. Expect null and size 0. |
| CMP-MM06 | Short frame header | Pass a bounded nonnull byte array shorter than `sizeof(uint32_t)`, with sentinel size. Expect null and size 0. |
| CMP-MM07 | Decompression output allocation failure | Prepare a valid nonempty frame before setting CMA's limit below its known advertised output size. Expect null and size 0; reset the limit in cleanup. |
| CMP-MM08 | Native zlib decoder error | Pass a regular valid tiny frame and inject a codec failure status after the destination allocation through a scoped ordinary status seam. Expect null, size zero, and destination cleanup. |
| CMP-MM09 | Successful codec with a size mismatch | Pass a valid tiny frame. Through the scoped decoder seam, delegate to the real codec, prove success, then report a different smaller consumed output length. Require null, size zero and destination cleanup. The mismatch branch requires successful codec status. |

Do not pass a pointer/length pair whose length exceeds the backing array. The oversize decompression test in `test_compression.cpp` currently does so to reach the size guard; this follow-up does not propose repeating that fixture. Do not use huge allocations or attacker-controlled lengths.

## Alias mapping

`ft_compress` is a direct return of `compress_buffer`; `ft_decompress` is a direct return of `decompress_buffer`. They introduce no separate state, conversion, allocation, or error path. `test_ft_compress_round_trip` already exercises both aliases on ordinary nonempty data. The null-size test exercises the `ft_compress` null-output-pointer path. `test_compress_rejects_oversize_input` and `test_decompress_rejects_oversize_payload` directly exercise the underlying buffer names.

Therefore the nine cases above are not duplicated for the aliases. If a future API compatibility change makes either alias do more than delegate, reassess this mapping then.

## Additional stage cases

| ID | Independent test |
|---|---|
| CBM-01 | Make the buffer compressor's `compress2` call return a native failure after successful result allocation. Observe the exact stage and verify size zero, null result, live-allocation baseline and a later normal encode. The stream deflate hook exercises a different codec call. |
| CBM-02 | Decline only the optional downsize `cma_realloc` after real compression succeeds and the header is written. Observe the original allocated pointer and real shrink request, then return null from the scoped seam. Verify the original pointer is returned, the reported frame extent decodes exactly, and caller cleanup frees it. A CMA cap cannot isolate this stage because a cap low enough to deny the smaller request would deny the initial larger request. |

Use a narrowly scoped test-build seam for CBM-01 and the existing [CMA backend controller](../../Test/Test/test_cma_failure_injection.hpp) for CBM-02. In CBM-02, fail `TEST_CMA_FAILURE_REALLOCATE` after allowing allocation, use a small compressible payload, and confirm one reallocation attempt and a reported frame size below the bound. Read the original tracked pointer before freeing it, and verify the tracked allocation is gone before ending the controller.

## Count

The direct allocation cases are reachable through the ordinary per-request CMA allocation limit, with fixture allocations prepared before the limit is applied. Restore the limit on every exit path. Check leak freedom against the live allocations at the selected stage.

**Count.** Nine existing direct-buffer specifications and two additional ordinary cases. Existing `test_ft_decompress_vector_to_string_reports_allocator_failure` is adapter coverage and does not replace CMP-MM07's direct return/size assertions.

## Evidence

- Implementation and public declarations: `Libft/Modules/Compression/Compression_zlib.cpp`, `Libft/Modules/Compression/compression.hpp`.
- Exact memory test bodies: `Libft/Test/Test/test_compression.cpp`, `Libft/Test/Test/test_compression_memory.cpp`.
- Existing cross-module ledger and IDs: `Libft/Docs/missing_test_cases/compression.md`.
- CMA allocation limit behavior: `Libft/Modules/CMA/cma_malloc.cpp`, `Libft/Modules/CMA/cma_set_alloc_limit.cpp`.
