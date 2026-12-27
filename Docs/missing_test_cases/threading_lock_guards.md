# Threading lock guard ownership cases

[Threading guard arguments and release draft registrations](threading_guard_release_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading unique lock ownership draft registrations](threading_unique_locks_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed [unique_lock.hpp](../../Modules/Threading/unique_lock.hpp), [lock_guard.hpp](../../Modules/Threading/lock_guard.hpp), [errno_guard.hpp](../../Modules/Threading/errno_guard.hpp), the [Threading README](../../Modules/Threading/README.md) and [pthread_internal.hpp](../../Modules/PThread/pthread_internal.hpp). The complete Test tree search found no direct use of these guards. Mutex primitive tests provide setup precedents and do not establish wrapper ownership. Each ID denotes one registration. U is default constructed, I is initialized and D follows checked explicit destruction.

Use initialized real `pt_mutex` and `pt_recursive_mutex` objects with the existing test-only lock overrides. Reset overrides before cleanup. Sample error codes before calling `owns_lock()`, `is_initialised()` or `mutex()`, since these accessors reset the guard's TLS error. Use test-build fields or PThread ownership queries to check postconditions without clearing error evidence. Recursive-depth tests may check the validation field or require two known release steps with the caller still owning after the first. Death fixtures use the existing lifecycle harness and keep cleanup outside a Windows signal jump.

## Unique lock lifecycle

| Case | Action | Expected result |
| --- | --- | --- |
| UL-L01 | Default lock | Starts U, unbound and nonowning. |
| UL-L02 | Initialize U with plain mutex | Binds an initialized mutex and enters I without acquiring it. |
| UL-L03 | Initialize U with recursive mutex | Binds a recursive mutex and enters I without acquiring it. |
| UL-L04 | Plain convenience constructor | Retired in favor of the explicit initialized lock/unlock fixture UL-O05. |
| UL-L05 | Recursive convenience constructor | Retired in favor of the explicit initialized lock/unlock fixture UL-O06. |
| UL-L06 | Plain convenience constructor lock failure | Retired in favor of explicit lock failure UL-O10. |
| UL-L07 | Recursive convenience constructor lock failure | Retired in favor of explicit lock failure UL-O11. |
| UL-L08 | Duplicate initialize on unlocked I | Require lifecycle abort with the original binding protected. |
| UL-L09 | Duplicate initialize while owning on I | Require lifecycle abort before releasing the original lock or adopting a different mutex. |
| UL-L10 | Destroy U | Returns success and preserves U in an unbound, nonowning state. |
| UL-L11 | Destroy D repeatedly | Repeated destroy succeeds and remains unbound and nonowning. |
| UL-L12 | Destroy a bound nonowning instance | Clears its binding without releasing an independent caller-owned acquisition on the same plain mutex. |
| UL-L13 | Destroy owned plain lock | Releases the actual mutex and leaves D with no binding or ownership. |
| UL-L14 | Destroy owned recursive lock | Given an external first acquisition, destroys only the guard's additional acquisition and preserves the external acquisition. |
| UL-L15 | Reinitialize after explicit destruction | Attaches a distinct initialized mutex without acquiring it. |
| UL-L16 | Move assignment of an owner into U | Transfers the association and acquisition to the destination and clears the source. Final release is by the receiver only. |
| UL-L17 | Move assignment between owning instances | Releases the old destination mutex, transfers the source lock, and leaves the source inert. |
| UL-L18 | Move assignment of unlocked binding | A nonowning I source transfers its binding and state without acquiring that mutex. |
| UL-L19 | Move assignment of D source into I | Old destination acquisition is released and receiver becomes unbound and D. |
| UL-L20 | Self move assignment on I | Preserves binding, ownership and the actual held mutex. |
| UL-L21 | move_from with owned source and empty receiver | Public helper transfers the live ownership to the destination and leaves source inert without unlocking. |
| UL-L22 | Destructor releasing a plain acquisition | Leaving scope without explicit unlock releases the mutex and permits another acquisition. |
| UL-L23 | Destructor releasing one recursive depth | Leaving scope restores the prior caller depth. The external acquisition still belongs to the caller. |
| UL-L24 | get_error on U | Aborts at the lifecycle guard. |
| UL-L25 | get_error_str on U | Aborts at the lifecycle guard. |
| UL-L26 | last_operation_error on U | Aborts through get_error. |

## Unique lock operations

| Case | Action | Expected result |
| --- | --- | --- |
| UL-O01 | lock on U | Require lifecycle abort. |
| UL-O02 | lock on D | Require lifecycle abort. |
| UL-O03 | unlock on U | Require lifecycle abort. |
| UL-O04 | unlock on D | Require lifecycle abort. |
| UL-O05 | Explicit lock and unlock of plain mutex | After explicit initialize, lock gives ownership and unlock releases it while keeping I and the binding. |
| UL-O06 | Explicit lock and unlock of recursive mutex | After explicit initialize, a lock adds one depth and unlock restores the prior depth. |
| UL-O07 | Duplicate lock when wrapper owns plain mutex | FT_ERR_MUTEX_ALREADY_LOCKED and the initial acquisition stays owned. |
| UL-O08 | Duplicate lock when wrapper owns recursive mutex | FT_ERR_MUTEX_ALREADY_LOCKED without increasing native depth. |
| UL-O09 | unlock of initialized but nonowning wrapper | Returns FT_ERR_INVALID_ARGUMENT and keeps a separate caller-held mutex owned. |
| UL-O10 | Explicit lock with injected plain mutex failure | Returns the injected status, leaves binding I and does not claim ownership. |
| UL-O11 | Explicit lock with injected recursive mutex failure | Returns the injected status and does not consume any prior caller acquisition. |
| UL-O12 | get_error after known failure on I | Returns the exact signed failure before any call that resets the last error field. |
| UL-O13 | get_error_str after known failure on I | Returns the matching ft_strerror text before any resetting observer call. |
| UL-O14 | last_operation_error after failure on I | Returns the current signed failure through the public forwarding method. |

## Paired cleanup adapter

| Case | Action | Expected result |
| --- | --- | --- |
| EG-O01 | Both guards own locks | Destructor unlocks second then first exactly once. Use simple counting guard instances that implement owns_lock and unlock. |
| EG-O02 | Only first guard owns | Destructor unlocks first only. |
| EG-O03 | Only second guard owns | Destructor unlocks second only. |
| EG-O04 | Neither guard owns | Destructor calls neither unlock. |
| EG-O05 | Dismiss with both owning | Scope exit leaves both locks owned and records zero unlocks. |
| EG-O06 | Repeat dismiss | The second dismissal is harmless and scope exit still performs no unlock. |

## Source and build prerequisites

The [guard contract follow-up](threading_guard_contract_followup.md) specifies the promoted GR-X cases and reconciles the historical counts below.

`lock_guard.hpp` names a recursive-pair order type and lock/unlock helpers with no declaration or definition found elsewhere in the source tree. There are also no detected translation units including this header. The normal build graph therefore does not prove that the header is usable. The following cases are tracked pending resolution of the standalone-header build and ownership contracts.

| Pending case | Independent behavior to verify |
| --- | --- |
| GR-X01 | Compile the lock-guard header on its own with the allowed internal flags. |
| GR-X02 | Generic plain lock guard acquires and releases exactly one acquisition. |
| GR-X03 | Generic recursive lock guard adds and releases one depth. |
| GR-X04 | Generic plain guard acquisition failure must not release an existing caller acquisition. |
| GR-X05 | Generic recursive guard acquisition failure must not release an existing caller acquisition. |
| GR-X06 | Dedicated recursive guard success adds and releases one depth. |
| GR-X07 | Dedicated recursive guard acquisition failure must not release the caller's prior depth. |
| GR-X08 | Pair guard acquires and releases both distinct mutexes with either argument order, with this row covering the forward order. |
| GR-X09 | Pair guard acquires and releases both distinct mutexes with the reversed argument order. |
| GR-X10 | A pair containing the same mutex twice preserves external recursive depth after release. |
| GR-X11 | Failure on the first pair acquisition leaves neither lock owned by the guard. |
| GR-X12 | Failure on the second pair acquisition rolls back the first without touching a caller-owned acquisition. |
| GR-X13 | get_error on D follows the shared lifecycle contract once guard-specific compatibility is resolved. |
| GR-X14 | get_error_str on D follows the shared lifecycle contract once compatibility is resolved. |
| GR-X15 | last_operation_error on D follows the get_error contract once compatibility is resolved. |
| GR-X16 | Move from U into an empty receiver follows the shared source-check contract. |
| GR-X17 | Move from U into an owning receiver checks source before releasing destination. |
| GR-X18 | Move from U into D follows the shared source-check contract. |
| GR-X19 | Self-move of U follows the source guard before treating the operation as a no-op. |
| GR-X20 | Destroy U preserves U if the shared no-op rule is applicable to this compatibility utility. |
| GR-X21 | When release fails and the primitive retains the lock, explicit unlock preserves the wrapper ownership indication. |
| GR-X22 | Destroy propagates an observable release failure under the agreed ownership policy. |
| GR-X23 | Move assignment preserves ownership of both mutexes if releasing the old destination fails. |
| GR-X24 | The errno adapter preserves the caller's previous error across paired cleanup if the README promise is retained. |

The dedicated recursive guard ignores acquisition status and unconditionally unlocks on scope exit. The unique lock currently clears ownership even if its primitive reports a release error, then destroy ignores the unlock result. These are source findings. Define an exact release-failure seam and retained-ownership policy before implementing GR-X21–23. The paired cleanup adapter stores guard pointers only. Its destructor has no explicit error snapshot or restore, despite the broader README wording. GR-X24 remains a contract issue rather than a passing behavior to assert today.

## Count

46 new missing cases (26 lifecycle and 20 ordinary). No historical MISSING parent is retired. The 24 source/build cases are tracked separately.
