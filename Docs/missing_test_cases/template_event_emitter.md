# Event emitter test inventory

[Template event emitter draft registrations](template_event_emitter_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 26 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_event_emitter-26) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/event_emitter.hpp`, its compile fixture, and all registered direct tests. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration. The emitter stores a copied event key and a raw callback function pointer. Track key lifetime and listener storage independently of an external callback target's lifetime.

## Receiver guards

Use scalar event keys and a nonthrowing callback. For D, initialize successfully and explicitly destroy before the tested call. Attribute termination to the selected lifecycle guard, using the method diagnostic where the Windows child runner captures it.

| U ID | D ID | Operation that must abort |
|---|---|---|
| EME-G01U | EME-G01D | `enable_thread_safety()` |
| EME-G02U | EME-G02D | `is_thread_safe()` |
| EME-G03U | EME-G03D | `lock(&acquired)` |
| EME-G04U | EME-G04D | `unlock(FT_FALSE)` |
| EME-G05U | EME-G05D | `on(event, callback)` |
| EME-G06U | EME-G06D | `emit(event, args...)` |
| EME-G07U | EME-G07D | `remove_listener(event, callback)` |
| EME-G08U | EME-G08D | `size()` |
| EME-G09U | EME-G09D | `empty()` |
| EME-G10U | EME-G10D | `clear()` |
| EME-G11U | EME-H01 | `get_error()` on U. D needs the source fix below. |
| EME-G12U | EME-H02 | `get_error_str()` on U. D needs the source fix below. |

## Lifecycle transitions

| ID | Expected result |
|---|---|
| EME-L01 | A second initialize on I aborts. |
| EME-L02 | Destroy on U succeeds and the owner remains eligible for first initialization. |
| EME-L03 | Repeated destroy on D succeeds without another free. |
| EME-L04 | Same-owner reinitialization after explicit destroy of a populated emitter starts empty. |
| EME-L05 | Exact configured listener-array allocation failure returns `FT_ERR_NO_MEMORY` without constructing a key. |
| EME-L06 | Retrying configured initialization on the same owner after allocation failure succeeds. |
| EME-L07 | Zero-capacity initialization makes no listener-array allocation. |
| EME-L08 | Explicit destroy releases each stored nontrivial key and the listener array once. |
| EME-L09 | Destructor on I releases the remaining keys and listener array. |
| EME-L10 | Destructor on D does not release previously destroyed storage again. |
| EME-L11 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| EME-L12 | Move from a distinct U source aborts. |
| EME-L13 | I self-move preserves listener registration order and count. |
| EME-L14 | D self-move succeeds and permits reinitialization. |
| EME-L15 | Move from D to U transfers configured capacity for later initialization. Use allocator observation during retry to distinguish the source configuration from the destination's original capacity. |
| EME-L16 | Move from D to populated I destroys the old listener keys and leaves the destination inactive. Verify subsequent initialization succeeds. |
| EME-L17 | Move from populated I to U transfers the registry and its mutex and allows the source to initialize again. |
| EME-L18 | Move from populated I to D transfers the registry without copying or moving its keys. |
| EME-L19 | Move from populated I into populated I releases the old destination key records and publishes the original source callback order. |
| EME-L20 | Disable thread safety on U with no mutex succeeds. |
| EME-L21 | Disable thread safety on D with no mutex succeeds. |
| EME-L22 | Move of an empty I emitter into U leaves the destination I empty. |

## Listener operations and failures

| ID | Expected result |
|---|---|
| EME-O01 | Registry growth allocation failure at full capacity preserves existing listeners and their dispatch order. |
| EME-O02 | Retrying registration after failed growth inserts the new listener once. |
| EME-O03 | Registration with reserved room copies its event key and makes no listener-array allocation. |
| EME-O04 | Growth with nontrivial event keys destroys the old storage objects and keeps their original callback mappings. |
| EME-O05 | Removal of a middle nontrivial key destroys the removed record and preserves each remaining callback mapping. |
| EME-O06 | Removing the only registration for an event leaves the event absent while other registered events remain callable. |
| EME-O07 | Removing one callback for an event leaves the same callback registered under a different event. |
| EME-O08 | Removing the sole registry entry leaves an empty registry. |
| EME-O09 | Missing event emission on a populated registry leaves the unrelated listener uncalled. |
| EME-O10 | Clear destroys all stored keys and retains reserved storage for another registration. |
| EME-O11 | Clear with thread safety enabled preserves an installed mutex. |
| EME-O12 | Clear on an already empty I owner performs no key destruction or backing free. |
| EME-O13 | Forced registration lock failure preserves the registry and makes no listener allocation. |
| EME-O14 | Forced emit lock failure results in no callback invocation and sets the injected diagnostic. |
| EME-O15 | Forced removal lock failure leaves the targeted listener registered. |
| EME-O16 | Size lock failure returns zero and sets the injected diagnostic. Seed a populated registry. |
| EME-O17 | Empty lock failure returns true and sets the injected diagnostic. Seed a populated registry. |
| EME-O18 | Clear lock failure preserves registrations. |
| EME-O19 | Public lock failure reports the injected status and clears the acquired flag. |
| EME-O20 | Exact mutex wrapper allocation failure leaves thread safety disabled and dispatch still usable. |
| EME-O21 | Repeated enable on an enabled emitter makes no new mutex allocation. |
| EME-O22 | Error-string query on I reports text for the last missing event error. |
| EME-O23 | With thread safety enabled, concurrent emit calls serialize listener execution. Use coordinated worker entry and observable callback overlap rather than elapsed-time thresholds. |
| EME-O24 | Distinct threads emitting a known and missing event respectively observe independent immediate diagnostic statuses. |

Enable the allocator observer only after event keys, callbacks and baseline listeners have been prepared. Start at capacity one with one stored listener for growth failure. Confirm a single attempted array allocation, then observe unchanged listener order after restoring normal allocation. For mutex allocation, verify the test build routes wrapper `nothrow` new through the observer. For lock failures install the mutex and seed the registry before injecting the override. Read status immediately and clear the override before probing preserved state or cleaning up. For concurrent dispatch observe status inside each worker; the parent thread has its own diagnostic slot.

## Already exercised and fixture work

- The registered bodies cover multiple callbacks, normal growth, first matching removal of duplicate event/callback pairs, preserved order after a bulk grow, missing event on an empty registry, and missing listener removal. The oversized configured-capacity body reaches the arithmetic rejection.
- EME-F01 replaces the broad allocation limit in the existing first-registration failure test with an exact one-shot observer. The test named `test_ft_event_emitter_capacity_overflow_sets_error` repeats that same first-allocation failure and never requests oversized capacity. EME-F02 corrects or consolidates the duplicate test without claiming a second arithmetic scenario.
- The existing concurrency body only reads an immutable registry with an atomic callback counter, and never enables thread safety. It proves all invocations occurred, while the parent-thread status does not establish worker outcomes. EME-O23 and EME-O24 address those distinct properties.

## Source decisions and fixture needs

- EME-H01 and EME-H02 track the D diagnostics, which currently abort despite the lifecycle contract allowing both queries.
- EME-H03 tracks U self-move, which checks identity before validating the source.
- EME-H04 and EME-H05 track propagation of I and D source diagnostics, which move currently overwrites with success.
- EME-H06 tracks native recursive mutex setup failure after successful wrapper allocation. Establish a separate exact fixture.
- EME-H07 tracks busy disable deleting the wrapper after unsuccessful mutex destruction. Define safe lock ownership and retry before testing the failure.
- EME-H08 tracks old-destination destroy failure during move once cleanup has safe ownership semantics.
- EME-H09 tracks null acquire output to public lock when a mutex is installed. Establish how ownership should be reported.
- EME-H10 tracks null callback registration. Establish rejection semantics before adding a regression; the callback invocation path assumes a callable function pointer.
- EME-H11 tracks throwing key copy during listener registration. EME-H12 tracks throwing key movement during registry growth. EME-H13 tracks throwing movement during nontrivial removal compaction. These occur after different amounts of state change and require separate rollback decisions.
- EME-H14 tracks callback exceptions and mutex release. Establish whether later listeners run or dispatch stops and propagates the exception.
- EME-H15 tracks same-emitter listener removal during dispatch. EME-H16 tracks registration during dispatch. EME-H17 tracks nested emit on the same emitter. Define ordering and visibility for these behaviors before adding reentrancy regressions.
- EME-H18 tracks listener cancellation semantics. No independent cancellation API is declared. Define the expected interaction of removal with an in-progress dispatch before counting an additional cancellation case.

The 68 accepted cases comprise 44 lifecycle and 24 ordinary cases. Two existing fixture repairs and 18 source or fixture decisions are tracked separately. TPL-L28 maps to the lifecycle and registration cases. TPL-O22 was provisional and maps to the operational allocation cases and the callback decisions without subtracting a historical missing entry.
