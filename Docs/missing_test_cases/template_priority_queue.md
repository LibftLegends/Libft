# Priority queue test inventory

[Template priority queue draft registrations](template_priority_queue_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 38 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_priority_queue-38) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/priority_queue.hpp` and all three dedicated test files. U means constructed but not initialized, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Lifecycle guards

Use ordinary scalar values and successfully initialize then destroy before each D operation. Select the overloads explicitly. Erase and update receive nonthrowing callbacks so the lifecycle guard is the only expected termination path.

| U ID | D ID | Method that must abort |
|---|---|---|
| PQU-G01U | PQU-G01D | `enable_thread_safety()` |
| PQU-G02U | PQU-G02D | `is_thread_safe()` |
| PQU-G03U | PQU-G03D | `lock(&acquired)` |
| PQU-G04U | PQU-G04D | `unlock(FT_FALSE)` |
| PQU-G05U | PQU-G05D | Lvalue `push` |
| PQU-G06U | PQU-G06D | Rvalue `push` |
| PQU-G07U | PQU-G07D | `pop()` |
| PQU-G08U | PQU-G08D | `erase_if(predicate)` |
| PQU-G09U | PQU-G09D | `update_elements(update)` |
| PQU-G10U | PQU-G10D | Mutable `top()` |
| PQU-G11U | PQU-G11D | Const `top()` |
| PQU-G12U | PQU-G12D | `size()` |
| PQU-G13U | PQU-G13D | `capacity()` |
| PQU-G14U | PQU-G14D | `reserve(capacity)` |
| PQU-G15U | PQU-G15D | `empty()` |
| PQU-G16U | PQU-G16D | `clear()` |
| PQU-G17U | PQU-H01 | `get_error()` on U. The D outcome needs the source fix below. |
| PQU-G18U | PQU-H02 | `get_error_str()` on U. The D outcome needs the source fix below. |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| PQU-L01 | A second `initialize()` on I aborts. |
| PQU-L02 | Destroy on U succeeds and preserves eligibility for first initialization. |
| PQU-L03 | Repeated destroy on D succeeds without another free. |
| PQU-L04 | Same-owner initialize after ordinary destroy starts empty at its configured initial capacity. |
| PQU-L05 | Exact configured backing allocation failure returns `FT_ERR_PRIORITY_QUEUE_NO_MEMORY` with no live allocation. |
| PQU-L06 | Retrying configured initialization on the same owner after forced backing allocation failure succeeds. |
| PQU-L07 | Initialize with positive configured capacity constructs no elements while reserving backing storage. |
| PQU-L08 | Default zero-capacity initialization makes no backing allocation. |
| PQU-L09 | Explicit destroy releases each live tracked heap element exactly once. |
| PQU-L10 | Destructor on I releases the remaining elements and backing storage. |
| PQU-L11 | Destructor on D does not release previously destroyed storage again. |
| PQU-L12 | Destructor on U completes normally and preserves a prior diagnostic of an I peer. |
| PQU-L13 | Move from a distinct U source aborts. |
| PQU-L14 | I self-move preserves the original top address and heap order. |
| PQU-L15 | D self-move leaves the original configured capacity available for reinitialization. |
| PQU-L16 | Move from D to U transfers configured capacity for later initialization. |
| PQU-L17 | Move from distinct D to D transfers the source's configured capacity. |
| PQU-L18 | Move from D to populated I destroys the old destination element and adopts the source configuration. |
| PQU-L19 | Move from I to D transfers the original allocation without moving the stored elements. |
| PQU-L20 | Move into an I owner transfers the stateful comparator, demonstrated by an insertion followed by ordered drain. Use different comparator state on source and destination. |
| PQU-L21 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| PQU-L22 | Disable thread safety on D with no mutex succeeds. |

## Operational cases

| ID | Expected result |
|---|---|
| PQU-O01 | Const top aliases the current highest-priority stored element. |
| PQU-O02 | Const top on I empty returns the fallback and records `FT_ERR_PRIORITY_QUEUE_EMPTY`. |
| PQU-O03 | A successful lvalue push into existing capacity copies the input and publishes the new top. |
| PQU-O04 | Exact first lvalue push allocation failure leaves an I zero-capacity queue empty. |
| PQU-O05 | Exact first rvalue push allocation failure leaves the queue empty and the input unmoved. |
| PQU-O06 | Exact lvalue push growth allocation failure leaves prior capacity, heap contents and order intact. |
| PQU-O07 | Rvalue growth allocation failure on a nontrivial heap leaves the prior heap and move-observable input intact. |
| PQU-O08 | Reserve arithmetic overflow rejects the request before allocating and leaves a populated heap intact. |
| PQU-O09 | Reserve equal to current capacity succeeds with zero allocation attempts. |
| PQU-O10 | Successful growth relocates each nontrivial element exactly once and destroys its old storage object. |
| PQU-O11 | Clear destroys all live elements and retains the backing allocation for refill. |
| PQU-O12 | Erase-if on I empty returns false without invoking its predicate. |
| PQU-O13 | Erase-if matching all elements destroys each stored element and leaves size zero without releasing capacity. |
| PQU-O14 | Erase-if removing the root and an internal value leaves the complete retained sequence in comparator order. |
| PQU-O15 | Update on an I populated heap with no changes returns false and retains heap order. |
| PQU-O16 | Updating one nonroot element so it outranks the old root establishes the new top. |
| PQU-O17 | Removing the last remaining element invokes the storage destructor once and leaves the queue empty. |
| PQU-O18 | Lvalue push lock failure preserves heap size and members. |
| PQU-O19 | Rvalue push lock failure does not consume the input. |
| PQU-O20 | Pop lock failure returns the fallback and preserves the root. |
| PQU-O21 | Erase-if lock failure returns false without invoking the predicate. |
| PQU-O22 | Update lock failure returns false without invoking its callback. |
| PQU-O23 | Mutable top lock failure returns the fallback and publishes `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| PQU-O24 | Const top lock failure returns the fallback and publishes `FT_ERR_SYS_MUTEX_LOCK_FAILED`. |
| PQU-O25 | Size lock failure returns zero and publishes the lock error. Seed a populated queue. |
| PQU-O26 | Capacity lock failure returns zero and publishes the lock error. Seed a positive capacity. |
| PQU-O27 | Reserve lock failure returns the lock error without attempting allocation. |
| PQU-O28 | Empty lock failure returns true and publishes the lock error. Seed a populated queue. |
| PQU-O29 | Clear lock failure preserves live elements. |
| PQU-O30 | Public lock failure reports `FT_ERR_SYS_MUTEX_LOCK_FAILED` and clears the acquired flag. |
| PQU-O31 | Exact mutex wrapper allocation failure leaves the heap usable with thread safety disabled. |
| PQU-O32 | Repeated enable on an enabled queue makes no new mutex allocation. |
| PQU-O33 | Initialized error-string query reports text for the empty-heap error. |

