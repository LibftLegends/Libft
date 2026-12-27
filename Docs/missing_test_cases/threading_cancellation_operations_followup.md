# Cancellation state, source, and token operations follow-up

[Threading cancellation owners draft registrations](threading_cancellation_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

This focused follow-up reconciles the cancellation operation ledger against the authoritative lifecycle and `_last_error` rules in [AGENTS.md](../../AGENTS.md), the implementation in [cancellation.hpp](../../Modules/Threading/cancellation.hpp) and [threading_cancellation.cpp](../../Modules/Threading/threading_cancellation.cpp), and the registered bodies in [callback tests](../../Test/Test/test_template_cancellation_callbacks.cpp), [thread-pool tests](../../Test/Test/test_thread_pool.cpp), [barrier tests](../../Test/Test/test_pthread_barrier.cpp), [latch tests](../../Test/Test/test_pthread_countdown_latch.cpp), and [queue tests](../../Test/Test/test_pthread_thread_safe_queue.cpp). It does not cover `pt_async`; that audit is separate.

## Scope and evidence

The existing [cancellation ledger](threading_cancellation.md) specifies 68 missing cases (49 lifecycle and 19 operational) and tracks 17 source/fixture follow-ups. This document promotes 11 distinct lifecycle/operation cases from that follow-up list: CAN-X01–CAN-X08 and CAN-X11–CAN-X13. CAN-X09 and CAN-X10 are count-neutral corrections to already-counted CAN-SL02 and CAN-OL02. CAN-X14–CAN-X17 are outside this review. Therefore this follow-up adds 11 registrations to the prior 68-case total; no existing MISSING row is retired.

Registered cancellation-related bodies checked here: four in `test_template_cancellation_callbacks.cpp`; three in `test_thread_pool.cpp` (skip, allow, and callback-trigger cases); one in each barrier, countdown-latch, and thread-safe-queue file. The two bodies in `test_pthread_async_cancellation.cpp` are excluded. None covers destroyed-source moves, fresh-U state preservation after destroy, reuse of a moved-from state, or callback-clone allocation failure. Existing callbacks-after-request checks one successful state move, callback execution, and a successful state `get_error()`; source future-token coverage checks cancellation and late callback behavior. The error-query bodies check valid I/D access and U aborts, but do not induce a non-success status then verify exact status propagation/reset.

Use only distinct fully constructed ordinary state/source instances and small valid callables. Destroyed source values are created by ordinary explicit destroy. For abort checks, use the existing lifecycle harness and keep cleanup outside a Windows signal-jump region. Tokens remain borrowed: use them only while their state owner remains alive, except where an owner move demonstrably transfers the same state to a live receiver.

## Promoted cases

| Case | Fixture and exact call | Expected result |
| --- | --- | --- |
| CAN-X01 | Default-constructed U state receiver; separate source state is explicitly destroyed; call `receiver.move(source)`. | Success; receiver becomes D. |
| CAN-X02 | Initialized receiver with one queued callback; separate source state is explicitly destroyed; call `receiver.move(source)`. | Success; old receiver callback capture is released; receiver becomes D. |
| CAN-X03 | Explicitly destroyed receiver and distinct explicitly destroyed source state; call `receiver.move(source)`. | Success; receiver remains D. |
| CAN-X04 | Explicitly destroyed state; call `state.move(state)`. | Success; state remains D. |
| CAN-X05 | Default-constructed U source receiver; distinct source is explicitly destroyed; call `receiver.move(source)`. | Success; receiver becomes D. |
| CAN-X06 | Initialized source receiver owns an initialized state with a queued callback; distinct source is explicitly destroyed; call `receiver.move(source)`. | Success; replaced owned state and its queued capture are released; receiver becomes D. Do not query tokens borrowed from the replaced state. |
| CAN-X07 | Explicitly destroyed receiver and distinct explicitly destroyed source; call `receiver.move(source)`. | Success; receiver remains D. |
| CAN-X08 | Explicitly destroyed source; call `source.move(source)`. | Success; source remains D. |
| CAN-X11 | Initialize a state, move it into a distinct U receiver, then call `initialize()` on the moved-from state, register one valid callback, and cancel it. | Reinitialization and registration succeed; callback runs once. Source currently clears its callback vector but leaves that member vector initialized, so its subsequent `initialize()` hits the vector's duplicate-initialize guard. |
| CAN-X12 | Initialize a state; register one callback with a valid small capturing callable; arm the CMA failure controller for the next allocation; call `register_callback(second_valid_callback)` while the callback vector still has inline capacity. | Report `FT_ERR_NO_MEMORY`; preserve the first callback and do not store/run an empty second callback. Source currently returns success because `ft_function` copy construction silently becomes empty and vector construction reports success. |
| CAN-X13 | Initialize a source state and register one valid callback; initialize a distinct receiver; arm the CMA failure controller for the next allocation; call `receiver.move(source_state)` while the receiver's vector is within inline capacity. | Report `FT_ERR_NO_MEMORY`; receiver ends D and source remains initialized with its callback intact. Source currently treats the failed callable clone as a successful empty callback insertion, then clears and destroys the source. |

For CAN-X12/X13, `ft_function::clone` uses `new (std::nothrow) FunctionType(*function)`. The repository's global `operator new`/nothrow overload routes to `cma_malloc`, and `test_cma_failure_controller_fail_next(..., TEST_CMA_FAILURE_ALLOCATE)` deterministically denies that allocation. Fixture setup and callable construction must finish before arming the controller. Check the controller's allocation attempt count after the targeted call, then end the controller before assertions that might allocate or before cleanup. The vector is within inline capacity, so no callback-array growth is part of these cases. `ft_function` copy construction currently leaves the destination empty when clone returns null; `ft_vector` does not observe this and reports success, making the current unexpected return and lost callback directly observable.

## Count-neutral lifecycle corrections

CAN-X09 is already represented by CAN-SL02, and CAN-X10 by CAN-OL02. Keep one registration for each existing row and strengthen its expected state: `destroy()` on a fresh U cancellation state/source returns `FT_ERR_SUCCESS` and preserves U; a later `initialize()` succeeds. The current bodies set `_initialised_state` to D in both U destroy branches, contrary to the authoritative no-op rule. Do not add two additional cases for these same calls.

## `_last_error` assertions to fold into existing cases

AGENTS.md requires every user-callable method other than getters/constructors/destructors to set the class thread-local error to success or the exact returned error on every exit. The state class only calls `set_error()` in `request_cancel`; `register_callback`, `is_cancelled`, `initialize`, `destroy`, `move`, and thread-safety helpers return without consistently updating it. The source class exposes `set_error()` and getters but its public methods never call `set_error()`. Tokens have no `_last_error` channel and are not part of this assertion set.

Add these postconditions to the matching rows in the existing ledger rather than counting them as duplicate tests. For state assertions, first seed a non-success status on the same thread by enabling safety on an initialized state, injecting a lock failure into `request_cancel()`, and then clearing the lock hook before the operation under test. Because `_last_error` is class-wide thread-local state, this distinguishes a real reset from its default success value. This seed is not available through the public source API; do not pretend that a source getter alone proves its setter ran.

| Existing row(s) | Add/verify exact status |
| --- | --- |
| CAN-O01, CAN-O02 | After each invalid callback return, `state.get_error()` equals `FT_ERR_INVALID_ARGUMENT`. |
| CAN-O04, CAN-O05 | Successful callback registration/cancellation exits leave `state.get_error()` equal to `FT_ERR_SUCCESS`. |
| CAN-O06 | After the injected lock error, `state.get_error()` equals the exact injected lock error; the later successful cancel/reset leaves it `FT_ERR_SUCCESS`. |
| CAN-O07, CAN-O08 | Failed cancel exposes the exact lock error through both numeric and text getters; a successful retry resets numeric status to `FT_ERR_SUCCESS`. CAN-O08 already checks text, so retain one text assertion. |
| CAN-O09 | Failed callback-vector growth sets exact `FT_ERR_NO_MEMORY`; subsequent successful operation resets it to success. |
| CAN-SL02/03/04/06/07/08/09/10/12/13/14/15/16; CAN-OL02/03/04/06/07/08/09/10/11/13 | Where the public lifecycle/move/safety operation returns, query the still-queryable object and require the operation's exact error or success. Seed state TLS first using the lock-failure path above. For moved/destroyed states, getters remain permitted by the lifecycle contract. |

CAN-OL07 already provides a public source setup failure. After the selected allocation denial, read `get_error()` on that destroyed source and require FT_ERR_NO_MEMORY. Then retry initialization and require a reset to FT_ERR_SUCCESS. Both assertions fit the same registration and distinguish correct error publication from an unchanged initial success value. Use the same exact-operation principle for other existing source rows.

## Thread-safety and operation boundary

State callback storage and cancellation flag are mutable shared state. Existing mutex-oriented CAN-O06–CAN-O08 cases exercise lock failure and retry for ordinary public operations. These fixtures do not race destroy/move against active operations: optional operation locking does not establish a safe concurrent lifetime transition, and such a fixture would exceed the stated synchronization contract. Token operations delegate to the live owner; a default token's validity/query/registration cases CAN-O11–CAN-O13 and valid-token alias/callback cases CAN-O14–CAN-O18 are already enumerated and are not duplicated here.

## Follow-up disposition

| Previously held item | Disposition in this document |
| --- | --- |
| CAN-X01–CAN-X08 | Promoted as eight independent D-source propagation cases under the explicit lifecycle source-state rule. |
| CAN-X09–CAN-X10 | Folded into existing CAN-SL02/CAN-OL02; count-neutral expected-state correction. |
| CAN-X11 | Promoted as one moved-from-state reinitialization and callback-use case. |
| CAN-X12–CAN-X13 | Promoted as two clone-allocation failure/rollback cases with the existing CMA failure controller and global-new route. |
| CAN-X14–CAN-X17 | Excluded; async review is handled separately. |

**Count:** 11 new independent cases in this follow-up; 2 count-neutral corrections; no source changes or tests were made.
