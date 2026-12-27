# Game Buff, Debuff, Skill, and Resistance Lifecycle Follow-up

[Game resistance draft registrations](game_resistance_drafts.md) are awaiting compilation and execution. The original audit follows.

**Implemented 112/116**  GES-01–81, 84 and 87–116. GES-82, 83, 85 and 86 refer to public lock and unlock methods absent from game_resistance. Reconcile those four rows before scheduling them. GES-108 and 109 exercise owners that had a mutex before teardown. [Batch evidence](game_cardgame_1000_implementation_batch.md)

Source-to-registered-body inventory for `game_buff`, `game_debuff`, `game_skill`, and `game_resistance` only. Read `Libft/AGENTS.md`, their declarations/implementations, and every matching `test_game_{buff,debuff,skill,resistance}*.cpp` body. No tests/builds/code were changed or run. Each row below is one independent missing FT_TEST behavior; do not merge rows that differ by method, receiver state, or lifecycle argument state.

## Existing coverage reconciliation

- Buff has broad default lifecycle, successful reinitialize/destroy, self-move, thread-safety, uninitialized access, and partial destroyed-state access coverage. Exact registrations include `test_game_buff_lifecycle_uninitialised_values.cpp`, `...uninitialised_remaining.cpp`, `...destroyed_state.cpp`, and `...lifecycle_state.cpp`.
- Debuff has broad uninitialized access coverage and default/destroy/init-twice cases in `test_game_debuff_lifecycle_uninitialised.cpp` and `...additional.cpp`; no dedicated destroyed-receiver access file/body was found.
- Skill covers default/init twice, some uninitialized access (ID, level, cooldown, modifier 1 getter/setter), copy/move from uninitialized source, valid source-mutex transfers, destroy twice, reinitialize, self-move, and thread-safety. No dedicated destroyed-receiver access body was found.
- Resistance covers uninitialized/destroyed setters and scalar getters, reset, enable/disable, thread-safety, and diagnostic access; `get_values`, `lock`, and `unlock` are not included in those individual state matrices.
- Abort cases must pass a helper that invokes the exact target method with otherwise valid arguments. A compound fixture that first triggers argument validation or a different lifecycle guard is not evidence for the intended row. On Windows, keep each abort probe isolated because the helper uses same-process signal handling.

## Missing active receiver guard cases

These are methods whose implementation explicitly calls the uninitialized/destroyed abort guard. D means DESTROYED after a successful explicit `destroy()`; U means a default receiver.

