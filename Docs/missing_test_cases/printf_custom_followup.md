# Printf custom specifier follow-up

[Windows verification and case index](printf_implementation_batch.md) covers all 69 planned cases, one additional registration and the FILE test correction. The original review follows.

Scope: inventory of custom-specifier registration, dispatch, handler failures, and the unresolved PRT-O08 allocation-failure case. Static source and direct test-body review only; no source/tests/builds were changed or run.

Evidence checked: `AGENTS.md`; `Docs/missing_test_cases/printf.md`; `Modules/Printf/printf.hpp`, `printf_custom_specifier.cpp`, `printf_engine.cpp`, `printf_format.cpp`, `printf_snprintf.cpp`, `printf_vsnprintf.cpp`, `printf_ft_fprintf.cpp`; direct bodies in `Test/Test/test_printf_additional_coverage.cpp`, `test_printf_fprintf.cpp`, and `test_printf_stress_allocation.cpp`.

## Inventory

| Area / cases | Direct test bodies and exact coverage | Count / disposition |
|---|---|---|
| Registration success, duplicate registration, null handler | `test_pf_custom_specifier_register_and_format` formats `%Q` with context and checks exact output/count. `test_pf_custom_specifier_duplicate_register_fails` and `test_pf_custom_specifier_duplicate_registration` each check duplicate error and unregister. `test_pf_custom_specifier_null_handler_fails` checks null-handler error. | 4 bodies; covered. No custom registry allocation path exists: registry entries are static storage; register/unregister serialize with the static pthread mutex. |
| Registry handler/context pairing under replacement | `test_pf_custom_registry_keeps_handler_context_pairs_during_replacement` concurrently replaces and unregisters `%Q`, while formatting accepts either complete marker/context pair or literal `%Q` fallback. | 1 body; covered for observed pair consistency/fallback. |
| Custom precedence over native conversion | `test_pf_custom_registry_overrides_a_native_sequential_specifier` temporarily registers `%d`, checks custom marker, then unregisters and checks native `%d` behavior. | 1 body; covered. |
| Sequential custom formatting to bounded buffer, descriptor, and FILE stream | `test_pf_custom_specifier_register_and_format` checks bounded-buffer result/output; `test_pf_custom_specifier_formats_fd` checks descriptor bytes/count; `test_pf_custom_specifier_formats_stream` is named as stream but invokes `pf_snprintf`, so it is another bounded-buffer case, not FILE coverage. | 3 bodies, 2 output routes; buffer and fd covered. No direct FILE custom-success body identified. |
| Handler returns error | `test_pf_custom_specifier_handler_failure_propagates` and `test_pf_custom_specifier_handler_error_propagates` register a handler returning `-1`, call `pf_snprintf`, assert `-1`, and unregister. Neither asserts output bytes, prior literal output, or side effects. | 2 bodies; basic error propagation covered. |
| Handler/output allocation failure under CMA limits | Stress bodies exercise CMA limits and custom handlers across snprintf, descriptor, and fprintf paths, including leak baselines/retry and repeated failures. Limits 1–6 do not assert which allocation failed, exact partial output, or `%n` effect order. | Covered for selected broad failure/leak scenarios; exact behavior unresolved under PRT-O08 below. |

## Dispatch and failure seams

- Registry storage is a fixed `UCHAR_MAX + 1` entry table. `pf_register_custom_specifier` rejects a null handler, locks, reports duplicate if the existing handler is non-null, then stores context/handler and publishes `registered`. `pf_unregister_custom_specifier` clears handler/context and registration under the same lock. Lock acquisition errors return `FT_ERR_INTERNAL`; unlock results are ignored. There is no registry-owned allocation or teardown seam to test.
- `pf_has_custom_specifier` reads the atomic registration flag without the mutex. Dispatch then locks and snapshots handler plus context together; if unregister wins between the atomic check and snapshot, the null handler leads to literal `%X` fallback. The replacement concurrency body covers whole handler/context pairs and fallback.
- In sequential dispatch, `pf_engine_process_sequential` checks the parsed custom token, flushes pending fd output before invoking it, calls `pf_try_format_custom_specifier`, then writes returned custom text. Handler or writer errors stop formatting. Thus a prior `%n` can already have occurred before a later custom handler fails; a following `%n` is not reached. The FILE writer is flushed after successful engine formatting; fd final pending output is flushed by `pf_printf_fd_v` even after engine failure.
- Positional argument collection rejects unsupported custom specifiers and the positional formatter also guards custom tokens; no direct body was found for this custom+positional rejection.
- `pf_try_format_custom_specifier` validates `handled` and `arguments`, initializes the caller's initially uninitialized `ft_string`, sets `handled`, then calls the handler. Its returned error propagates. A callback allocation exception is caught by `pf_engine_format_with_flush` as `FT_ERR_NO_MEMORY` for `std::bad_alloc` or `FT_ERR_INTERNAL` for other exceptions. A `ft_string` append error returned by the handler propagates as-is. The custom output string is local to dispatch and is released on return/unwind.
- The bounded-buffer route (`pf_vsnprintf`) writes incrementally, but on any negative result clears `buffer[0]` when size is positive; exact partial bytes are therefore intentionally not retained by that API. The descriptor route may already have emitted flushed spans, and the final flush is attempted after formatter failure. `%n` side effects are not rolled back by these routes.

