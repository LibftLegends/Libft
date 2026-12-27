# Printf output and failure checklist

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

Scope: supported public formatting and output APIs from `Modules/Printf/printf.hpp`, with exact caller-buffer bounds, writer failure boundaries, CMA-backed engine growth, and the directly reachable lifecycle toggles. This is a static native-Windows workspace review. No source, tests, or builds were changed or run.

Evidence checked: `Modules/Printf/printf.hpp`, `printf_snprintf.cpp`, `printf_vsnprintf.cpp`, `printf_printf.cpp`, `printf_ft_fprintf.cpp`, `printf_format.cpp`, `printf_engine.cpp`, `printf_custom_specifier.cpp`; source graph `mk/modules/Printf.mk`; registered test graph `module.txt`; bodies in `test_printf_snprintf.cpp`, `test_printf_fprintf.cpp`, `test_printf_additional_coverage.cpp`, `test_printf_stress_allocation.cpp`, and `test_printf_print_args.cpp`. `AGENTS.md` has only the documented `%L` floating-point compatibility exemption for this module.

## Public API evidence

| API / behavior | Existing body evidence | Status |
|---|---|---|
| `pf_printf` stdout success and invalid format | `test_pf_printf_writes_to_stdout`, `test_pf_printf_null_format_returns_error`/`test_pf_printf_null_format_sets_errno`; wrapper calls `pf_printf_fd_v(1, ...)`. | COVERED for representative success/null format; “sets errno” test name has no errno assertion. |
| `pf_printf_fd` return count, invalid descriptor/format, grouped output, and short writes | `test_pf_printf_fd_invalid_fd_returns_error`, `test_pf_printf_fd_null_format_returns_error`, `test_pf_printf_fd_combines_spans_and_retries_short_writes`; `su_write` loops over positive short writes. | COVERED. |
| `pf_printf_fd` write failure before `%n` | `test_pf_printf_fd_failure_before_percent_n_leaves_count_untouched` fails the first hooked write and asserts `-1` and untouched sequential/positional `%n` counts. | COVERED for failure before any emitted bytes. Partial-output failure is PRT-O07. |
| `pf_snprintf` exact fit, truncation, zero size, null arguments, embedded NUL, `%n`, bounded conversion growth | Bodies in `test_printf_snprintf.cpp` and `test_printf_additional_coverage.cpp`; long formats cross the stack buffer boundary. Bounded writer counts full formatted length while copying at most `size-1` and terminating when size is nonzero. | COVERED for listed cases. |
| `pf_vsnprintf` direct `va_list` formatting, positional/native modifiers, invalid forms, size zero, invalid format cleanup | `test_pf_vsnprintf_matches_standard_*`, `test_pf_vsnprintf_preserves_literal_spans_and_positional_arguments`, `...uses_native_types_for_length_modifiers`, `...rejects_missing_positions_and_unrepresentable_width`, and `...rejects_invalid_native_specifiers_before_output`. | COVERED for listed cases. Direct null-buffer/nonzero-size guard remains PRT-O11. |
| `ft_fprintf` / `ft_vfprintf` success, null stream/format, stream write failure | `test_ft_fprintf_writes_and_counts`, `test_ft_fprintf_null_arguments_return_error`, `test_ft_vfprintf_writes_output`, `test_ft_vfprintf_null_arguments_return_error`, `test_ft_vfprintf_write_failure_sets_errno`. | COVERED for listed outcomes; write-failure body asserts `-1` but not `errno`. A deterministic flush-hook failure through the direct FILE-stream path remains PRT-O10. |
| `pf_snprintf` temporary-stream hooks | `test_pf_snprintf_tmpfile_failure`, `...fflush_failure`, `...ftell_failure`, and `...clears_output_when_tell_hook_throws` verify `-1`, output clearing, reset/retry. | COVERED for hooked temporary-stream path. These do not assert `ft_vfprintf`/`ft_fprintf` stream-flush behavior. |
| Custom specifier registration and dispatch | Registration success, duplicate/null handler rejection, handler error propagation, stream/descriptor formatting, custom registry replacement concurrency are covered by `test_printf_additional_coverage.cpp` and `test_printf_fprintf.cpp`. | COVERED for listed cases. |
| Allocation-limited engine and output-owner cleanup | `test_printf_stress_allocation.cpp` varies CMA limits 1–6, exercises `snprintf`, `vsnprintf`, fd, and FILE paths, checks some byte baselines, retry after reset, repeated failures, and formatting with thread safety enabled. | COVERED for error return, retry, and specific leak cases. Exact partial buffer/`%n` behavior after a late custom-handler allocation failure remains provisional PRT-O08. |
| `pf_enable_thread_safety` / `pf_disable_thread_safety` | `test_pf_enable_thread_safety_idempotent`, `test_pf_disable_thread_safety_without_enable_is_safe`. Production functions unconditionally return success; registry synchronization uses a statically initialized pthread mutex. | COVERED; PRT-L03 allocation-failure scenario is NOT APPLICABLE because these toggles allocate nothing. |

