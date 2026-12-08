# Threading module review

The [module manifest](../../mk/modules/Threading.mk) lists the compiled sources and direct public headers. The [module README](../../Modules/Threading/README.md) describes the two queue families, thread and scheduler owners, cancellation and lock helpers. The [scope matrix](../missing_test_scope_matrix.md) tracks the accepted backlog at the module level. Each case ID denotes one independently registered test.

| Area | Source and test inventory |
|---|---|
| Plain thread and thread pool | [Baseline ownership and barrier cases](thread_owner_barrier_cancel.md), [startup and native transfer](threading_thread_start_and_transfer.md), [explicit thread lifecycle migration](threading_thread_lifecycle_migration.md), [pool lifecycle](thread_pool_lifecycle.md), [pool worker and lock stages](threading_pool_operations_followup.md), [typed argument reconciliation](threading_thread_and_pool_argument_followup.md) |
| Once, latch, barrier and deque-backed queue | [Receiver and ordinary operations](threading_once_latch_queue.md), [guard and wait-generation follow-up](threading_concurrency_contract_followup.md) |
| Scheduler blocking queue | [Baseline](blocking_queue.md), [failure and lifecycle stages](threading_blocking_queue_followup.md) |
| Cancellation and async helpers | [Cancellation baseline](threading_cancellation.md), [state and source contracts](threading_cancellation_operations_followup.md), [async worker and promise arguments](threading_async_followup.md) |
| Scheduler, scheduled records and handles | [Scheduler owner and public guards](task_scheduler_lifecycle_guards.md), [scheduler-record arguments](threading_scheduler_argument_followup.md), [scheduled state and handle baseline](scheduled_task_state_handle.md), [explicit state and handle lifecycle](threading_scheduler_owner_lifecycle_migration.md), [runtime operations](threading_scheduler_operations_followup.md), [submission staging](threading_scheduler_submission_failures.md), [worker and timer failure stages](threading_scheduler_timer_failures.md), [trace registry](threading_trace_followup.md) |
| Unique locks and other guards | [Ownership and cleanup baseline](threading_lock_guards.md), [typed arguments and ownership failures](threading_guard_contract_followup.md), [explicit RAII guard lifecycles](threading_raii_guard_lifecycle.md) |

The plain thread owner and scheduled task state and handle manage resources and must gain explicit lifecycles under [AGENTS.md](../../AGENTS.md). Their current constructors and flags do not expose all required states. The typed-argument fixtures use reachable live objects or wait for the corresponding explicit lifecycle migration. Old and migrated specifications are reconciled by ID.

The queue and wait fixtures distinguish a genuinely parked waiter from a thread that merely started calling an API. Generation tests keep the owner alive through destroy, reinitialize and the old waiter exiting. The native worker fault fixtures select the exact create, wait or release stage. They keep cleanup real and verify it before any seam is removed or test controller is destroyed.

| Follow-up | Net missing cases | Net lifecycle cases |
|---|---:|---:|
| Async submission and cancellation | 15 | 4 |
| Once, latch, barrier and deque-backed queue | 26 | 18 |
| Native scheduler blocking queue | 27 | 17 |
| Explicit thread lifecycle | 34 | 34 |
| Lock-guard contracts and argument states | 39 | 43 |
| Pool operation failures and lifecycle | 19 | 13 |
| Explicit RAII guard lifecycles | 34 | 34 |
| Scheduled state and handle lifecycle migration | 68 | 72 |
| Scheduler submission staging | 24 | 16 |
| Scheduler worker and timer failures | 19 | 13 |
| Cancellation state and source follow-up | 11 | 10 |
| Scheduler runtime operations | 9 | 5 |
| Scheduler record lifecycle migration | 12 | 12 |
| **Net additions from the closing pass** | **337** | **291** |

Threading has **758 accepted cases**, including the previous 421. The thread migration replaces two earlier rows, lock guards replace four and reclassify four receiver abort rows, and scheduled handles replace two obsolete assignments and reclassify two setup-failure cases. Four existing bodies need corrections or stronger assertions. The two trace test-support rows are counted separately.

Existing waits and worker lifecycle tests still require native Windows verification. Source prerequisites, unresolved callback quiescence and native operation semantics remain documented in their owning checklists.
