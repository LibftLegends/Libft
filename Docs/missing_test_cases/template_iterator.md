# Standalone iterator test inventory

[Template iterator draft registrations](template_iterator_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 18 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_iterator-18) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/iterator.hpp`, its compile fixture and both registered direct test files. This is the standalone forward pointer wrapper `Iterator<T>`. Nested container iterators have separate contracts. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration.

The wrapper borrows a pointer and has no bounds or reverse operation. An initialized null pointer, a valid element pointer, and a one-past pointer used for comparison are distinct cases. The recorded boundary tests operate on live array elements and compare the endpoint without dereferencing or incrementing it.

## Receiver and operand guards

Use ordinary default construction for U and successfully initialize then destroy for D. Keep the opposite comparison operand I to attribute the failure to the intended guard. Where the Windows child runner captures diagnostics, verify the specific operation and operand context.

| U ID | D ID | Operation and expected result |
|---|---|---|
| ITR-G01U | ITR-G01D | Prefix increment aborts. |
| ITR-G02U | ITR-G02D | Comparison with inactive left operand aborts. |
| ITR-G03U | ITR-G03D | Comparison with inactive right operand aborts. |
| ITR-G04U | ITR-G04D | Dereference aborts. |
| ITR-G05U | ITR-G05D | Direct arrow aborts. |
| ITR-G06U | ITR-G06D | Enable thread safety aborts. |
| ITR-G07U | ITR-G07D | Public lock aborts. |
| ITR-G08U | ITR-G08D | Thread-safety query returns false with `FT_ERR_INVALID_STATE`. Use a valid peer of the same specialization to read the U diagnostic slot. |
| ITR-G09U | ITR-G09D | Disable returns `FT_ERR_INVALID_STATE` on U and succeeds with no mutex on D. |

## Lifecycle transitions

| ID | Isolated expected result |
|---|---|
| ITR-L01 | A second empty initialize on I aborts. |
| ITR-L02 | A second pointer initializer on I aborts. |
| ITR-L03 | Destroy on U succeeds and permits first initialization. |
| ITR-L04 | Repeated destroy on D succeeds without another mutex release. |
| ITR-L05 | Empty initialize after explicit destroy creates an I iterator for which direct arrow returns null with the initialized-null diagnostic. |
| ITR-L06 | Explicit destroy releases an installed mutex exactly once. |
| ITR-L07 | Destructor on I releases an installed mutex and leaves the borrowed element alive. |
| ITR-L08 | Destructor on D does not release a previously disposed mutex again. |
| ITR-L09 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| ITR-L10 | Move from a distinct U source aborts. |
| ITR-L11 | I self-move preserves the original pointer and installed mutex. |
| ITR-L12 | D self-move succeeds and preserves valid destroyed diagnostic access. |
| ITR-L13 | Move from distinct D to U makes the destination D. Verify diagnostic access immediately. |
| ITR-L14 | Move from D into I releases the old destination mutex and leaves the destination D. |
| ITR-L15 | Move from I to D transfers the borrowed pointer and the source mutex. |

## Traversal, access and failures

| ID | Isolated expected result |
|---|---|
| ITR-O01 | Two I iterators over the same element compare equal through `operator!=`. |
| ITR-O02 | Two I iterators over distinct live elements compare unequal. |
| ITR-O03 | Two I iterators created by empty initialization compare equal with a success diagnostic. |
| ITR-O04 | An iterator at the last live element compares unequal to its one-past endpoint. |
| ITR-O05 | One increment from the last live element reaches equality with the one-past endpoint. |
| ITR-O06 | Direct arrow on a valid element returns the borrowed address. |
| ITR-O07 | Proxy arrow on a valid element returns the borrowed address and success. |
| ITR-O08 | Dereference of an I null iterator returns an error proxy whose arrow is null. |
| ITR-O09 | Direct arrow on an I null iterator returns null and records `FT_ERR_INVALID_ARGUMENT`. |
| ITR-O10 | Increment on an I null iterator leaves the pointer null and records `FT_ERR_INVALID_ARGUMENT`. |
| ITR-O11 | Increment lock failure records the injected diagnostic and preserves the borrowed address. |
| ITR-O12 | Dereference lock failure returns a null proxy with the injected status. |
| ITR-O13 | Direct arrow lock failure returns null with the injected status. |
| ITR-O14 | Comparison failure at the left operand lock reports the injected diagnostic without comparing pointers. |
| ITR-O15 | Public lock failure reports the injected error and clears the acquired flag. |
| ITR-O16 | Exact mutex-wrapper allocation failure leaves thread safety disabled and the borrowed pointer usable. |

For mutex lifetime cases observe wrapper allocation and release separately from native mutex storage. For injected lock failures enable the intended mutex first, snapshot the status immediately and clear the override before probing other operations. Compare the endpoint as a pointer only. For empty-range comparison the same address can be used as first and last without reading either iterator.

## Existing evidence

- The registered diagnostic body covers both U aborts and valid D access. The ordinary thread-safety body checks enable, lock, unlock and disable. The move bodies explicitly call `move` into U and into populated I, with pointer transfer, thread-safety checks and source reuse.
- The two tests with “manual copy” and “manual assignment” in their names initialize separate iterators or explicitly destroy and reinitialize a destination. They cover normal dereference, increment to the last element and destroy/reinitialize with a pointer. The wrapper's copy constructors and assignment operators are deleted.
- The compile fixture instantiates `Iterator<int32_t>`. The unordered-map iterator tests check container-specific bounds and provide no direct evidence for a standalone pointer wrapper.

## Source decisions and fixture needs

- ITR-H01 tracks null pointer initialization. The function returns an error after setting state to I. Resolve the lifecycle failure-state contract before asserting state or retry.
- ITR-H02 tracks U self-move. Identity is checked before source validation.
- ITR-H03 and ITR-H04 track diagnostic propagation for I and D sources. Explicit move replaces the diagnostic with success.
- ITR-H05 and ITR-H06 track inactive unlock for U and D. Resolve silent cleanup versus lifecycle guarding.
- ITR-H07 tracks native mutex setup failure after successful wrapper allocation. Establish a separate failure fixture.
- ITR-H08 tracks busy disable deleting a mutex wrapper after unsuccessful destruction. Establish safe ownership and retry before testing the failure.
- ITR-H09 tracks failure of old-destination cleanup during move once busy handling preserves safe ownership.
- ITR-H10 tracks null acquired-flag output with an installed mutex. Establish the public ownership contract.
- ITR-H11 tracks comparison failure at the second mutex after successful first acquisition. The global override alone cannot target the second lock with both enabled.
- ITR-H12 tracks opposite-order concurrent comparison. Acquisition follows operand order. Define a consistent lock-order contract before adding a concurrent regression.
- ITR-H13 tracks the standalone end-access contract. The class stores no end metadata. Check whether a bounded iterator is intended before adding reject-at-end tests. Reverse traversal has no declared entry point.

The 49 accepted cases comprise 33 lifecycle and 16 ordinary cases. Thirteen source or fixture decisions are tracked separately. TPL-L31 and TPL-O13 were provisional and map to the expanded cases without retiring a historical MISSING entry.
