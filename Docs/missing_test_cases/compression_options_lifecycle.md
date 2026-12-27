# Compression stream options lifecycle and lock failures

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#compression_options_lifecycle-6) lists 6 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Reviewed the [options declarations](../../Modules/Compression/compression.hpp), [implementation](../../Modules/Compression/Compression_stream.cpp), and direct [FT_TEST bodies](../../Test/Test/test_compression_stream.cpp). The existing transition body checks repeated disable/enable under access. The existing release body checks disable releases the optional mutex and reenabling works. These bodies do not assert exact lifecycle state or isolate lock failure for the individual options methods. The prior [Compression audit](compression.md) retains its preset, callback semantics, resource allocation, and nested native mutex allocation cases.

Each ID is one registration. U is default constructed, I is initialized, and D follows checked explicit destruction. Expose read-only state for test builds where an exact state assertion is required. Keep production visibility. The options class has deleted copy and move operations. The snapshot struct is defined in the implementation file. Use a single shared test-visible definition when an actual snapshot output is needed.

## Confirmed abort guards

Each row describes two registrations. These three methods hold a transition mutex when they call the abort helper. Use a child process that terminates on the abort and confirms the expected diagnostic. Do not recover with a Windows in-process signal jump across the live lock guard. The [Errno diagnostic fixture requirements](errno_diagnostic_cases.md) describe the necessary child boundary. The Compression diagnostic currently comes from its own helper.

| U case | D case | Call and guard |
| --- | --- | --- |
| CSO-G01-U | CSO-G01-D | `enable_thread_safety()` aborts in its state guard. |
| CSO-G02-U | CSO-G02-D | `disable_thread_safety()` aborts in its state guard. |
| CSO-G03-U | CSO-G03-D | `is_thread_safe()` aborts in its state guard. |

## State and cleanup

| Case | Expected outcome |
| --- | --- |
| CSO-L01 | A default object is U with no optional recursive mutex and its safety flag is false. Use test-build inspection before any API that requires I. |
| CSO-L02 | Plain initialize from U succeeds and enters I. Optional safety is still disabled. |
| CSO-L03 | Explicit destroy from I succeeds and enters D. The existing destroy resource check CMP-LS01 remains the designated strengthening for enabled-mutex release. |
| CSO-L04 | Plain initialize from explicitly destroyed state enters I again and accepts a valid operation. Stored-value policy on reuse is tracked separately. |
| CSO-L05 | Repeated enable on I returns success and preserves the exact original optional mutex pointer. |
| CSO-L06 | Repeated disable on I without a mutex returns success and leaves it absent. |
| CSO-L07 | Deny the outer recursive-mutex object allocation with the exact CMA request cap after successful options initialize. Verify the denied request, FT_ERR_NO_MEMORY, absent pointer and disabled flag, then reset and retry. CMP-LM03 independently targets the nested native backing allocation. |
| CSO-L08 | With safety enabled, let the initialized options leave scope without explicit destroy. Record the optional outer mutex pointer before exit and use the CMA test controller to verify that exact owned allocation has been released. Assert before removing the controller. Native storage uses a separate allocator and needs separate evidence. |

## Individual access lock failures

Initialize with deliberate nondefault values, enable safety, and observe a nonnull recursive mutex before arming `pt_recursive_mutex_lock_override_error_code`. Use `FT_ERR_SYS_MUTEX_LOCK_FAILED`, one operation per registration, and restore the override before inspection. The injection returns before the access body reads or updates configuration. Verify the injected status, the extra row postcondition, and that a valid access succeeds after restoring the override. This confirms the transition lock was released on the failing path. Do not assert unlock-failure behavior using the lock override.

