# Debug module — focused missing-test ledger

[Verified Debug results and case index](debug_implementation_batch.md) cover the 24 planned Debug cases. Labels below reflect the original review. Compatebility cases are tracked separately.

## Scope and evidence

Debug is a free-function module; it has no lifecycle class, state machine, or lifecycle `FT_TEST` rows. The public declaration inventory comes from `Libft/Modules/Debug/debug.hpp` and `README.md`. I inspected `debug.cpp`, every body in `Libft/Test/Test/test_debug_symbolization.cpp`, and the called Compatebility symbolizer implementation to distinguish wrapper behavior from helper behavior. Historical lineage was reconciled against `Libft/Docs/missing_test_case_count.md`, `tmp/libft_perf_review/missing-tests-count-runtime.md`, and `tmp/libft_perf_review/missing-tests-atomic-runtime.md`.

No vulnerability-triggering inputs were run. All findings are static source and test-body review only.

## Public API inventory and evidence

| Public API | Actual body evidence | Status in this ledger |
|---|---|---|
| `dbg_enable_crash_stack_traces`, `dbg_disable_crash_stack_traces`, `dbg_crash_stack_traces_enabled` | No test calls these APIs. Source uses one module-level `ft_bool`; enable/disable set it and clear Debug error state. | One stable state-transition case, DB-Q01. Concurrent use is provisional because the shared flag and error value are non-atomic and README gives no thread-safety guarantee. |
| `dbg_trace_message` | No test calls this API. Source ignores null, otherwise writes the supplied line and newline to `stderr`. | DT-F01–03 in the [trace follow-up](debug_trace_followup.md) specify the three independent outcomes. |
| `dbg_print_stack_trace` | The Linux batch-order test calls `cmp_stack_trace_print`. | The [trace follow-up](debug_trace_followup.md) records the Debug no-op assertion. |
| `dbg_symbolize_address` | `test_debug_symbolize_address_reports_symbol_and_location` checks successful symbol and location strings. `test_debug_symbolize_address_reuses_results_with_smaller_buffers` (Windows only) checks a both-buffers-short result, NUL termination, partial contents, and reuse. | Normal success is covered. Invalid arguments and one-output-at-a-time truncation are stable gaps. |
| `dbg_get_error`, `dbg_get_error_str` | No test calls either getter. `dbg_symbolize_address` forwards the helper result into `dbg_set_error`; enable/disable set success. | Exact diagnostic-channel publication/readback is missing (DB-Q09). |
| `DBG_STACK_TRACE_MAX_FRAMES`, `DBG_EXPORT` | Declaration/build attributes only; not runtime behaviors. | No individual test case. |

### Compatebility overlap and coverage correction

`test_debug_symbolize_address_handles_cached_and_dll_frames_concurrently` calls `cmp_stack_trace_symbolize_address` directly for its baseline and worker loops; it does not call `dbg_symbolize_address` concurrently. This supports coverage of the lower-level Compatebility cache path, not Debug's exported wrapper or its non-atomic `g_dbg_error` write. Likewise, `test_debug_stack_trace_print_preserves_order_across_batches` calls `cmp_stack_trace_print`; it does not call `dbg_print_stack_trace`. Keep these test bodies assigned to Compatebility. `test_debug_symbolize_address_reports_symbol_and_location` is direct Debug API coverage.

## Stable MISSING cases

Each row describes one independently runnable `FT_TEST` case. For invalid arguments, the common expectation is the stable `FT_ERR_INVALID_ARGUMENT`; null/zero inputs are rejected by the public implementation on Linux, Windows, and macOS. These rows verify the separate argument failure site and that writable outputs are not modified when validation returns before the helper writes them.

