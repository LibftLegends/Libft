# Printf direct writer follow-up

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

Scope: direct descriptor and `FILE *` writers in `printf_format.cpp`, `printf_printf.cpp`, and `printf_ft_fprintf.cpp`; static native-Windows workspace review. No source, tests, or builds were changed or run. Existing missing-case inventory is `printf.md`.

## Direct writer assertions inspected

| Path | Existing FT_TEST evidence | Finding |
|---|---|---|
| `pf_printf_fd` through `pf_fd_writer` / `su_write` | `test_pf_printf_fd_combines_spans_and_retries_short_writes` asserts return count 13, one normal write, five writes at a 3-byte hook limit, and exact `prefix abc 7!` output. `test_pf_printf_fd_failure_before_percent_n_leaves_count_untouched` fails the first hooked syscall for sequential and positional `%n`; it asserts both returns `-1`, count remains `-1`, and two hook calls occurred. | Successful short-write retry and first-write failure are covered. The separate post-output failure case is already PRT-O07 and is excluded here. |
| `pf_printf` stdout wrapper | `test_pf_printf_writes_to_stdout` asserts count and captured text. `test_pf_printf_null_format_returns_error` asserts `-1`. | Representative success and null format are covered. |
| `ft_vfprintf` / `ft_fprintf` through `pf_stream_writer` | `test_ft_vfprintf_write_failure_sets_errno` closes the temporary stream's underlying descriptor, calls the variadic `ft_vfprintf` helper with `"%s", "fail"`, and asserts only return `-1`; it does not assert `errno`. Success tests assert count and stream contents. Null stream/format tests assert `-1`. | FILE write failure and success/null paths are covered. Final `pf_flush_stream` failure is already PRT-O10 and is excluded here. |

## Stable missing cases

**Count: 0 additional registrations.** Correct one existing body. Closing the underlying descriptor before calling `ft_vfprintf` and checking only minus one does not prove that the writer failed in `fwrite`. A buffered stream can defer failure to its final flush. Replace that setup with a scoped writer seam, record one failed write of the expected payload, and assert that the final flush is skipped. Use a valid stream throughout and name the body after the observed failure.

## Held item

**Distinct held items: 1.** FILE-writer errno semantics remain unspecified by the inspected test assertions and API evidence. Keep this out of the stable case count unless the module contract specifies which errno value (or whether errno must be set) after `fwrite` failure.