## Independent cases

| ID | Single call or failure | Required observation |
|---|---|---|
| PFC-01 | Use a registered custom conversion in a positional format. | Return minus one before the handler runs. Verify its invocation count remains zero and restore the registry. |
| PFC-02 | Direct FILE formatting where a short literal precedes a custom handler returning an error. | Return minus one. Restore hooks, then read the stream to verify the preceding literal was submitted and no handler-result bytes were written. |
| PFC-03 | Direct FILE formatting with a successful custom handler and context. | Require exact context-derived bytes, successful returned byte count and a single handler invocation. The existing stream-named test actually calls the bounded buffer wrapper. |
| PFC-04 | Bounded formatting with a literal and count store before a custom handler whose first output allocation fails. | Return minus one, clear the start of the caller buffer, preserve its outer guard, preserve the successful earlier count, and leave the later count sentinel untouched. |
| PFC-05 | Descriptor formatting with the same handler-local allocation failure after a prior literal and count store. | Return minus one, record the exact preceding literal at the write hook, preserve the earlier count, and leave the later count sentinel untouched. |
| PFC-06 | FILE formatting with the same handler-local allocation failure after a prior literal and count store. | Return minus one, verify preceding bytes submitted to the stream after restoring the hooks, preserve the earlier count, and leave the later sentinel untouched. |
| PFC-07 | Unregister a conversion known to be absent. | Return success and remain absent. Other registrations stay untouched. |
| PFC-08 | Handler unregisters its own conversion while running. | Verify the current call finishes and subsequent formatting uses the unregistered fallback. Use the existing bounded child harness so a regression that calls the callback under the registry lock reports a timeout. |
| PFC-09 | `pf_try_format_custom_specifier` with a null handled flag and an otherwise valid fixture. | Return `FT_ERR_INVALID_ARGUMENT`, do not initialize the output or call the handler. |
| PFC-10 | `pf_try_format_custom_specifier` with null argument-list pointer and a true handled sentinel. | Return `FT_ERR_INVALID_POINTER`, set the flag false and do not initialize output. |
| PFC-11 | `pf_try_format_custom_specifier` with a valid argument-list pointer for an unregistered conversion. | Return success and set handled false. Output remains uninitialized. |
| PFC-12 | Descriptor formatting where a leading literal fails to flush just before the custom callback. | Return minus one, record the attempted write and require zero handler invocations. PRT-O07 covers a separate flush before a count store. |

## Allocation checkpoint and remaining policy

PFC-04–06 replace the provisional grouped PRT-O08 row. Prepare the capture buffers and registry before installing the existing CMA test controller. The custom callback receives an initialized empty output. In the callback, arm one ordinary allocation failure immediately before the first append of a fixed nonempty string, capture attempt and live-slot deltas, and propagate the append result. Use preallocated capture state. This isolates the backing-buffer allocation from parser token growth and works regardless of the total number of earlier parsing allocations. Reset injection after each format call and restore registry and hook state before asserting. Inspect controller live slots before its cleanup so that the controller cannot mask a leak.

No allocation occurs in empty `ft_string::initialize()` on a fresh output. Test the first append in the handler for backing allocation evidence. Native registry lock failures need a scoped mutex seam. Keep registry lock acquire/cleanup policy separate from the allocation cases.

The sequential engine manually ends its local `va_copy` on normal returns. Check cleanup on callback exceptions before treating the engine's translated-error status alone as proof that the copied argument list was released.

**12 ordinary registrations.** The three route-specific failure rows each select one formatter path.