| ID | Status | Standalone case and expected assertions | Existing FT_TEST body checked |
|---|---|---|---|
| DB-Q01 | MISSING | Call `dbg_disable_crash_stack_traces` to establish disabled state; call enable once and verify success plus enabled getter; disable for cleanup. | No body calls any crash-trace toggle/getter. |
| DB-Q02 | MISSING | Call enable once to establish enabled state; call enable again and verify success plus enabled getter; disable for cleanup. | No body covers repeated enable. |
| DB-Q03 | MISSING | Call enable to establish enabled state; call disable once and verify getter false. Leave module disabled. | No body covers disable/getter. |
| DB-Q04 | MISSING | Call disable once to establish disabled state; call disable again and verify getter remains false. Leave module disabled. | No body covers repeated disable. |
| DB-Q05 | MISSING | Call `dbg_symbolize_address` with a null address and valid nonzero output buffers. Expect `FT_ERR_INVALID_ARGUMENT`; sentinel bytes in both writable buffers remain unchanged. | `test_debug_symbolize_address_reports_symbol_and_location` supplies a valid address only. |
| DB-Q06 | MISSING | Call with valid address and null symbol buffer, while location buffer is valid. Expect `FT_ERR_INVALID_ARGUMENT`; location sentinel remains unchanged. | Same valid-address success body; no null-output argument case. |
| DB-Q07 | MISSING | Call with valid address and null location buffer, while symbol buffer is valid. Expect `FT_ERR_INVALID_ARGUMENT`; symbol sentinel remains unchanged. | Same; no null-output argument case. |
| DB-Q08 | MISSING | Call with valid address, valid buffers, and zero symbol capacity. Expect `FT_ERR_INVALID_ARGUMENT`; the other writable buffer remains unchanged. | Existing small-buffer body uses nonzero capacities. |
| DB-Q09 | MISSING | Call with valid address, valid buffers, and zero location capacity. Expect `FT_ERR_INVALID_ARGUMENT`; the other writable buffer remains unchanged. | Existing small-buffer body uses nonzero capacities. |
| DB-Q10 | MISSING | Use address `&dbg_print_stack_trace`, symbol capacity 1, and a sufficiently large location buffer. Expect `FT_ERR_OUT_OF_RANGE` and NUL termination of symbol output; do not assert location contents because backend write ordering differs. Run on supported native symbolizer targets; the fixture function is already resolved by the direct success body. | The Windows-only small-buffer body uses capacity 5 for both outputs, so it does not isolate symbol truncation. |
| DB-Q11 | MISSING | Use address `&dbg_print_stack_trace`, a sufficiently large symbol buffer, and location capacity 1. Expect `FT_ERR_OUT_OF_RANGE` and NUL termination of location output; do not assert symbol contents because backend write ordering differs. This one-byte location is deterministically short even on Windows: the known fixture address yields a location, and the Debug fallback also returns out-of-range when `snprintf` receives capacity 1. | The Windows-only small-buffer body uses capacity 5 for both outputs, so it does not isolate location truncation. |
| DB-Q12 | MISSING | Set a deterministic error through a null-address symbolization call, then assert `dbg_get_error()` returns exactly `FT_ERR_INVALID_ARGUMENT`; reset error state with disable. | Existing bodies assert direct return values only; getter is never called. |
| DB-Q13 | MISSING | Set a deterministic error through a null-address symbolization call, then assert `dbg_get_error_str()` text matches `ft_strerror(FT_ERR_INVALID_ARGUMENT)`; reset error state with disable. | Existing bodies assert direct return values only; error-string getter is never called. |
## Provisional, covered, and excluded rows

