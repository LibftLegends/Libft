# Basic and Errno behavior census

Native Windows static review. Documentation only: no code, tests, or builds changed or run. This scoped census supplements [`missing_test_case_count.md`](../missing_test_case_count.md), whose known FND rows are referenced but not duplicated. Expected results derive from source branches and API behavior; test evidence is cited by body name.

## Basic memory and string primitives

Declarations are in [`basic.hpp`](../../Modules/Basic/basic.hpp). Paths below are relative to `Libft/Test/Test`.

| API / independent case | Expected behavior | Test evidence | Status |
|---|---|---|---|
| `ft_strlen_raw` | Counts bytes through first NUL | `test_basic_strlen_simple`, `..._embedded_null`, `..._size_t_large_buffer` in [`test_basic_strlen.cpp`](../../Test/Test/test_basic_strlen.cpp) | COVERED for practical buffers. Null raw input is outside its precondition. |
| `ft_strlen_size_t` | Null gives 0; otherwise full length | `..._size_t_nullptr`, `..._size_t_large_buffer` in same file | COVERED. |
| `ft_strlen` | Null gives 0; otherwise clamps above `FT_INT32_MAX` | `..._nullptr`, `..._simple`; clamp is explicit in header | Clamp cannot be constructed reliably in current test fixture; no count. |
| `ft_strchr` | First match, terminator match, null input, miss, signed search value | [`test_basic_strchr.cpp`](../../Test/Test/test_basic_strchr.cpp): basic, first match, terminator, null, not found, negative search value | COVERED for tested edges. |
| `ft_atoi` | Signs, leading space, suffix stop, null/no digits, signed limits/wrap | [`test_basic_atoi.cpp`](../../Test/Test/test_basic_atoi.cpp): named bodies cover each behavior | COVERED. |
| `ft_validate_int` | Accept valid signed forms; reject empty, whitespace, malformed signs and overflow | [`test_basic_validate_int.cpp`](../../Test/Test/test_basic_validate_int.cpp): signed limits, plus/zeroes, embedded spacing/signs, overflow, null | COVERED for enumerated syntax/range. |
| `ft_bzero` | Zero full/partial span; zero length no-op; null positive-size delegates to `ft_memset` (no error status or errno contract) | [`test_basic_bzero.cpp`](../../Test/Test/test_basic_bzero.cpp): basic, partial, zero length, and calls with null zero/positive spans (which return normally) | COVERED for buffer behavior; errno-named tests do not inspect errno, and neither `ft_bzero` nor `ft_memset` declares or sets it. |
| `ft_memchr` | Search only requested span; unsigned-byte matching; find NUL/last byte; zero/miss/null outcomes  | [`test_basic_memchr.cpp`](../../Test/Test/test_basic_memchr.cpp), [`test_basic_additional_coverage.cpp`](../../Test/Test/test_basic_additional_coverage.cpp): found/miss, null, zero, signed-byte, and bound cases | COVERED for explicit edges. |
| `ft_memrchr` | Return last match; miss/zero/null behavior; unsigned-byte comparison | [`test_basic_memrchr.cpp`](../../Test/Test/test_basic_memrchr.cpp): eight bodies cover last match, miss, NUL, zero, null-zero/null-positive, first byte, signed byte | COVERED. No errno contract is declared or implemented. |
| `ft_memcpy` | Copy exact count; null/zero handling; identical pointers; project-defined forward overlap; tail preservation | [`test_basic_memcpy.cpp`](../../Test/Test/test_basic_memcpy.cpp): normal, zero, null, same pointer, overlap, partial/tail, fixed/runtime parity; [`test_errno.cpp`](../../Test/Test/test_errno.cpp) checks null return then successful copy | COVERED for tested behavior. |
| `ft_memmove` | Correct both overlap directions; null/zero, same pointer  | [`test_basic_memmove.cpp`](../../Test/Test/test_basic_memmove.cpp): overlap directions, null combinations, zero, same pointer, recovery, cross-block overlap and fixed helper parity | COVERED for tested behavior. |
| `ft_memcpy_s` | Exact copy, null/zero policy, overlap and undersize errors, destination result and recovery | [`test_basic_memcpy_s.cpp`](../../Test/Test/test_basic_memcpy_s.cpp): normal, null, zero, overlap, undersize, recovery | COVERED for asserted cases. |
| `ft_memmove_s` | Exact copy; overlap safe; null/undersize errors clear declared destination as specified | Same file: `test_basic_memmove_s_*`; FND-01a/b/c | COVERED. |
| `ft_memcmp` | Equal/order, unsigned high bit, bounded comparison, zero length and null-pointer results | [`test_basic_memcmp.cpp`](../../Test/Test/test_basic_memcmp.cpp): equality/order, unaligned mismatch, high bit, zero, limit, null-pointer result | COVERED for explicit edges. |
| `ft_memmem` null haystack, positive needle span | Null result | [`basic_memmem.cpp`](../../Modules/Basic/basic_memmem.cpp) returns null for null inputs after empty-needle case; [`test_basic_memmem.cpp`](../../Test/Test/test_basic_memmem.cpp) lacks null haystack with positive needle size | **MISSING B-MEM-02a**. |
| `ft_memmem` null needle, positive needle span | Null result | Same source/test; current null needle test uses zero needle size | **MISSING B-MEM-02b**. |
| `ft_memmem` binary match / first result / no-fit | Find first complete binary match; reject oversized/no-fit pattern | `test_basic_memmem_finds_first_complete_binary_match`, `..._matches_reference_for_seeded_binary_inputs` | COVERED. |
| `ft_memswap` self-alias | Return left pointer and leave bytes unchanged | [`basic_memswap.cpp`](../../Modules/Basic/basic_memswap.cpp) explicit branch; [`test_basic_memswap.cpp`](../../Test/Test/test_basic_memswap.cpp) tests only distinct buffers | **MISSING B-MEM-03a**. |
| `ft_memswap` valid left, null right, zero size | Return left unchanged before null checks | Same source; test body lacks this operand combination | **MISSING B-MEM-03b**. |
| `ft_memswap` null left, nonzero size | Return null | Same source; test body lacks null-left case | **MISSING B-MEM-03c**. |
| `ft_memswap` null right, nonzero size | Return null | Same source; test body lacks null-right case | **MISSING B-MEM-03d**. |
| `ft_strcat_s` unterminated destination | Return `FT_ERR_INVALID_ARGUMENT`; bound any clearing/writes by destination_size | [`basic_strcat_s.cpp`](../../Modules/Basic/basic_strcat_s.cpp) checks bounded existing length; no matching test body; other secure-string tests in [`test_basic_strcpy_s.cpp`](../../Test/Test/test_basic_strcpy_s.cpp), [`test_basic_string_bounds.cpp`](../../Test/Test/test_basic_string_bounds.cpp) | **MISSING FND-01f** (already baseline). |
| `ft_strncat_s` empty/zero/exact/bounds | Respect append maximum; exact fit, empty input, too small, invalid existing span | [`test_basic_string_bounds.cpp`](../../Test/Test/test_basic_string_bounds.cpp): empty/max=0, exact fit, capacity overflow, invalid existing length | COVERED. |
| `ft_strcpy_s`, `ft_strncpy_s` | Null/zero, empty, exact fit, truncation/too small, terminator and recovery | [`test_basic_strcpy_s.cpp`](../../Test/Test/test_basic_strcpy_s.cpp), [`test_basic_string_bounds.cpp`](../../Test/Test/test_basic_string_bounds.cpp) | COVERED for explicit cases. |
| `ft_constant_time_equal` | Equal/different spans; null/null with zero length true; positive-size null fails closed | [`test_basic_constant_time_compare.cpp`](../../Test/Test/test_basic_constant_time_compare.cpp) asserts equal, different, null-zero and null-positive | COVERED. |

