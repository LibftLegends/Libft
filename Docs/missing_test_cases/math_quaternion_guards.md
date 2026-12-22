# Quaternion runtime method-state guard audit

Windows verification on 2026-12-19 covered 29 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#math_quaternion_guards-29) lists their IDs and registrations and supersedes their original missing labels below.

Static source/body reconciliation for the public `quaternion` runtime API. Constructor, initialize, move, and destroy lifecycle transitions are out of scope. No source, tests, or builds were changed or run.

## Source guard contract

[`quaternion.hpp`](../../Modules/Math/quaternion.hpp) declares four component getters, `add`, `multiply`, `conjugate`, `length`, `normalize`, three thread-safety accessors, and two error accessors. [`math_linear_algebra_quaternion.cpp`](../../Modules/Math/math_linear_algebra_quaternion.cpp) calls `abort_if_not_initialised` for component getters and arithmetic/derived methods; that helper aborts for both UNINITIALISED and DESTROYED. `add` and `multiply` guard receiver and operand separately. The thread-safety accessors use direct `errno_abort_if_uninitialised_or_destroyed` calls (source lines 480, 501, 516). `get_error` and `get_error_str` abort only for UNINITIALISED; a DESTROYED instance is permitted by source.

## Existing evidence

[`test_quaternion.cpp`](../../Test/Test/test_quaternion.cpp) has valid-state arithmetic/normalization assertions only. [`test_math_linear_algebra_thread_safety_parity.cpp`](../../Test/Test/test_math_linear_algebra_thread_safety_parity.cpp), `test_quaternion_operation_parity_thread_safety_on_off`, also tests successful normalize before/after enabling safety. No body found asserts invalid-state behavior for a quaternion getter, add/multiply operand, conjugate, length, thread-safety accessor, or error accessor.

The only direct destroyed-runtime guard assertion found is `test_quaternion_destroyed_runtime_method_aborts` in [`test_math_linear_algebra_lifecycle_state_matrix.cpp`](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp). Its helper constructs a valid quaternion with the real four-component constructor, calls `destroy()`, then calls `normalize()` inside the abort-capture operation. The object lifetime is valid, but Windows `test_expect_sigabrt_signal` catches SIGABRT with `siglongjmp`; that jump skips destruction of this callback-local non-trivial quaternion. Classify this as **STRENGTHEN: existing registration fixture repair**, not portable COVERED and not a new registration/MISSING behavior. It verifies only the intended DESTROYED `normalize` abort. The shared Math Windows replay index records this exact FT_TEST and required replay fixture in [`raw_storage_low_level_evidence_index.md`](raw_storage_low_level_evidence_index.md). Existing successful calls that use constructed quaternions do not establish guard outcomes.

## Missing isolated guard cases

Each row is one public entrypoint/state outcome. For operand rows, the receiver should be a valid four-component-constructed quaternion and only the named operand invalid. For receiver rows, use a real default-constructed UNINITIALISED instance or a real constructed-then-destroyed instance. Keep fixture objects and valid operands outside the Windows signal/longjmp callback; call through an external fixture pointer inside it. `add` and `multiply` have distinct receiver and operand guard sites. These cases should assert the abort result explicitly.

| ID | Entry point / invalid position | State | Evidence/status |
|---|---|---|---|
| QG-01 | `get_w` receiver | UNINITIALISED | MISSING. |
| QG-02 | `get_x` receiver | UNINITIALISED | MISSING. |
| QG-03 | `get_y` receiver | UNINITIALISED | MISSING. |
| QG-04 | `get_z` receiver | UNINITIALISED | MISSING. |
| QG-05 | `get_w` receiver | DESTROYED | MISSING. |
| QG-06 | `get_x` receiver | DESTROYED | MISSING. |
| QG-07 | `get_y` receiver | DESTROYED | MISSING. |
| QG-08 | `get_z` receiver | DESTROYED | MISSING. |
| QG-09 | `add` receiver | UNINITIALISED | MISSING. |
| QG-10 | `add` operand | UNINITIALISED | MISSING; operand invokes `other.abort_if_not_initialised`. |
| QG-11 | `add` receiver | DESTROYED | MISSING. |
| QG-12 | `add` operand | DESTROYED | MISSING. |
| QG-13 | `multiply` receiver | UNINITIALISED | MISSING. |
| QG-14 | `multiply` operand | UNINITIALISED | MISSING. |
| QG-15 | `multiply` receiver | DESTROYED | MISSING. |
| QG-16 | `multiply` operand | DESTROYED | MISSING. |
| QG-17 | `conjugate` receiver | UNINITIALISED | MISSING. |
| QG-18 | `conjugate` receiver | DESTROYED | MISSING. |
| QG-19 | `length` receiver | UNINITIALISED | MISSING. |
| QG-20 | `length` receiver | DESTROYED | MISSING. |
| QG-21 | `normalize` receiver | UNINITIALISED | MISSING; DESTROYED has an existing assertion but needs the Windows replay fixture repair described above. |
| QG-22 | `enable_thread_safety` receiver | UNINITIALISED | MISSING. |
| QG-23 | `enable_thread_safety` receiver | DESTROYED | MISSING. |
| QG-24 | `disable_thread_safety` receiver | UNINITIALISED | MISSING. |
| QG-25 | `disable_thread_safety` receiver | DESTROYED | MISSING. |
| QG-26 | `is_thread_safe` receiver | UNINITIALISED | MISSING. |
| QG-27 | `is_thread_safe` receiver | DESTROYED | MISSING. |
| QG-28 | `get_error` receiver | UNINITIALISED | MISSING. Source explicitly aborts this state. |
| QG-29 | `get_error_str` receiver | UNINITIALISED | MISSING. Source explicitly aborts this state. |

`get_error` and `get_error_str` on DESTROYED are not missing guard cases: source deliberately allows them. Null receiver testing is not applicable to these member calls. Lock failure behavior after a valid-state guard is a separate synchronization/error-path concern and is not included here.

## Counting note

This audit identifies **29 missing isolated guard outcomes** plus one existing destroyed-normalize registration needing fixture repair. It excludes lifecycle entrypoints owned by the separate lifecycle audit and does not treat a shared guard helper as proof that each public method's call site is exercised.