| ID | Owner | Receiver state | Exact operation to invoke and expected outcome | Progress |
|---|---|---|---|---|
| GES-01 | `game_buff` | D | `add_modifier1(1)` aborts. | IMPLEMENTED |
| GES-02 | `game_buff` | D | `sub_modifier1(1)` aborts. | IMPLEMENTED |
| GES-03 | `game_buff` | D | `get_modifier2()` aborts. | IMPLEMENTED |
| GES-04 | `game_buff` | D | `set_modifier2(1)` aborts. | IMPLEMENTED |
| GES-05 | `game_buff` | D | `add_modifier2(1)` aborts. | IMPLEMENTED |
| GES-06 | `game_buff` | D | `sub_modifier2(1)` aborts. | IMPLEMENTED |
| GES-07 | `game_buff` | D | `unlock(FT_FALSE)` aborts. | IMPLEMENTED |
| GES-08 | `game_buff` | D | `disable_thread_safety()` returns success without a mutex. | IMPLEMENTED |
| GES-09 | `game_buff` | D | `is_thread_safe()` returns false after destroy. | IMPLEMENTED |
| GES-10 | `game_debuff` | D | `get_id()` aborts. | IMPLEMENTED |
| GES-11 | `game_debuff` | D | `set_id(1)` aborts. | IMPLEMENTED |
| GES-12 | `game_debuff` | D | `get_duration()` aborts. | IMPLEMENTED |
| GES-13 | `game_debuff` | D | `set_duration(1)` aborts. | IMPLEMENTED |
| GES-14 | `game_debuff` | D | `add_duration(1)` aborts. | IMPLEMENTED |
| GES-15 | `game_debuff` | D | `sub_duration(1)` aborts. | IMPLEMENTED |
| GES-16 | `game_debuff` | D | `get_modifier1()` aborts. | IMPLEMENTED |
| GES-17 | `game_debuff` | D | `set_modifier1(1)` aborts. | IMPLEMENTED |
| GES-18 | `game_debuff` | D | `add_modifier1(1)` aborts. | IMPLEMENTED |
| GES-19 | `game_debuff` | D | `sub_modifier1(1)` aborts. | IMPLEMENTED |
| GES-20 | `game_debuff` | D | `get_modifier2()` aborts. | IMPLEMENTED |
| GES-21 | `game_debuff` | D | `set_modifier2(1)` aborts. | IMPLEMENTED |
| GES-22 | `game_debuff` | D | `add_modifier2(1)` aborts. | IMPLEMENTED |
| GES-23 | `game_debuff` | D | `sub_modifier2(1)` aborts. | IMPLEMENTED |
| GES-24 | `game_debuff` | D | `get_modifier3()` aborts. | IMPLEMENTED |
| GES-25 | `game_debuff` | D | `set_modifier3(1)` aborts. | IMPLEMENTED |
| GES-26 | `game_debuff` | D | `add_modifier3(1)` aborts. | IMPLEMENTED |
| GES-27 | `game_debuff` | D | `sub_modifier3(1)` aborts. | IMPLEMENTED |
| GES-28 | `game_debuff` | D | `get_modifier4()` aborts. | IMPLEMENTED |
| GES-29 | `game_debuff` | D | `set_modifier4(1)` aborts. | IMPLEMENTED |
| GES-30 | `game_debuff` | D | `add_modifier4(1)` aborts. | IMPLEMENTED |
| GES-31 | `game_debuff` | D | `sub_modifier4(1)` aborts. | IMPLEMENTED |
| GES-32 | `game_debuff` | D | `enable_thread_safety()` aborts. | IMPLEMENTED |
| GES-33 | `game_debuff` | D | `lock(&lock_acquired)` aborts with non-null output. | IMPLEMENTED |
| GES-34 | `game_debuff` | D | `unlock(FT_FALSE)` aborts. | IMPLEMENTED |
| GES-35 | `game_skill` | U | `add_modifier1(1)` aborts. | IMPLEMENTED |
| GES-36 | `game_skill` | U | `sub_modifier1(1)` aborts. | IMPLEMENTED |
| GES-37 | `game_skill` | U | `get_modifier2()` aborts. | IMPLEMENTED |
| GES-38 | `game_skill` | U | `set_modifier2(1)` aborts. | IMPLEMENTED |
| GES-39 | `game_skill` | U | `add_modifier2(1)` aborts. | IMPLEMENTED |
| GES-40 | `game_skill` | U | `sub_modifier2(1)` aborts. | IMPLEMENTED |
| GES-41 | `game_skill` | U | `get_modifier3()` aborts. | IMPLEMENTED |
| GES-42 | `game_skill` | U | `set_modifier3(1)` aborts. | IMPLEMENTED |
| GES-43 | `game_skill` | U | `add_modifier3(1)` aborts. | IMPLEMENTED |
| GES-44 | `game_skill` | U | `sub_modifier3(1)` aborts. | IMPLEMENTED |
| GES-45 | `game_skill` | U | `get_modifier4()` aborts. | IMPLEMENTED |
| GES-46 | `game_skill` | U | `set_modifier4(1)` aborts. | IMPLEMENTED |
| GES-47 | `game_skill` | U | `add_modifier4(1)` aborts. | IMPLEMENTED |
| GES-48 | `game_skill` | U | `sub_modifier4(1)` aborts. | IMPLEMENTED |
| GES-49 | `game_skill` | U | `enable_thread_safety()` aborts. | IMPLEMENTED |
| GES-50 | `game_skill` | U | `lock(&lock_acquired)` aborts with non-null output. | IMPLEMENTED |
| GES-51 | `game_skill` | U | `unlock(FT_FALSE)` aborts. | IMPLEMENTED |
| GES-52 | `game_skill` | D | `get_id()` aborts. | IMPLEMENTED |
| GES-53 | `game_skill` | D | `set_id(1)` aborts. | IMPLEMENTED |
| GES-54 | `game_skill` | D | `get_level()` aborts. | IMPLEMENTED |
| GES-55 | `game_skill` | D | `set_level(1)` aborts. | IMPLEMENTED |
| GES-56 | `game_skill` | D | `get_cooldown()` aborts. | IMPLEMENTED |
| GES-57 | `game_skill` | D | `set_cooldown(1)` aborts. | IMPLEMENTED |
| GES-58 | `game_skill` | D | `add_cooldown(1)` aborts. | IMPLEMENTED |
| GES-59 | `game_skill` | D | `sub_cooldown(1)` aborts. | IMPLEMENTED |
| GES-60 | `game_skill` | D | `get_modifier1()` aborts. | IMPLEMENTED |
| GES-61 | `game_skill` | D | `set_modifier1(1)` aborts. | IMPLEMENTED |
| GES-62 | `game_skill` | D | `add_modifier1(1)` aborts. | IMPLEMENTED |
| GES-63 | `game_skill` | D | `sub_modifier1(1)` aborts. | IMPLEMENTED |
| GES-64 | `game_skill` | D | `get_modifier2()` aborts. | IMPLEMENTED |
| GES-65 | `game_skill` | D | `set_modifier2(1)` aborts. | IMPLEMENTED |
| GES-66 | `game_skill` | D | `add_modifier2(1)` aborts. | IMPLEMENTED |
| GES-67 | `game_skill` | D | `sub_modifier2(1)` aborts. | IMPLEMENTED |
| GES-68 | `game_skill` | D | `get_modifier3()` aborts. | IMPLEMENTED |
| GES-69 | `game_skill` | D | `set_modifier3(1)` aborts. | IMPLEMENTED |
| GES-70 | `game_skill` | D | `add_modifier3(1)` aborts. | IMPLEMENTED |
| GES-71 | `game_skill` | D | `sub_modifier3(1)` aborts. | IMPLEMENTED |
| GES-72 | `game_skill` | D | `get_modifier4()` aborts. | IMPLEMENTED |
| GES-73 | `game_skill` | D | `set_modifier4(1)` aborts. | IMPLEMENTED |
| GES-74 | `game_skill` | D | `add_modifier4(1)` aborts. | IMPLEMENTED |
| GES-75 | `game_skill` | D | `sub_modifier4(1)` aborts. | IMPLEMENTED |
| GES-76 | `game_skill` | D | `enable_thread_safety()` aborts. | IMPLEMENTED |
| GES-77 | `game_skill` | D | `lock(&lock_acquired)` aborts with non-null output. | IMPLEMENTED |
| GES-78 | `game_skill` | D | `unlock(FT_FALSE)` aborts. | IMPLEMENTED |
| GES-79 | `game_skill` | U | `get_error()` aborts. | IMPLEMENTED |
| GES-80 | `game_skill` | U | `get_error_str()` aborts. | IMPLEMENTED |
| GES-81 | `game_resistance` | U | `get_values(percent, flat)` aborts with valid output references. | IMPLEMENTED |
| GES-82 | `game_resistance` | U | `lock(&lock_acquired)` aborts with non-null output. | API ABSENT |
| GES-83 | `game_resistance` | U | `unlock(FT_FALSE)` aborts. | API ABSENT |
| GES-84 | `game_resistance` | D | `get_values(percent, flat)` aborts with valid output references. | IMPLEMENTED |
| GES-85 | `game_resistance` | D | `lock(&lock_acquired)` aborts with non-null output. | API ABSENT |
| GES-86 | `game_resistance` | D | `unlock(FT_FALSE)` aborts. | API ABSENT |
| GES-108 | `game_buff` | D | `disable_thread_safety()` returns success when destroy has removed the mutex. | IMPLEMENTED |
| GES-109 | `game_buff` | D | `is_thread_safe()` returns false after destroy. | IMPLEMENTED |
| GES-110 | `game_debuff` | D | `disable_thread_safety()` returns success when destroy has removed the mutex. | IMPLEMENTED |
| GES-111 | `game_debuff` | D | `is_thread_safe()` returns false after destroy. | IMPLEMENTED |
| GES-112 | `game_debuff` | D | `get_error()` remains callable and returns the thread-local diagnostic value. | IMPLEMENTED |
| GES-113 | `game_debuff` | D | `get_error_str()` remains callable and returns the diagnostic string. | IMPLEMENTED |
| GES-114 | `game_skill` | D | `get_error()` remains callable and returns the thread-local diagnostic value. | IMPLEMENTED |
| GES-115 | `game_skill` | D | `get_error_str()` remains callable and returns the diagnostic string. | IMPLEMENTED |
| GES-116 | `game_resistance` | D | `is_thread_safe()` returns false after destroy. | IMPLEMENTED |

