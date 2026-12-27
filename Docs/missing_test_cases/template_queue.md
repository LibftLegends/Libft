# Template queue test inventory

[Template queue draft registrations](template_queue_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 14 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_queue-14) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/queue.hpp` and the five dedicated registered test files. The queue owns its own singly linked nodes and one spare node. It shares a storage pattern with the deque and has a separate implementation. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Destroyed receiver guards

Each setup initializes successfully, explicitly destroys, then calls the indicated operation in the lifecycle death fixture. Use a scalar value for both enqueue overloads and explicitly select const access for QUE-G10. Check the method in the diagnostic when supported by the child runner.

| ID | D operation that must abort |
|---|---|
| QUE-G01 | `enable_thread_safety()` |
| QUE-G02 | `disable_thread_safety()` |
| QUE-G03 | `is_thread_safe()` |
| QUE-G04 | `lock(&acquired)` |
| QUE-G05 | `unlock(FT_FALSE)` |
| QUE-G06 | Lvalue `enqueue` |
| QUE-G07 | Rvalue `enqueue` |
| QUE-G08 | `dequeue()` |
| QUE-G09 | Mutable `front()` |
| QUE-G10 | Const `front()` |
| QUE-G11 | `front_proxy()` |
| QUE-G12 | `size()` |
| QUE-G13 | `empty()` |
| QUE-G14 | `clear()` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| QUE-L01 | Same owner reinitializes after explicit destroy of a populated queue and starts empty. |
| QUE-L02 | Explicit destroy releases each live tracked element once. |
| QUE-L03 | Explicit destroy frees the already empty spare without another element destructor. |
| QUE-L04 | Destructor on I releases the remaining element and its node. |
| QUE-L05 | Destructor on I with only a spare frees it without destroying an element. |
| QUE-L06 | Destructor on D does not release previously destroyed storage again. |
| QUE-L07 | Move from a distinct U source aborts. Replace the existing unconditional-success registration with this case. |
| QUE-L08 | Explicit U self-move aborts because source validation precedes the identity check. |
| QUE-L09 | I self-move preserves the original front element address and FIFO order. |
| QUE-L10 | D self-move succeeds and leaves destroyed diagnostic access valid. |
| QUE-L11 | Move from D to U puts the destination in D. Immediate diagnostic access distinguishes D from U. |
| QUE-L12 | Move from distinct D to D preserves valid destroyed diagnostic access. |
| QUE-L13 | Move from distinct D to populated I destroys the old destination element once and leaves the destination destroyed. |
| QUE-L14 | Move from populated I to D transfers the original nodes with no element copy or move. |
| QUE-L15 | Move from populated I to populated I releases the old destination node and its tracked element exactly once. |
| QUE-L16 | Move from I empty with no cached node into U leaves the destination I empty. |

## Ordinary cases

| ID | Expected result |
|---|---|
| QUE-O01 | Empty dequeue returns the default scalar and records `FT_ERR_EMPTY`. |
| QUE-O02 | Empty mutable front records `FT_ERR_EMPTY`. |
| QUE-O03 | Empty const front records `FT_ERR_EMPTY`. |
| QUE-O04 | Const front on a populated queue aliases the stored element. |
| QUE-O05 | Valid front proxy's arrow yields the stored element's address. |
| QUE-O06 | Valid front proxy's dereference aliases the stored element. |
| QUE-O07 | Valid front proxy's value conversion copies the stored value. |
| QUE-O08 | Empty front proxy reports invalid and exposes `FT_ERR_EMPTY` through its own error accessor. |
| QUE-O09 | Empty front proxy's arrow returns null and publishes its saved error to the queue diagnostic. |
| QUE-O10 | Empty front proxy's value conversion returns the default scalar. |
| QUE-O11 | Default-constructed proxy reports `FT_ERR_INVALID_STATE` and returns null from arrow without a parent. |
| QUE-O12 | Clear destroys all live elements once and releases both live and cached node storage. |
| QUE-O13 | With one spare already present, dequeue immediately frees the removed node and retains only one spare. |
| QUE-O14 | First lvalue enqueue allocation failure leaves the queue empty. |
| QUE-O15 | First rvalue enqueue allocation failure leaves the queue empty and the input unmoved. |
| QUE-O16 | Lvalue enqueue allocation failure into a populated queue preserves the original nodes and FIFO order. |
| QUE-O17 | Rvalue enqueue allocation failure into a populated queue leaves the input unmoved and the original nodes linked. |
| QUE-O18 | Retrying a failed enqueue into a populated queue succeeds and preserves the prior order. |
| QUE-O19 | Lvalue enqueue lock failure preserves membership without a node allocation. |
| QUE-O20 | Rvalue enqueue lock failure leaves the input unmoved. |
| QUE-O21 | Dequeue lock failure returns the fallback and preserves the stored front element. |
| QUE-O22 | Mutable front lock failure sets the injected diagnostic without returning the actual front reference. |
| QUE-O23 | Const front lock failure sets the injected diagnostic without returning the actual front reference. |
| QUE-O24 | Front proxy lock failure produces an invalid proxy with the injected status. |
| QUE-O25 | Size lock failure returns zero and publishes the injected status. Seed a populated queue. |
| QUE-O26 | Empty lock failure returns true and publishes the injected status. Seed a populated queue. |
| QUE-O27 | Clear lock failure preserves the nodes and publishes the injected status. |
| QUE-O28 | Public lock failure reports the injected status and clears the acquired flag. |
| QUE-O29 | Mutex wrapper allocation failure leaves thread safety disabled and records `FT_ERR_NO_MEMORY`. |
| QUE-O30 | Repeating enable makes no new mutex allocation. |

Use the CMA observer after successful setup to prove the single target attempt and compare live storage before and after the operation. For first enqueue, initialize without adding nodes. For populated failure, seed live nodes with enqueues and no intervening dequeues, ensuring no spare exists. Use a nonthrowing move-observable element for branches that must leave the input unchanged. Queue node allocation and mutex wrapper allocation are distinct attempts. For QUE-O29 confirm the test harness routes the wrapper's `nothrow` allocation through the selected observer. For QUE-O19–28 enable the recursive mutex before setting the test-only lock override. Snapshot the diagnostic before any query, restore the override, and inspect cleanup or preserved data.

## Existing evidence and repairs

- The dedicated lifecycle tests directly exercise the 14 U counterparts of the new D guards, double initialization abort, no-abort U destruction and repeated destroy. The dedicated diagnostic test covers both U aborts and valid D access for both diagnostic methods.
- QUE-F01 strengthens the existing fresh `destroy()` body by asserting the returned success status. QUE-F02 strengthens the repeated destroy body by asserting both statuses. They currently discard both statuses and will pass as long as execution returns. QUE-L01 independently covers subsequent same-owner reuse after explicit destroy.
- The test named `test_ft_queue_initialize_move_from_uninitialised_source_aborts` returns success without calling anything, so QUE-L07 needs an actual invocation of `move`. The two deque-like legacy names for successful constructor and assignment transfer do delegate to explicit `move` in their test bodies. Their assertions cover transfer into U and into populated I, with mutex adoption, source reinitialization and FIFO order. QUE-L15 requires the distinct old-owner cleanup evidence.
- The cache test checks the spare moving into U, later reuse and eventual release using allocation deltas. The basic bodies assert normal lvalue and rvalue enqueue and FIFO removal. One calls empty dequeue but never reads its result or immediate diagnostic. The thread-safety bodies check install, lock contention, and disable.

## Source decisions and fixture needs

- QUE-H01 and QUE-H02 track move diagnostics from I and D sources respectively when moving into I. The implementation reads a specialization-wide slot after destination cleanup overwrites it. Resolve the success return and saved diagnostic semantics independently of node transfer.
- QUE-H03 tracks busy disable. The implementation deletes the mutex wrapper even when its destroy reports busy. Establish safe ownership and unlock/retry semantics before testing this path.
- QUE-H04 tracks failed cleanup of an old I move destination and source preservation once the busy cleanup path is safe.
- QUE-H05 tracks native recursive mutex storage failure after wrapper allocation. Establish a separate failure fixture.
- QUE-H06 tracks public lock with null acquire output and an installed mutex. Resolve how the caller can establish ownership before testing it.
- QUE-H07 through QUE-H10 track copy or move construction failure into fresh versus cached node storage. These are four scenarios with different construction and rollback obligations. The node selection occurs while the mutex is held. Establish supported throwing-element semantics before running them.
- QUE-H11 tracks throwing dequeue result assignment. Establish the guarantee for element and mutex ownership before testing it.
- QUE-H12 tracks invalid-proxy `is_valid()` updating the owning queue's diagnostic to success. Establish the intended behavior before accepting a regression.
- QUE-H13 tracks mutable invalid-proxy dereference fallback behavior. Establish the fallback reference contract first.

The 60 new cases comprise 30 lifecycle and 30 ordinary cases, with two existing fixture repairs and 13 source or fixture decisions tracked separately. TPL-L13 is replaced by the move cases. TPL-O08's queue component is resolved through QUE-O14–18 and QUE-H07–10, while its stack and priority queue components remain open.
