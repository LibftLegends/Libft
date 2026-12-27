# Printf descriptor argument helpers

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

The [source](../../Modules/Printf/printf_print_args.cpp) implements the internal descriptor helpers. The [existing helper bodies](../../Test/Test/test_printf_print_args.cpp) assert ordinary text and numeric output, null strings and pointers, no output for null or failed counts on selected calls, and one failed integer write. Use a scoped `su_set_write_syscall_hook` with preallocated capture state. End injection before asserting and compare the actual submitted byte spans with the expected ones. The cases below call the helper directly and do not duplicate descriptor format-engine failures.

| ID | Independent call or failure | Required observation |
|---|---|---|
| PRA-01 | `ft_putstr_fd("")` with count seven | No writer invocation and count remains seven. |
| PRA-02 | `ft_putchar_fd('Z')` with count seven | Exactly one byte and count eight, proving the helper increments a prior count. |
| PRA-03 | `ft_putptr_fd` with first write failure | Fail the prefix write, set count to `SIZE_MAX` and make no hex-digit write attempt. Use a valid local-object address. |
| PRA-04 | `ft_putptr_fd` with second write failure | Accept exactly `"0x"`, fail digits, and set count to `SIZE_MAX`. |
| PRA-05 | `ft_putnbr_fd(-42)` with first write failure | Fail the sign write, set count to `SIZE_MAX`, and make no magnitude write attempt. |
| PRA-06 | `ft_putnbr_fd(-42)` with second write failure | Accept exactly `"-"`, fail the magnitude, and set count to `SIZE_MAX`. |
| PRA-07 | `ft_putoctal_fd(0)` | Write one ASCII zero and advance the count by one. |
| PRA-08 | `ft_putoctal_fd(UINT64_MAX)` | Exactly `"1777777777777777777777"`, count 22, exercising every bit across triplet boundaries. |
| PRA-09 | `ft_puthex_fd(UINT64_MAX, FT_FALSE)` | Exactly 16 lower-case `f` characters, count 16. |
| PRA-10 | `ft_putfloat_fd(1.25, precision=-1)` | Use default six-digit precision. Compare bytes and count to the same-CRT `"%.6f"` reference. |
| PRA-11 | `ft_putscientific_fd(1.25, FT_FALSE, precision=-1)` | Use six digits after the decimal point. Compare bytes and count to `"%.6e"`. |
| PRA-12 | `ft_putgeneral_fd(12.5, FT_FALSE, precision=0)` | One significant digit. Compare bytes and count to `"%.1g"`. |
| PRA-13 | `ft_putgeneral_fd(12.5, FT_FALSE, precision=-1)` | Six significant digits. Compare bytes and count to `"%.6g"`. |
| PRA-14 | `ft_putfloat_fd(1.25, precision=300)` with first Libft allocation failing | The CRT length preflight requires 302 output bytes, so this direct helper's first CMA allocation requests 303 including the terminator. Require one attempted allocation of that size, no live slots, no write, and count set to `SIZE_MAX`. Existing large precision covers success only. |
| PRA-15 | `ft_putfloat_fd(1.25, precision=3)` with descriptor write failure | Prove the stack-format callback reached the write hook, then require `SIZE_MAX` for the count. |
| PRA-16 | `pf_write_ft_string_fd` with an initialized empty string | No write, unchanged nonzero starting count. |
| PRA-17 | `pf_write_ft_string_fd` with a known stored string error | On a valid initialized string, call `append(nullptr, 1)` to set its stored invalid-argument error. Verify that error before calling the wrapper, then require no write and `SIZE_MAX` for the count. |
| PRA-18 | `pf_write_ft_string_fd` with an initialized string containing an embedded NUL | Seed the string from an explicit byte count. Writes contain the entire byte span and advance the count by the stored length, including the NUL. |

Two paths need separate source decisions. The string accessors return sentinel data and length on mutex rejection without publishing a fresh `ft_string` error, so the wrapper has no reliable per-access failure result. Confirm the accessor error contract before specifying those missing failure tests. The low-level raw count also needs a checked-addition policy that preserves its reserved error value. Verify that policy at the arithmetic helper without writing data during an overflow check.

**18 ordinary cases.**
