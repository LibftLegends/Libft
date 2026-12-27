# Unique pointer test inventory

[Template unique ptr draft registrations](template_unique_ptr_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_unique_ptr-22) lists 22 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Reviewed `Modules/Template/unique_ptr.hpp`, `pointer_allocation.hpp`, the authoritative lifecycle instructions in `AGENTS.md`, and every direct Test call site. U means default-constructed, I means initialized, and D means destroyed. Each U or D ID is its own registration. Start each D case by successfully initializing and explicitly destroying the owner.

## Lifecycle

| ID | Call on U / D | Expected result |
|---|---|---|
| UP-G01U / UP-G01D | mutable dereference | Proxy reports `FT_ERR_INVALID_STATE`. |
| UP-G02U / UP-G02D | const dereference | Const proxy reports `FT_ERR_INVALID_STATE`. |
| UP-G03U / UP-G03D | mutable arrow called directly | Returns null. |
| UP-G04U / UP-G04D | const arrow called directly | Returns null. |
| UP-G05U / UP-G05D | mutable subscript | Proxy reports `FT_ERR_INVALID_STATE`. |
| UP-G06U / UP-G06D | const subscript | Const proxy reports `FT_ERR_INVALID_STATE`. |
| UP-G07U / UP-G07D | mutable `get` | Returns null. |
| UP-G08U / UP-G08D | const `get` | Returns null. |
| UP-G09U / UP-G09D | `release` | Returns null. |
| UP-G10U / UP-G10D | `reset` with caller-owned scalar | No ownership transfer. Prove with a counted object's lifetime and caller cleanup. |
| UP-G11U / UP-G11D | boolean conversion | Returns false. |

For D, verify `get_error()` immediately after the operation as part of the guard outcome. For U, use only public results and cleanup evidence. A second owner of the same specialization can see the same thread-local slot, but calling a diagnostic on U is itself a death case.

| ID | One transition or guard |
|---|---|
| UP-L01 | `get_error()` on U aborts. |
| UP-L02 | `get_error_str()` on U aborts. |
| UP-L03 | `get_error_str()` on D reports the error recorded by a rejected operation on that owner. |
| UP-L04 | `destroy()` on U returns success and the object remains eligible for first initialization. |
| UP-L05 | `destroy()` on an empty I owner reaches D. |
| UP-L06 | Repeated `destroy()` on D does not release the previously owned object twice. |
| UP-L07 | Empty `initialize()` on an explicitly destroyed scalar owner creates an empty I owner. |
| UP-L08 | Raw-scalar `initialize` on D takes ownership of the supplied object. |
| UP-L09 | Positive-size `initialize` on D creates an accessible array. |
| UP-L10 | `initialize_value` on D constructs one accessible object with the supplied argument. |
| UP-L11 | Scope exit from U completes silently and preserves the specialization's prior diagnostic. |
| UP-L12 | Scope exit from D does not release a previously destroyed tracked object twice. |
| UP-L13 | Scope exit from I deletes the owned scalar exactly once. |
| UP-L14 | Scope exit from I destroys every owned array element exactly once. |
| UP-L15 | Explicit `move` from a distinct U source aborts. |
| UP-L16 | Explicit self-move on I succeeds and keeps ownership. |
| UP-L17 | Explicit self-move on D succeeds and leaves the object destroyed. |
| UP-L18 | Moving from I empty to U produces an I empty destination. |
| UP-L19 | Moving from I scalar to D installs the original scalar in the destination. |
| UP-L20 | Moving from D to U makes the destination D, as shown by valid diagnostic access. |
| UP-L21 | Moving from D to I releases the old destination scalar exactly once and leaves the destination D. |
| UP-L22 | Explicit move of an array transfers array length and ownership to the destination. |
| UP-L23 | Move assignment from a distinct U source aborts. |
| UP-L24 | Self-move assignment on I leaves the same scalar owned. |
| UP-L25 | Allocation-backed array initialization with an injected null allocation returns `FT_ERR_NO_MEMORY` and ends D. |
| UP-L26 | In-place value initialization with an injected null allocation returns `FT_ERR_NO_MEMORY` and ends D. |
| UP-L27 | Same-owner array retry after allocation failure succeeds and owns the requested elements. |
| UP-L28 | Same-owner value retry after allocation failure succeeds and owns the requested scalar. |
| UP-L29 | Value-constructor exception releases its allocation. Track the allocation separately from the constructor attempt. |
| UP-L30 | Scope exit from U after explicitly enabling thread safety releases the separately owned mutex. |

UP-L25/26 use an exact one-shot allocation target. Class-local `nothrow` allocation hooks can isolate scalar and array allocation, or the CMA controller can count the target attempt when the test links the global overrides. Seed the fixture first. Reject evidence from a count overflow, from a constructor exception, or from a failing test setup. UP-L29 targets the cleanup invoked by the C++ new expression on constructor throw. Enable the observer before only the target call and restore it before asserting. UP-L01/02/15/23 need the existing lifecycle death-test route with each callback exercised, including native Windows release verification.

## Ordinary cases

