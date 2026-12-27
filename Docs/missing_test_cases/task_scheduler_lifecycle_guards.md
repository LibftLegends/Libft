# `ft_task_scheduler` lifecycle, guard, and setup coverage

[Threading scheduler lifecycle draft registrations](threading_scheduler_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#task_scheduler_lifecycle_guards-46) lists 46 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

The [Threading module review](threading_module_review.md) gives the current module total. The [runtime operation cases](threading_scheduler_operations_followup.md) resolve the scheduler-specific startup and destroy ordering rows TS-R12 and TS-R13. The pool's independent provisional TH-G03 row is resolved in its [pool operation checklist](threading_pool_operations_followup.md).

Count-only audit of public `ft_task_scheduler` methods declared in `Modules/Threading/task_scheduler.hpp`, compared with direct scheduler bodies in `Test/Test/test_task_scheduler.cpp` and cross-prefix bodies in `test_pthread_task_scheduler_{cancel,metrics,thread_safety,tracing}.cpp`. This sheet does not recount `ft_thread_pool`, `ft_blocking_queue`, `pt_mutex`, condition-variable wrapper, or resource-ledger cases.

## Contract and current evidence

`ft_task_scheduler` has explicit fresh, destroyed, and initialized states. `initialize()` aborts when called on an initialized object; `destroy()` is a successful no-op from fresh/destroyed states. `submit`, `schedule_after`, `schedule_every`, all metrics getters, and public thread-safety methods call `abort_if_not_initialised`, which aborts for fresh and destroyed objects. Abort testing must invoke the method on a constructed scheduler object in the specified state, not call an unconstructed helper or test only a pointer/value result.

Current tests establish successful initialization, submit, one-shot scheduling, periodic scheduling, cancellation, metrics under active/idle/queued work, and basic safety enable/lock/disable. They do not test lifecycle aborts, duplicate initialize, fresh/repeated destroy, or reinitialize-after-destroy. `test_task_scheduler_queue_failure_releases_mutex` is queue-submission allocation/recovery coverage but is not a direct scheduler `submit()` promise-allocation assertion.

## Lifecycle and actual abort-guard cases

Each row is one public call/state result. Fresh and destroyed states are kept separate because both are guard cases and each test must create its own concrete scheduler lifecycle state. Use the existing `test_expect_sigabrt_signal` helper convention with an operation callback that constructs the scheduler itself; for destroyed cases, initialize and destroy that same object inside the callback before making the guarded call. This keeps the test tied to a real constructed object under both POSIX child-process and Windows signal-capture behavior.

| ID | Public call / state | Existing FT_TEST evidence | Proposed assertion | Status |
|---|---|---|---|---|
| TS-L01 | `initialize()` from fresh | Scheduler submit/schedule/metrics tests initialize successfully | Existing baseline covered | COVERED |
| TS-L02 | `initialize()` while already initialized aborts | No duplicate-initialize body | Construct and initialize, then capture abort from a second initialize call | MISSING |
| TS-L03 | `initialize()` after destroy succeeds and starts fresh metrics | No same-object reinitialize body | Initialize/destroy/reinitialize; assert worker total and all counters match a new one-worker scheduler | MISSING |
| TS-L04 | `destroy()` on fresh object is successful no-op | No fresh-destroy body | Construct, call destroy, assert success | MISSING |
| TS-L05 | repeated `destroy()` after initialized teardown succeeds | Tests call destroy once | Initialize/destroy, call destroy again, assert success | MISSING |
| TS-L06 | `initialize(thread_count)` overrides the constructor-configured count | Tests initialize using the constructor count, not the initialize argument | Construct with count 1, initialize with count 2, assert worker total is 2 | MISSING |
| TS-G01 | `submit()` on fresh constructed scheduler aborts | No abort capture in scheduler tests | Call submit on a default-constructed scheduler and capture lifecycle abort | MISSING |
| TS-G02 | `submit()` on destroyed scheduler aborts | No destroyed-state submit body | Initialize/destroy; call submit and capture abort | MISSING |
| TS-G03 | `schedule_after()` on fresh constructed scheduler aborts | No abort capture | Call on fresh scheduler and capture abort | MISSING |
| TS-G04 | `schedule_after()` on destroyed scheduler aborts | No destroyed-state guard body | Initialize/destroy; call and capture abort | MISSING |
| TS-G05 | `schedule_every()` on fresh constructed scheduler aborts | No abort capture | Call on fresh scheduler and capture abort | MISSING |
| TS-G06 | `schedule_every()` on destroyed scheduler aborts | No destroyed-state guard body | Initialize/destroy; call and capture abort | MISSING |
| TS-G07 | Scalar `get_queue_size()` on fresh scheduler aborts | Metrics tests query only after initialize | Capture abort on a constructed fresh scheduler | MISSING |
| TS-G08 | Scalar `get_queue_size()` on destroyed scheduler aborts | No destroyed-state metrics query | Initialize/destroy; capture abort | MISSING |
| TS-G09 | Output `get_queue_size(out)` on fresh scheduler aborts for nonnull `out` | No abort or output-pointer guard-order body | Pass valid output pointer on fresh scheduler; capture abort | MISSING |
| TS-G10 | Output `get_queue_size(out)` on destroyed scheduler aborts for nonnull `out` | No destroyed-state output getter body | Initialize/destroy; pass valid pointer and capture abort | MISSING |
| TS-G11 | Scalar `get_scheduled_task_count()` on fresh scheduler aborts | Metrics tests query only after initialize | Capture abort | MISSING |
| TS-G12 | Scalar `get_scheduled_task_count()` on destroyed scheduler aborts | No destroyed-state query | Initialize/destroy; capture abort | MISSING |
| TS-G13 | Output `get_scheduled_task_count(out)` on fresh scheduler aborts for nonnull `out` | No output overload abort body | Pass valid pointer; capture abort | MISSING |
| TS-G14 | Output `get_scheduled_task_count(out)` on destroyed scheduler aborts for nonnull `out` | No destroyed output query | Initialize/destroy; capture abort | MISSING |
| TS-G15 | Scalar `get_worker_active_count()` on fresh scheduler aborts | Metrics tests query only after initialize | Capture abort | MISSING |
| TS-G16 | Scalar `get_worker_active_count()` on destroyed scheduler aborts | No destroyed-state query | Initialize/destroy; capture abort | MISSING |
| TS-G17 | Output `get_worker_active_count(out)` on fresh scheduler aborts for nonnull `out` | No output overload abort body | Pass valid pointer; capture abort | MISSING |
| TS-G18 | Output `get_worker_active_count(out)` on destroyed scheduler aborts for nonnull `out` | No destroyed output query | Initialize/destroy; capture abort | MISSING |
| TS-G19 | Scalar `get_worker_idle_count()` on fresh scheduler aborts | Metrics tests query only after initialize | Capture abort | MISSING |
| TS-G20 | Scalar `get_worker_idle_count()` on destroyed scheduler aborts | No destroyed-state query | Initialize/destroy; capture abort | MISSING |
| TS-G21 | Output `get_worker_idle_count(out)` on fresh scheduler aborts for nonnull `out` | No output overload abort body | Pass valid pointer; capture abort | MISSING |
| TS-G22 | Output `get_worker_idle_count(out)` on destroyed scheduler aborts for nonnull `out` | No destroyed output query | Initialize/destroy; capture abort | MISSING |
| TS-G23 | Scalar `get_worker_total_count()` on fresh scheduler aborts | Metrics tests query only after initialize | Capture abort | MISSING |
| TS-G24 | Scalar `get_worker_total_count()` on destroyed scheduler aborts | No destroyed-state query | Initialize/destroy; capture abort | MISSING |
| TS-G25 | Output `get_worker_total_count(out)` on fresh scheduler aborts for nonnull `out` | No output overload abort body | Pass valid pointer; capture abort | MISSING |
| TS-G26 | Output `get_worker_total_count(out)` on destroyed scheduler aborts for nonnull `out` | No destroyed output query | Initialize/destroy; capture abort | MISSING |
| TS-G27 | `enable_thread_safety()` on fresh scheduler aborts | Safety test initializes before use | Capture abort on fresh constructed scheduler | MISSING |
| TS-G28 | `enable_thread_safety()` on destroyed scheduler aborts | No destroyed-state safety call | Initialize/destroy; capture abort | MISSING |
| TS-G29 | `disable_thread_safety()` on fresh scheduler aborts | Safety test disables only after initialize | Capture abort on fresh scheduler | MISSING |
| TS-G30 | `disable_thread_safety()` on destroyed scheduler aborts | No destroyed-state safety call | Initialize/destroy; capture abort | MISSING |
| TS-G31 | `is_thread_safe()` on fresh scheduler aborts | Safety test queries only after initialize | Capture abort on fresh scheduler | MISSING |
| TS-G32 | `is_thread_safe()` on destroyed scheduler aborts | No destroyed-state query | Initialize/destroy; capture abort | MISSING |
| TS-G33 | `lock(out)` on fresh scheduler aborts | Safety test locks only after initialize | Pass nonnull flag pointer; capture abort | MISSING |
| TS-G34 | `lock(out)` on destroyed scheduler aborts | No destroyed-state lock body | Initialize/destroy; capture abort | MISSING |
| TS-G35 | `unlock(acquired)` on fresh scheduler aborts even when `acquired=false` | No fresh unlock body | Call unlock(false) and capture abort | MISSING |
| TS-G36 | `unlock(acquired)` on destroyed scheduler aborts even when `acquired=false` | No destroyed unlock body | Initialize/destroy; call unlock(false), capture abort | MISSING |

Output metrics methods check null pointers before the lifecycle guard. That argument-order case is separate from the nonnull abort rows: five null-output calls on fresh and destroyed states should return `FT_ERR_INVALID_ARGUMENT` without abort. No body currently proves that guard ordering. They are listed separately below and are not lifecycle-abort cases.

| ID | Public call / state | Existing evidence | Proposed assertion | Status |
|---|---|---|---|---|
| TS-A01 | `get_queue_size(nullptr)` on fresh scheduler returns invalid argument before abort guard | No null-output ordering body | Assert `FT_ERR_INVALID_ARGUMENT` without signal capture | MISSING |
| TS-A02 | `get_scheduled_task_count(nullptr)` on fresh scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A03 | `get_worker_active_count(nullptr)` on fresh scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A04 | `get_worker_idle_count(nullptr)` on fresh scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A05 | `get_worker_total_count(nullptr)` on fresh scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A06 | `get_queue_size(nullptr)` on destroyed scheduler returns invalid argument before abort guard | No null-output ordering body | Initialize/destroy; assert invalid argument without signal capture | MISSING |
| TS-A07 | `get_scheduled_task_count(nullptr)` on destroyed scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A08 | `get_worker_active_count(nullptr)` on destroyed scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A09 | `get_worker_idle_count(nullptr)` on destroyed scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |
| TS-A10 | `get_worker_total_count(nullptr)` on destroyed scheduler returns invalid argument before abort guard | No null-output ordering body | Assert exact error | MISSING |

## Allocator, baseline, and coverage-strength cases

| ID | Independent behavior / exact fault target | Existing FT_TEST evidence | Proposed assertion | Status |
|---|---|---|---|---|
| TS-R01 | Safety mutex object allocation failure in initialized scheduler | `test_ft_task_scheduler_thread_safety_resets_errno` only covers success | After initialize, let the single worker become idle and confirm queue/scheduled counts are zero; capture CMA live-block baseline; set `cma_set_alloc_limit(1)` so the next global `new (nothrow) pt_recursive_mutex` allocation fails; call enable, reset limit immediately, then assert `-1`, `_state_mutex == nullptr`, unsafe state, and unchanged CMA baseline before retry succeeds. Global nothrow new routes through `cma_malloc` in `CMA/cma_global_overloads.cpp`. | MISSING; deterministic CMA allocation seam |
| TS-R02 | Nested `pt_recursive_mutex::initialize()` allocation failure during scheduler safety enable | Standalone recursive mutex failure is covered elsewhere, but not scheduler owner rollback | With the initialized scheduler idle, capture CMA live-block baseline; set `pt_recursive_mutex_fail_native_allocation_for_test`; call enable, capture `hook_consumed = !pt_recursive_mutex_fail_native_allocation_for_test` before clearing the hook, then assert `-1`, `_state_mutex == nullptr`, unsafe state, hook consumed, and CMA baseline restored before retry succeeds. | MISSING; exact nested native seam |
| TS-R03 | First scheduler-owned `pt_mutex::initialize()` failure during `initialize()` | No scheduler initialize rollback test | Set `pt_mutex_fail_native_allocation_for_test` immediately before initialize; assert `FT_ERR_INVALID_STATE` and destroyed state, reset/check hook and retry initialization. The subcall reports `FT_ERR_NO_MEMORY`, but scheduler initialization maps this first mutex failure to `FT_ERR_INVALID_STATE`. This hits `_scheduled_mutex` first, not later mutex call sites. | MISSING; exact first native seam |
| TS-R04 | `submit()` promise object allocation failure | Current queue failure test targets scheduled work and later task progress, not the submit promise allocation | Initialize scheduler, set CMA limit so the next promise allocation fails, call submit, reset limit before assertions, assert `FT_ERR_NO_MEMORY`, then retry and complete a future | MISSING; exact first submit allocation branch |
| TS-R05 | `schedule_after()` promise allocation failure returns invalid future/handle pair | Existing schedule-after body tests only success | Initialize, force first promise allocation failure, restore allocator limit, assert key and handle invalid; then schedule normally and complete | MISSING; exact first one-shot allocation branch |
| TS-R06 | `schedule_every()` state allocation failure returns invalid handle | Existing periodic body tests only success | Initialize, force first `ft_scheduled_task_state` allocation failure, restore limit, assert invalid handle; then schedule normally and cancel | MISSING; exact first periodic allocation branch |
| TS-R07 | Initialized safety disable followed by repeated disable is idempotent | Safety test disables once | Disable twice and assert both succeed and state stays unsafe | MISSING |
| TS-R08 | Repeated enable on an already-safe initialized scheduler is idempotent | Safety test enables once | Enable twice; assert both succeed and state remains safe | MISSING |
| TS-R09 | Public `unlock(false)` on initialized safe scheduler is no-op | Safety test only unlocks true acquired flag | Enable safety, call unlock(false), acquire and release normally | MISSING |
| TS-R10 | Destroy while safety is enabled releases owned safety mutex and permits reinitialize | Existing safety test disables before scope exit; scheduler destroy in other tests is unprotected | Enable safety, call destroy without prior disable, then reinitialize and assert safety starts false. This checks observable cleanup and reuse; it does not assert internal teardown ordering. | MISSING |
| TS-R11 | Full retry after setup allocation failure confirms all partial objects were cleaned | No scheduler owner rollback/retry assertion | Reinitialize after TS-R03 and run a submit/get/destroy lifecycle | Included in TS-R03; do not double count |
| TS-R12 | Native worker creation failure after earlier workers start | Resource ledger TH-G03 covers native worker creation seam as provisional; no exact deterministic seam found in scheduler body | Reuse TH-G03 once; do not add another scheduler-local count | PROVISIONAL; shared resource ledger |
| TS-R13 | `destroy()` safety teardown ordering versus AGENTS first-cleanup rule | Source sets running false, shuts down and joins workers/timer before `teardown_thread_safety()` | **HOLD**: final safety state after destroy/reinitialize cannot prove first-cleanup ordering. Source order may conflict with the AGENTS requirement; resolve contract/source sequencing separately before writing a behavior assertion. | HOLD; order is not observable from final state alone |

## Totals and deduplication

- Audited surface: **1** public owner class, `ft_task_scheduler`.
- Stable missing cases in this sheet: **61**: **58 lifecycle/guard/argument/setup cases** (TS-L02–L06, TS-G01–G36, TS-A01–A10, TS-R01–R03, TS-R07–R10) plus **3 operational allocation cases** (TS-R04–R06). TS-L01 is covered; TS-R11 is folded into TS-R03, not an additional row; TS-R12 is provisional and reused from TH-G03; TS-R13 is on hold.
- Constructed-object abort coverage: no direct scheduler test captures any TS-G01–G36 abort. Each suggested row uses an actual constructed object; destroyed cases initialize and destroy first.
- Existing `ft_task_scheduler` direct/cross-prefix tests inspected: `test_task_scheduler.cpp`, `test_pthread_task_scheduler_cancel.cpp`, `test_pthread_task_scheduler_metrics.cpp`, `test_pthread_task_scheduler_thread_safety.cpp`, and `test_pthread_task_scheduler_tracing.cpp`. They prove positive behavior but do not exercise lifecycle guards.
- `ft_sharedptr::initialize()` at `Template/shared_ptr.hpp:397` allocates nothing; the next allocation in both `submit()` and `schedule_after()` is the `ft_promise` object. `TS-R04` is separate from TH-C02: it targets the initial promise object allocation in `submit`, whereas TH-C02 exercises schedule/queue failure and scheduler recovery. TS-R05/06 target distinct first allocation sites of their methods.
- CMA failure-limit scenarios must keep the scheduler quiescent: initialize one worker, wait until it is idle, verify no queued or scheduled work, set the limit only around one synchronous call, and restore it immediately. Do not change global allocation behavior while tasks are running.
- No source, tests, builds, or runtime executions were performed.

## References

- Contract: [AGENTS.md](../../AGENTS.md)
- Public declarations and template methods: [task_scheduler.hpp](../../Modules/Threading/task_scheduler.hpp)
- Implementation: [threading_task_scheduler.cpp](../../Modules/Threading/threading_task_scheduler.cpp)
- Direct behavior: [test_task_scheduler.cpp](../../Test/Test/test_task_scheduler.cpp)
- Cross-prefix cancellation: [test_pthread_task_scheduler_cancel.cpp](../../Test/Test/test_pthread_task_scheduler_cancel.cpp)
- Metrics: [test_pthread_task_scheduler_metrics.cpp](../../Test/Test/test_pthread_task_scheduler_metrics.cpp)
- Safety: [test_pthread_task_scheduler_thread_safety.cpp](../../Test/Test/test_pthread_task_scheduler_thread_safety.cpp)
- Shared resource ledger: `tmp/libft_perf_review/missing-tests-count-resources.md` (TH-G03 / TH-C02)
