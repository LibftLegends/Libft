# Scheduler submission staging and rollback

[Threading scheduler submission draft registrations](threading_scheduler_submission_drafts.md) are awaiting compilation and execution. The original audit follows.

The [scheduler templates](../../Modules/Threading/task_scheduler.hpp) prepare the promise, shared ownership, worker capture, callable wrapper, and queue or timer entry in stages. The [scheduler guard ledger](task_scheduler_lifecycle_guards.md) already specifies denial of the first allocation for each public submission mode. The [runtime operation cases](threading_scheduler_operations_followup.md) separately target native locks and later execution transitions.

Use the existing CMA controller and prepare the idle scheduler outside the failure scope. Arm only the named allocation or scoped operation, capture its identity and recorded ordinal, then check caller outputs, live objects and whether any task was published. Use a separate deterministic admission indicator and a bounded observer. A rejected asynchronous operation must not leave the caller with a future that can never become ready or a handle that claims to own an unscheduled task.

| ID | Independent case and expected result |
|---|---|
| TH-SF-01 | Let `submit()` allocate its raw promise. Fail the subsequent Libft shared-pointer reference-count allocation at adoption. Require FT_ERR_NO_MEMORY, release of the original promise, unmodified initially unbound output and no queued work. Shared-pointer reset does not take ownership on failure. |
| TH-SF-02 | Allow promise adoption in `submit()`, then fail allocation of the capture wrapper. Require FT_ERR_NO_MEMORY, no publication and no change to the caller's initially unbound output. |
| TH-SF-03 | Let the raw capture wrapper allocation succeed in `submit()`, then fail constructing its outer std::shared_ptr control block. Require FT_ERR_NO_MEMORY and immediate release of the raw wrapper and temporary ownership. |
| TH-SF-04 | Let all submit ownership stages succeed, then deny the queued callable's ft_function allocation. Require FT_ERR_NO_MEMORY before queue admission, unchanged output and no empty callable dispatch. |
| TH-SF-05 | Permit actual callable allocation in `submit()`, then fail the actual immediate-queue node allocation. Require FT_ERR_NO_MEMORY and intact output state, and verify a clean retry completes. The similarly named existing test calls `schedule_after()` under its fault and hits that operation's first promise allocation. |
| TH-SF-06 | Let immediate queue insertion succeed, then fail only the post-insertion metric update. Require successful submission, a usable future and exactly one callback. A diagnostic accounting fault must not report rejection after the worker can already consume the task. |
| TH-SF-07 | In `schedule_after()` let the promise allocate, then fail its Libft reference-count allocation. Require no task or published result and release of the original promise. |
| TH-SF-08 | In `schedule_after()` fail the task-state object allocation after promise ownership is prepared. Require rejection, release of the promise and absent scheduled work. |
| TH-SF-09 | In `schedule_after()` let the task state allocate, then deny allocation of its Libft reference count. Require release of both task state and promise, and no result publication. |
| TH-SF-10 | In `schedule_after()` let handle prerequisites succeed, then fail the raw worker capture allocation. Require rejection with no active handle or unresolved returned future. |
| TH-SF-11 | In `schedule_after()` deny the outer std::shared_ptr control block after raw capture allocation succeeds. Require the precise allocation error surfaced by the migrated API, real cleanup and no callback. |
| TH-SF-12 | In `schedule_after()` deny copying the valid callable into its ft_function. Require a failed submission with no callback invoked synchronously on the caller's thread. The current source runs the callback inline after this failure. |
| TH-SF-13 | In `schedule_after()` fill the actual scheduled vector to its observed reserve boundary and deny the next growth after fully preparing the task. Require preserved previously scheduled entries and precise rejection of the new task, with no synchronous callback. |
| TH-SF-14 | In `schedule_every()` let the state object allocate and fail the subsequent Libft reference count. Require a failed submission, release of the original state and no handle publication. |
| TH-SF-15 | In `schedule_every()` let the state and shared ownership succeed, then deny the ft_function allocation. Require failed submission and no active handle. |
| TH-SF-16 | Deny actual scheduled-vector growth during `schedule_every()` with a valid prepared periodic entry. Require failed submission and preservation of preexisting entries; verify no empty or false-valid handle is published. |
| TH-SF-17 | Reject a zero interval for periodic scheduling before native worker or heap operations for that submission. Require a reportable invalid-argument result and no invocation. Current source can enqueue it as an immediate nonrepeating task. |
| TH-SF-18 | Reject a negative interval for periodic scheduling before publishing any timer entry. Require the same invalid-argument status with no invocation. |
| TH-SF-19 | Reject a positive period that truncates to zero milliseconds under the current API resolution. A sub-millisecond supported alternative would need explicit timer-resolution semantics. Verify it does not silently become one-shot work. |
| TH-SF-20 | Use an unsigned integral millisecond duration just beyond the signed internal range and require rejection before conversion can turn it into early work. Keep the fixture local and do not wait for the nominal duration. |
| TH-SF-21 | Use the same bounded out-of-range conversion input for `schedule_after()`. Require rejection and unchanged timer state before any clock wait. |
| TH-SF-22 | Select the timer's actual callable-clone allocation after it has extracted a valid accepted one-shot task, before dispatch. Require one completion through the timer fallback and no duplicate queue delivery. TS-OP-04 targets the independent queue insertion fallback after a successful clone. |
| TH-SF-23 | Select a periodic task's scheduled-heap reinsert failure after one real completed iteration. Verify its retained handle reaches an observable cancelled or terminal failure state and no later work is silently promised. Existing periodic cancellation bodies use successful reinsertion. |
| TH-SF-24 | Finish one-shot scheduling with a void result and confirm empty return is published exactly once; the existing one-shot body directly verifies a value result. |

TH-SF-17–21 specify the accepted scheduling input domain. A rejected unrepresentable or nonpositive periodic interval must not behave as ordinary immediate work. Continue to accept supported positive intervals and ordinary immediate one-shot scheduling.

**Strengthen TH-SF-S01.** The current queue-failure recovery body calls `schedule_after()` with an allocation ceiling of one byte. Its failure happens on the raw promise before any queue or timer insertion. Verify that allocation stage, the exact number of callbacks, and the valid retry in the existing body. TH-SF-05 and TH-SF-13 independently target the two actual queue/heap insertion boundaries.

**Count.** 24 missing cases, including 16 ownership or failure rollback cases (TH-SF-01–05, 07–16 and 23) and eight ordinary cases. One existing-body correction. Native execution is pending.
