# Cancellation state, source, token and async cases

[Threading asynchronous cancellation draft registrations](threading_async_cancellation_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading cancellation owners draft registrations](threading_cancellation_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#threading_cancellation-48) lists 48 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Evidence comes from [cancellation.hpp](../../Modules/Threading/cancellation.hpp), [threading_cancellation.cpp](../../Modules/Threading/threading_cancellation.cpp), [concurrency.hpp](../../Modules/Threading/concurrency.hpp), [callback tests](../../Test/Test/test_template_cancellation_callbacks.cpp), and [async cancellation tests](../../Test/Test/test_pthread_async_cancellation.cpp). The direct bodies verify one state move from I to U, late token callback, source cancellation and numeric/text error queries already gated on the expected states. Async value tests verify an active token and a pre-cancelled token. Each new ID denotes one test registration. U is default constructed, I is initialized and D follows checked explicit destruction.

Tokens borrow the state pointer. Use or inspect an associated token only while an owner still owns that state. Drop tokens before replacing/destroying their owner, except for a source move whose receiver demonstrably takes and retains the same ownership. For abort cases, use the existing lifecycle harness with fully constructed receivers and arrange cleanup outside any Windows signal jump. Use the repository's test-build inspection convention for private fields that need exact state checks.

## Current method guards

| U case | D case | Owner | Call |
| --- | --- | --- | --- |
| CAN-STG01-U | CAN-STG01-D | State | `register_callback(valid_callback)` aborts |
| CAN-STG02-U | CAN-STG02-D | State | `request_cancel()` aborts |
| CAN-STG03-U | CAN-STG03-D | State | `is_cancelled()` aborts |
| CAN-STG04-U | CAN-STG04-D | State | `enable_thread_safety()` aborts |
| CAN-SOG05-U | CAN-SOG05-D | Source | `get_token()` aborts |
| CAN-SOG06-U | CAN-SOG06-D | Source | `request_cancel()` aborts |
| CAN-SOG07-U | CAN-SOG07-D | Source | `is_cancellation_requested()` aborts |

## Move source guards

| U receiver case | I receiver case | D receiver case | Source used by the move |
| --- | --- | --- | --- |
| CAN-STM-U | CAN-STM-I | CAN-STM-D | A distinct U cancellation state triggers its move-source abort. |
| CAN-SOM-U | CAN-SOM-I | CAN-SOM-D | A distinct U cancellation source triggers its move-source abort. |

## Cancellation state transitions

| Case | Action | Expected outcome |
| --- | --- | --- |
| CAN-SL01 | Plain initialize on I | Aborts at duplicate-initialize guard. |
| CAN-SL02 | Destroy U | Returns success. A later initialize works. |
| CAN-SL03 | Destroy D again | Returns success. |
| CAN-SL04 | Explicit destroy with a queued capture | Destroys the queued sole-owned probe exactly once without running the callback. |
| CAN-SL05 | Destructor with a queued capture | Releases the sole-owned probe without executing the callback or calling destroy explicitly. |
| CAN-SL06 | Reinitialize after explicit destruction | Previous cancellation flag is reset and only newly registered callbacks run. |
| CAN-SL07 | Move I source into I receiver | Replaces a receiver with a distinct callback. Only the source callback is dispatched on subsequent receiver cancellation. The old receiver capture is released. |
| CAN-SL08 | Move I source into explicitly destroyed receiver | Receives the callback and can cancel normally. |
| CAN-SL09 | Move cancelled I source into U | Receiver is already cancelled and a subsequently registered valid callback runs immediately. |
| CAN-SL10 | Self-move I | Returns success and preserves the exact pending callback, which runs once on cancellation. |
| CAN-SL11 | Self-move U | Aborts at the source check before self handling. |
| CAN-SL12 | Enable safety twice | Second call returns FT_ERR_ALREADY_INITIALISED, and the original synchronization remains usable. |
| CAN-SL13 | Disable safety twice | Both calls succeed and normal cancellation still works without a mutex. |
| CAN-SL14 | Enable safety with outer-object allocation denial | Use a cap below sizeof(pt_recursive_mutex) during only the call. Verify the denied CMA request and FT_ERR_NO_MEMORY with no mutex published. Retry succeeds. |
| CAN-SL15 | Enable safety with nested native allocation denial | Arm the one-shot recursive mutex native flag after successful initialization. Verify consumption, FT_ERR_NO_MEMORY, no mutex published and successful retry. |
| CAN-SL16 | Move with destination vector growth allocation denied | Use nine constructible tiny callbacks and a cap that admits each small target clone but denies the first heap-backed callback array. Confirm growth allocation recorded and receiver ends D. Source retains all nine callbacks in order and can be cancelled normally. |

## Cancellation source transitions

| Case | Action | Expected outcome |
| --- | --- | --- |
| CAN-OL01 | Plain initialize on I | Aborts at duplicate-initialize guard. |
| CAN-OL02 | Destroy U | Returns success. A later initialize works. |
| CAN-OL03 | Destroy D again | Returns success. |
| CAN-OL04 | Explicit destroy with a queued capture | Releases the queued sole-owned probe without running its callback. |
| CAN-OL05 | Destructor with a queued capture | Releases the state and queued sole-owned probe without invoking the callback. |
| CAN-OL06 | Initialize after explicit destroy | Returns success. A new token is valid and starts uncancelled, after discarding all tokens from the old state. |
| CAN-OL07 | Initialize with outer-state allocation denial | Use a cap below sizeof(ft_cancellation_state) during only initialize. Verify CMA denial, FT_ERR_NO_MEMORY and receiver D with null state. Retry succeeds. |
| CAN-OL08 | Move I into U | A token obtained from source before move stays usable while receiver owns the same state. Cancelling via receiver is observed by that token. |
| CAN-OL09 | Move I into I | Receiver's prior queued capture is released and its new token observes cancellation from the moved state. No outstanding token from the replaced receiver is queried. |
| CAN-OL10 | Move I into D | Receiver gets the original state and a fresh token reports the original cancellation flag. |
| CAN-OL11 | Self-move I | Returns success and the existing valid token still sees state changes. |
| CAN-OL12 | Self-move U | Aborts at the source check before self handling. |
| CAN-OL13 | Reinitialize moved-from source | After ownership has transferred to a live receiver, moved-from source acquires a new uncancelled state without changing the receiver. |

## Operational cases

For lock errors use an initialized, already-enabled state and the recursive mutex lock override. Restore it before state assertions, capture checks and cleanup. For allocation failures, use a small test-specific cap, clear the failure record before the target call and snapshot it before subsequent allocations. The denied allocation size must uniquely identify the intended checkpoint. Use separate capture probes with externally visible destruction and no production-state manipulation.

| Case | Owner | Action | Expected outcome |
| --- | --- | --- | --- |
| CAN-O01 | State | Empty callback before cancellation | FT_ERR_INVALID_ARGUMENT and no callback runs. |
| CAN-O02 | State | Empty callback after cancellation | FT_ERR_INVALID_ARGUMENT even though normally a late valid callback would run immediately. |
| CAN-O03 | State | Repeat cancellation | Pending callback runs once across both requests. |
| CAN-O04 | State | Order of multiple callbacks | Three distinct pre-registered callbacks run exactly once in registration order. |
| CAN-O05 | State | Cancel with empty callback list | Succeeds and reports cancellation requested. |
| CAN-O06 | State | Register while mutex acquisition fails | Use an initialized state with safety enabled and a valid callback. Return injected status. After resetting the hook, cancel and confirm the rejected callback never runs. |
| CAN-O07 | State | Cancel while mutex acquisition fails | With a pending callback, return injected status and preserve uncancelled state and callback. After restore, retry runs the pending callback once. |
| CAN-O08 | State | Error query after a failed cancellation | With safety enabled, establish the exact recursive lock error, reset the hook and verify get_error_str returns the text for that failure before calling other operations. |
| CAN-O09 | State | Register with callback-vector growth denied | Fill eight inline slots before the test cap. The ninth registration attempts growth, returns FT_ERR_NO_MEMORY and preserves existing slots. Observe the allocation record before retry. Use a trivially small callable and verify the denied request size targets storage, not cloning. |
| CAN-O10 | Source | Repeat cancellation via source | A valid token registers a callback before request. Repeating the source request produces no second invocation. |
| CAN-O11 | Token | Default validity | Default token is invalid. |
| CAN-O12 | Token | Default cancel query | Default token reports no cancellation. |
| CAN-O13 | Token | Default callback registration | Default token returns FT_ERR_INVALID_ARGUMENT for a valid callback and does not invoke it. |
| CAN-O14 | Token | Copy from valid token | Both tokens observe state changes while the same source remains alive. |
| CAN-O15 | Token | Copy from invalid token | Both tokens remain invalid. |
| CAN-O16 | Token | Move from valid token | Moved-from token is invalid and destination observes cancellation while source owner is alive. |
| CAN-O17 | Token | Move from invalid token | Destination and moved-from token remain invalid. |
| CAN-O18 | Token | Register before owner cancels | Registration through a valid token succeeds, does not run inline, and runs once upon owner request. |
| CAN-O19 | Async | Invalid token value-returning submission | pt_async succeeds and the detached computation publishes a known result with one execution. Observe completion with a bounded wait. |

## Findings that require source or fixture work

- Source and state move currently abort on a D source. The later explicit source-state rule in AGENTS allows destroyed-state propagation. Track independent D-to-U, D-to-I, D-to-D and D self-move checks for each owner after resolving that discrepancy. Fresh destroy also sets D, unlike the generic no-op state rule.
- Moving a state clears the source callback vector and sets the outer state D. Clearing the vector leaves the vector itself I, so reinitialization of the moved-from state reaches its duplicate vector initialization guard. Preserve a state-reuse regression requirement after correcting the two lifecycle states. This differs from moving the owning source pointer.
- Allocation failure in a callback clone can construct an empty ft_function while ft_vector reports successful construction. Registration and moving a state that owns callbacks both depend on that operation. Verify a separate exact status-and-rollback case for each after the callback copy path can signal failure. Keep the already enumerated callback-array allocation cases distinct.
- The void cancellation-aware async overload forwards to the generic PThread async implementation, which passes the callable result as an argument to set_value. Source inspection finds no void-specific lower overload. Once fixed, independently verify active and pre-cancelled void submissions. Checking cancellation between submission and invocation for both result types also needs an explicit worker-entry gate. The source and promise must live through worker completion.
- Optional synchronization protects individual state operations. Concurrent lifetime changes are outside these fixtures. Callback throwing, destruction of a mutex while active, and propagation of cancellation-source errors to its own TLS need contract review.

| Case awaiting a source or fixture change | Independent outcome |
| --- | --- |
| CAN-X01 | Move a D state into U and propagate D. |
| CAN-X02 | Move a D state into I and release the old receiver's callbacks before propagating D. |
| CAN-X03 | Move a D state into D and preserve D. |
| CAN-X04 | Self-move a D state and preserve D. |
| CAN-X05 | Move a D source into U and propagate D. |
| CAN-X06 | Move a D source into I and release the old receiver's owned state before propagating D. |
| CAN-X07 | Move a D source into D and preserve D. |
| CAN-X08 | Self-move a D source and preserve D. |
| CAN-X09 | Destroy a U cancellation state and preserve U. |
| CAN-X10 | Destroy a U cancellation source and preserve U. |
| CAN-X11 | After a successful state move, initialize the moved-from state and register a new callback. Both state and vector must be ready for initialization. |
| CAN-X12 | Deny callback clone allocation within an existing inline slot during registration. Report allocation failure and preserve the prior registered callbacks. |
| CAN-X13 | Deny callback clone allocation during state move within inline capacity. Report allocation failure, leave receiver D and preserve source callbacks. |
| CAN-X14 | Active void async submission compiles and publishes completion after one callback execution. |
| CAN-X15 | Pre-cancelled void async submission compiles and completes without running the callback. |
| CAN-X16 | Cancelling a value-returning submission at the worker-entry gate publishes the existing default value and skips the callback. |
| CAN-X17 | Cancelling a void submission at the worker-entry gate publishes completion and skips the callback. |

## Count

68 individually specified missing cases (49 lifecycle and 19 ordinary). No historical MISSING parent is retired. The 17 source and fixture follow-ups are tracked separately.
