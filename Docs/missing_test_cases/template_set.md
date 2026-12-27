# Ordered set test inventory

[Template set draft registrations](template_set_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 28 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_set-28) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/set.hpp`, Libft's lifecycle and thread-safety rules, and all four direct registered test files. U is default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Lifecycle guards

For each D setup, initialize successfully and explicitly destroy before the call. For each U setup, construct normally without initialization. Assert process termination through the lifecycle abort route. Check the method name in the diagnostic when using a child runner that captures stderr. This distinguishes each insert and find overload.

| U ID | D ID | Method that must abort |
|---|---|---|
| SET-G01U | SET-G01D | `enable_thread_safety()` |
| SET-G02U | SET-G02D | `is_thread_safe()` |
| SET-G03U | SET-G03D | `lock(&acquired)` |
| SET-G04U | SET-G04D | `unlock(FT_FALSE)` |
| SET-G05U | SET-G05D | `insert(const T&)` |
| SET-G06U | SET-G06D | `insert(T&&)` |
| SET-G07U | SET-G07D | Mutable `find(key)` |
| SET-G08U | SET-G08D | Const `find(key)` |
| SET-G09U | SET-G09D | `remove(key)` |
| SET-G10U | SET-G10D | `size()` |
| SET-G11U | SET-G11D | `empty()` |
| SET-G12U | SET-G12D | `clear()` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| SET-L01 | A second `initialize()` on I aborts. Use an already initialized empty set. |
| SET-L02 | `destroy()` on U returns success and the same set can initialize. |
| SET-L03 | Second `destroy()` on D returns success without destroying a tracked element again. |
| SET-L04 | Same-object initialization after explicit destroy of a populated I set starts empty. |
| SET-L05 | Dirty I set with a tracked element releases that element exactly once on explicit destroy. |
| SET-L06 | Destructor on I destroys its tracked element and releases its backing allocation. |
| SET-L07 | Destructor on D does not repeat the element destruction. |
| SET-L08 | Destructor on U completes normally and preserves the specialization's prior diagnostic. |
| SET-L09 | `move` from a distinct U source aborts. |
| SET-L10 | Self-move of I preserves the element and its address. |
| SET-L11 | Self-move of D succeeds and leaves the set eligible for reinitialization. |
| SET-L12 | Move from distinct D to U puts the destination in D. Successful diagnostic access distinguishes D from U. |
| SET-L13 | Move from distinct D to D leaves the destination destroyed. |
| SET-L14 | Move from distinct D to I releases the old destination element exactly once and leaves the destination destroyed. |
| SET-L15 | Move from I to D transfers the original element allocation. |
| SET-L16 | Configured backing allocation failure returns `FT_ERR_NO_MEMORY` and leaves the owner D with no live allocation. |
| SET-L17 | Retrying configured initialization on the same owner after the forced allocation failure succeeds and yields an empty set. |
| SET-L18 | `disable_thread_safety()` on U returns `FT_ERR_INVALID_STATE`. |
| SET-L19 | `disable_thread_safety()` on D with no mutex returns success. |

## Operational and failure cases

| ID | Expected result |
|---|---|
| SET-O01 | Const lookup returns the address of the matching key in an I set. |
| SET-O02 | Const lookup on I with an absent key returns null with `FT_ERR_NOT_FOUND`. |
| SET-O03 | Mutable lookup on I with an absent key returns null with `FT_ERR_NOT_FOUND`. Sample the diagnostic before any later call. |
| SET-O04 | `empty()` on I empty returns true with a success diagnostic. |
| SET-O05 | `empty()` on I populated returns false with a success diagnostic. |
| SET-O06 | Clear of a populated nontrivial set destroys each stored element once and leaves the set empty. |
| SET-O07 | The first subsequent insertion after clear can reuse capacity without a new allocation. |
| SET-O08 | Allocation failure on first lvalue insertion leaves the I set empty. |
| SET-O09 | Allocation failure on first rvalue insertion leaves the I set empty and does not consume the supplied key. |
| SET-O10 | At capacity, lvalue insertion growth failure preserves prior membership and the addresses of retained keys. |
| SET-O11 | At capacity, rvalue insertion growth failure preserves prior membership and does not consume the supplied key. |
| SET-O12 | Retrying insertion of the same distinct key after forced growth failure succeeds. Verify the earlier keys are still present. |
| SET-O13 | At capacity, duplicate lvalue insertion makes zero allocation attempts. |
| SET-O14 | At capacity, duplicate rvalue insertion makes zero allocation attempts and does not consume the supplied key. |
| SET-O15 | Lock failure in lvalue insert preserves membership. |
| SET-O16 | Lock failure in rvalue insert does not consume the supplied key. |
| SET-O17 | Lock failure in mutable find returns null and publishes `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| SET-O18 | Lock failure in const find returns null and publishes `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| SET-O19 | Lock failure in remove preserves the targeted key. |
| SET-O20 | Lock failure in size returns zero with `FT_ERR_SYS_MUTEX_LOCK_FAILED`. Seed a nonempty set. |
| SET-O21 | Lock failure in empty returns true with `FT_ERR_SYS_MUTEX_LOCK_FAILED`. Seed a nonempty set. |
| SET-O22 | Lock failure in clear preserves the elements. |
| SET-O23 | Public lock failure reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and clears the acquired flag. |
| SET-O24 | First mutex allocation failure in enable returns `FT_ERR_NO_MEMORY` and leaves thread safety disabled. |
| SET-O25 | Repeating enable after success preserves the installed mutex, verified by zero new allocation attempts. |

For SET-L16/17 and SET-O07–14 use the CMA failure controller or allocation observer. Construct test keys and seed the set before arming the hook. For first insertion use initial capacity zero. For growth and duplicate cases use capacity one and seed one element before observing the call. For SET-O07 configure reserved capacity, clear after seeding, and then observe the insertion. Verify allocator deltas around the intended operation and restore the controller before assertions. Use a nonthrowing move-observable key where preservation of the input is required. SET-O24 targets the `nothrow` creation of the mutex and requires evidence the test binary routes it through CMA. For SET-O15–23 use the test recursive-mutex lock override only after enable succeeds. Snapshot the error immediately and clear the override before probing membership or disposing of the fixture.

## Existing evidence

- The registered seeded insert/remove oracle covers ordinary membership, successful growth for trivial keys, duplicate suppression by size, lookup across many insert positions and both present and absent removal. The registered nontrivial test covers middle removal, shifting for string keys and the explicit configured-capacity overflow guard. Allocation failure, element lifetime and allocator counts require independent evidence.
- The move bodies cover an I populated source into U and into I, with mutex transfer, as well as an unlocked set moving to U. They show the moved-from owner can initialize and enable again. They do not execute moves from an explicitly D source.
- The diagnostic lifecycle body already asserts U abort for both diagnostic methods and valid D access for both. The thread-safety bodies assert normal install, acquisition, contended lock and then normal disable.
- SET-F01 repairs the registered `test_ft_set_resets_errno_after_successful_insert`. It calls find on U before initialization. After a later successful find it expects `FT_ERR_NOT_FOUND` and `FT_ERR_SUCCESS` from consecutive reads of the same diagnostic slot. Initialize first, establish the miss with an immediate diagnostic read, then assert the successful insert's diagnostic before any lookup can overwrite it. Keep this repair separate from the independent SET-O03 miss case.

## Cases requiring a source decision or exact fixture

- SET-H01, U self-move. The implementation returns success before validating source state. The authoritative contract requires validation before the self check.
- SET-H02, D source diagnostic propagation. Move currently writes success. Seed a non-success diagnostic just before moving and settle the shared thread-local contract before implementing this assertion.
- SET-H03, I source diagnostic propagation. Resolve the same contract with an I source and confirm any internal destination cleanup cannot overwrite the saved source value.
- SET-H04, failed native mutex storage allocation during enable. It uses native `malloc` in recursive mutex setup, separate from the CMA-backed mutex object allocation. Identify an exact fixture.
- SET-H05, busy disable. The implementation clears the owner pointer and deletes the mutex wrapper even if its destroy reports busy. Define safe ownership and unlock/retry semantics and fix the path before a regression runs.
- SET-H06, destroy failure with a held mutex. Define a safe retry postcondition with observable element ownership and lock cleanup.
- SET-H07, move cleanup failure. Settle the destination state and source preservation when old destination cleanup fails.
- SET-H08, insertion copy construction failure after shifting. The insertion path shifts elements before constructing the new key and has no recovery handler. Establish supported throwing-element and rollback semantics.
- SET-H09, relocation move construction failure during growth. The current nontrivial loop individually moves and then destroys elements. Resolve exception support and cleanup for partial relocation.
- SET-H10, public lock with a null acquired flag and installed mutex. The path can acquire a lock without emitting the acquisition flag. Resolve null-output behavior before implementing the guard regression.

The 68 new cases comprise 43 lifecycle and 25 ordinary cases. TPL-L10 maps to the lifecycle transitions. TPL-O07 maps to SET-O08–12 and the source-dependent SET-H08. SET-F01 is an existing registration repair. SET-H01–10 are enumerated separately from the count.