Receiver-state follow-up count: **95**. Buff/debuff/skill state reads are based on the exact named registered operation bodies, not on similarly named helpers in another class. Safe diagnostics and optional-mutex methods are included only where their state-specific result is not directly asserted.

## Lifecycle argument guard gaps

These source guards inspect lifecycle state of the source object. Keep each source state and overload independent; the tested source must reach the intended abort helper. Do not initialize/destroy a destination in a way that causes destination-state handling to mask source-state validation.

| ID | Owner | Entry point / source state | Expected behavior | Existing-body reconciliation | Progress |
|---|---|---|---|---|---|
| GES-87 | `game_buff` | `initialize(const game_buff&)`, source U | Abort through source lifecycle guard. | No exact copy-initialize invalid-source body found. | IMPLEMENTED |
| GES-88 | `game_buff` | `initialize(const game_buff&)`, source D | Copy initialization propagates DESTROYED source state per implementation. | No direct destroyed-source copy-init body found. | IMPLEMENTED |
| GES-89 | `game_buff` | `initialize(game_buff&&)`, source U | Abort through move-source guard. | Existing self-move U is not a distinct-source test. | IMPLEMENTED |
| GES-90 | `game_buff` | `initialize(game_buff&&)`, source D | Propagate DESTROYED state. | No direct move-initialize destroyed-source body found. | IMPLEMENTED |
| GES-91 | `game_buff` | `move(source)`, source U and distinct from receiver | Abort. | Existing self-move U does not enter the source guard. | IMPLEMENTED |
| GES-92 | `game_buff` | `move(source)`, source D | Propagate DESTROYED state. | No direct destroyed-source move body found. | IMPLEMENTED |
| GES-93 | `game_debuff` | `initialize(const game_debuff&)`, source U | Abort through source lifecycle guard. | No exact invalid-copy source body found. | IMPLEMENTED |
| GES-94 | `game_debuff` | `initialize(const game_debuff&)`, source D | Propagate DESTROYED state. | No direct destroyed-source copy-init body found. | IMPLEMENTED |
| GES-95 | `game_debuff` | `initialize(game_debuff&&)`, source U | Abort through move-source guard. | No direct invalid move-init body found. | IMPLEMENTED |
| GES-96 | `game_debuff` | `initialize(game_debuff&&)`, source D | Propagate DESTROYED state. | No direct destroyed-source move-init body found. | IMPLEMENTED |
| GES-97 | `game_debuff` | `move(source)`, source U and distinct from receiver | Abort. | No direct distinct invalid-source move body found. | IMPLEMENTED |
| GES-98 | `game_debuff` | `move(source)`, source D | Propagate DESTROYED state. | No direct destroyed-source move body found. | IMPLEMENTED |
| GES-99 | `game_skill` | `initialize(const game_skill&)`, source D | Propagate DESTROYED state. | Existing invalid-copy body uses only an U source. | IMPLEMENTED |
| GES-100 | `game_skill` | `initialize(game_skill&&)`, source D | Propagate DESTROYED state. | Existing invalid move-init body uses only an U source. | IMPLEMENTED |
| GES-101 | `game_skill` | `move(source)`, source D | Propagate DESTROYED state. | Existing invalid `move` body uses only an U source. | IMPLEMENTED |
| GES-102 | `game_resistance` | `initialize(const game_resistance&)`, source U | Abort through source lifecycle guard. | No direct invalid-copy source body found. | IMPLEMENTED |
| GES-103 | `game_resistance` | `initialize(const game_resistance&)`, source D | Propagate DESTROYED state. | No direct destroyed-source copy-init body found. | IMPLEMENTED |
| GES-104 | `game_resistance` | `initialize(game_resistance&&)`, source U | Abort through move-source guard. | No direct invalid move-init body found. | IMPLEMENTED |
| GES-105 | `game_resistance` | `initialize(game_resistance&&)`, source D | Propagate DESTROYED state. | No direct destroyed-source move-init body found. | IMPLEMENTED |
| GES-106 | `game_resistance` | `move(source)`, source U and distinct from receiver | Abort. | No direct invalid-source move body found. | IMPLEMENTED |
| GES-107 | `game_resistance` | `move(source)`, source D | Propagate DESTROYED state. | No direct destroyed-source move body found. | IMPLEMENTED |

Lifecycle-argument follow-up count: **21**. Total rows in this document: **116** registrations. Existing init-twice, ordinary destroy/idempotency, successful reinitialize, self-move, source-mutex transfer, and uninitialized-source skill tests are excluded as covered.

## Reconciliation caveats

- For buff, some tests have historical duplicate FT_TEST names across files. The evidence unit here is the registered function body and exact method invocation, not the registration label alone. `test_game_buff_lifecycle_uninitialised_values.cpp` directly invokes the missing U operations listed there; do not count a second lexical duplicate as another behavior.
- `game_resistance`, `game_debuff`, and `game_skill` diagnostics intentionally abort only in UNINITIALISED; destroyed-state diagnostics are valid. Do not demand destroyed-state aborts for these methods.
- `disable_thread_safety()` is intentionally safe with no mutex for U/D states; only unasserted independent D/no-mutex results are proposed above.
- No argument-validation rows are added: these four classes' lifecycle overloads have receiver/source lifecycle guards, not nullable pointer parameters. Arithmetic edge behavior is covered in existing dedicated tests and is outside this lifecycle-only audit.
