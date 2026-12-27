# Threading lock management and typed arguments

[Threading RAII acquisitions and rollback draft registrations](threading_raii_acquire_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading guard arguments and release draft registrations](threading_guard_release_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading unique lock ownership draft registrations](threading_unique_locks_drafts.md) are awaiting compilation and execution. The original audit follows.

The [lock guard inventory](threading_lock_guards.md) records independent ownership assertions and several compile or contract holds. These specifications promote selected holds and cover live mutex and guard arguments separately. The [unique lock](../../Modules/Threading/unique_lock.hpp) currently declares its move assignment deleted and also defines it, while `move_from` delegates to that assignment. The [RAII guard header](../../Modules/Threading/lock_guard.hpp) refers to pair-lock types and helpers that are absent from the source tree. Standalone header compilation is a prerequisite for the runtime tests and remains the static check GR-X01.

Use the [native lifecycle fixture](errno_diagnostic_cases.md) and real mutex classes. U means default uninitialized, D means explicitly destroyed with the C++ owner still alive, and I means initialized. Keep the receiver and other arguments valid for the named operation. Use a scoped, exact release seam when a mutex must remain held after a reported error. Measure ownership and native depth before cleanup and never destroy a still-held test mutex.

| ID | Independent case and expected result |
|---|---|
| TH-GA-01 | `ft_unique_lock<pt_mutex>::initialize` with plain mutex U aborts before storing the binding. |
| TH-GA-02 | `ft_unique_lock<pt_mutex>::initialize` with plain mutex D aborts before storing the binding. |
| TH-GA-03 | `ft_unique_lock<pt_recursive_mutex>::initialize` with recursive mutex U aborts before storing the binding. |
| TH-GA-04 | `ft_unique_lock<pt_recursive_mutex>::initialize` with recursive mutex D aborts before storing the binding. |
| TH-GA-05 | Generic plain lock guard binds or acquires against mutex U. Require argument lifecycle abort before acquisition. |
| TH-GA-06 | Generic plain lock guard binds or acquires against mutex D. Require argument lifecycle abort before acquisition. |
| TH-GA-07 | Generic recursive lock guard binds or acquires against mutex U. Require argument lifecycle abort. |
| TH-GA-08 | Generic recursive lock guard binds or acquires against mutex D. Require argument lifecycle abort. |
| TH-GA-09 | Dedicated recursive lock guard receives mutex U. Require argument lifecycle abort. |
| TH-GA-10 | Dedicated recursive lock guard receives mutex D. Require argument lifecycle abort. |
| TH-GA-11 | Recursive pair lock guard receives an inactive first mutex U and distinct second mutex I. Require abort before either mutex is acquired. |
| TH-GA-12 | Recursive pair lock guard receives first mutex D and distinct second mutex I. Require abort before either mutex is acquired. |
| TH-GA-13 | Recursive pair lock guard receives first mutex I and distinct second mutex U. Require abort before either mutex is acquired. |
| TH-GA-14 | Recursive pair lock guard receives first mutex I and distinct second mutex D. Require abort before either mutex is acquired. |
| TH-GA-15 | The paired cleanup adapter receives a unique lock in U as its first argument. With a distinct initialized second guard, require abort before borrowing the guards. |
| TH-GA-16 | The paired cleanup adapter receives a unique lock in D as its first argument. With a distinct initialized second guard, require abort before borrowing the guards. |
| TH-GA-17 | The paired cleanup adapter receives a unique lock in U as its second argument. With a distinct initialized first guard, require abort before borrowing the guards. |
| TH-GA-18 | The paired cleanup adapter receives a unique lock in D as its second argument. With a distinct initialized first guard, require abort before borrowing the guards. |
| TH-GA-19 | Explicit unique-lock move from D into U produces D, leaves both unbound and performs no underlying mutex operation. |
| TH-GA-20 | Explicit unique-lock move from D into D preserves D on both and performs no underlying mutex operation. |
| TH-GA-21 | Self-move of a D unique lock succeeds with unbound D state preserved. |
| GR-X02 | Generic plain guard holds one actual acquisition until scope exit and releases exactly that acquisition. |
| GR-X03 | Generic recursive guard adds one depth and releases it, preserving a prior external depth. |
| GR-X04 | Fail generic plain guard acquisition against a caller-owned mutex. Its cleanup must preserve the caller's ownership. |
| GR-X05 | Fail generic recursive guard acquisition before adding depth. Its cleanup must preserve the original external depth. |
| GR-X06 | Dedicated recursive guard adds and releases one depth while leaving an external acquisition held. |
| GR-X07 | Fail dedicated recursive guard acquisition and verify cleanup does not consume an external depth. |
| GR-X08 | Acquire then release both distinct recursive mutexes through the pair wrapper in the chosen stable ordering. |
| GR-X09 | Pass the same distinct mutexes in reverse argument order. Verify the same stable acquisition order and both released. |
| GR-X10 | Pass the same mutex twice with one caller-owned depth. Scope exit must preserve the caller's original depth. |
| GR-X11 | Deny the first mutex acquisition used by the pair wrapper. Require no second acquisition and no lock acquired by the wrapper. |
| GR-X12 | Deny the second acquisition after the first succeeds. Require the first acquisition to be released and neither caller-owned depth consumed. |
| GR-X13 | Read `get_error()` on D after seeding the exact class TLS error through another initialized guard. Require the seeded code. |
| GR-X14 | Read `get_error_str()` on D after seeding the class TLS error through another initialized guard. Require the matching error string. |
| GR-X15 | Read `last_operation_error()` on D with the class TLS seeded. Require the exact forwarded code. |
| GR-X16 | Move from U into U. Require source-state abort. |
| GR-X17 | Move from U into I holding a real lock. Require abort before the destination is released. |
| GR-X18 | Move from U into D. Require source-state abort before mutation. |
| GR-X19 | Self-move in U requires the source-state abort before the same-object bypass. |
| GR-X21 | The exact underlying unlock returns a recoverable error without releasing. Public unlock must return the error and keep the binding and ownership so a retry can release the mutex. |
| GR-X22 | Underlying release reports a recoverable error during explicit destroy. Require propagation of that error, no reliance on later controller cleanup and a defined retry path for any still-owned resource. |
| GR-X23 | Fail the destination release before explicit move replaces an I owner. Neither original lock may be orphaned, and the source must remain unchanged. Observe both underlying ownership states before clearing the seam. |
| GR-X24 | Give the paired cleanup adapter two initialized unique locks and a known class TLS error immediately before adapter scope exit. Verify it releases both in order and restores that error as promised by the Threading documentation. |

Retire UL-L04–07 as constructor-path specifications once those fallible constructors move to explicit initialization plus acquisition. Their ordinary success and acquisition-failure behavior is already covered by UL-O05/06/10/11. Update UL-L08/09 to require duplicate-initialize abort and UL-L10 to verify U is preserved. Update UL-O01–04 to require receiver-state abort and move them into the lifecycle subtotal. GR-X20 folds into UL-L10. GR-X22 must report an actual release failure without losing track of ownership. It is not a request to destroy a locked underlying mutex.

**Count.** 43 added lifecycle or ownership cases in this sheet, four superseded historical cases in the current scoped count, and four ordinary cases reclassified as lifecycle. Net +39 cases and +43 lifecycle. The standalone-header and lock ownership fixes and native execution are pending.
