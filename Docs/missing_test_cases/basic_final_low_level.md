# Basic final low-level header and template audit

Native Windows static body review for fixed-size memory-copy dispatch, constexpr/raw strlen, class_nullptr conversions, limits, and portable 64-bit format aliases. This is a reconciliation supplement to basic_byte_memory.md and basic_header_support.md; it introduces no duplicate global IDs. No source, tests, builds, or tracker changed or run.

## Fixed-size copy dispatch

| Public template | Production branch | Direct FT_TEST evidence | Disposition |
|---|---|---|---|
| ft_memcpy_fixed<0> | Returns destination before null checks. | test_basic_memcpy_fixed_matches_runtime_copy calls ft_memcpy_fixed<0>(actual, ft_nullptr) and asserts actual is returned. | COVERED for zero-size source-null behavior. The output value itself demonstrates validation was bypassed. |
| ft_memcpy_fixed<16> | Same pointer returns early; otherwise, when destination is at/after source with non-overlap, dispatches to ft_memmove_fixed<16>; overlap follows project forward-propagating ft_memcpy semantics. | test_basic_memcpy_fixed_matches_runtime_copy compares complete buffers against runtime ft_memcpy for all source/destination offsets 0..24. It includes identity, both overlap directions, and separated regions. Null operands at positive size are asserted. | COVERED for Size 16, including compile-time template route behavior. This is not evidence for the 32-byte threshold or >32 fallback. |
| ft_memcpy_fixed<32> | Size <=32 inline route; unsigned address subtraction with destination before source wraps and routes through ft_memmove_fixed. | No exact ft_memcpy_fixed<32> instantiation found. test_basic_fixed_memmove_matches_standard_for_overlaps exercises ft_memmove_fixed<32> only. | MISSING alias B-MEM-04a in basic_byte_memory.md / foundation_baseline.md: backward-overlap layout that proves the wrapped subtraction route and memmove result. |
| ft_memcpy_fixed<33> | Size >32 delegates to runtime ft_memcpy. | No exact ft_memcpy_fixed<33> instantiation found. Existing fixed-memmove 33-byte instantiation does not exercise this wrapper. | MISSING alias B-MEM-04b in basic_byte_memory.md / foundation_baseline.md: right-overlap fixture proves the fallback and project forward-copy result. |
| ft_memmove_fixed<0,1,7,16,32,33> | Zero returns destination before pointer checks; sizes <=32 use local temporary storage for overlap safety; >32 delegates to runtime ft_memmove. | test_basic_fixed_memmove_matches_standard_for_overlaps calls the template for all six sizes. For positive sizes, check_fixed_memmove tests every source/destination offset 0..35 against std::memmove over full 80-byte arrays; explicit null checks cover zero and positive sizes. | COVERED for zero, null, identity, both overlap directions, threshold, and fallback size. |

The B-MEM-04a/b rows are already accepted missing aliases. This audit confirms there is no indirect ft_memcpy_fixed<32>/<33> assertion hidden in the fixed-memmove matrix; do not create new IDs alongside those two canonical cases.

## strlen constexpr and runtime route

| Declaration | Direct body evidence | Disposition |
|---|---|---|
| ft_strlen_raw | test_basic_strlen.cpp has static_assert(ft_strlen("compile\0time") == 7) and static_assert(ft_strlen_size_t("compile\0time") == 7U), both reaching ft_strlen_raw through public constexpr wrappers. Raw null is outside the documented nonnull precondition. | COVERED for constexpr counted-to-NUL behavior through wrappers. |
| ft_strlen_size_t | Static assertion above plus test_basic_strlen_size_t_nullptr and test_basic_strlen_size_t_large_buffer. The large buffer is filled at runtime and terminates at byte 2048. | COVERED for constexpr, null, and runtime-sized data. |
| ft_strlen | Static assertion plus test_basic_strlen_nullptr, test_basic_strlen_simple, and test_basic_strlen_embedded_null. | COVERED for constexpr ordinary/embedded-NUL and runtime/null. The clamp above INT32_MAX remains impractical as a reliable fixture and stays uncounted per existing basic_scalar_string_errno.md. |

## class_nullptr support conversions

| Conversion | Evidence and status |
|---|---|
| Ordinary object/data pointer conversion | Broad direct public-API use in Basic null-input FT_TEST bodies; BHS ledger considers this covered. test_cma_alloc also explicitly casts ft_nullptr to void*. |
| Member pointer conversion | No typed member-pointer initialization or assertion found. **MISSING alias BHS-01** in basic_header_support.md. |
| Function pointer conversion | No typed function-pointer initialization or assertion found. Ordinary object-pointer conversions and the unique_ptr fixture do not instantiate this overload. **MISSING alias BHS-02** in basic_header_support.md. |

The two missing conversion tests are runtime assertions, not compile-time-only tasks: class_nullptr conversion operators are not declared constexpr.

## limits types, constants, and formatting aliases

| Declaration/assertion | Existing exact proof | Disposition |
|---|---|---|
| ft_size_t is uint64_t | No direct is_same/static_assert assertion found. | **MISSING compile-time alias BHS-03**. Excluded from FT_TEST registration totals. |
| ft_bool is uint8_t | No direct type-identity assertion found. | **MISSING compile-time alias BHS-04**. Excluded from FT_TEST registration totals. |
| FT_FALSE equals 0 and FT_TRUE equals 1 | No direct exact-value assertions found; broad macro use is not proof of numeric identity. | **MISSING compile-time aliases BHS-05/BHS-06**. Excluded from FT_TEST registration totals. |
| FT_CHAR_BIT equals 8 | Header defines 8; repository scan found no direct test mentioning FT_CHAR_BIT. | **MISSING compile-time constant BHS-07**. Excluded from FT_TEST registration totals. |
| FT_INT32_MAX/MIN, FT_LLONG_MAX/MIN, FT_ULLONG_MAX, FT_SYSTEM_SIZE_MAX | Direct boundary uses in atoi, fixed parsers, strtol/strtoul, test_basic_limits, and checked-arithmetic bodies. | COVERED at their documented use sites; no duplicate constant assertion assigned here. |
| FT_INT64_DECIMAL_FORMAT / FT_UINT64_DECIMAL_FORMAT and underlying portable signed/unsigned format macros | test_printf_stress_mixed_numeric_formats uses both macros but only checks that output is nonempty and contains an ambiguous “80000000” substring plus unrelated float/string fields. It does not assert the separate signed and unsigned decimal fields exactly. | **STRENGTHEN EXISTING BHS-08/BHS-09**: assert exact output fields in the current FT_TEST. Two assertion targets, one existing body, zero new registrations. |

## Counts and historical aliases

- New IDs from this audit: **0**.
- Existing runtime FT_TEST gaps retained by canonical IDs: B-MEM-04a/b (2), BHS-01/02 (2). Keep them in their current ledgers; this supplement is evidence and reconciliation only.
- Existing compile-time-only tasks retained by canonical IDs: BHS-03..07 (5). Do not count as runnable FT_TEST registrations.
- Existing formatting assertion targets retained by canonical IDs: BHS-08/09 (strengthen the same FT_TEST body; no registration count).
- Fixed-memmove, strlen, ordinary pointer conversion, and listed numeric constants have direct proof. No allocation/native seam or additional security behavior was found in this slice.