For allocator cases observe the intended allocation after object and key setup. Use default capacity zero for first push, or reserve and fill a positive capacity for growth. Preserve a non-destructive observation of the input, size and diagnostic before draining. Failed push and failed reserve have different outward errors, `FT_ERR_NO_MEMORY` and `FT_ERR_PRIORITY_QUEUE_NO_MEMORY` respectively. Use distinct lifetime counters for backing relocation and heap repair in PQU-O10, for example use reserve growth to avoid sift moves. Confirm PQU-O31 routes wrapper `nothrow` allocation through the test build's observer. For lock failures use a successfully installed recursive mutex, capture the mapped error immediately, restore the override and then inspect data.

## Existing evidence and fixture improvements

- The registered scalar and reference-oracle bodies prove ordinary push, pop, comparator ordering, duplicates, and growth. The move-only editing body covers partial erase, erase with no further matches, updating values and empty update. It verifies retained values after the joint edit sequence. The scalar error body checks empty pop and mutable top diagnostics. Its move-themed name does not correspond to a call to `move`.
- The two dedicated explicit move registrations exercise a populated I source moved into U and into populated I. They assert payload transfer, mutex transfer and source initialization/reuse. The thread-safety registrations assert installation, blocking acquisition and ordinary disable.
- PQU-F01 strengthens the existing reserve allocation failure body with exact attempt and live-allocation evidence at the reserve call. Its existing assertions already establish the returned error, unchanged capacity and successful retry.
- PQU-F02 strengthens the existing scalar rvalue growth failure body by asserting that the allocation failure came from the heap growth attempt. The paired configured overflow case in that registration reaches a different guard. It cannot serve as allocation-failure evidence.

## Source decisions and fixture needs

- PQU-H01 and PQU-H02 track the D diagnostics. Both methods currently abort on D, contrary to Libft's lifecycle contract. Verify both explicit-destroy and failed-initialization states once corrected.
- PQU-H03 tracks U self-move. The identity guard currently runs before invalid source checking.
- PQU-H04 and PQU-H05 track I and D source diagnostic propagation respectively. Explicit move sets success after state transfer.
- PQU-H06 tracks comparator assignment throwing in explicit move. Assignment occurs after old destination cleanup, so establish the supported comparator contract and failure postcondition.
- PQU-H07 tracks enable after native recursive mutex storage allocation failure. Establish an exact fixture separate from wrapper allocation.
- PQU-H08 tracks busy disable. The implementation detaches and deletes the mutex wrapper even if destruction reports busy.
- PQU-H09 tracks old destination cleanup failure in move and source preservation once a safe busy path is defined.
- PQU-H10 tracks null acquire output to public lock when a mutex is installed. Resolve the ownership contract first.
- PQU-H11 and PQU-H12 track throwing copy and move construction respectively during insertion into already reserved storage. Both run under the queue lock.
- PQU-H13 tracks throwing move during backing relocation. The old range is destroyed one element at a time as relocation advances.
- PQU-H14 tracks throwing comparator during heap repair. Establish supported comparator semantics before designing a regression.
- PQU-H15 tracks throwing result move assignment in pop. PQU-H16 tracks throwing root reconstruction from the last element. They occur at different points relative to root lifetime and size changes.
- PQU-H17 tracks throwing element move during erase compaction. Callback throwing itself is outside the documented callback contract.

The 89 new cases comprise 56 lifecycle and 33 ordinary cases. Two existing fixture repairs and 17 source or fixture decisions are tracked separately. TPL-L14 is replaced by the lifecycle cases. Reserve and growth cases plus the element construction decisions resolve the priority queue portion of TPL-O08. Its stack portion remains open.
