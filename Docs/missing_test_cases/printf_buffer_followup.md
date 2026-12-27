# Printf bounded-buffer follow-up inventory

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

This inventory covers only the bounded output-buffer contract in `pf_snprintf`,
`pf_vsnprintf`, and their shared writer in `printf_vsnprintf.cpp`. It uses the
existing `Libft/Test/Test/test_printf_snprintf.cpp` assertions and excludes
PRT-O11 (direct `pf_vsnprintf` with a null buffer and positive size), which is
already recorded in `printf.md`.

## Correction list

| ID | Input / operation | Exact fixture and assertions | Count |
|---|---|---|---:|
| PRT-B01 | `pf_snprintf` with capacity one and nonempty output | Initialize `char buffer[2] = {'X', 'G'}`; call `pf_snprintf(buffer, 1U, "%s", "abc")`; assert return `3`, `buffer[0] == '\0'`, and `buffer[1] == 'G'`. Existing truncation coverage uses capacities 6 and 8, while zero-size coverage writes nothing; no current body directly asserts the one-byte-capacity terminator and adjacent canary. | 1 |
| PRT-B02 | Direct `pf_vsnprintf` with capacity one and nonempty output | Through the existing `pf_vsnprintf_wrapper`, initialize `char buffer[2] = {'X', 'G'}` and call `pf_vsnprintf_wrapper(buffer, 1U, "%s", "abc")`; assert return `3`, `buffer[0] == '\0'`, and `buffer[1] == 'G'`. The direct `pf_vsnprintf` tests cover exact fit, longer truncation, and zero size, but do not exercise capacity one. | 1 |

The source path `pf_format_buffer` reduces a nonzero capacity by one, so at
capacity one the writer copies zero bytes and the success path writes the
terminator at index zero. The hook-backed path likewise limits the copy to
`size - 1` and terminates after the copied bytes. These cases pin that boundary
for both public entry points, including preservation of the byte immediately
after the declared capacity.

## Held list

| Topic | Disposition |
|---|---|
| Positive-size null buffer passed directly to `pf_vsnprintf` | Already tracked as PRT-O11 in `printf.md`; excluded here to avoid duplication. |
| Error after partial bounded output and `%n` side effects | Already held as provisional PRT-O08 in `printf.md`; allocation-failure behavior is not promoted by this buffer-only audit. |
| Hook-backed temporary-stream truncation at capacity one | Held: the direct bounded writer and hook-backed path share the documented size-minus-one contract, but the existing hook tests concern open/flush/tell failures. Add a dedicated hook-path capacity-one case only if coverage requires that alternate implementation path as an independent behavior. |

## Count disposition

Confirmed missing assertions in this focused inventory: **2** (PRT-B01 and
PRT-B02). These are proposed test registrations only; no source or test files
were changed.
