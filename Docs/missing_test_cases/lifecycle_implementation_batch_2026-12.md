# Lifecycle test implementation batch — 2026-12-10

**Time update.** All [228 original Time cases](time_parser_batch.md) are resolved. All 364 Time tests passed on Windows and Linux, including the strengthened FLC-14 self-copy and self-move checks. Earlier findings below describe the audit baseline.

This document records the lifecycle cases implemented in this batch and maps each group back to its design ledger. “Implemented” means a registered test body exists; “verified” additionally means it passed in the full native Windows run. The batch adds **104 net registrations** after accounting for the four grouped registrations replaced by individual cases.

## Added cases and design-ledger mapping

| Count | Scope and design rows | Test source | What the tests cover |
|---:|---|---|---|
| 13 | PThread mutex ledger **PML-01–PML-12**, plus the destroyed recursive `unlock_state(false)` case **PML-13** | [`test_pthread_mutex_lifecycle_followup.cpp`](../../Test/Test/test_pthread_mutex_lifecycle_followup.cpp) | Uninitialized plain/recursive mutex `unlock`, `try_lock`, state queries/helpers, `unlock_state(false)`, and ownership queries; destroyed recursive `unlock_state(false)`. |
| 16 | PThread argument ledger **PTH-ARG-01U/D–PTH-ARG-08U/D** | [`test_pthread_lifecycle_argument_guards.cpp`](../../Test/Test/test_pthread_lifecycle_argument_guards.cpp) | U/D mutex arguments to condition `wait`, `wait_for`, and `wait_until`; U/D plain and recursive nullable lock/unlock helpers. `PTH-ARG-09D` (`pt_async` with a destroyed promise) remains unimplemented. |
| 25 | Map ledger **MAP-LC-004**, **MAP-G01-U/D**, **MAP-G02-U/D**, **MAP-G04-U/D**, **MAP-G05-U/D**, **MAP-G18-U/D–MAP-G25-U/D** | [`test_template_map_lifecycle_guards_followup.cpp`](../../Test/Test/test_template_map_lifecycle_guards_followup.cpp) | Reinitialization abort; insert overload, mutable/const find, empty, size, capacity, mutable/const end and at, and thread-safety-enable receiver guards in U/D. |
| 28 | Time ledger **FLC-01–FLC-13** (15 atomic outcomes), **FGS-01–FGS-08**, and **FGU-01–FGU-05** | [`test_time_lifecycle_followup.cpp`](../../Test/Test/test_time_lifecycle_followup.cpp) | Timer/FPS copy and move source/destination transitions, direct rvalue initialization, and invalid-state thread-safety/FPS guards. The proposed safe-state cases FLC-15–17 were retired because they contradicted the lifecycle contract; FGS-01–08 cover these methods as U/D aborts instead. |
| 22 net | CPP_class stream ledgers: stringbuf **SB-IO12**; istringstream lifecycle/diagnostic rows; ofstream destroyed-operation rows | [`test_cpp_class_stringbuf_copy_move.cpp`](../../Test/Test/test_cpp_class_stringbuf_copy_move.cpp), [`test_cpp_class_istringstream_lifecycle.cpp`](../../Test/Test/test_cpp_class_istringstream_lifecycle.cpp), [`test_cpp_class_ofstream_lifecycle.cpp`](../../Test/Test/test_cpp_class_ofstream_lifecycle.cpp) | Replaces four grouped registrations with individually named test registrations. Stringbuf covers U/D guards individually with persistent fixtures; istringstream separates each U/D guard and error query; ofstream separates each destroyed-state operation and query. |

The shared-pointer pair-operations test also needed the test-runner registration header to compile; this is a harness include repair, not a lifecycle case addition.

## Existing test repairs found while running the suite

- The byte-buffer abort fixture now uses persistent, normally constructed objects. Its double-initialize case asserts that the first initialize succeeded before the second call aborted, then destroys the buffer for cleanup. The move test inspects the test-visible mutex pointer after destroy instead of calling a guarded public query on a destroyed object.
- The istringstream uninitialized self-move case has its own persistent uninitialized receiver, separate from the receiver that other invalid-state tests destroy.
- Ofstream destroyed-source moves now assert the nested file's correct, different state for initialized and fresh destinations.
- The existing FPS mutex-failure and destroy/reinitialize tests inspect `_mutex` after destruction instead of calling `is_thread_safe()` on a destroyed receiver.
- The old Timer “thread-safety queries are legal after destroy” test was replaced by a destroy-releases-mutex assertion. U/D calls to `disable_thread_safety()` and `is_thread_safe()` are covered separately by the new abort cases.
- The old Timer “thread-safety queries are legal while uninitialized” test was replaced by a default-state/no-mutex assertion. Those U calls are also covered by FGS-01 and FGS-03.
- The regular-file containment test keeps its original `Scripting/export_values.asset` fixture. The first full run was launched from the repository root, which made that relative fixture fail; rerunning from `Libft\Test`, the working directory used by the test target, resolves it correctly.

## Design rows that remain open

- **PThread:** `PTH-ARG-09D` remains open. `PML-14` and later ordinary/resource-strengthening rows in the mutex ledger are not part of this batch.
- **Template map:** the other `MAP-LC-*`, `MAP-G-*`, and ordinary/error rows remain as recorded in [`template_map.md`](template_map.md). Only the IDs listed above are implemented here.
- **Time:** **FLC-14** (self-copy/self-move preserving a populated FPS value) and all other owner, allocation, and operation cases not listed above remain open. The former FLC-15–17 safe-state expectations were retired because those calls must abort on uninitialized/destroyed receivers. Their U/D aborts are FGS-01–08. The separate FPS getter/setter/sleep/enable guard cells are FGU-01–05.
- **CPP_class:** this batch closes the listed method-guard gaps and splits. It does not claim that the broader string/stream lifecycle, native-resource, allocation, lock-failure, or fixture-reliability ledgers are complete.

## Windows verification status

- Native Windows `make -j4 internal-tests` completed successfully (exit code 0). The first attempt exposed and fixed an unused static helper under `-Werror`, then an unrelated missing `test_system_utils_runner.hpp` include in `test_template_shared_ptr_pair_operations.cpp`.
- The full native Windows suite passed from `Libft\Test` with `FT_TEST_HIDE_SUCCESSFUL=1`: **7,918/7,918 tests passed**, exit code 0. Running from the repository root had produced 11 asset-path failures; those were working-directory failures, not code failures.
- The Windows abort helper currently uses an in-process signal-handler / `setjmp` path rather than a child process with per-case diagnostic capture. These tests therefore assert the lifecycle abort signal, but this batch does not add the separately specified Windows child diagnostic fixture.
