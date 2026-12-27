# Debug trace and formatting follow-up

See the [stack trace and syslog results](compat_diagnostics_batch.md) for current Compatebility test coverage.

[Verified Debug results and case index](debug_implementation_batch.md) cover the 24 planned Debug cases. Labels below reflect the original review. Compatebility cases are tracked separately.

## Scope and evidence

This inventory covers Debug trace writes and the related Compatebility capture/render/skip entry points. It compares implementation paths with direct `FT_TEST` calls and assertions; a production caller or a test of another layer does not count as direct coverage. Evidence reviewed: `Libft/Modules/Debug/debug.cpp`, `debug.hpp`, `README.md`, `Libft/Modules/Compatebility/compatebility_stack_trace.cpp/.hpp`, and `Libft/Test/Test/test_debug_symbolization.cpp`.

`test_debug_stack_trace_print_preserves_order_across_batches` calls `cmp_stack_trace_print` directly on Linux. It asserts sequential frame labels and total emitted frame count for `CMP_STACK_TRACE_MAX_FRAMES + 3` inputs (including a null frame). It does not call `dbg_print_stack_trace`. No test in the reviewed test tree calls `dbg_trace_message` or `cmp_stack_trace_capture`. CMA/SCMA production uses of capture are not tests. No Debug trace-write or capture-output assertion was found.

## Verified missing direct cases

Each row is a separate `FT_TEST` case. For trace-message rows, output is the bytes emitted to `stderr`; use an isolated stderr capture that restores the original descriptor on every exit. Reuse the descriptor capture shape in `Libft/Test/test_internal.hpp`. Flush first, capture only the one call, restore stderr before any assertion, and normalize the Windows CRT text-mode CRLF to LF before exactly comparing the captured logical line. These expectations describe current implementation behavior; README documents a plain trace line, while null behavior is not separately documented.

| ID | API / branch | Exact fixture and expected assertions | Existing direct coverage |
|---|---|---|---|
| DT-F01 | `dbg_trace_message`, null input | Call with `static_cast<const char *>(ft_nullptr)`; captured stderr is exactly zero bytes. | No direct call; null is an early return in `debug.cpp`. |
| DT-F02 | `dbg_trace_message`, empty input | Call with `""`; captured stderr is exactly one LF byte (`\n`), then verify the stream can be restored/read. | No direct call; `%s\n` emits the newline and function flushes stderr. |
| DT-F03 | `dbg_trace_message`, formatting and newline | Call with literal `"trace %s 100%"`; captured stderr equals exactly `trace %s 100%\n`. This checks that percent sequences are data, not a format string. | No direct call. |
| DT-F04 | `dbg_print_stack_trace`, compatibility no-op | Capture stderr, invoke the public Debug function once, assert zero bytes. | No direct call. The README calls it a compatibility no-op; existing render test invokes `cmp_stack_trace_print`. |
## Compatibility ownership

These rows call the compatibility interface directly. CDI-01, CDI-02, CDI-03 and CDI-09 already cover the null capture destination, zero capture capacity, POSIX skip limit, and zero print count. They are aliases DT-F05/06/07/09 and do not add registrations. The remaining cases extend [the compatibility diagnostics review](compat_diagnostics.md).

| ID | Single fixture | Required observation |
|---|---|---|
| DT-F08 | On POSIX, script a three-frame capture for a public request of capacity two and skip one. | Native request stays at three, reported count is two, the destination contains exactly the two frames after skipping, and the next slot stays at its sentinel. CDI-04 covers a distinct capped request. |
| DT-F10 | Call the printer with a null stream, valid frame array and count one. | A scoped symbolizer/formatter spy records zero calls. A separate empty stream would not show this guard was reached. |
| DT-F11 | Call the printer with a valid temporary stream, null frame array and count one. | The stream stays empty and the spy records no lookup. |
| DT-F12 | On Windows, script the capture backend for capacity two and skip one, with one frame returned. | Observe exact native arguments, count one, and only the first slot changed. CDI-07/08 cover distinct clamped requests. |
| DT-F13 | On Windows, make the printer's symbolizer return an error for one valid opaque frame. | Observe one lookup and one indexed raw-address line. Compare address text to the formatter's output for that same fixture address. |
| DT-F14 | On Windows, script symbolization success with both a symbol and location. | Emit the indexed symbol and one indented location line, exactly once. |
| DT-F15 | On Windows, script symbolization success with a symbol and empty location. | Emit just the indexed symbol line and never emit a location line. |

## Covered and unresolved branches

| Item | Disposition | Evidence / limit |
|---|---|---|
| Linux formatter ordering and batch rollover | COVERED, limited | The existing direct Compatebility test uses `CMP_STACK_TRACE_MAX_FRAMES + 3U` repeated `&dbg_print_stack_trace` addresses, sets `frames[3]` null, and asserts sequential `    #N ` labels and total count. It does not assert exact symbol/location or fallback pointer text. |
| Debug wrapper formatting | MISSING | `dbg_print_stack_trace()` has an empty body; the formatter test is not a wrapper test. DT-F04 captures its externally observable no-op result. |
| Frame rendering exact text across backends | UNRESOLVED / do not assert common text | Linux uses symbol/location resolution with pointer fallback; macOS uses `backtrace_symbols` with pointer fallback; Windows uses symbolization and optional location. Only frame numbering/order is currently stable across the implementations. |
| Capture skip semantics across backends | UNRESOLVED / platform-specific | Linux/macOS reject `skip_count >= CMP_STACK_TRACE_MAX_FRAMES + 8U` and bound capacity by that limit. Windows forwards/clamps skip to `ULONG_MAX`; unsupported platforms return zero. Keep DT-F08 and DT-F12 target-conditional. CDI-03 owns the POSIX skip-limit case. |
| Debug crash toggles or symbolization | OUT OF SCOPE | Tracked in `debug.md`; this follow-up is limited to trace writes and formatting/capture/render/skip coverage. |

## Totals

- **Four ordinary Debug registrations** (DT-F01–04).
- **Seven ordinary Compatebility registrations** (DT-F08, DT-F10–15). Four earlier Compatibility IDs are aliases and add zero.
- Review remains static. Native Windows verification follows implementation. POSIX rows remain source-scoped under the current Windows-only execution requirement.