| ID / lineage | Status | Scope and evidence |
|---|---|---|
| DB-P01 (DB-O06 / atomic `test_debug_symbolize_unknown_address`) | PROVISIONAL | Unknown/non-module address results vary by backend and sometimes depend on native symbolizer state. The public Debug README does not define whether an address without source information is an error or a successful fallback string. First document a cross-platform result contract; do not assert native text. |
| DB-P02 (DB-O08) | PROVISIONAL | Native fallback initialization/lookup failure has no backend-neutral deterministic seam. Preserve the existing recommendation to avoid testing platform-specific error text. |
| DB-P03 (DB-O07 / atomic `test_debug_trace_message_null_and_empty`) | RESOLVED | [DT-F01–03](debug_trace_followup.md) specify null, empty and ordinary output separately. |
| DB-P04 (DB-O07 / atomic `test_debug_concurrent_enable_disable`) | PROVISIONAL / do not implement against current contract | No concurrency guarantee exists; both module globals are ordinary non-atomic values. The directly concurrent Compat test does not exercise Debug calls. Do not prescribe concurrent toggling assertions absent a synchronization/API contract. |
| Existing wrapper buffer test | COVERED | `test_debug_symbolize_address_reuses_results_with_smaller_buffers` is Windows-conditional and directly checks the combined-short case, NUL termination, partial contents, and reuse. No new assertion is proposed for that behavior; DB-Q10/Q11 cover only independent capacities. |
| `dbg_print_stack_trace` no-op | RESOLVED | [DT-F04](debug_trace_followup.md) checks that the documented no-op emits no stderr bytes. The compatibility printer's order test remains separate. |

## Historical matching and retirement

| Historical item | Ledger disposition |
|---|---|
| Baseline DB-O01 | COVERED and retained: direct success/output assertions in `test_debug_symbolize_address_reports_symbol_and_location`. |
| Baseline DB-O02 | Demoted from direct Debug coverage: the reused smaller-buffer test is direct Debug coverage for joint truncation; the cached/DLL concurrency body exercises only the Compatebility function. It does not prove Debug wrapper concurrency. DB-Q10/Q11 split the independent output outcomes. |
| Baseline DB-O03 | Retired as Debug coverage: the body exercises `cmp_stack_trace_print`; it does not invoke exported `dbg_print_stack_trace`. No stable standalone test behavior is counted for the documented no-op. |
| Baseline DB-O04 | Replaced by DB-Q01–DB-Q04: enable transition, repeated enable, disable transition, repeated disable, each with a deterministic baseline and cleanup. |
| Baseline DB-O05 | Replaced by DB-Q05–DB-Q09: null address, each null output, and each zero-capacity output are distinct argument sites. The former one-byte cases are represented by DB-Q10/Q11 truncation rows, using `&dbg_print_stack_trace` and capacity 1. |
| Baseline DB-O06 | Replaced by DB-Q10/Q11 and DB-P01: separate output truncations are stable; unknown-address semantics remain provisional. |
| Baseline DB-O07 | Replaced by DB-P03/P04; trace semantics and Debug concurrency are provisional rather than accepted missing cases. |
| Baseline DB-O08 | Retained as DB-P02; no promotion. |
| Atomic Debug rows (4 MISSING / 2 PROVISIONAL) | Retired/recounted in this ledger: four missing parents are decomposed into thirteen stable standalone cases; two provisional children remain provisional; native fallback remains an additional unexpanded provisional parent. |

## Counts and unresolved scope

- **Lifecycle:** 0 rows (not applicable; public API has no lifecycle class).
- **Other:** 17 countable rows: **MISSING 13**, **PROVISIONAL 4**. Two direct behaviors are COVERED: symbolization success and the existing joint-short-buffer/reuse case. Compat-only helper tests are not counted as Debug direct coverage.
- **Parent retirements:** DB-O04 through DB-O07 replaced by their children/dispositions (13 MISSING children and three provisional outcomes); DB-O01 retained COVERED; DB-O02 corrected to Compatebility-only for the concurrency portion; DB-O03 retired as a false direct-coverage claim; DB-O08 remains provisional as DB-P02.
- **Unresolved scope:** public contract for unknown addresses; trace-message null/empty semantics and portable stderr assertions; whether Debug globals will receive a synchronization contract; native symbolizer fallback failure seam; behavior of the documented no-op beyond the absence of output. No methods are omitted from `debug.hpp` declaration inventory.

No source or test files were changed, no build or test run was performed, and no platform failure path was triggered.

The [broader Debug review](debug_module_review.md) reconciles this initial 13-case slice with 11 additional wrapper and trace cases.