| ID | One behavior to exercise |
|---|---|
| UP-O01 | Mutable dereference of an I empty owner reports `FT_ERR_INVALID_POINTER`. |
| UP-O02 | Const dereference of an I empty owner reports `FT_ERR_INVALID_POINTER`. |
| UP-O03 | Direct mutable arrow on I empty returns null and records `FT_ERR_INVALID_POINTER`. |
| UP-O04 | Direct const arrow on I empty returns null and records `FT_ERR_INVALID_POINTER`. |
| UP-O05 | Mutable dereference on I scalar refers to the original object. |
| UP-O06 | Const dereference on I scalar refers to the original object. |
| UP-O07 | Direct const arrow on I scalar returns the original object's address. |
| UP-O08 | Const `get()` on I scalar returns the same address. |
| UP-O09 | Mutable subscript on an I scalar rejects index zero with `FT_ERR_INVALID_OPERATION`. |
| UP-O10 | Const subscript on an I scalar rejects index zero with `FT_ERR_INVALID_OPERATION`. |
| UP-O11 | Const subscript reads the last valid element of an I array. |
| UP-O12 | Const subscript rejects the exact end of an I array. |
| UP-O13 | Const subscript on an I null array reports `FT_ERR_INVALID_OPERATION`. |
| UP-O14 | Boolean conversion on I empty returns false with a success diagnostic. |
| UP-O15 | Boolean conversion on I owned returns true. |
| UP-O16 | `release()` from scalar ownership returns the original object without deleting it. |
| UP-O17 | `release()` from array ownership returns the original array without deleting any element. |
| UP-O18 | `release()` on an I empty owner returns null with a success diagnostic. |
| UP-O19 | `reset()` on an I empty owner keeps it empty and usable. |
| UP-O20 | Scalar-to-scalar `reset` destroys the previous scalar exactly once. |
| UP-O21 | Array-to-scalar `reset` destroys every previous element exactly once. |
| UP-O22 | Scalar-to-empty `reset()` deletes the old scalar exactly once. |
| UP-O23 | Reset to a valid new array uses the new array length for subsequent indexing. |
| UP-O24 | Range-rejected reset to a supplied array preserves existing scalar ownership. Use bounded allocated storage and check status before any subscript. |
| UP-O25 | Lock failure in `reset` preserves existing ownership. Keep the candidate caller-owned until the status is observed. |
| UP-O26 | Lock failure in `release` leaves the original scalar owned. |
| UP-O27 | Lock failure through the public `lock` method clears the acquired flag. |
| UP-O28 | Repeated thread-safety enable leaves the existing mutex installed, including while the caller owns its lock. |
| UP-O29 | Mutex allocation failure during enable leaves the owner usable without a mutex. Target the single `nothrow` allocation before mutex initialization. |
| UP-O30 | Busy `disable_thread_safety` returns `FT_ERR_THREAD_BUSY` and keeps the held mutex installed so the caller can unlock it. |
| UP-O31 | `std::in_place` construction places the argument into the new owned object. |
| UP-O32 | Failed raw-array compatibility construction releases the supplied array exactly once. Trigger the checked count before indexing. |

Use the existing test-only recursive lock override for UP-O25–27 with an enabled, live mutex. Restore it before further owner operations. Snapshot the diagnostic before any `get()` or `is_thread_safe()` call overwrites it.

## Existing evidence and decisions before additional cases

- `test_ft_uniqueptr_uninitialised_self_move_aborts` covers U self-move through `move`. Direct move into U with a populated source transfers its mutex and value in `test_ft_uniqueptr_move_constructor_rebuilds_mutex`, despite the legacy name. `test_ft_uniqueptr_move_assignment_rebuilds_mutex` covers a populated I destination receiving an I source and source reuse as empty. `test_ft_uniqueptr_get_error_is_valid_after_destroy` covers `get_error()` on D.
- `test_ft_uniqueptr_reset_same_pointer_preserves_object` proves no self-reset deletion and eventual exact-once scalar deletion. `test_ft_uniqueptr_array_bounds_and_empty_contract` covers mutable last and exact-end indices, zero and null arrays, array size overflow, rejected raw adoption followed by retry. `test_ft_unique_ptr_variadic_constructor_uses_custom_concept` covers explicit `initialize_value` success and mutable arrow.
- The registered partial array constructor rollback body checks one allocation, one partial destruction, no surviving allocation, and same-overload retry. The registered value exception body checks `FT_ERR_INTERNAL` and empty reinitialization. UP-L29 supplies its independent deallocation gap. The source-lock failure test covers injected source-lock error, source ownership, same-thread ownership rejection, and retry with an initially inactive destination.
- The plain `test_ft_unique_ptr_basic`, `array`, `release`, and `swap` functions have no registration or caller in the repository. Credit corresponding assertions only after independently registering or covering their outcomes.
- UP-H01–04 each require an agreed fix for a duplicate initializer (`initialize()`, `initialize(pointer, ...)`, `initialize(size)`, `initialize_value(...)`, respectively). The header currently returns `FT_ERR_INVALID_STATE` while `AGENTS.md` requires an abort absent an exception. The documented unique-pointer exceptions address constructors, assignment, and proxies.
- UP-H05 tracks self move assignment on U. Its identity short-circuit bypasses the U-source guard in `move`, although the lifecycle instructions validate source state before identity. UP-H06 tracks `destroy()` while a mutex is held. The implementation returns busy before storage cleanup and the general contract requires cleanup to continue. Establish the safe ownership and retry contract before writing the regression.
- UP-H07 tracks enable after native recursive mutex setup failure. Establish the exact supported injection point and distinguish it from UP-O29's allocation failure. UP-H08 tracks lock-free pointer observations with optional locking enabled. Resolve whether external locking is required before selecting a concurrency test. UP-H09 tracks mutable empty-proxy fallback conversion. Decide the fallback reference contract before asserting it. UP-H10 tracks array length failure raised by the allocation expression after the explicit count check. Require an exact portable fixture before adding that case.

This adds 84 cases, with 52 lifecycle and 32 ordinary. The ten UP-H cases are separate. TPL-L18 maps to the lifecycle and reset cases above. TPL-O11 maps to UP-O01–04, UP-O20–22, UP-L25–29 and the existing partial-array rollback assertions. UP-O20 replaces both overlapping historical reset descriptions with one registration.
