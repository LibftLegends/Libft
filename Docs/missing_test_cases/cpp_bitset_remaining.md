# `ft_bitset` remaining standalone and lifecycle cases

[CPP_class bitset draft registrations](cpp_class_bitset_followup_drafts.md) are awaiting compilation and execution. The original audit follows.

Static inventory from the native Windows workspace, 2026-12-07. Documentation only; no tests, builds, or source changes. Sources reviewed: `Modules/CPP_class/bitset.hpp`, `Modules/CPP_class/cpp_class_bitset.cpp`, the three direct `FT_TEST` files named below, `AGENTS.md`, and `Docs/missing_test_cases/cpp_bitset_followup.md`. The previous follow-up records ten missing scenarios; this note adds only cases not already listed there. The previously documented no-mutex lock, repeated enable, copy/move into initialized receiver, and destroyed-source copy/move scenarios are not repeated.

## Existing direct test evidence

`Test/Test/test_template_bitset.cpp` covers basic set/reset/flip/test/clear, out-of-range set/reset/test, zero and exact-block sizing, cross-block copy to a fresh receiver, allocation failure and retry, error-query lifecycle, inactive operations, default destroy, and repeated-initialize abort. `Test/Test/test_template_bitset_thread_safety.cpp` covers an enabled lock/unlock access and one enable/disable cycle. `Test/Test/test_template_bitset_thread_safety_contract.cpp` covers move from an initialized source to an uninitialized receiver, busy teardown retry, caller-held-source-lock rejection, and injected source-lock failures for copy/move. None exercises reinitializing a destroyed receiver from a live source or repeated disable.

## Additional independently runnable scenarios

U = uninitialised, I = initialized, D = destroyed. Each row proposes one registration. Clean up live receivers and sources explicitly.

| ID | Status | Scenario and fixture/assertions | Basis / non-overlap |
|---|---|---|---|
| BITSET-R01 | MISSING | Copy into a D receiver: initialize source with 9 bits and set bits 0 and 8; initialize and destroy destination; call `destination.initialize(source)`. Assert success, size/content match source, then destroy both. | Lifecycle contract permits D receivers for copy initialization. Existing cross-block copy uses a U receiver, and prior BITSET-03 uses an I receiver. |
| BITSET-R02 | MISSING | Move into a D receiver: initialize source with 9 bits and set bits 0 and 8; initialize and destroy destination; call `destination.move(source)`. Assert success, receiver content, source reaches D, then destroy receiver. | Lifecycle contract permits D receivers for move. Existing move tests use U or I receivers; prior BITSET-04 uses an I receiver. |
| BITSET-R03 | MISSING | Repeated disable: initialize a value, enable thread safety, disable and assert success/disabled, then disable again and assert success/still disabled; destroy. | `disable_thread_safety()` explicitly succeeds when `_mutex` is null. Direct bodies only test a single disable after enable; the earlier follow-up adds repeated enable, not repeated disable. |
| BITSET-R04 | MISSING | Copy D source into U receiver. Assert both D and no new allocation. | BITSET-07 holds the I receiver variant. |
| BITSET-R05 | MISSING | Copy D source into D receiver. Assert both D and no new allocation. | Distinct receiver state. |
| BITSET-R06 | MISSING | Move D source into U receiver. Assert both D and no new allocation. | BITSET-08 holds the I receiver variant. |
| BITSET-R07 | MISSING | Move D source into D receiver. Assert both D and no new allocation. | Distinct receiver state. |
| BITSET-R08 | MISSING | Copy-initialize from a distinct U source into U receiver. | Abort from the explicit copy source guard. |
| BITSET-R09 | MISSING | Move from a distinct U source into U receiver. | Abort from the explicit move source guard. |
| BITSET-R10 | MISSING | Call rvalue initialize with a distinct U source and U receiver. | Abort through delegated move. |
| BITSET-R11 | MISSING | Call no-argument initialize on I. | Abort, then verify existing size and bits. The double-initialize callback currently uses the explicit-size overload. |
| BITSET-R12 | MISSING | Self-copy from U. | Abort at source guard before self-alias handling. |
| BITSET-R13 | MISSING | Self-move from U. | Abort at source guard before self-alias handling. |
| BITSET-R14 | MISSING | Self-copy from D. | Success and D state preserved. A subsequent initialize reuses the configured size. |
| BITSET-R15 | MISSING | Self-move from D. | Success and D state preserved. A subsequent initialize reuses the configured size. |
| BITSET-R16 | MISSING | Call rvalue initialize on D receiver with I source. | Transfer exact storage and content, mark source D and leave receiver I. |
| BITSET-R17 | MISSING | Call rvalue initialize on I receiver with D source. | Release previously owned storage and leave both D. |
| BITSET-R18 | MISSING | Call destroy again on D. | Return success, retain D and original configured width, and release no additional resources. |
| BITSET-R19 | MISSING | During explicit bitset destroy, inject a mutex error report after actual successful native release. | Exact error, mutex and bit allocation both released, owner D. Use the same targeted test-only release-then-report seam specified for [DataBuffer teardown](cpp_data_buffer_diagnostics_followup.md). The existing busy case holds its lock intentionally and checks another branch. |

Read exact lifecycle state via a narrow test-build accessor if private fields are unavailable. Keep all fixture objects outside expected-abort callbacks. For D state cases, start only with successfully initialized and explicitly destroyed instances.

## Standalone lock and mutation operations

For the injected failures, enable safety on a live bitset with at least one set bit. Arm the existing recursive mutex lock override immediately before the target public call. Capture the diagnostic, restore the hook, check state, and retry. Each row is a separate registration.

| ID | Call | Exact check |
|---|---|---|
| BITSET-R20 | `set` with injected lock failure. | Exact lock error. Initially clear bit stays clear until retry. |
| BITSET-R21 | `reset` with injected lock failure. | Exact lock error. Initially set bit stays set until retry. |
| BITSET-R22 | `flip` with injected lock failure. | Exact lock error and unchanged bit. Retry flips it once. |
| BITSET-R23 | `test` with injected lock failure on a set bit. | False and exact lock error. Retry returns true. |
| BITSET-R24 | `size` with injected lock failure. | Zero and exact lock error. Retry returns the configured nonzero size. |
| BITSET-R25 | `clear` with injected lock failure. | Exact lock error and unchanged set bits across two backing blocks. Retry clears both. |
| BITSET-R26 | `lock(&acquired)` with injected lock failure and initially true flag. | Return and record exact lock error and clear the flag. After removing the fault, acquire and release normally. |
| BITSET-R27 | `lock(ft_nullptr)` on I with safety enabled. | `FT_ERR_INVALID_ARGUMENT` and no acquisition attempt. Arm a distinguishable lock fault to confirm argument validation precedes it. |

This follow-up contains **27 missing cases**, 19 lifecycle and eight ordinary. Existing inactive-method and error-query callbacks remain covered. Move both callback-local bitsets in `test_ft_bitset_error_queries_follow_lifecycle_contract` to enclosing registered-test storage for Windows signal-jump safety. Count that as one existing-body correction.
