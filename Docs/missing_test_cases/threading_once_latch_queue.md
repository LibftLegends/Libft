# Once, countdown latch and thread-safe queue cases

[Threading waiter handoff and barrier draft registrations](threading_handoff_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading queue allocation and transfer draft registrations](threading_queue_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading concurrency lifecycle draft registrations](threading_concurrency_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#threading_once_latch_queue-26) lists 26 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Source evidence comes from [threading_concurrency.cpp](../../Modules/Threading/threading_concurrency.cpp) and [concurrency.hpp](../../Modules/Threading/concurrency.hpp). Existing bodies are [once](../../Test/Test/test_pthread_once.cpp), [countdown latch](../../Test/Test/test_pthread_countdown_latch.cpp), and [thread-safe queue](../../Test/Test/test_pthread_thread_safe_queue.cpp). The queue is the std::deque-backed `ft_thread_safe_queue<T>`, separate from `ft_blocking_queue<T>` in the scheduler. Each ID denotes one registration. U is default-constructed, I is successfully initialized and D follows checked explicit destruction.

The existing once body covers first and repeated successful status callback, post-run has_run and ordinary destroy. Existing latch bodies cover final countdown and plain wait, timed timeout and a pre-cancelled token on a positive count. Existing queue bodies cover rvalue push, successful and empty try_pop, necessary ordinary plain pop behavior, timed timeout and a pre-cancelled token on an empty queue.

The [contract follow-up](threading_concurrency_contract_followup.md) adds separately specified lifecycle, allocator and wait-generation cases. Each abort test uses the [native fixture](errno_diagnostic_cases.md).

## Once lifecycle

| Case | Action | Expected result |
| --- | --- | --- |
| ON-L01 | Status callback on U | Require lifecycle abort before invoking the valid callback. |
| ON-L02 | Status callback on D | Require lifecycle abort before invoking the valid callback. |
| ON-L03 | Void callback on U | Require lifecycle abort before invoking the valid callback. |
| ON-L04 | Void callback on D | Require lifecycle abort before invoking the valid callback. |
| ON-L05 | Fresh has_run | Require lifecycle abort before querying the run flag. |
| ON-L06 | Duplicate initialize before first callback | Require lifecycle abort before resetting the initialized owner. |
| ON-L07 | Duplicate initialize after callback success | Require lifecycle abort before any reset of the already-run flag. |
| ON-L08 | Destroy U | Returns success, preserves U, and a later valid initialize and call work. |
| ON-L09 | Destroy D again | Returns success and remains available for reinitialization. |
| ON-L10 | Destroy a previously run instance | Returns success, sets D and resets the run flag as observed through a test state probe. |
| ON-L11 | Reinitialize after destroy | A previously used instance runs a new callback once. |

## Once callback outcomes

| Case | Action | Expected result |
| --- | --- | --- |
| ON-O01 | Failed status callback | Return FT_ERR_IO from the executed callback. The status propagates, has_run stays false and a retry runs. |
| ON-O02 | Empty status callback before first run | FT_ERR_INVALID_ARGUMENT and has_run stays false. |
| ON-O03 | Empty void callback before first run | FT_ERR_INVALID_ARGUMENT and has_run stays false. |
| ON-O04 | Empty status callback after successful run | The already-called guard returns success and has_run stays true. |
| ON-O05 | Empty void callback after successful run | The already-called guard returns success and has_run stays true. |
| ON-O06 | Repeated valid void callback | First call executes once and sets has_run. Second valid call returns success without execution. |
| ON-O07 | Two callers contend on once | Gate two callers into the same instance with valid status callbacks. Both calls succeed and one invocation is recorded. |

## Latch lifecycle and waits

| Case | Action | Expected result |
| --- | --- | --- |
| CL-L01 | count_down on U | Require lifecycle abort. |
| CL-L02 | count_down on D | Require lifecycle abort. |
| CL-L03 | wait on U | Require lifecycle abort. |
| CL-L04 | wait on D | Require lifecycle abort. |
| CL-L05 | wait_for on U | Require lifecycle abort with finite timeout. |
| CL-L06 | wait_for on D | Require lifecycle abort with finite timeout. |
| CL-L07 | Token wait on U | Require lifecycle abort with a valid uncancelled token. |
| CL-L08 | Token wait on D | Require lifecycle abort with a valid uncancelled token. |
| CL-L09 | Duplicate initialize | Start at three and reduce to two. Require lifecycle abort before overwriting the existing count. |
| CL-L10 | Destroy U | Succeeds, preserves U and leaves the count field zero. |
| CL-L11 | Repeated destroy D | Succeeds, preserves D and keeps the count field zero. |
| CL-L12 | Destroy I with outstanding count | Verify zero through a test state probe after the transition to D. |
| CL-L13 | Reinitialize D | After a used instance is destroyed, initialize with a different positive count and observe that count. |
| CL-L14 | Destroy while plain waiter is parked | Waiter returns FT_ERR_TERMINATED and completes while the fixture is still alive. |
| CL-L15 | Destroy while timed waiter is parked | The timed waiter returns FT_ERR_TERMINATED before its timeout. |
| CL-L16 | Destroy while valid-token waiter is parked | Token stays uncancelled and waiter returns FT_ERR_TERMINATED. |
| CL-L17 | Cancel after token waiter is parked | Wait returns FT_ERR_TERMINATED and the latch count is unchanged. |

## Latch operations

| Case | Action | Expected result |
| --- | --- | --- |
| CL-O01 | Initialize with zero | Succeeds, count is zero and plain wait can return immediately. |
| CL-O02 | Count down from two | Succeeds and leaves one outstanding. |
| CL-O03 | Count down at zero | Succeeds without underflow. |
| CL-O04 | Timed wait when count already zero | Succeeds even with timeout zero. |
| CL-O05 | Valid-token wait when count already zero | Succeeds with an uncancelled token. |
| CL-O06 | Final countdown wakes a timed waiter | Verified parked wait completes successfully before its deadline. |
| CL-O07 | Final countdown wakes a valid-token waiter | Wait completes with token still uncancelled. |
| CL-O08 | Invalid token uses plain latch wait | Use an already released latch. The call with an invalid default token succeeds. |

## Queue lifecycle

| Case | Action | Expected result |
| --- | --- | --- |
| TQ-L01 | Const push on U | Require lifecycle abort. Pass valid ordinary input and observe no copy or move before the abort. |
| TQ-L02 | Const push on D | Require lifecycle abort. Pass valid ordinary input and observe no copy or move before the abort. |
| TQ-L03 | Rvalue push on U | Require lifecycle abort. Pass valid ordinary input and observe no copy or move before the abort. |
| TQ-L04 | Rvalue push on D | Require lifecycle abort. Pass valid ordinary input and observe no copy or move before the abort. |
| TQ-L05 | try_pop on U | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L06 | try_pop on D | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L07 | Plain blocking_pop on U | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L08 | Plain blocking_pop on D | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L09 | Timed pop on U | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L10 | Timed pop on D | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L11 | Token blocking_pop on U | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L12 | Token blocking_pop on D | Require lifecycle abort. Pass real output storage and use valid timeout or token where applicable. |
| TQ-L13 | Duplicate initialize on populated I | Require lifecycle abort before clearing the existing queue. |
| TQ-L14 | Destroy U | Returns success, preserves U and permits valid initialization later. |
| TQ-L15 | Destroy D again | Second destroy returns success. |
| TQ-L16 | Destroy I holding an owned value | With no external ownership, explicit destroy releases the queued value exactly once. |
| TQ-L17 | Reinitialize D | Queue starts empty after explicit destroy of an earlier populated generation and can accept a new item. |
| TQ-L18 | Destroy while plain pop is parked | Waiter returns FT_ERR_TERMINATED with output sentinel preserved. |
| TQ-L19 | Destroy while timed pop is parked | Wait returns FT_ERR_TERMINATED with output sentinel preserved before its timeout. |
| TQ-L20 | Destroy while valid-token pop is parked | Token remains uncancelled and waiter returns FT_ERR_TERMINATED with output sentinel preserved. |
| TQ-L21 | Destructor on I holding an owned value | Scope exit without waiting consumers or explicit destroy releases the queued value exactly once. |

## Queue operations

| Case | Action | Expected result |
| --- | --- | --- |
| TQ-O01 | Null output for try_pop | Returns FT_ERR_INVALID_POINTER from a populated I queue and preserves the item. |
| TQ-O02 | Null output for plain blocking_pop | Returns FT_ERR_INVALID_POINTER and leaves a populated I queue unchanged. |
| TQ-O03 | Null output for timed pop | Returns FT_ERR_INVALID_POINTER with finite timeout and preserves the item. |
| TQ-O04 | Null output for valid-token pop | Valid uncancelled token, FT_ERR_INVALID_POINTER, item preserved. |
| TQ-O05 | Successful const push | Pass a distinct const lvalue and observe copied value with caller object unchanged. |
| TQ-O06 | Timed pop with a value already present | Succeeds with timeout zero and consumes exactly one item. |
| TQ-O07 | Timed pop after a verified wait | Add an item after the timed waiter has parked and verify it wakes with that value before its deadline. |
| TQ-O08 | Valid-token pop after a verified wait | Push after an uncancelled token waiter parks and verify wake and consumption. |
| TQ-O09 | Cancel after a token pop has parked | Wait returns FT_ERR_TERMINATED with output unchanged. |
| TQ-O10 | Invalid token uses plain queue pop | Use a preloaded queue and invalid default token. Pop succeeds with the queued value. |
| TQ-O11 | Copy construction throws during const push | Configure the element copy constructor to count and throw std::bad_alloc once with deque allocations permitted. Verify one throw, FT_ERR_NO_MEMORY, prior queue contents and successful retry. |
| TQ-O12 | Move construction throws during rvalue push | Use a separate move-constructor flag. Throw before mutating the caller value, then verify FT_ERR_NO_MEMORY, prior queue contents and successful retry. |
| TQ-O13 | Deque allocation fails during const push | Use a trivially copying value with known prior deque contents. At the confirmed growth checkpoint, deny the allocation and verify FT_ERR_NO_MEMORY, prior contents and successful retry. |
| TQ-O14 | Deque allocation fails during rvalue push | Exercise the rvalue overload with a trivially moving value and confirm the exact deque allocation fault and rollback. |

## Shared fixture requirements

- For destroy and cancellation wake tests, a worker setting a flag before calling the API cannot prove it entered the condition wait. Add a test-build-only acknowledgement at the wait boundary, observed under the owner's mutex, and use bounded cleanup that keeps the object alive until all workers have exited. Use a valid uncancelled token at setup and restore or destroy local fixtures before assertions.
- For resource cleanup, track a lifetime independent of element copies using a shared probe with one final destructor. Release the external strong reference before the action. Hold no waiter across owner destruction.
- For deque allocation, verify the global C++ allocation hook is active in the actual link image. Determine the next allocation boundary using an allocation record on the same supported toolchain. Set the CMA cap only around the target push, save the denial record before clearing the cap and assert the failure came from deque growth rather than value setup or its copy/move constructor. A std::deque capacity inferred from element count is insufficient.
- During the current review, do not exercise artificial system exhaustion or concurrent entry after an owner has been destroyed. Queue initialization currently does not take the queue mutex. Concurrent reinitialization before a parked waiter observes the destroy transition, queue query policies in U/D, cancelled-token versus ready-value precedence, and state on an initial uninitialized destroy need contract review. Throwing move assignment into a pop output also needs a policy decision because the method is noexcept.

## Existing registrations to strengthen

- **CL-S01.** The current countdown wake body sleeps before count_down. Preserve its result assertions and replace the sleep with proof that the worker has reached the wait boundary.
- **TQ-S01.** The current plain queue pop wake body also sleeps. Preserve its assertions and establish parking before push so the body actually exercises the notification path.

## Count

78 new missing cases (49 lifecycle and 29 ordinary) and two existing registrations to strengthen. No historical MISSING parent is retired.
