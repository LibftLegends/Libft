# Once, latch, barrier and deque-backed queue contract follow-up

[Threading waiter handoff and barrier draft registrations](threading_handoff_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading queue allocation and transfer draft registrations](threading_queue_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading concurrency lifecycle draft registrations](threading_concurrency_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

These cases extend the [once, latch and queue](threading_once_latch_queue.md) and [barrier](thread_owner_barrier_cancel.md) inventories. Current bodies were inspected in the registered [once](../../Test/Test/test_pthread_once.cpp), [latch](../../Test/Test/test_pthread_countdown_latch.cpp), [barrier](../../Test/Test/test_pthread_barrier.cpp), and [queue](../../Test/Test/test_pthread_thread_safe_queue.cpp) suites. The relevant implementations are [threading_concurrency.cpp](../../Modules/Threading/threading_concurrency.cpp) and [concurrency.hpp](../../Modules/Threading/concurrency.hpp).

Use the [native lifecycle fixture](errno_diagnostic_cases.md) for guarded receiver calls. For delayed waits, use a test-build acknowledgement at the wait transition and keep the class object and output alive until every waiter has completed. For destroy/reinitialize cases, hold the old waiter before it reacquires or rechecks state, complete the two lifecycle operations on the other thread, then release it. Record the observed generation, last wake status and postconditions before resetting the fixture.

| ID | Independent case and expected result |
|---|---|
| TH-CU-01 | Call plain `ft_barrier::arrive_and_wait()` on D. Require lifecycle abort. The repeated-destroy/reuse body currently asserts a return code at this call; move the invalid invocation to its own test and keep the reuse body on legitimate states. |
| TH-CU-02 | Call token-enabled barrier arrival with a pre-cancelled valid token as the only participant. Require FT_ERR_TERMINATED before completing a generation; an ensuing ordinary arrival must still complete its own generation. The existing pre-cancelled test uses two participants and exercises the wait-loop path. |
| TH-CU-03 | Park a plain barrier waiter in an old generation. Destroy and reinitialize the still-live barrier before giving the waiter a chance to recheck state. Old arrival returns FT_ERR_TERMINATED and does not advance the replacement barrier. |
| TH-CU-04 | Repeat the old-generation barrier case through the valid-token overload. Keep the token uncancelled so the result identifies destruction. |
| TH-CU-05 | Park a plain latch waiter, destroy and reinitialize with a positive count, then release the old waiter to recheck. Require FT_ERR_TERMINATED and unchanged new count. |
| TH-CU-06 | Use the timed latch wait with sufficient deadline and the same generation handoff. Require FT_ERR_TERMINATED rather than a timeout in the replacement generation. |
| TH-CU-07 | Use the token latch wait with an uncancelled valid token. Require FT_ERR_TERMINATED and unchanged new count. |
| TH-CU-08 | With a plain deque-backed queue pop parked, destroy the queue and reinitialize before the waiter rechecks. Enqueue a value for the new generation, then release the old waiter and require FT_ERR_TERMINATED, its sentinel preserved and the new item still available. |
| TH-CU-09 | Use the timed deque-backed queue pop with an unreached deadline and repeat the generation handoff. Require FT_ERR_TERMINATED before the replacement item can be read. |
| TH-CU-10 | Use the valid-token deque-backed queue pop, keeping the token uncancelled. Require FT_ERR_TERMINATED and the replacement record still available. |
| TH-CU-11 | Record CMA allocation attempts during construction of a default deque-backed queue in an already prepared fixture. Default construction must remain uninitialized and neither request queue storage nor fail. Its embedded std::deque may allocate on the native standard-library implementation. |
| TH-CU-12 | After default construction completes without storage, fail the first actual backing-store allocation during queue initialization. Require FT_ERR_NO_MEMORY, D state, immediate cleanup and successful retry. Check the actual allocation trace on the configured Windows toolchain before selecting the failure index. |
| TH-CU-13 | Trigger an element's move-assignment failure during `try_pop` using a controlled element that throws std::bad_alloc before mutation. Require FT_ERR_NO_MEMORY, the element staying queued and a later successful move obtaining it once. |
| TH-CU-14 | Trigger the same pre-mutation assignment failure through plain `blocking_pop` with an item already ready. Require a reported failure and preserved item. |
| TH-CU-15 | Trigger the same pre-mutation assignment failure through `blocking_pop_for` with an item ready and a valid finite timeout. Require a reported failure and preserved item. |
| TH-CU-16 | Trigger the same pre-mutation assignment failure through valid-token `blocking_pop` with an item ready and token uncancelled. Require a reported failure and preserved item. |
| TH-CU-17 | Push distinct tracked values into an initialized deque-backed queue. Verify FIFO order across two direct pops. Existing successful direct body pops just one item. |
| TH-CU-18 | Race a status callback and a void callback to enter one initialized `ft_once` using a bounded start gate. Both return success, exactly one callback runs, and the owner records success. ON-O07 uses only status callbacks. |
| TH-CU-19 | Register two waiters on a latch with count one, proving both have reached the wait boundary. The last countdown must release both. Existing wake tests have one waiter. |
| TH-CU-20 | Query `ft_once::has_run()` on D. Require lifecycle abort. ON-L05 covers U. |
| TH-CU-21 | Query `ft_countdown_latch::get_count()` on U. Require lifecycle abort. |
| TH-CU-22 | Query `ft_countdown_latch::get_count()` on D. Require lifecycle abort. |
| TH-CU-23 | Query `ft_thread_safe_queue<int>::empty()` on U. Require lifecycle abort. |
| TH-CU-24 | Query `ft_thread_safe_queue<int>::empty()` on D. Require lifecycle abort. |
| TH-CU-25 | Query `ft_thread_safe_queue<int>::size()` on U. Require lifecycle abort. |
| TH-CU-26 | Query `ft_thread_safe_queue<int>::size()` on D. Require lifecycle abort. |

Use a controlled pre-mutation assignment failure for TH-CU-13–16. It verifies caller-observable rollback without inventing a strong guarantee for arbitrary move assignments that themselves corrupt the source before throwing. The current methods are noexcept and do not catch assignment exceptions. A real STL backend may defer its first deque allocation until insertion. If so, use the actual initialization storage backend for TH-CU-12 and retain the independent deque insertion allocation cases TQ-O13/14.

**Strengthen TH-CU-S01.** Preserve the barrier repeated-destroy and reuse assertions in their existing test. Remove its invalid inline arrival call after moving that lifecycle behavior to TH-CU-01. Strengthening items CL-S01 and TQ-S01 already cover the original sleep-based wake fixtures.

**Count.** 26 new cases (18 lifecycle or ownership, eight ordinary) and one existing body correction. The related corrections to existing inventory outcomes retain the existing IDs. Native execution is pending.
