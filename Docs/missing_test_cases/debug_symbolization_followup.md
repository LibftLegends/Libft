# Debug symbolization and diagnostic publication

[Verified Debug results and case index](debug_implementation_batch.md) cover the 24 planned Debug cases. Labels below reflect the original review. Compatebility cases are tracked separately.

[Debug's wrapper](../../Modules/Debug/debug.cpp) passes all public arguments through to the compatibility symbolizer. The wrapper can supply its compiled source location for its own compatibility entry point when the backend leaves the location empty. [Existing tests](../../Test/Test/test_debug_symbolization.cpp) assert the real symbol name, real location, and Windows reuse after truncation. These cases isolate wrapper decisions from native lookup, debug symbols, process startup and cache state.

Use a fixture-local compatibility-symbolizer seam for DB-S01–06. Use valid addresses of module functions and real caller buffers, record the forwarded address and capacities, and write fixture data only within those capacities. Start from the documented success baseline. Capture the direct return and stored Debug status separately, then remove the seam and restore the original enabled flag and success baseline before checking results. A fallback formatter seam is required only for DB-S06.

| ID | Single fixture outcome | Expected Debug result |
|---|---|---|
| DB-S01 | Backend succeeds for `&dbg_print_stack_trace` and supplies a symbol but an empty location. | Return success, preserve the symbol, and populate a terminated location whose final component is `debug.cpp`. Use a buffer large enough for the compiled source path. |
| DB-S02 | Backend returns `FT_ERR_OUT_OF_RANGE` for `&dbg_print_stack_trace` after filling a short symbol buffer and leaving location empty. | Populate the full fallback location, preserve the truncated symbol and return and store the original out-of-range status. This tests that a successful fallback does not overwrite the backend error. |
| DB-S03 | Backend returns `FT_ERR_SYSTEM` with an empty location for `&dbg_print_stack_trace`. | Propagate and store the system error and leave the scripted empty location unchanged. The fallback runs only on success or truncation. |
| DB-S04 | Backend succeeds for `&dbg_print_stack_trace` with a known nonempty location. | Preserve the exact scripted location. This is the branch where a successful native result takes priority over the source-file fallback. |
| DB-S05 | Backend succeeds for `&dbg_get_error` and leaves location empty. | Return success and leave the location empty. This isolates the wrapper's address identity check without relying on what a host symbolizer can resolve. |
| DB-S06 | Backend succeeds for `&dbg_print_stack_trace` with an empty location, and the scoped fallback formatter reports a negative result. | Return and store `FT_ERR_SYSTEM`. Confirm that this is a formatter failure after one compatibility call, separately from DB-S03. |
| DB-S07 | Seed the last error with the invalid-address guard, then perform a successful symbolization of the known fixture function. | The return and diagnostic getter report success. The error string matches `ft_strerror(FT_ERR_SUCCESS)`. |

## Reconciliation with the existing cases

- The final assertion in the existing Windows reuse body already isolates a five-byte location with a full symbol buffer. DB-Q11 stays as the different one-byte boundary and can use a successful backend with an empty location to guarantee that it exercises truncation of the wrapper's fallback itself. Assert a NUL in that byte, a guard beyond it unchanged, and the returned and stored out-of-range status. Keep native reuse in the existing body.
- Initialize DB-Q10's location to a sentinel and check guards on the one-byte symbol. Its native source test checks independently limited symbol capacity, whereas DB-S02 verifies what the wrapper does with the backend's resulting status.
- For DB-Q01 and DB-Q03, seed a known error before the single transition and assert both the enabled state and error reset. This tightens their existing proposed fixtures without introducing another registration.
- Native backend initialization, subprocess, cache and symbol-lookup failure stages remain with the [compatibility stack-trace review](compat_diagnostics.md). Arbitrary-address results remain unspecified. The function-address cases above use only known program functions.
- The module flag and diagnostic value are shared plain globals. The multi-threaded symbolizer test calls the compatibility layer and cannot establish the race-free behavior of the public Debug wrapper. Decide the intended sharing of the flag and diagnostic state before adding concurrent Debug tests.

**Seven ordinary registrations.** DB-Q10/Q11 remain in the earlier count.
