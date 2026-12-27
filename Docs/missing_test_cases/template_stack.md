# Stack test inventory

[Template stack draft registrations](template_stack_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 29 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_stack-29) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/stack.hpp` and every registered direct use in `test_template_stack_move.cpp`, `test_template_stack_thread_safety.cpp`, and `test_template.cpp`. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Lifecycle guards

For D, initialize successfully and explicitly destroy before the tested call. For U, use ordinary default construction. Select each push and top overload explicitly. Assert lifecycle termination and use the method diagnostic for attribution where the Windows child runner captures it.

| U ID | D ID | Method that must abort |
|---|---|---|
| STK-G01U | STK-G01D | `enable_thread_safety()` |
| STK-G02U | STK-G02D | `is_thread_safe()` |
| STK-G03U | STK-G03D | `lock(&acquired)` |
| STK-G04U | STK-G04D | `unlock(FT_FALSE)` |
| STK-G05U | STK-G05D | Lvalue `push` |
| STK-G06U | STK-G06D | Rvalue `push` |
| STK-G07U | STK-G07D | `pop()` |
| STK-G08U | STK-G08D | Mutable `top()` |
| STK-G09U | STK-G09D | Const `top()` |
| STK-G10U | STK-G10D | `size()` |
| STK-G11U | STK-G11D | `empty()` |
| STK-G12U | STK-G12D | `clear()` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| STK-L01 | A second `initialize()` on I aborts. |
| STK-L02 | Destroy on U returns success and the owner can initialize. |
| STK-L03 | Repeated destroy on D returns success without another node release. |
| STK-L04 | Same-owner initialization after destroy of a populated I stack starts empty. |
| STK-L05 | Explicit destroy releases each live tracked element once. |
| STK-L06 | Destructor on I releases the remaining elements and their nodes. |
| STK-L07 | Destructor on I with only a spare frees it without another element destructor. |
| STK-L08 | Destructor on D does not release previously destroyed storage again. |
| STK-L09 | Destructor on U completes normally and preserves a prior diagnostic of an I peer. |
| STK-L10 | Move from a distinct U source aborts. |
| STK-L11 | U self-move aborts because the source guard precedes identity handling. |
| STK-L12 | I self-move preserves the original top address and order. |
| STK-L13 | D self-move returns success and leaves destroyed diagnostic access valid. |
| STK-L14 | Move from D to U makes the destination D. Immediate diagnostic access distinguishes the states. |
| STK-L15 | Move from distinct D to D preserves valid destroyed diagnostic access. |
| STK-L16 | Move from D to populated I destroys the old destination element exactly once and leaves the destination destroyed. |
| STK-L17 | Move from populated I to D adopts the original nodes without moving their elements. |
| STK-L18 | Move from populated I to populated I releases the old destination nodes and elements once. |
| STK-L19 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| STK-L20 | Disable thread safety on D without a mutex returns success. |

## Operational cases

| ID | Expected result |
|---|---|
| STK-O01 | Empty pop returns the scalar fallback and records `FT_ERR_EMPTY`. |
| STK-O02 | Empty mutable top records `FT_ERR_EMPTY`. |
| STK-O03 | Empty const top records `FT_ERR_EMPTY`. |
| STK-O04 | Const top on I populated aliases the stored element. |
| STK-O05 | Three distinct pushes drain in exact LIFO order without a move between stacks. |
| STK-O06 | Clear destroys all live elements and releases the live nodes plus the spare. |
| STK-O07 | Pop with an existing spare frees the removed node and retains only one spare. |
| STK-O08 | First lvalue push allocation failure leaves the stack empty. |
| STK-O09 | First rvalue push allocation failure leaves the stack empty and the input unmoved. |
| STK-O10 | Lvalue push allocation failure into a populated stack preserves the original nodes and order. |
| STK-O11 | Rvalue push allocation failure into a populated stack leaves the input unmoved and the original nodes intact. |
| STK-O12 | Retrying a failed push into a populated stack succeeds and retains previous order. |
| STK-O13 | Lvalue push lock failure leaves the stack contents unchanged without a node allocation. |
| STK-O14 | Rvalue push lock failure leaves the input unmoved. |
| STK-O15 | Pop lock failure returns the fallback and preserves the top. |
| STK-O16 | Mutable top lock failure returns a fallback reference and records `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| STK-O17 | Const top lock failure returns a fallback reference and records `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| STK-O18 | Size lock failure returns zero and publishes the lock error. Seed a populated stack. |
| STK-O19 | Empty lock failure returns true and publishes the lock error. Seed a populated stack. |
| STK-O20 | Clear lock failure preserves the live nodes. |
| STK-O21 | Public lock failure reports the lock error and clears the acquired flag. |
| STK-O22 | Exact mutex wrapper allocation failure leaves the stack usable with thread safety disabled. |
| STK-O23 | Repeated enable on an enabled stack makes no new mutex allocation. |
| STK-O24 | Initialized error-string query returns text for the last empty-stack error. |

Observe allocation attempts around only the target call. A first push uses a fresh initialized stack. A populated allocation-failure case uses successful pushes and no pops during setup so the spare cannot satisfy the tested call. Count the target attempt, record the diagnostic immediately and check the number of live allocations after failure. Use a nonthrowing move-observable element for tests that require input preservation. For STK-O22, verify that the build routes wrapper creation through the selected allocation observer. For lock failures install thread safety and prepare the stack before setting the recursive mutex test override, then restore it before reading preserved contents or cleaning up.

## Existing evidence and repairs

- The reusable-node registration proves a spare node can transfer from I into U, be reused, and be freed by explicit destroy. Its allocation and free deltas cover that storage path. STK-L05 instead covers live elements with observed destructors.
- The dedicated move registrations cover I populated into U and into I populated, including destination mutex adoption and source reuse. STK-S01–03 strengthen the three registered move/drain bodies whose assertions only compare length. Check reverse insertion order and inspect successful pop status, so the populated destination test also distinguishes incoming values from the replaced ones. STK-L18 independently verifies old-owner cleanup with lifetime counters.
- The registered diagnostic body exercises both U aborts and valid D access for both diagnostics. The thread-safety bodies exercise normal enable, lock, contended acquisition and disable.
- STK-F01 repairs `test_ft_stack_resets_errno_after_successful_push`, which calls pop on U and expects successive reads of the same diagnostic slot to yield distinct errors. Initialize first, observe the empty pop error immediately, then assert the successful push's diagnostic before calling top. STK-O01 independently covers both the empty pop result and its diagnostic.

## Source decisions and fixture needs

- STK-H01 and STK-H02 track I and D source diagnostic propagation respectively when moving into I. Destination cleanup runs before reading the specialization's shared diagnostic slot. Define status and diagnostic propagation independently.
- STK-H03 tracks busy thread-safety disable. It detaches and deletes the mutex wrapper even when mutex destruction reports busy. Establish safe ownership and unlock/retry semantics first.
- STK-H04 tracks move when cleanup of an old I destination fails. Establish safe cleanup and source preservation before testing it.
- STK-H05 tracks native recursive mutex storage failure after wrapper allocation. Establish a separate failure fixture for the native allocation.
- STK-H06 tracks public lock with null acquire output and a live mutex. Resolve how acquire ownership should be reported.
- STK-H07 through STK-H10 track throwing copy or move construction into fresh versus cached node storage. Decide the supported element contract and recovery for each condition.
- STK-H11 tracks throwing result move assignment in pop. The top link is updated before element transfer completes. Establish the supported element contract and cleanup before adding a regression.

The 68 new cases comprise 44 lifecycle and 24 ordinary cases, plus three strengthening tasks, one fixture repair, and 11 source or fixture decisions tracked separately. TPL-L11 is replaced by the lifecycle cases. TPL-O08 is replaced by the stack, queue, and priority queue inventories together. Stack first-node and subsequent-node allocation failure are separate from its element construction obligations.
