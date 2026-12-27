# Deck and loot owner lifecycle and failure cases

[RNG deck and loot draft registrations](rng_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#rng_deck_loot_lifecycle-47) lists 47 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Sources are `Modules/RNG/deck.hpp`, `loot_table.hpp`, `Modules/Template/vector.hpp`, and `AGENTS.md`. The complete test-tree include search identified `Test/Test/test_rng_deck_shuffle.cpp` and `test_loot_table.cpp`. The deck tests assert initialized-source rvalue moves into fresh/initialized receivers, initialized self-move, destroyed-source copy/move into fresh receivers and reuse after move. The loot-table tests compare seeded copied/moved draws, moved-from size, overflow and one-item results. The table fixture with negative rarity already uses the actual clamp in `add_element` before effective-weight arithmetic, resolving RNG-48. No direct `ft_loot_entry` test was found.

Each ID is one registration. U is default constructed, I is initialized successfully, and D follows checked explicit destruction. For exact private-state assertions, use the repository's test-build-only inspection convention. Deck scenarios distinguish the deck state and mutex from the vector's own state and mutex. Cards and loot are borrowed pointers to live local values. In death fixtures use the existing abort harness, verify setup, and match the actual guard's method and state when supported. Source guards must run before receiver cleanup or self-handling.

## Public operations that currently abort

| U case | D case | Call | Guard site |
| --- | --- | --- | --- |
| RLO-DKG01-U | RLO-DKG01-D | `pop_random_element()` | `vector.hpp:675` |
| RLO-DKG02-U | RLO-DKG02-D | `get_random_element()` | `vector.hpp:675` |
| RLO-DKG03-U | RLO-DKG03-D | `draw_top_element()` | `vector.hpp:675` |
| RLO-DKG04-U | RLO-DKG04-D | `peek_top_element()` | `vector.hpp:675` |
| RLO-DKG05-U | RLO-DKG05-D | `shuffle()` | `vector.hpp:648` |
| RLO-DKG06-U | RLO-DKG06-D | `enable_thread_safety()` | `vector.hpp:584` |
| RLO-LTG01-U | RLO-LTG01-D | `add_element(&item, 3, 0)` | `loot_table.hpp:736` |
| RLO-LTG02-U | RLO-LTG02-D | `get_random_loot()` | `loot_table.hpp:776` |
| RLO-LTG03-U | RLO-LTG03-D | `pop_random_loot()` | `loot_table.hpp:793` |
| RLO-LTG04-U | RLO-LTG04-D | `size()` | `loot_table.hpp:822` |

Deck operation diagnostics come from the inherited vector on these normal U/D fixtures. Table diagnostics come from the table's own explicit guards. Use valid arguments for `add_element`.

## Source-state guards

Each cell names one independent abort check for the specified receiver state before the call. The U source is a distinct default-constructed object. Self cases are listed with lifecycle transitions.

| Class and overload | U receiver | I receiver | D receiver | Source guard |
| --- | --- | --- | --- | --- |
| Deck Copy | RLO-DKSC-U | RLO-DKSC-I | RLO-DKSC-D | `deck.hpp:96` |
| Deck Rvalue initialize | RLO-DKSM-U | RLO-DKSM-I | RLO-DKSM-D | `deck.hpp:136` |
| Table Copy | RLO-LTSC-U | RLO-LTSC-I | RLO-LTSC-D | `loot_table.hpp:500` |
| Table Rvalue initialize | RLO-LTSM-U | RLO-LTSM-I | RLO-LTSM-D | `loot_table.hpp:551` |
| Entry Copy | RLO-LESC-U | RLO-LESC-I | RLO-LESC-D | `loot_table.hpp:163` |
| Entry Rvalue initialize | RLO-LESM-U | RLO-LESM-I | RLO-LESM-D | `loot_table.hpp:206` |

## Deck lifecycle transitions

Lifecycle source lines 69–236 in `deck.hpp`.

| Case | Action | Expected result |
| --- | --- | --- |
| RLO-DKL01 | Destroy U | Success and both deck and vector remain U. |
| RLO-DKL02 | Destroy I | With heap-backed contents and both mutexes enabled, success clears resources and makes both states D. |
| RLO-DKL03 | Destroy D again | Success preserves D in both layers. |
| RLO-DKL04 | Plain initialize on I | Abort at the deck's duplicate-initialize guard. |
| RLO-DKL05 | Plain initialize after explicit destroy | Populated, thread-safe fixture reinitializes as empty I with both mutexes absent. Existing reuse tests cover moved-from and propagated D. |
| RLO-DKL06 | Copy I into U | Heap-backed source retains its exact card pointers and order. The receiver has independent pointer-array storage. |
| RLO-DKL07 | Copy I into I | Source order replaces a distinct old receiver card. Source is unchanged. |
| RLO-DKL08 | Copy I into D | A destroyed receiver becomes I and stores the source cards. |
| RLO-DKL09 | Copy D into I | Populated, thread-safe receiver releases both mutexes and becomes D at both layers. |
| RLO-DKL10 | Copy D into D | Success preserves D at both layers. |
| RLO-DKL11 | Rvalue initialize D into I | Populated, thread-safe receiver releases both mutexes and becomes D at both layers. |
| RLO-DKL12 | Rvalue initialize D into D | Success preserves D at both layers. |
| RLO-DKL13 | Rvalue initialize I into D | Receiver becomes I with original source cards. Source becomes D. |
| RLO-DKL14 | Copy self I | Preserves cards, storage identity and safety. |
| RLO-DKL15 | Copy self D | Success preserves D. |
| RLO-DKL16 | Rvalue initialize self D | Success preserves D. |
| RLO-DKL17 | Copy self U | Abort at source check before self check. |
| RLO-DKL18 | Rvalue initialize self U | Abort at source check before self check. |
| RLO-DKL19 | Implicit destruction of I | With heap-backed cards and safety disabled, use CMA free-count delta in an isolated test to verify underlying storage release. Pointees live outside the deck scope. |
| RLO-DKL20 | Copy of thread-safe deck | Receiver owns safety at both layers and retains source card order. Verify disabling receiver safety leaves source safety intact. |
| RLO-DKL21 | Repeated enable on I | Second enable succeeds with no native allocation. Arm the native allocation flag only for the second call, clear it before assertions and verify it was still armed. |
| RLO-DKL22 | Repeated disable on I | Second disable succeeds and both layers remain I and unsynchronized. |

## Loot table lifecycle transitions

Lifecycle source lines 477–670 in `loot_table.hpp`.

| Case | Action | Expected result |
| --- | --- | --- |
| RLO-LTL01 | Destroy U | Success preserves U. |
| RLO-LTL02 | Destroy I | With entries and mutex, success clears published storage/count/capacity and mutex and ends in D. |
| RLO-LTL03 | Destroy D again | Success preserves D. |
| RLO-LTL04 | Plain initialize on I | Abort at the duplicate guard. |
| RLO-LTL05 | Initialize D | Previously populated table becomes empty I, and can accept a new item. |
| RLO-LTL06 | Copy D into U | Success changes receiver to D. |
| RLO-LTL07 | Copy D into I | Old entries and mutex are cleared and receiver ends in D. |
| RLO-LTL08 | Copy D into D | Success preserves D. |
| RLO-LTL09 | Rvalue initialize D into U | Success changes receiver to D. |
| RLO-LTL10 | Rvalue initialize D into I | Old entries and mutex are cleared and receiver ends in D. |
| RLO-LTL11 | Rvalue initialize D into D | Success preserves D. |
| RLO-LTL12 | Copy I into I | Copy a single known item over populated receiver, then draw it. Source still owns its own storage. |
| RLO-LTL13 | Copy I into D | A destroyed receiver becomes I and returns the copied item. |
| RLO-LTL14 | Rvalue initialize I into I | Releases old receiver entries, receives the source's item and leaves source I and empty. |
| RLO-LTL15 | Rvalue initialize I into D | Receiver becomes I with the transferred item. Source is empty and still I. |
| RLO-LTL16 | Self-copy I | Preserves entry storage and mutex identity. |
| RLO-LTL17 | Self-rvalue initialize I | Preserves entry storage and mutex identity. |
| RLO-LTL18 | Self-copy D | Success preserves D. |
| RLO-LTL19 | Self-rvalue initialize D | Success preserves D. |
| RLO-LTL20 | Self-copy U | Abort at source check before self check. |
| RLO-LTL21 | Self-rvalue initialize U | Abort at source check before self check. |
| RLO-LTL22 | Implicit destruction of I | Create a populated table with safety disabled and check isolated CMA free-count delta when it leaves scope. |
| RLO-LTL23 | Repeated enable on I | Second enable succeeds and keeps the identical mutex pointer. |
| RLO-LTL24 | Repeated disable on I | Second disable succeeds. Mutex remains absent while table stays I. |

## Loot entry lifecycle transitions

Lifecycle source lines 141–311 in `loot_table.hpp`.

| Case | Action | Expected result |
| --- | --- | --- |
| RLO-LEL01 | Initialize U | State I with item null, weight 1, rarity 0 and no mutex. |
| RLO-LEL02 | Destroy U | Success preserves U. |
| RLO-LEL03 | Destroy I | Initialized, nondefault thread-safe entry has no mutex and resets item, weight and rarity on transition to D. |
| RLO-LEL04 | Destroy D again | Success preserves D. |
| RLO-LEL05 | Plain initialize on I | Abort at the duplicate guard. |
| RLO-LEL06 | Initialize D | An explicitly destroyed entry returns to I with default fields. |
| RLO-LEL07 | Copy D into U | Success changes receiver to D. |
| RLO-LEL08 | Copy D into I | Clears old receiver values and mutex and ends in D. |
| RLO-LEL09 | Copy D into D | Success preserves D. |
| RLO-LEL10 | Rvalue initialize D into U | Success changes receiver to D. |
| RLO-LEL11 | Rvalue initialize D into I | Clears old receiver values and mutex and ends in D. |
| RLO-LEL12 | Rvalue initialize D into D | Success preserves D. |
| RLO-LEL13 | Copy I into U | Copies nondefault item pointer, weight and rarity without changing source. |
| RLO-LEL14 | Copy I into I | Replaces an old receiver's values and mutex. Source values remain unchanged. |
| RLO-LEL15 | Copy I into D | Receiver becomes I with the source values. |
| RLO-LEL16 | Rvalue initialize I into U | Receiver gets old values. Source remains I with default values. |
| RLO-LEL17 | Rvalue initialize I into I | Receiver replaces old ownership and values with source values. Source remains I with defaults. |
| RLO-LEL18 | Rvalue initialize I into D | Receiver becomes I with source values. Source remains I with defaults. |
| RLO-LEL19 | Self-copy I | Preserves fields and mutex identity. |
| RLO-LEL20 | Self-rvalue initialize I | Preserves fields and mutex identity. |
| RLO-LEL21 | Self-copy D | Success preserves D. |
| RLO-LEL22 | Self-rvalue initialize D | Success preserves D. |
| RLO-LEL23 | Self-copy U | Abort at source check before self check. |
| RLO-LEL24 | Self-rvalue initialize U | Abort at source check before self check. |
| RLO-LEL25 | Copy of thread-safe entry | Receiver gets an independent mutex. Disabling it does not affect the source. |
| RLO-LEL26 | Move of thread-safe entry | Receiver gets an independent mutex and source keeps its original mutex with default values. |
| RLO-LEL27 | Enable on I | Success publishes a mutex. |
| RLO-LEL28 | Repeated enable on I | Success keeps the identical mutex pointer. |
| RLO-LEL29 | Disable on I | Success clears mutex and preserves values and state I. |
| RLO-LEL30 | Repeated disable on I | Second disable succeeds, mutex remains absent and state stays I. |

## Failed lifecycle transitions

Arm hooks after setup and restore before assertions and retry. Recursive mutex lock override tests inject the existing `pt_recursive_mutex_lock_override_error_code`. Use `FT_ERR_SYS_MUTEX_LOCK_FAILED`. Native backing-storage failure uses `pt_recursive_mutex_fail_native_allocation_for_test`. Verify the one-shot was consumed and clear it before assertions. The native hook does not fail allocation of the outer C++ object. Use isolated execution for process-global overrides and allocator limits. On copy/move errors, assert receiver D, inspect that staged ownership was cleaned up and assert source remained usable.

| Case | Owner | Action | Expected result |
| --- | --- | --- | --- |
| RLO-LF01 | Deck | Copy heap-backed source with CMA denial | Use 32 items, a fresh receiver and a 1-byte limit scoped to the call. Vector copy storage allocation fails, receiver is D at both layers and source is unchanged. |
| RLO-LF02 | Deck | Copy thread-safe source with native mutex allocation failure | Use inline cards so vector copy succeeds. Arm native fail flag before call and verify it is consumed by destination base mutex initialization, before deck mutex initialization. Receiver ends D at both layers. Source contents and safety remain intact. |
| RLO-LF03 | Deck | Move I into U with source deck lock error | Enable source safety and inject recursive mutex lock failure. Entry point locks the deck mutex before the vector move. Receiver ends D at both layers. Source remains I with original storage and safety. |
| RLO-LF04 | Table | Copy I into U with source lock error | Use a populated, thread-safe source. Recursive lock override targets source lock before reserve. Receiver becomes D with no storage or mutex and source contents remain. |
| RLO-LF05 | Table | Rvalue initialize I into U with source lock error | Use the same source setup with a fresh receiver. Lock fails before transfer. Receiver is D and source retains storage and mutex. |
| RLO-LF06 | Table | Copy I into U with native mutex allocation failure | Use a populated, thread-safe source. Allocation limit stays clear. Native flag is consumed after reserve. Receiver is D with storage released, source still usable. |
| RLO-LF07 | Table | Rvalue initialize I into U with native mutex allocation failure | Use a populated, thread-safe source. Native failure occurs after source lock and before transfer. Receiver ends D and source retains data and its mutex. |
| RLO-LF08 | Entry | Copy I into U with native mutex allocation failure | Use thread-safe source with nondefault values. Native flag is consumed during receiver safety setup. Receiver is D with defaults and no mutex. Source remains intact. |
| RLO-LF09 | Entry | Rvalue initialize I into U with native mutex allocation failure | Use thread-safe source with nondefault values. Failure is before source fields reset. Receiver is D with defaults and no mutex. Source remains intact. |

## Ordinary operation and failure cases

Confirm setup and restore the lock or allocation hook before assertions. Use a valid value for setters whose invalid input would return before locking. In lock-failure fixtures with a test-only mutex getter, acquire the source mutex before the injected operation and verify the caller's lock is still held after restoring the override. Direct non-abort field checks start in I.

| Case | Owner | Action | Expected result |
| --- | --- | --- | --- |
| RLO-O01 | Deck | Draw top on empty I | Returns FT_ERR_EMPTY and null. |
| RLO-O02 | Deck | Draw top on populated I | Returns the last of three borrowed pointers, removes it and preserves the order of the first two. |
| RLO-O03 | Deck | Peek top on empty I | Returns FT_ERR_EMPTY and null. |
| RLO-O04 | Deck | Peek top on populated I | Returns the last borrowed pointer and preserves all three pointers and size. |
| RLO-O05 | Deck | pop_random_element() with deck lock failure | Exercise the deck-specific mutex with a populated I fixture, injecting the lock error before the vector or RNG call. Assert the injected code, null for pair results and unchanged cards. |
| RLO-O06 | Deck | get_random_element() with deck lock failure | Exercise the deck-specific mutex with a populated I fixture, injecting the lock error before the vector or RNG call. Assert the injected code, null for pair results and unchanged cards. |
| RLO-O07 | Deck | draw_top_element() with deck lock failure | Exercise the deck-specific mutex with a populated I fixture, injecting the lock error before the vector or RNG call. Assert the injected code, null for pair results and unchanged cards. |
| RLO-O08 | Deck | peek_top_element() with deck lock failure | Exercise the deck-specific mutex with a populated I fixture, injecting the lock error before the vector or RNG call. Assert the injected code, null for pair results and unchanged cards. |
| RLO-O09 | Deck | shuffle() with deck lock failure | Exercise the deck-specific mutex with a populated I fixture, injecting the lock error before the vector or RNG call. Assert the injected code, null for pair results and unchanged cards. |
| RLO-O10 | Deck | Enable with native failure at vector layer | With both mutexes absent, arm the native flag before enabling. It is consumed in vector mutex initialization. Both mutexes remain absent, returns FT_ERR_NO_MEMORY and retry succeeds. |
| RLO-O11 | Deck | Enable with native failure at deck layer | Enable just the vector layer through its qualified member first. Arm the flag before deck enable. The base call is idempotent and the flag is consumed by deck mutex initialization. Returns FT_ERR_NO_MEMORY, leaves the pre-existing vector mutex in place and publishes no deck mutex. |
| RLO-O12 | Table | Add with lock failure | On populated I with positive weight, returns injected status and retains entries. |
| RLO-O13 | Table | Get with lock failure | On populated I returns injected status and null, retaining the item. |
| RLO-O14 | Table | Pop with lock failure | On populated I returns injected status and null, retaining the item. |
| RLO-O15 | Table | Size with lock failure | On nonempty I returns zero. After hook reset, returns original nonzero size. |
| RLO-O16 | Table | Enable with native mutex allocation failure | Arm one-shot native flag on I with no mutex. Returns FT_ERR_NO_MEMORY with no published mutex. Retry succeeds. |
| RLO-O17 | Entry | Set a nonnull item | Status success and get returns exact address. |
| RLO-O18 | Entry | Clear with a null item | Start nonnull, set null and verify success and get returns null. |
| RLO-O19 | Entry | Set positive weight | Status success and get returns exact value 9. |
| RLO-O20 | Entry | Set zero weight | FT_ERR_INVALID_ARGUMENT and the old positive weight remains. |
| RLO-O21 | Entry | Set negative weight | FT_ERR_INVALID_ARGUMENT and the old positive weight remains. |
| RLO-O22 | Entry | Set positive rarity | Status success and get returns exact value 2. |
| RLO-O23 | Entry | Set negative rarity | Start positive. Status success and stored rarity is zero. |
| RLO-O24 | Entry | Effective weight when rarity is below weight | Weight 7, rarity 2 yields 2 via integer division. |
| RLO-O25 | Entry | Effective weight at rarity equal to weight | Weight 3, rarity 3 yields 1. |
| RLO-O26 | Entry | Effective weight when rarity exceeds weight | Weight 3, rarity INT32_MAX yields 1. |
| RLO-O27 | Entry | set_item(&replacement) with lock failure | Injected status propagates and prior item pointer is preserved. |
| RLO-O28 | Entry | get_item() with lock failure | Injected status propagates and returns null. |
| RLO-O29 | Entry | set_weight(9) with lock failure | Injected status propagates and prior weight is preserved. |
| RLO-O30 | Entry | get_weight() with lock failure | Injected status propagates and returns zero. |
| RLO-O31 | Entry | set_rarity(2) with lock failure | Injected status propagates and prior rarity is preserved. |
| RLO-O32 | Entry | get_rarity() with lock failure | Injected status propagates and returns zero. |
| RLO-O33 | Entry | get_effective_weight() with lock failure | Injected status propagates and returns zero. |
| RLO-O34 | Entry | Enable with native mutex allocation failure | Arm the one-shot native flag on I with no mutex. Returns FT_ERR_NO_MEMORY with no published mutex. Retry succeeds. |

## Lifecycle assertions that depend on a source fix

The authoritative lifecycle contract requires public field mutations and reads to use an initialized owner. Loot owner synchronization toggles omit explicit lifecycle checks. `ft_deck::disable_thread_safety()` returns an error on U and succeeds on D through the vector base. Its precise intended invalid-state policy needs to be reconciled with the vector's documented cleanup behavior before changing it. The rows below identify exact independent obligations. They are tracked separately from stable registrations while the source and lifecycle policy are reconciled. The safety-status queries and test-only getters remain unguarded by existing design and require contract evidence before treating them as guarded operations.

| U candidate | D candidate | Call | Existing behavior to reconcile |
| --- | --- | --- | --- |
| RLO-X01-U | RLO-X01-D | Deck disable | Returns a status through the vector layer |
| RLO-X02-U | RLO-X02-D | Table enable | May allocate a mutex |
| RLO-X03-U | RLO-X03-D | Table disable | Returns success with no mutex |
| RLO-X04-U | RLO-X04-D | Entry enable | May allocate a mutex |
| RLO-X05-U | RLO-X05-D | Entry disable | Returns success with no mutex |
| RLO-X06-U | RLO-X06-D | Entry set_item | Mutates field |
| RLO-X07-U | RLO-X07-D | Entry get_item | Returns current field |
| RLO-X08-U | RLO-X08-D | Entry set_weight | Mutates field with positive input |
| RLO-X09-U | RLO-X09-D | Entry get_weight | Returns current field |
| RLO-X10-U | RLO-X10-D | Entry set_rarity | Mutates field |
| RLO-X11-U | RLO-X11-D | Entry get_rarity | Returns current field |
| RLO-X12-U | RLO-X12-D | Entry get_effective_weight | Computes from current fields |

Remaining evidence work includes observing the loot-entry and stream destructor's native mutex release, exact failures of outer C++ allocations, reaching deck mutex allocation after the vector mutex was newly allocated in the same call, and disambiguating any inherited deck APIs already mapped in the vector census. No oversized synthetic container is needed for these rows.

## Count

157 accepted missing registrations (123 lifecycle and 34 ordinary) in this original inventory. The [owner reconciliation](rng_owner_reconciliation.md) adds all 24 independently specified lifecycle regressions, for 181 in the combined ownership slice. The nine original RNG holds in this scope were proposals outside the accepted counts. No historical MISSING parent is retired.
