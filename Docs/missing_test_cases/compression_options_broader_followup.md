# Compression options broader follow-up

[Windows verification and case index](compression_implementation_batch.md) covers all 124 accepted cases and 17 existing tests strengthened. The original review follows.

Native Windows static inventory of [`compression.hpp`](../../Modules/Compression/compression.hpp), [`Compression_stream.cpp`](../../Modules/Compression/Compression_stream.cpp), and the exact `FT_TEST` registrations in [`test_compression_stream.cpp`](../../Test/Test/test_compression_stream.cpp). This note extends [`compression.md`](compression.md) and [`compression_options_lifecycle.md`](compression_options_lifecycle.md); it does not replace their rows. No source or test files were changed, and no builds or tests were run.

## Existing registered coverage

The two direct lifecycle/locking bodies are `test_compress_stream_options_thread_safety_transitions_are_safe` and `test_compress_stream_options_disable_thread_safety_releases_mutex`. They exercise repeated enable/disable transitions and mutex release/re-enable. They do not prove exact lifecycle state, per-accessor lock failure, or option field behavior under an injected failure. Other exact option bodies are `test_ft_compress_stream_with_options_rejects_zero_buffer`, `test_ft_compress_stream_with_options_supports_custom_buffers`, `test_ft_compress_stream_speed_preset_sets_expected_values`, `test_ft_compress_stream_ratio_preset_sets_expected_values`, `test_ft_compress_stream_ratio_preset_outperforms_speed_preset`, `test_ft_compress_stream_rejects_invalid_window_bits`, `test_ft_decompress_stream_with_options_rejects_zero_buffer`, and `test_ft_decompress_stream_with_options_supports_custom_buffers`.

The preset tests observe valid values and a compression-size comparison. The invalid-window test reaches only the upper bound (`16`); the compress and decompress zero-buffer tests each select just one of the two zero-size predicates. No registered body calls `reset`, the callback setters/getters, `snapshot`, invalid compression-level/memory-level/strategy options, oversized buffer values, or either preset with null. `compression.md` already lists those public validation and callback gaps; they remain distinct from the lifecycle/locking inventory below.

## Disjoint public state and validation calls

Each row aliases an already counted outcome in the older matrix. CSB-V01–V10 map in order to CMP-OM06–08 and CMP-OM10–16. CSB-V11–V13 map to CMP-OM27, CMP-OM28, and CMP-OM22. For stream validation rows, initialize options, reset to usable defaults, change only the field named in the row, pass valid descriptors and a bounded valid input fixture, and assert stream failure before codec init. Use a negative memory level in V04 because zero selects the default. The constructor leaves buffer sizes zero, so initialize alone is insufficient to reach most of these validations cleanly.

| Case | Public call and setup | Expected outcome / scope |
|---|---|---|
| CSB-V01 | Compression stream with `compression_level < Z_DEFAULT_COMPRESSION` | Rejects settings. Lower bound, separate from upper bound. |
| CSB-V02 | Compression stream with `compression_level > Z_BEST_COMPRESSION` | Rejects settings. |
| CSB-V03 | Compression stream with nonzero `window_bits < COMPRESS_STREAM_MIN_WINDOW_BITS` | Rejects settings. Lower bound, separate from the existing covered upper bound. |
| CSB-V04 | Compression stream with `memory_level < COMPRESS_STREAM_MIN_MEMORY_LEVEL` | Rejects settings. |
| CSB-V05 | Compression stream with `memory_level > COMPRESS_STREAM_MAX_MEMORY_LEVEL` | Rejects settings. |
| CSB-V06 | Compression stream with strategy not equal to any accepted zlib strategy | Rejects settings. |
| CSB-V07 | Compression stream with input buffer size above `uInt` maximum | Rejects settings. |
| CSB-V08 | Compression stream with output buffer size above `uInt` maximum | Rejects settings. |
| CSB-V09 | Compression stream with output buffer size zero | Rejects settings. Existing compress zero-buffer body selects input zero instead. |
| CSB-V10 | Decompression stream with input buffer size zero | Rejects settings. Existing decompress zero-buffer body selects output zero instead. |
| CSB-V11 | `ft_compress_stream_apply_speed_preset(nullptr)` | Safe no-op. |
| CSB-V12 | `ft_compress_stream_apply_ratio_preset(nullptr)` | Safe no-op, distinct public entry point. |
| CSB-V13 | `snapshot(nullptr)` on initialized options | `FT_ERR_INVALID_ARGUMENT`; no snapshot data is written. |