| Case | Call | Additional assertion |
| --- | --- | --- |
| CSO-O01 | `reset()` | All changed option fields remain unchanged. |
| CSO-O02 | `set_input_buffer_size(512U)` | Original input size remains unchanged. |
| CSO-O03 | `set_output_buffer_size(1024U)` | Original output size remains unchanged. |
| CSO-O04 | `set_progress_callback(progress, new_context)` | Previous progress callback and context remain unchanged. |
| CSO-O05 | `set_cancel_callback(cancel, new_context)` | Previous cancel callback and context remain unchanged. |
| CSO-O06 | `set_callbacks(progress, cancel, new_context)` | Both previous callbacks and context remain unchanged. |
| CSO-O07 | `set_compression_level(Z_BEST_SPEED)` | Original compression level remains unchanged. |
| CSO-O08 | `set_window_bits(15)` | Original window bits remain unchanged. |
| CSO-O09 | `set_memory_level(4)` | Original memory level remains unchanged. |
| CSO-O10 | `set_strategy(Z_HUFFMAN_ONLY)` | Original strategy remains unchanged. |
| CSO-O11 | `get_input_buffer_size()` | Error paired with value zero. |
| CSO-O12 | `get_output_buffer_size()` | Error paired with value zero. |
| CSO-O13 | `get_progress_callback()` | Error paired with null callback. |
| CSO-O14 | `get_cancel_callback()` | Error paired with null callback. |
| CSO-O15 | `get_callback_user_data()` | Error paired with a null pointer. |
| CSO-O16 | `get_compression_level()` | Error paired with Z_BEST_COMPRESSION. |
| CSO-O17 | `get_window_bits()` | Error paired with value zero. |
| CSO-O18 | `get_memory_level()` | Error paired with value zero. |
| CSO-O19 | `get_strategy()` | Error paired with Z_DEFAULT_STRATEGY. |
| CSO-O20 | `snapshot(&sentinel)` | Every output field keeps the prefilled sentinel. |

## Source changes needed before further lifecycle tests

The option access functions below share the lock helper, which currently has no lifecycle guard. They cannot establish the expected U/D aborts until the contract and implementation are aligned. Keep one planned registration per listed cell. Use valid arguments and distinguish lifecycle rejection from null-argument errors.

| U candidate | D candidate | Call |
| --- | --- | --- |
| CSO-X01-U | CSO-X01-D | `reset()` |
| CSO-X02-U | CSO-X02-D | `set_input_buffer_size(512U)` |
| CSO-X03-U | CSO-X03-D | `set_output_buffer_size(1024U)` |
| CSO-X04-U | CSO-X04-D | `set_progress_callback(progress, new_context)` |
| CSO-X05-U | CSO-X05-D | `set_cancel_callback(cancel, new_context)` |
| CSO-X06-U | CSO-X06-D | `set_callbacks(progress, cancel, new_context)` |
| CSO-X07-U | CSO-X07-D | `set_compression_level(Z_BEST_SPEED)` |
| CSO-X08-U | CSO-X08-D | `set_window_bits(15)` |
| CSO-X09-U | CSO-X09-D | `set_memory_level(4)` |
| CSO-X10-U | CSO-X10-D | `set_strategy(Z_HUFFMAN_ONLY)` |
| CSO-X11-U | CSO-X11-D | `get_input_buffer_size()` |
| CSO-X12-U | CSO-X12-D | `get_output_buffer_size()` |
| CSO-X13-U | CSO-X13-D | `get_progress_callback()` |
| CSO-X14-U | CSO-X14-D | `get_cancel_callback()` |
| CSO-X15-U | CSO-X15-D | `get_callback_user_data()` |
| CSO-X16-U | CSO-X16-D | `get_compression_level()` |
| CSO-X17-U | CSO-X17-D | `get_window_bits()` |
| CSO-X18-U | CSO-X18-D | `get_memory_level()` |
| CSO-X19-U | CSO-X19-D | `get_strategy()` |
| CSO-X20-U | CSO-X20-D | `snapshot(&sentinel)` |

Additional contract cases retain their earlier IDs. CMP-LM01 covers duplicate initialize, CMP-LM02a/b cover no-op destruction on U/D, CMP-LM04 covers cleanup routing, and CMP-LP01 covers values retained or reset across a full destroy and reinitialize. The options implementation currently prints its own diagnostic and duplicates state constants. The shared lifecycle contract calls for the Errno helpers and shared constants. Correcting those source details is a separate implementation task.

## Count

34 new individually specified cases (14 lifecycle and 20 ordinary). The six confirmed guards and exact state transitions replace grouped CMP-L03. The 40 unguarded-method expectations are tracked separately and add no stable registrations. The unmatched fourth entry in the older Compression aggregate remains unresolved.