## Stable missing cases

| ID | Independent behavior to add | Why existing bodies do not cover it |
|---|---|---|
| PRT-O07 | Descriptor writer emits one complete span, then a later span write fails before a following `%n`; assert public return `-1`, the exact bytes that reached the syscall hook, and the `%n` target remains unchanged. | Existing `test_pf_printf_fd_failure_before_percent_n_leaves_count_untouched` fails on the first write, before any output. `test_pf_printf_fd_combines_spans_and_retries_short_writes` proves only successful short-write retries. Deterministic hook: prepare a format with a 512-byte literal span, then `%s%n`; let hook call 1 accept all 512 bytes and fail call 2 with `EIO`. The `%s` bytes stay pending until `%n` flushes; assert output contains exactly the first span, result is `-1`, and `%n` remains sentinel. |
| PRT-O10 | `ft_vfprintf` reports `-1` when its final `pf_flush_stream` fails after a successful format/write. | Current flush-hook tests drive `pf_vsnprintf`'s temporary-stream branch; the direct `ft_vfprintf`/`ft_fprintf` bodies test success, null arguments, and write failure but not flush failure. Use a temporary stream and `pf_set_fflush_function` with a hook returning `-1`/`EIO`; call the `ft_vfprintf` helper with a short payload. After restoring the hook, flush/rewind/read the stream and assert the formatted bytes were submitted before the flush error and return was `-1`. `ft_fprintf` delegates to this `ft_vfprintf` path. |
| PRT-O11 | Direct `pf_vsnprintf(nullptr, positive_size, valid_format, args)` returns `-1`. | The positive-size null-buffer test calls `pf_snprintf`, whose wrapper rejects before reaching `pf_vsnprintf`; current direct `pf_vsnprintf` null-buffer coverage only uses size zero. Use the existing variadic `pf_vsnprintf_wrapper` and assert `-1`. |

The three cases are independently runnable registrations. PRT-O07 was already described as a missing candidate in the grouped case-count document but was not imported into the scope matrix; this audit confirms the exact uncovered branch. PRT-O10 and PRT-O11 are additional confirmed gaps.

## Earlier holds and their disposition

| ID / topic | Disposition |
|---|---|
| PRT-L03 thread-safety allocation failure | Remove from missing/provisional consideration: `pf_enable_thread_safety()` performs no allocation and returns success unconditionally. `pf_disable_thread_safety()` likewise returns success; mutex setup failure is not reachable in these toggles. |
| PRT-O08 late custom-handler allocation failure | Resolved in [PFC-04–06](printf_custom_followup.md#independent-cases). Arm the exact failure inside the custom callback, and verify bounded, descriptor, and FILE outcomes separately. |
| PRT-O09 dynamic width/precision edge semantics | Resolved in [PFE-01–04](printf_engine_followup.md). Ordinary negative width and precision have separate sequential and positional cases. Minimum dynamic width rejection is already asserted. |
| CMA growth and direct writer seam | `printf_engine.cpp` uses STL vectors/strings and `ft_string` for token/argument/custom-output work; stress tests cover CMA-limited execution. `printf_format.cpp` batches fd output in 512-byte spans and flushes before formatter side effects (`%n` and custom callbacks). `System_utils_file_io.cpp::su_write_internal` retries successful short writes and returns failure on non-retryable errors. |

## Count disposition

Confirmed stable missing Printf registrations in this focused audit: **3** (PRT-O07, PRT-O10, PRT-O11). No change is made to the historical grouped snapshot totals; those remain a pre-expansion baseline. The scope matrix should import these three accepted cases separately.

The [broader Printf review](printf_module_review.md) reconciles this initial slice with the additional cases.
