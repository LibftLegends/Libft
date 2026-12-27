# Deque test inventory

[Template deque draft registrations](template_deque_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 38 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_deque-38) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/deque.hpp`, Libft's lifecycle and thread-safety rules, the four deque test files, and direct test references to the type. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

## Lifecycle guards

Use ordinary default construction for U and successful initialization followed by explicit destroy for D. Check that the selected call terminates through the lifecycle abort route. Use an ordinary scalar element so argument setup and default construction cannot account for the abort. Capture the method diagnostic when supported by the Windows child runner.

| U ID | D ID | Method that must abort |
|---|---|---|
| DEQ-G01U | DEQ-G01D | `enable_thread_safety()` |
| DEQ-G02U | DEQ-G02D | `disable_thread_safety()` |
| DEQ-G03U | DEQ-G03D | `is_thread_safe()` |
| DEQ-G04U | DEQ-G04D | `lock(&acquired)` |
| DEQ-G05U | DEQ-G05D | Lvalue `push_front` |
| DEQ-G06U | DEQ-G06D | Rvalue `push_front` |
| DEQ-G07U | DEQ-G07D | Lvalue `push_back` |
| DEQ-G08U | DEQ-G08D | Rvalue `push_back` |
| DEQ-G09U | DEQ-G09D | `pop_front()` |
| DEQ-G10U | DEQ-G10D | `pop_back()` |
| DEQ-G11U | DEQ-G11D | Mutable `front()` |
| DEQ-G12U | DEQ-G12D | Const `front()` |
| DEQ-G13U | DEQ-G13D | Mutable `back()` |
| DEQ-G14U | DEQ-G14D | Const `back()` |
| DEQ-G15U | DEQ-G15D | `size()` |
| DEQ-G16U | DEQ-G16D | `empty()` |
| DEQ-G17U | DEQ-G17D | `clear()` |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| DEQ-L01 | A second `initialize()` on I aborts. |
| DEQ-L02 | `destroy()` on U succeeds and the same owner can initialize. |
| DEQ-L03 | Second `destroy()` on D succeeds without another node release. |
| DEQ-L04 | Same-object initialize after explicit destroy of a populated I owner starts empty. |
| DEQ-L05 | Explicit destroy releases each live tracked element exactly once. |
| DEQ-L06 | Explicit destroy frees the already empty spare node without destroying its old element again. |
| DEQ-L07 | Destructor on I releases the live elements and their nodes. |
| DEQ-L08 | Destructor on I with only a spare frees it without destroying an element. |
| DEQ-L09 | Destructor on D does not release previously destroyed storage again. |
| DEQ-L10 | Destructor on U completes without changing the prior shared diagnostic. |
| DEQ-L11 | Move from a distinct U source aborts. |
| DEQ-L12 | I self-move preserves the original node and element address. |
| DEQ-L13 | D self-move returns success and leaves destroyed diagnostic access valid. |
| DEQ-L14 | Move from distinct D to U puts the destination in D. Use immediate diagnostic access to distinguish the states. |
| DEQ-L15 | Move from distinct D to D leaves the destination destroyed. |
| DEQ-L16 | Move from D to a populated I destination destroys the old destination element exactly once and leaves the destination destroyed. |
| DEQ-L17 | Move from populated I to populated I destroys the old destination element and adopts the original source node without moving or copying its element. |
| DEQ-L18 | Moving from I empty with no cached node to U makes the destination I empty. |

## Operational cases

| ID | Expected result |
|---|---|
| DEQ-O01 | Const front on a populated deque aliases the first element. |
| DEQ-O02 | Const back on a populated deque aliases the last element. |
| DEQ-O03 | Mutable front on I empty records `FT_ERR_EMPTY`. |
| DEQ-O04 | Const front on I empty records `FT_ERR_EMPTY`. |
| DEQ-O05 | Mutable back on I empty records `FT_ERR_EMPTY`. |
| DEQ-O06 | Const back on I empty records `FT_ERR_EMPTY`. |
| DEQ-O07 | Removing the sole element with pop front clears the opposite endpoint. |
| DEQ-O08 | Removing the sole element with pop back clears the opposite endpoint. |
| DEQ-O09 | Pop front with an existing spare frees the removed node and retains only one spare. |
| DEQ-O10 | Pop back with an existing spare frees the removed node and retains only one spare. |
| DEQ-O11 | Clear with live nontrivial elements and a spare releases every node and destroys the live elements once. |
| DEQ-O12 | Clear leaves an installed mutex usable. |
| DEQ-O13 | Exact allocation failure on first lvalue push front leaves the deque empty. |
| DEQ-O14 | Exact allocation failure on first rvalue push front leaves the deque empty and the input unmoved. |
| DEQ-O15 | Exact allocation failure on first lvalue push back leaves the deque empty. |
| DEQ-O16 | Exact allocation failure on lvalue push front of a populated deque preserves its existing elements and endpoints. |
| DEQ-O17 | Exact allocation failure on rvalue push front of a populated deque leaves the input unmoved and the original nodes linked. |
| DEQ-O18 | Exact allocation failure on lvalue push back of a populated deque preserves its original elements and endpoints. |
| DEQ-O19 | Exact allocation failure on rvalue push back of a populated deque leaves the input unmoved and the original nodes linked. |
| DEQ-O20 | Retrying a failed push into a populated deque succeeds and retains the old node order. |
| DEQ-O21 | Lvalue push front lock failure leaves the old deque intact. |
| DEQ-O22 | Rvalue push front lock failure leaves the input unmoved. |
| DEQ-O23 | Lvalue push back lock failure leaves the old deque intact. |
| DEQ-O24 | Rvalue push back lock failure leaves the input unmoved. |
| DEQ-O25 | Pop front lock failure returns the fallback and preserves the front element. |
| DEQ-O26 | Pop back lock failure returns the fallback and preserves the back element. |
| DEQ-O27 | Mutable front lock failure publishes the injected status without yielding the actual element reference. |
| DEQ-O28 | Const front lock failure publishes the injected status without yielding the actual element reference. |
| DEQ-O29 | Mutable back lock failure publishes the injected status without yielding the actual element reference. |
| DEQ-O30 | Const back lock failure publishes the injected status without yielding the actual element reference. |
| DEQ-O31 | Size lock failure returns zero and publishes the injected status. Seed a populated deque. |
| DEQ-O32 | Empty lock failure returns true and publishes the injected status. Seed a populated deque. |
| DEQ-O33 | Clear lock failure preserves the nodes and publishes the injected status. |
| DEQ-O34 | Public lock failure reports the injected status and clears the acquired flag. |
| DEQ-O35 | Exact allocation failure of the mutex wrapper leaves thread safety disabled and records `FT_ERR_NO_MEMORY`. |
| DEQ-O36 | Repeated enable on an enabled deque makes no new mutex allocation. |

For allocator cases use the CMA observer and controller after constructing keys and initializing the deque. First insertion starts without a spare. For populated failure, seed live nodes with pushes and no pops, ensuring the next push reaches allocation. Snapshot the target diagnostic and compare the allocator attempt count before restoring normal calls. For DEQ-O09/10, seed two elements, pop once to populate the spare, then observe the tested pop separately. Track allocator and element destruction independently, since caching a raw node extends its storage lifetime beyond its element lifetime. Use a move-observable nonthrowing test element. For lock failures use the recursive mutex lock override after installing the mutex, snapshot the status before any query, and clear the override before probing contents. For DEQ-O35 verify that the build routes its `nothrow` wrapper allocation through the selected observer.

## Existing evidence and fixture work

- The registered push/pop order and empty-pop bodies exercise successful rvalue insertion, mutable populated endpoint access, normal clear, and both empty pop results. The cache body directly checks one allocation and one free across pop, explicit move of the spare, reuse from the other end, and clear.
- The direct move bodies in `test_template_deque_move.cpp` exercise a populated I source moved into U, D and an empty I destination, plus source reinitialization and mutex transfer. DEQ-L17 exercises a populated I destination with a tracked element. The two registrations in `test_template_deque_move_errors.cpp` never call `move`. The test named `test_ft_deque_move_transfers_ownership` also transfers values with a pop/push loop. Those bodies provide evidence for their actual calls.
- The diagnostic body covers both U aborts and D acceptance. The thread-safety bodies cover normal enable/disable, lock without a mutex and blocking acquisition with a mutex.
- DEQ-F01 strengthens `test_ft_deque_allocation_failure_sets_error`. It forces first rvalue push back to fail and asserts the resulting empty state and retry. Replace the broad allocation limit with an exact one-shot observer that asserts a single node-allocation attempt and zero surviving nodes, so this path remains distinguishable from cached-node success.

## Cases requiring a source decision or exact fixture

- DEQ-H01 tracks U self-move. The implementation checks object identity before source state, while the lifecycle rules require the reverse order.
- DEQ-H02 and DEQ-H03 track I-source and D-source diagnostic propagation respectively. Explicit move currently replaces the diagnostic with success. Confirm the shared thread-local contract before implementing these assertions.
- DEQ-H04 and DEQ-H05 track `unlock(false)` in U and D respectively. Current code returns silently in both states. Confirm whether inactive lifecycle guarding or cleanup semantics govern this method.
- DEQ-H06 tracks native mutex storage allocation failure, which occurs after wrapper allocation and outside the wrapper's CMA allocation path.
- DEQ-H07 tracks busy disable. The implementation drops the mutex pointer and deletes its wrapper even when mutex destruction reports busy. Establish safe ownership and unlock/retry semantics before testing the failure.
- DEQ-H08 tracks busy cleanup of an old I move destination. Resolve cleanup semantics and verify source preservation once there is a safe failure path.
- DEQ-H09 tracks null acquire output to public lock. Resolve the contract with a mutex installed before testing lock ownership.
- DEQ-H10 and DEQ-H11 track throwing copy construction into a fresh and a cached node respectively. Node preparation and locking precede element construction. Establish the supported exception contract and cleanup before adding regressions.
- DEQ-H12 and DEQ-H13 track throwing move construction into a fresh and a cached node respectively.
- DEQ-H14 and DEQ-H15 track throwing result move assignment in front and back pops respectively. The implementation changes links before transferring the value. Resolve the supported element contract before implementing failure regressions.

The 88 new cases comprise 52 lifecycle and 36 ordinary cases. TPL-L05 maps to the explicit move cases and source-dependent move decisions. TPL-O03 maps to first-node and subsequent-node allocation and lifetime cases. Deque initialization allocates no node, explicit move transfers pointers, and the public API has no resize or copy operation. TPL-L04 was provisional in the historical snapshot and its lifecycle outcomes are resolved here without subtracting a historical missing entry.
