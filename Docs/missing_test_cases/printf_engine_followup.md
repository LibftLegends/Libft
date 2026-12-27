# Printf engine formatting and callback outcomes

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

The [Printf README](../../Modules/Printf/README.md) specifies printf-compatible output, a callback-based engine, and contiguous positional arguments. The [existing bounded tests](../../Test/Test/test_printf_snprintf.cpp) cover exact fit, truncation, positive dynamic width, rejected minimum width, several malformed format fields, sequential and positional `%ln`, and sequential `%jn` and `%tn`. This ledger adds independent behaviors and separates the format rules from output-stream injection.

| ID | Single format or call | Required observation |
|---|---|---|
| PFE-01 | Sequential `"[%*d]"` with width -4 and value 7 | Output `"[7   ]"`, length six. |
| PFE-02 | Sequential `"[%.*s]"` with precision -1 and text `"abc"` | Output `"[abc]"`, length five. |
| PFE-03 | Positional `"[%2$*1$d]"` with width -4 and value 7 | Output `"[7   ]"`, length six. |
| PFE-04 | Positional `"[%2$.*1$s]"` with precision -1 and text `"abc"` | Output `"[abc]"`, length five. |
| PFE-05 | Positional `"[%2$.*1$s]"` with precision 2 and text `"abc"` | Output `"[ab]"`, length four. |
| PFE-06 | `pf_engine_format` with a literal prefix followed by an unfinished conversion marker | `FT_ERR_INVALID_ARGUMENT`, unchanged count, and no callback. Supply no conversion arguments. |
| PFE-07 | `pf_engine_format` mixing positional and sequential integer fields in one format | `FT_ERR_INVALID_ARGUMENT`, unchanged count, and no callback. Supply valid integer inputs of the same promoted type. |
| PFE-08 | `pf_engine_format` with null format | `FT_ERR_INVALID_ARGUMENT`, count unchanged, no callback. |
| PFE-09 | `pf_engine_format` with null writer and valid format | `FT_ERR_INVALID_ARGUMENT` and unchanged count. |
| PFE-10 | `pf_engine_format` with null count and valid writer and format | `FT_ERR_INVALID_ARGUMENT` and no callback. |
| PFE-11 | `pf_engine_format` with empty format and a valid nonzero starting count | Success, unchanged count and no callback. |
| PFE-12 | `pf_engine_format` with a literal-only format and writer returning `FT_ERR_IO` | Writer sees the exact literal once and the result is `FT_ERR_IO`. Callback preserves the starting count. |
| PFE-13 | `pf_engine_format` with an opening literal and a valid integer conversion, where writer rejects the first literal | `FT_ERR_IO`, one attempted callback with the literal, no callback for the conversion, and unchanged count. |
| PFE-14 | `pf_engine_format` with a literal-only format and callback throwing `std::bad_alloc` | `FT_ERR_NO_MEMORY`, one callback attempt and unchanged count. This exercises the engine's exception boundary without risking an allocator-stage mismatch. |
| PFE-15 | `pf_engine_format` with a literal-only format and callback throwing a test sentinel exception | `FT_ERR_INTERNAL`, one callback attempt and unchanged count. |
| PFE-16 | `pf_engine_format` with a callback that decrements the starting count from seven to six and returns success | Catch the callback contract violation as `FT_ERR_INVALID_ARGUMENT` without any count arithmetic overflow. |
| PFE-17 | Literal-only `pf_engine_format` with existing count seven and text `"abc"` | Success and count ten after the writer appends a three-byte span. |

Use the direct engine vararg fixture for the callback and parser cases and capture callback count and bytes in preallocated storage. PFE-01 through PFE-04 resolve the old PRT-O09 hold by applying the README's compatibility contract independently in the sequential and positional branches. Minimum-width overflow stays covered by the existing bodies.

## Count stores

Use a trusted constant format, an initialized target with the exact native pointed-to type, and distinct same-type guards neighboring the target. For each row, format `"abc"` followed by the single listed store, then assert visible text `"abc"`, returned length three, target three and guards unchanged. The public bounded engine handles the store directly and the test does not depend on the CRT implementing a count store.

| ID | Store and target type |
|---|---|
| PFE-18 | Sequential `%hhn`, signed-char target. |
| PFE-19 | Sequential `%hn`, short target. |
| PFE-20 | Sequential `%lln`, native long-long target. |
| PFE-21 | Sequential `%zn`, signed counterpart of native `size_t`. |
| PFE-22 | Positional `%1$hhn`, signed-char target. |
| PFE-23 | Positional `%1$hn`, short target. |
| PFE-24 | Positional `%1$lln`, native long-long target. |
| PFE-25 | Positional `%1$zn`, signed counterpart of native `size_t`. |
| PFE-26 | Positional `%1$jn`, `intmax_t` target. |
| PFE-27 | Positional `%1$tn`, `ptrdiff_t` target. |

**27 ordinary cases.** All count stores use in-range counts and valid target types.
