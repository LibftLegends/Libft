# PThread

The `PThread` module wraps the low-level pthread-style primitives used by the rest of the library. It is the compatibility layer for mutexes, recursive mutexes, condition variables, native thread wrappers, reader/writer locks, atomic helpers, and lock tracking.

[recursive_mutex_helpers.hpp](recursive_mutex_helpers.hpp) supplies
`pt_recursive_mutex_lock_if_not_null` and `pt_recursive_mutex_unlock_if_not_null`
for public templates with optional locking. Both return `FT_ERR_SUCCESS` for
a null pointer and otherwise forward the result of the mutex method.
The caller owns the mutex and its lifetime.

## Mutexes, Conditions, and Locks

- `pt_mutex` - Lifecycle mutex with `initialize`, `destroy`, `lock`, `unlock`, `try_lock`, ownership checks, state-lock helpers, and legacy `lockState`.
- `pt_recursive_mutex` - Lifecycle recursive mutex with the same lock/unlock/try-lock/ownership surface for recursive locking.
- `pt_condition_variable` - Condition variable with lifecycle/thread-safety helpers, `wait`, `wait_for`, `wait_until`, `signal`, and `broadcast`.
- `ft_recursive_mutex_pair_lock_order` - Describes lock order for two recursive mutexes.

## Threads and Basic PThread Wrappers

- `s_thread_id` and `pt_thread_id_type` - Native thread id wrappers.
- `AsyncData` - Async task payload used by thread helpers.
- `pt_buffer` - Public pointer/size/capacity buffer struct.
- `pthread.hpp` wrappers - Thread creation/join, sleep/yield, rwlock, and platform synchronization wrappers used by the rest of the library.

The atomic wait wrappers block on a specific 32-bit address. After changing a
value, producers should call the corresponding wake helper so blocked callers
can observe the change. Windows uses native address waits when they are available.

## Lock Tracking and Error Guards

- `pt_lock_tracking` - Static lock tracking interface for owned mutexes, waits, acquisitions, releases, thread exits, waiter snapshots, and per-thread state.
  After `notify_thread_enter`, even an uncontended acquisition publishes the owner.
  Its release must remove that owner before another thread checks for a wait cycle.
  The `test_pt_registered_owner_` cases distinguish released, retained and reacquired locks.
- `s_pt_thread_lock_info`, `s_pt_lock_wait_snapshot`, and `s_pt_lock_tracking_thread_state` - Public tracking records.

## Reader/Writer Locks

- `s_pt_rwlock` - Low-level reader/writer lock state with mutex, reader/writer conditions, active/waiting counters, writer tickets, ownership records, strategy, lifecycle state, and error code.
- `e_pt_rwlock_strategy` - Reader/writer lock fairness strategy enum.
- `pt_rwlock_strategy_rdlock` / `pt_rwlock_strategy_rdunlock` - Blocking read-side acquisition and mode-specific release. Multiple readers may enter together.
- `pt_rwlock_strategy_wrlock` / `pt_rwlock_strategy_wrunlock` - Blocking write-side acquisition and mode-specific release. Writer-priority mode queues writers by ticket and blocks later readers.
- `pt_rwlock_strategy_try_rdlock` / `pt_rwlock_strategy_try_wrlock` - Non-blocking read/write acquisition.

`PT_RWLOCK_STRATEGY_WRITER_PRIORITY` is the recommended queued mode. Readers
enter freely while no writer is waiting. When a writer queues, free reader
admission closes. After a writer completes, all readers waiting at that phase
boundary are admitted together, even if later writers are already queued; new
readers arriving after the phase cutoff wait for a later phase. Writers always
run one at a time in ticket order. This prevents starvation while retaining
concurrent reader batches. The lock is non-recursive: read/read, read/write,
write/read, and write/write reacquisition by the same thread return
`FT_ERR_MUTEX_ALREADY_LOCKED`. Read-to-write upgrades and write-to-read
downgrades are unsupported. Use the explicit mode-specific unlock functions in
new code; the generic unlock function remains only for compatibility.

The direct `pt_rwlock_*` functions around native `pthread_rwlock_t` remain
compatibility wrappers and do not promise deterministic writer FIFO ordering.

The optimized strategy keeps a 64-entry inline reader-ownership cache per
thread and transparently spills additional distinct held locks into a Libft
buffer. The cache size is not a public lock-count limit; spill allocation
failure leaves admission and ownership state unchanged.

Higher-level thread orchestration, cancellation, task scheduling, RAII lock helpers, and the `pt_errno_guard` compatibility wrapper now live in the separate `Threading` module. `PThread` keeps compatibility exemptions for native pthread types and legacy method names because this module is the primitive layer used by higher-level lifecycle classes.
