# PThread lifecycle-class arguments

[PThread async submission draft registrations](pthread_async_drafts.md) are awaiting compilation and execution. The original audit follows.

**Implementation update (2026-12-10):** PTH-ARG-01U/D through PTH-ARG-08U/D have individual registrations in [`test_pthread_lifecycle_argument_guards.cpp`](../../Test/Test/test_pthread_lifecycle_argument_guards.cpp), and all passed the native Windows full suite (**7,918/7,918**). PTH-ARG-09D remains missing; see the [implementation batch log](lifecycle_implementation_batch_2026-12.md).

The [PThread public declarations](../../Modules/PThread/pthread.hpp), [condition declarations](../../Modules/PThread/condition.hpp), and [mutex helper declarations](../../Modules/PThread/pthread_internal.hpp) establish the named entry points. The existing condition ownership test uses a correctly initialized mutex held by another thread. That is a distinct ordinary return-code case. The plain and recursive mutex guard tests invoke the class methods directly.

Use normally constructed owners and the [native lifecycle child fixture](errno_diagnostic_cases.md). For D initialize and explicitly destroy the object while keeping its C++ lifetime active. The nullable helpers' null sentinel remains a supported no-op. The cases use only live, non-null objects.

| ID | Public or shared entry point | Argument state | Independent regression |
|---|---|---|---|
| PTH-ARG-01U | `pt_condition_variable::wait` | `mutex` in U | Use a constructed condition object and a live mutex argument in the listed state. Expect the delegated pt_mutex::is_owned_by_thread guard before native condition setup. |
| PTH-ARG-01D | `pt_condition_variable::wait` | `mutex` in D | Use a constructed condition object and a live mutex argument in the listed state. Expect the delegated pt_mutex::is_owned_by_thread guard before native condition setup. |
| PTH-ARG-02U | `pt_condition_variable::wait_for` | `mutex` in U | Use a short valid relative duration. Expect the same ownership-query guard through the timed relative entry point. |
| PTH-ARG-02D | `pt_condition_variable::wait_for` | `mutex` in D | Use a short valid relative duration. Expect the same ownership-query guard through the timed relative entry point. |
| PTH-ARG-03U | `pt_condition_variable::wait_until` | `mutex` in U | Use a valid absolute timespec. Expect the same ownership-query guard before native condition setup. |
| PTH-ARG-03D | `pt_condition_variable::wait_until` | `mutex` in D | Use a valid absolute timespec. Expect the same ownership-query guard before native condition setup. |
| PTH-ARG-04U | `pt_mutex_lock_if_not_null` | `mutex_pointer` in U | Pass a live non-null pt_mutex pointer. Expect the underlying pt_mutex::lock guard. |
| PTH-ARG-04D | `pt_mutex_lock_if_not_null` | `mutex_pointer` in D | Pass a live non-null pt_mutex pointer. Expect the underlying pt_mutex::lock guard. |
| PTH-ARG-05U | `pt_mutex_unlock_if_not_null` | `mutex_pointer` in U | Pass a live non-null pt_mutex pointer. Expect the underlying pt_mutex::unlock guard. |
| PTH-ARG-05D | `pt_mutex_unlock_if_not_null` | `mutex_pointer` in D | Pass a live non-null pt_mutex pointer. Expect the underlying pt_mutex::unlock guard. |
| PTH-ARG-06U | `pt_recursive_mutex_lock_if_not_null` | `mutex_pointer` in U | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive lock guard. |
| PTH-ARG-06D | `pt_recursive_mutex_lock_if_not_null` | `mutex_pointer` in D | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive lock guard. |
| PTH-ARG-07U | `pt_recursive_mutex_try_lock_if_not_null` | `mutex_pointer` in U | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive try-lock guard. |
| PTH-ARG-07D | `pt_recursive_mutex_try_lock_if_not_null` | `mutex_pointer` in D | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive try-lock guard. |
| PTH-ARG-08U | `pt_recursive_mutex_unlock_if_not_null` | `mutex_pointer` in U | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive unlock guard. |
| PTH-ARG-08D | `pt_recursive_mutex_unlock_if_not_null` | `mutex_pointer` in D | Pass a live non-null pt_recursive_mutex pointer. Expect the underlying recursive unlock guard. |
| PTH-ARG-09D | `pt_async` (value-returning overload in `pthread.hpp`) | Promise in D | Destroy a real constructed value promise before calling. The caller must receive the lifecycle abort at submission before an async worker or user callable runs. Observe callable entry separately so a later abort from the worker cannot satisfy the case. |

### Other argument contracts

- The typed `pt_async` helper currently launches a detached worker without checking the promise state first. `ft_promise<int>` starts initialized in its current constructor, so the valid object fixture can reach D through `destroy()`. A live U fixture depends on resolving the existing [promise constructor policy](template_promise_value.md). Do not fabricate one. Cancellation-aware wrappers belong to the Threading audit. [Async implementation](../../Modules/PThread/pthread.hpp), [promise implementation](../../Modules/Template/promise.hpp)
- The native pthread structs and the C-style strategy lock have status-returning APIs. The registered strategy lock body explicitly expects `FT_ERR_INVALID_STATE` for pre-init read and write calls. Keep that evidence visible if reconciling its contract with the lifecycle-class conventions. [Strategy lock test](../../Test/Test/test_pthread_rwlock_writer_queue.cpp)
- `pt_buffer<T>` uses an explicit pointer/size/capacity state and restricts values to trivially copyable element types. Its buffer ownership and return-code cases remain in the existing PThread buffer ledger.

**Count.** 17 additional lifecycle cases. Native execution is pending.