## Basic conversion and parse allocation rows (existing ledger only)

| API / case | Expected behavior | Evidence | Status |
|---|---|---|---|
| `ft_utf8_to_utf16` CMA failure | Null result and output length reset to zero | [`advanced_wide.cpp`](../../Modules/Advanced/advanced_wide.cpp) one CMA allocation; [`test_basic_wstrlen.cpp`](../../Test/Test/test_basic_wstrlen.cpp) has success/invalid/null tests but no allocation injection | **MISSING FND-02a** (baseline). |
| `ft_utf8_to_utf32` CMA failure | Null result and output length reset to zero | Same test file; direct one allocation in source | **MISSING FND-02b** (baseline). |
| `adv_utf16_to_utf8`, `adv_utf32_to_utf8` | Invalid/null inputs, success, and owner allocation failure | [`test_basic_wstrlen.cpp`](../../Test/Test/test_basic_wstrlen.cpp): direct owner allocation failure for both | COVERED for those paths. The [Advanced wide-conversion follow-up](advanced_transform_followup.md#failure-fixture-corrections) corrects the UTF-16 append-failure fixture. |
| `ft_span_dup` | Null/nonzero fails; null/zero yields empty; allocator failure returns null | [`test_basic_additional_coverage.cpp`](../../Test/Test/test_basic_additional_coverage.cpp), [`test_basic_strlen.cpp`](../../Test/Test/test_basic_strlen.cpp) | COVERED. Advanced helper tested cross-prefix; not a Basic-header declaration. |

## Errno public callable APIs

Declarations are in [`errno.hpp`](../../Modules/Errno/errno.hpp). Registry constants/macros are not callable APIs. `ft_errno` is not declared in this header.

| API / independent case | Expected behavior | Test evidence | Status |
|---|---|---|---|
| `ft_strerror` documented codes | Return registered message for each documented value, including dense gaps/sparse and filesystem cases | [`test_errno_registry.cpp`](../../Test/Test/test_errno_registry.cpp): documented-code loop, dense/sparse/gap and filesystem body cases | COVERED (FND-03a). |
| `ft_strerror(INT32_MIN)` | Return `Unrecognized error code` fallback | Same file asserts exact string | COVERED (FND-03b). |
| `ft_strerror(INT32_MAX)` | System/unknown fallback | No assertion found | **MISSING FND-03f** (baseline). |
| `ft_perror(nullptr, nonzero)` | Error text and newline; success status | [`test_errno.cpp`](../../Test/Test/test_errno.cpp) null-message capture checks message | COVERED. |
| `ft_perror(nonempty, nonzero)` | Prefix + colon-space + error text + newline | Same file custom and long prefix bodies | COVERED. |
| `ft_perror(empty nonnull, nonzero)` | `": " + error text + newline` | No body with empty prefix | **MISSING FND-03d** (baseline). |
| `ft_perror(prefix with newline, nonzero)` | Preserve prefix bytes before error suffix/newline | No body with embedded newline prefix | **MISSING FND-03g** (baseline). |
| `ft_perror(nullptr, FT_ERR_SUCCESS)` | Null-message branch emits `ft_strerror(FT_ERR_SUCCESS)` and newline | Four calls in [`test_errno.cpp`](../../Test/Test/test_errno.cpp) use non-success errors; no success/null call | **MISSING ERR-O-02a**. |
| `ft_perror(nonnull prefix, FT_ERR_SUCCESS)` | Success branch emits prefix and newline, without colon/error text | Same four non-success call sites; no success/non-null call | **MISSING ERR-O-02b**. |
| `ft_perror` output failure | Return `FT_ERR_SYSTEM` on stderr write failure | `test_errno_perror_reports_write_failure_on_read_only_stderr` redirects descriptor and checks `ferror`/status | COVERED on tested compatibility host (FND-03c); native Windows-specific failure injection is **PROVISIONAL**, excluded from count. |
| `ft_exit` requested status | Process exits using requested code regardless of optional diagnostic | [`errno_exit.cpp`](../../Modules/Errno/errno_exit.cpp); no direct ft_exit child-process test found | **MISSING ERR-O-01**. Assert status only to avoid OS-specific diagnostic text. |
| `ft_exit` optional diagnostic conditions | Nonnull message with zero errno emits prefix/newline; null message with nonzero errno emits mapped text/newline; null message with zero errno emits no diagnostic | `errno_exit.cpp`; no direct child-process body currently asserts these branches. Active IDs ERR-O-03b/c/d are MISSING. ERR-O-03a aliases requested-status ERR-O-01. Use a child process with captured stderr for each behavior. |

## Errno diagnostic/state surfaces

- [`errno_internal.hpp`](../../Modules/Errno/errno_internal.hpp) declares internal-only `errno_write_stderr`, `errno_write_stderr_fragments`, and lifecycle abort helpers; these are not public API count items. `test_errno_lifecycle_abort.cpp` covers uninitialized/destroyed abort and initialized acceptance.
- `test_ft_errno_is_thread_local` in `test_errno.cpp` checks `ft_strlen` on a worker and its return value; it does not read or compare errno state in both threads. This is not thread-local errno evidence. No errno getter/setter is declared in `errno.hpp`; thread-local errno behavior belongs to its owning utility module and is outside this public Errno inventory.
- `ft_perror` uses stdio (`fwrite`, `fflush`, `ferror`) in `errno_internal.cpp`, not direct OS `write`. Existing descriptor redirection is not proof of native Windows failure behavior.

## Count delta for reconciliation

New missing IDs in this subset: **B-MEM-02a, B-MEM-02b, B-MEM-03a, B-MEM-03b, B-MEM-03c, B-MEM-03d, ERR-O-01, ERR-O-02a, ERR-O-02b, ERR-O-03b, ERR-O-03c, ERR-O-03d** (12 total). ERR-O-03a aliases ERR-O-01. Historical FND-01f, FND-02a/b, FND-03d/f/g remain recorded but are excluded from this incremental count. No code, tests, or builds changed or run.




