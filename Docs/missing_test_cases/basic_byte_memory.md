# Basic byte-memory, range, and alignment census

**Implemented and passed on Linux, 2026-12-18** — B-MEM-04a/b (2 tests). [Test registrations](../../Test/Test/test_basic_memory_boundaries.cpp) · [Focused run](../review_checkpoint.md#basic-test-progress)

See the [memory contract and body audit](basic_memory_body_audit.md) for additional cases, exact fixture corrections, and the `ft_memmove_s` overlap discrepancy.

Native Windows source and test-manifest review. Scope: applicable declarations in `Modules/Basic/basic.hpp` for byte memory, checked size arithmetic, and alignment, including header-only fixed-size copy/move templates. Source and `FT_TEST` bodies were inspected; no tests, builds, or code were changed/run. The security workflow prioritizes caller-controlled lengths, aliasing/overlap, overflow/alignment arithmetic, and exact boundary behavior.

## Declaration-to-test map

| Declaration | Exact inspected evidence | Status / caveat |
|---|---|---|
| `ft_memchr` | `test_basic_memchr.cpp`: `test_basic_memchr_found`, `..._not_found`, `..._null_char`, `..._zero_length`, `..._nullptr_zero`, `..._zero_length_clears_errno`, `..._null_sets_errno`, `..._limit_stops_search`, `..._signed_byte`, `..._miss_clears_errno`, `..._recovers_after_null_failure`, `..._matches_last_byte`; `test_basic_additional_coverage.cpp` also contains memchr boundary calls. | COVERED; test file is in `BASIC_TEST_FILES`. |
| `ft_memrchr` | `test_basic_memrchr.cpp`: `test_basic_memrchr_found`, `..._not_found`, `..._null_char`, `..._zero_length`, `..._nullptr_zero`, `..._null_sets_errno`, `..._matches_first_byte`, `..._signed_byte`. | COVERED in the global native Windows test graph: `mk/global_test_graph.mk` discovers `Test/Test/*.cpp` by wildcard, which includes this file. It is omitted from the `BASIC_TEST_FILES` group variable, but repository search found no in-repo consumer of that variable, so this is not evidence of exclusion from the global executable. |
| `ft_memcpy` | `test_basic_memcpy.cpp`: basic copy, zero length, null argument(s), same pointer, forward-overlap result, tail preservation, and exhaustive small-offset forward-copy matrix (`test_basic_memcpy_matches_forward_copy_across_overlaps`); errno file has failure then success calls. | COVERED for observed implementation contract. `test_basic_memcpy.cpp` is in the manifest. The runtime overlap semantics are project-defined and intentionally forward-propagating, not standard `memcpy` overlap semantics. |
| `ft_memmove` | `test_basic_memmove.cpp`: both overlap directions, zero length, null-zero and null-positive cases, same pointer, failure then valid call, single-byte overlap, and cross-block overlap (`test_basic_memmove_forward_overlap_across_copy_blocks`). | COVERED for observed source/test behavior; file is in native test manifest. The named `...null_zero_length_clears_errno` body asserts only the null result, not errno. See contract note below. |
| `ft_memmove_fixed<Size>` | `test_basic_fixed_memmove_matches_standard_for_overlaps` calls sizes 0, 1, 7, 16, 32, and 33. For positive sizes, `check_fixed_memmove<Size>` tests every source/destination offset in 0..35 and compares full buffers to `std::memmove`; explicit pointer tests cover size-zero source-null and positive-size null operands. | COVERED at zero, internal threshold/overlap, and `>32` delegation boundary. The containing source file is in the native test manifest. |
| `ft_memcpy_fixed<Size>` | `test_basic_memcpy_fixed_matches_runtime_copy` asserts size-zero behavior, positive-size null operands, then compares size-16 results against runtime copy for source/destination offsets 0..24. | COVERED for zero, null, identity, below-threshold, and overlap/non-overlap behavior at size 16. The exact branch boundary sizes 32 and 33 are absent; see B-MEM-04a/b. |
| `ft_memcpy_s` | `test_basic_memcpy_s.cpp` named secure-copy cases: exact/normal, null/zero, overlap, undersize, destination behavior, recovery; `basic_errno.md` maps these. | COVERED for inspected cases; no distinct gap beyond existing FND findings. |
| `ft_memmove_s` | `test_basic_memcpy_s.cpp` includes `test_basic_memmove_s_null_destination_rejects_copy`, `..._null_source_zeroes_destination`, `..._exact_fit_succeeds`, `..._destination_too_small`, `..._small_buffer_zeroes_entire_destination_size`; `basic_errno.md` maps FND-01a/b/c. | COVERED for those cases; do not duplicate FND-01 rows. |
| `ft_memcmp` | `test_basic_memcmp.cpp`: exact difference after unaligned prefix, equality/order, zero length, high-bit unsigned ordering, bounded late mismatch, null error, and recovery. | COVERED for these edges; file is in manifest. |
| `ft_memset` | `test_basic_memset.cpp`: null, normal, large, zero, signed/oversized fill values, partial/tail preservation, overflow, recovery, return pointer. | COVERED for inspected cases; file is in manifest. |
| `ft_memswap` | `test_basic_memswap.cpp` tests ordinary distinct-buffer exchange only. The source has separate zero-size, null pointer, and same-pointer early returns. | Existing independent gaps are B-MEM-03a, B-MEM-03b.1, B-MEM-03b.2, B-MEM-03b.3 in `foundation_baseline.md`; aliases, not new IDs here. |
| `ft_memmem` | `test_basic_memmem.cpp`: first match, miss, empty needle (including null needle/zero), binary first-match and seeded reference comparisons. Source returns before validation for empty needle. | Positive-length null haystack/needle gaps are B-MEM-02a/b in `foundation_baseline.md`; aliases, not new IDs here. |
| `ft_size_add_checked` | `test_basic_size_add_checked.cpp`: success and overflow; BR-17 null result pointer is COVERED; BR-18 sentinel preservation is STRENGTHEN-EXISTING. | Null-output gap absent; overflow sentinel enhancement is not a new test registration. File is in manifest. |
| `ft_size_multiply_checked` | `test_basic_size_multiply_checked.cpp`: zero/product success, overflow; BR-19 null output is MISSING; BR-20 sentinel preservation is STRENGTHEN-EXISTING. | Alias BR-19/20 in `basic_remaining.md`; do not create duplicate IDs. File is in manifest. |
| `ft_is_power_of_two` | `test_basic_is_power_of_two.cpp`: zero, one, 1024, and 1023. | COVERED for zero, low/high power, and adjacent non-power examples; file is in manifest. |
| `ft_align_up_checked` | `test_basic_align_up_checked.cpp`: round-up, already aligned, invalid alignment 3, max-value overflow; BR-21 null output is MISSING; BR-22/23 sentinel preservation are STRENGTHEN-EXISTING. | Alias BR-21/22/23 in `basic_remaining.md`; do not create duplicate IDs. File is in manifest. |

## New independent cases

| ID | One test setup | Expected assertions | Status |
|---|---|---|---|
| B-MEM-04a | Use a 33-byte array with `destination = base` and `source = base + 1`; call `ft_memcpy_fixed<32>`. | This layout makes unsigned `destination_address - source_address` wrap to a large value, forcing the inline `Size <= 32` route through `ft_memmove_fixed<32>`. Assert the return pointer and all 33 bytes against `std::memmove` (overlap-safe expected result). | MISSING |
| B-MEM-04b | Use a 34-byte array with `destination = base + 1` and `source = base`; call `ft_memcpy_fixed<33>`. | This right-overlap layout forces the `Size > 32` runtime fallback. Assert the return pointer, unchanged `base[0]`, and 33 propagated copies of the original `base[0]` in `base[1..33]`, matching the documented forward-overlap `ft_memcpy` behavior. | MISSING |

The two cases target different compile-time branches. The existing exhaustive template matrix is for `<16>` only; the fixed memmove matrix's `<32>/<33>` instantiations do not instantiate fixed memcpy.

## Existing IDs and deduplication

- `B-MEM-02a/b`, `B-MEM-03a`, and `B-MEM-03b.1/.2/.3` remain the canonical memmem/memswap missing IDs from `foundation_baseline.md`.
- BR-17 through BR-23 in `basic_remaining.md` remain canonical checked-arithmetic IDs. BR-18/20/22/23 strengthen existing assertions; BR-19/21 are new registrations. This sheet adds no aliases to their count.
- FND-01f and FND-02a/b are already in the foundation baseline and are outside this byte-memory delta.
- Global Windows test source discovery in `Libft/mk/global_test_graph.mk` uses `$(wildcard Test/Test/*.cpp)`, so it includes `test_basic_memrchr.cpp`. The separate `BASIC_TEST_FILES` variable in `mk/test/test_groups.mk` omits it, but no current in-repository makefile reference to `BASIC_TEST_FILES` was found. Do not describe the omission as a global Windows coverage gap; it matters only if an external/targeted group consumer uses the variable.

## Contract and evidence residuals

- `basic_errno.md` describes `ft_memmove` errno recovery, but `basic_memmove.cpp` has no `ft_errno` writes or error include. `test_basic_memmove_errno_recovers_after_failure` checks a null result followed by a valid copy but does not inspect errno; `test_basic_memmove_null_zero_length_clears_errno` checks only the return value. Treat errno mutation for `ft_memmove` as **disputed/undocumented**, not an additional case, until its public contract is clarified. `ft_memcpy` similarly has no errno mutation in source.
- The current source deliberately defines overlap behavior for `ft_memcpy` and its fixed wrapper. It differs from standard-library `memcpy`; use the project contract/source behavior when specifying expected bytes.
- This is a static native-Windows manifest review only. No compiler target discovery, test execution, or build verification was performed.

## Count

- New missing registrations: **2** (B-MEM-04a/b).
- Existing aliases/cases with zero added count: **B-MEM-02a/b**, **B-MEM-03a/03b.1/.2/.3**, **FND-01f**, **FND-02a/b**, **BR-17..BR-23**.
- Group-selection residual: `test_basic_memrchr.cpp` is absent from the unused-in-repo `BASIC_TEST_FILES` declaration, while global Windows test discovery compiles the wildcard source set. No global exclusion was found.
- Disputed contract: errno side effects for `ft_memmove` and `ft_memcpy`.