Callback storage, option reset defaults, stream callback outcomes, stream allocation checkpoints, and copy-free lifecycle state cases are already enumerated in `compression.md` and `compression_options_lifecycle.md`; this inventory intentionally does not duplicate them. In particular, callback setters/getters and callback success/cancel paths remain separate registrations as described by CMP-OM02–05 and CMP-OM18–21/29–32. `snapshot(nullptr)` is a normal initialized-object argument test, not a lifecycle abort fixture.

## Real-object lifecycle abort fixtures

`enable_thread_safety`, `disable_thread_safety`, and `is_thread_safe` explicitly guard uninitialized and destroyed receiver states before returning. The six cases CSO-G01-U/D through CSO-G03-U/D in `compression_options_lifecycle.md` are the right separate outcomes. No current `FT_TEST` registration in the stream test file invokes these guards in a child process. A suitable fixture must construct a real `t_compress_stream_options` object in the child, explicitly destroy it for D cases, invoke one public method, and verify termination plus the diagnostic. Keep the receiver local to that child: it is non-owning from the parent driver's perspective, so parent cleanup cannot touch an object whose guard intentionally aborts while a transition lock is held. Do not emulate it with a fake object or recover across the live lock guard.

For native Windows, use the child-process pattern and requirements already recorded in [`errno_diagnostic_cases.md`](errno_diagnostic_cases.md): separate helper invocation, captured inherited stderr, timeout, and distinct launch/timeout/normal-return/abort observations. The lifecycle helper currently belongs to Compression itself, so the expected first diagnostic must be taken from `abort_lifecycle_error` and normalized only for CRLF; do not assume the shared Errno diagnostic until implementation changes. This fixture verifies real object state and abort behavior without parent ownership ambiguity.

The options source also conflicts with authoritative lifecycle clauses in `AGENTS.md`: duplicate `initialize()` returns `FT_ERR_INVALID_STATE` instead of aborting; `destroy()` on uninitialized/already-destroyed returns invalid state instead of success; and `destroy()` tears down the mutex directly instead of routing through `disable_thread_safety()`. CMP-LM01 and CMP-LM02a/b are specified as regressions in the [options contract follow-up](compression_options_contract_cases.md). CMP-LM04 records the cleanup routing requirement. `compression_options_lifecycle.md` already records the 40 accessors' unguarded U/D candidates as blocked on source alignment (CSO-X01–X20); retain that hold instead of writing death tests that expect behavior the implementation does not have. README documents lifecycle entry/exit and optional synchronization, but does not settle retained-versus-default option values after destroy/reinitialize; CMP-LP01 remains provisional.

## Scoped failure fixtures

| Case | Fixture and operation | Exact evidence |
|---|---|---|
| CSB-F01 | Initialized options with safety disabled; force the next `pt_recursive_mutex::initialize` native allocation failure; call `enable_thread_safety()` | Return is the mutex initialization error; optional mutex remains null and safety false; clear the thread-local failure controller and retry successfully. This is the nested backing allocation and matches CMP-LM03. |
| CSB-F02 | Initialized options; cap CMA just below the outer `new (nothrow) pt_recursive_mutex` object allocation request; call `enable_thread_safety()` | `FT_ERR_NO_MEMORY`, no published mutex and safety false; reset cap and retry. This is distinct from CSB-F01's native backing allocation and is CSO-L07. |
| CSB-F03 | Initialized options with safety enabled and a known nondefault field; arm `pt_recursive_mutex_lock_override_error_code(FT_ERR_SYS_MUTEX_LOCK_FAILED)` around exactly one setter/accessor | Return/pair reports the injected lock error, setter leaves prior value intact or getter returns its documented neutral value; restore override before inspection and prove a later normal access succeeds. Use the existing CSO-O01–O20 per-method matrix; never inject unlock failure with this lock override. |
| CSB-F04 | Initialized options with safety enabled; let the real object leave scope without explicit destroy while CMA tracking is active | Record the exact optional mutex pointer, then verify that tracked outer allocation was released before disabling/removing the controller. Native mutex backing allocation is separate evidence. This is CSO-L08, not a substitute for direct destroy verification. |

Do not add speculative fault cases for `std::mutex` transition-lock failure: the implementation has no deterministic seam for it. Lock failures above target the recursive mutex access seam only. `get_mutex_for_validation()` returns a non-owning observation pointer in test builds; tests may compare it or inspect its identity but must not delete it or outlive the options owner.

## Count and exclusions

All 13 validation/argument cases and four fixture groups map to previously counted registrations. The [options contract follow-up](compression_options_contract_cases.md) separately promotes three settled lifecycle discrepancies to missing regressions and records independent preset and snapshot cases.
