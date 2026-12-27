# Linear algebra owner lock-failure follow-up

[Math owner locks draft registrations](math_transfer_drafts.md) are awaiting compilation and execution. The original audit follows.

Static inventory of copy, explicit-move, and rvalue-initialize failures caused by locking a live source owner. No source, test, or build files were changed; no builds or tests were run.

This supplements [math_owners.md](math_owners.md), [public guards](math_linear_algebra_public_guards.md), and [operation locks](math_linear_algebra_operation_locks.md). Those inventories cover lifecycle and operation behavior broadly; this page narrows to source-lock failure during owner transfer and the diagnostic visible afterward.

## Shared setup and assertions

For each independently runnable row below, initialize the source with distinctive nonzero components, enable its thread safety, and initialize the destination with different nonzero components. Use the existing `pt_recursive_mutex_lock_override_error_code` seam set to `FT_ERR_INTERNAL`; capture the API return before restoring the seam. Each test should make one failing call only, so the public entry point and resulting diagnostic are unambiguous.

Capture `destination.get_error()` and `destination.get_error_str()` immediately after clearing the seam, before source accessors overwrite the class TLS diagnostic. Assert the exact returned error, D destination state, and matching diagnostic and message. Then verify the live source's components and retained mutex and retry the same entry point. Querying the diagnostic through the destroyed receiver proves that state permits both queries.

Copy and move have distinct implementation branches. The rvalue overload is a distinct public entry point but delegates directly to `move(other)`, so its failure mechanics and receiver/source outcomes are the same; still give it a separate body when proving that overload's observable contract.

## Independently runnable cases

| ID | Owner | Public call under injected source-lock failure | Receiver/source and diagnostic assertions | Status/evidence |
|---|---|---|---|---|
| MLAF-01 | `vector2` | `destination.initialize(static_cast<const vector2 &>(source))` | Shared assertions above. | MISSING. Copy branch lock failure returns `set_error(lock_error)` after destination enters D. |
| MLAF-02 | `vector2` | `destination.move(source)` | Shared assertions above. | MISSING. Explicit move has its own source-lock branch. |
| MLAF-03 | `vector2` | `destination.initialize(static_cast<vector2 &&>(source))` | Shared assertions above. | MISSING. Rvalue overload delegates to `move`. |
| MLAF-04 | `vector3` | `destination.initialize(static_cast<const vector3 &>(source))` | Shared assertions above. | MISSING. |
| MLAF-05 | `vector3` | `destination.move(source)` | Shared assertions above. | MISSING. |
| MLAF-06 | `vector3` | `destination.initialize(static_cast<vector3 &&>(source))` | Shared assertions above. | MISSING. |
| MLAF-07 | `vector4` | `destination.initialize(static_cast<const vector4 &>(source))` | Shared assertions above. | MISSING. |
| MLAF-08 | `vector4` | `destination.move(source)` | Shared assertions above. | MISSING. |
| MLAF-09 | `vector4` | `destination.initialize(static_cast<vector4 &&>(source))` | Shared assertions above. | MISSING. |
| MLAF-10 | `matrix2` | `destination.initialize(static_cast<const matrix2 &>(source))` | Shared assertions above. | MISSING. |
| MLAF-11 | `matrix2` | `destination.move(source)` | Shared assertions above. | MISSING. |
| MLAF-12 | `matrix2` | `destination.initialize(static_cast<matrix2 &&>(source))` | Shared assertions above. | MISSING. |
| MLAF-13 | `matrix3` | `destination.initialize(static_cast<const matrix3 &>(source))` | Shared assertions above. | MISSING. |
| MLAF-14 | `matrix3` | `destination.move(source)` | Shared assertions above. | MISSING. |
| MLAF-15 | `matrix3` | `destination.initialize(static_cast<matrix3 &&>(source))` | Shared assertions above. | MISSING. |
| MLAF-16 | `matrix4` | `destination.initialize(static_cast<const matrix4 &>(source))` | Shared assertions above. | STRENGTHEN existing combined test `test_matrix4_copy_and_move_lock_failure_keep_source`: split its copy call into its own body; add source component and `get_error`/`get_error_str` assertions. |
| MLAF-17 | `matrix4` | `destination.move(source)` | Shared assertions above. | STRENGTHEN same combined body; currently it asserts only error and destroyed destination, then source transform result. |
| MLAF-18 | `matrix4` | `destination.initialize(static_cast<matrix4 &&>(source))` | Shared assertions above. | MISSING. Existing body invokes explicit `move`, not rvalue initialize. |
| MLAF-19 | `quaternion` | `destination.initialize(static_cast<const quaternion &>(source))` | Shared assertions above. | MISSING. Quaternion copy branch explicitly initializes destination before source lock, then destroys destination on lock failure. |
| MLAF-20 | `quaternion` | `destination.move(source)` | Shared assertions above. | MISSING. Explicit move has its own source-lock branch. |
| MLAF-21 | `quaternion` | `destination.initialize(static_cast<quaternion &&>(source))` | Shared assertions above. | MISSING. Rvalue overload delegates to `move`. |

## Reconciliation and scope notes

- The owner ledger records the matrix4 copy/move evidence. Its existing test injects both failures and asserts destroyed receivers but checks neither diagnostic getter. Split the two already registered outcomes when implementing the correction.
- The three shared vector, matrix2/3/4 copy implementations set destination state to destroyed before attempting the source lock. Their lock error is recorded through the owner's class TLS `set_error`. Move follows the same destination-destroyed / source-unchanged failure behavior. Quaternion copy differs internally by initializing the destination and calling `destroy()` when source lock fails; externally it also returns the lock error and leaves destination destroyed. Quaternion move has the direct D-state failure branch.
- Every `initialize(T &&)` overload directly returns `this->move(other)`. It cannot add an independent lock branch, but an overload-specific test verifies the public overload routes to the same externally visible error and states.
- `get_error`/`get_error_str` abort only for `UNINITIALISED`, not `DESTROYED`; therefore querying diagnostics through the failed destination is supported. Since these values are class TLS, tests should avoid describing them as instance-owned diagnostic fields.
- This inventory excludes successful paths, allocation failures, initialization aborts, uninitialized-source aborts, and thread-safety policy. Those remain in the cited inventories.

Count **19 missing lifecycle cases** and **one existing-body correction** for the combined matrix4 body.
