# Trie test inventory

[Template trie draft registrations](template_trie_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows verification on 2026-12-19 covered 13 cases from this ledger. The [second lifecycle batch](lifecycle_implementation_batch_1000.md#template_trie-13) lists their IDs and registrations and supersedes their original missing labels below.

Reviewed `Modules/Template/trie.hpp`, both direct registered test files, the compile fixture and README. U means default-constructed, I initialized, and D explicitly destroyed. Each ID denotes one registration. The trie owns its nodes, edge arrays and terminal metadata. Stored payload pointers refer to caller-owned objects.

## Receiver guards

| U ID | D ID | Operation that must abort |
|---|---|---|
| TRI-G01U | TRI-G01D | `insert` with a valid key and live payload |
| TRI-G02U | TRI-G02D | `search` with a valid key |
| TRI-G03U | TRI-G03D | `enable_thread_safety()` |
| TRI-G04U | TRI-G04D | `is_thread_safe()` |
| TRI-G05U | TRI-G05D | `lock(&acquired)` |

Use ordinary default construction for U. Initialize and explicitly destroy before each D call. Attribute termination to the selected method using a child-process diagnostic where available.

## Lifecycle transitions

| ID | Expected result |
|---|---|
| TRI-L01 | A second initialize on I aborts. |
| TRI-L02 | Destroy on U succeeds and permits first initialization. |
| TRI-L03 | Repeated destroy on D releases no additional allocations. |
| TRI-L04 | Same-owner initialize after ordinary destroy is empty and permits new insertion. |
| TRI-L05 | Initialize creates an empty trie without allocating. |
| TRI-L06 | Explicit destroy releases terminal metadata, descendant nodes and edge arrays once. |
| TRI-L07 | Destructor on I with both root data and descendant data releases both. |
| TRI-L08 | Destructor on D performs no additional release. |
| TRI-L09 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| TRI-L10 | Move from a distinct U source aborts. |
| TRI-L11 | I self-move preserves the original terminal record address. |
| TRI-L12 | D self-move succeeds and preserves valid destroyed diagnostic access. |
| TRI-L13 | Move from distinct D to U makes the destination D. Immediate diagnostic access distinguishes it from U. |
| TRI-L14 | Move from D to populated I releases the old tree and leaves the destination D. |
| TRI-L15 | Move from populated I to D transfers the original terminal record and key metadata. |
| TRI-L16 | Move from populated I into populated I releases the prior destination tree before adopting the source tree. |
| TRI-L17 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| TRI-L18 | Disable thread safety on D with no mutex succeeds. |

## Search, insertion and allocation

| ID | Expected result |
|---|---|
| TRI-O01 | Null search key returns null with `FT_ERR_INVALID_ARGUMENT`. |
| TRI-O02 | Search for a nonempty key on I empty returns null with `FT_ERR_NOT_FOUND`. |
| TRI-O03 | Search for the empty key on I empty returns null with success because the root exists without terminal data. |
| TRI-O04 | Insert of a null payload pointer associates the supplied unset marker with a terminal record. |
| TRI-O05 | Adding the terminal record for a prefix preserves the existing longer key's data. |
| TRI-O06 | Duplicate-key replacement makes no allocation while updating both payload and marker. |
| TRI-O07 | Root terminal-record allocation failure leaves no terminal data and no new live allocation. |
| TRI-O08 | Exact child-edge growth allocation failure after child creation releases the unattached child and preserves existing terminals. |
| TRI-O09 | Exact terminal-record allocation failure under an existing prefix preserves the descendants and does not publish a terminal at that prefix. |
| TRI-O10 | Retrying terminal insertion after a forced allocation failure publishes the intended metadata. |
| TRI-O11 | Forced insert lock failure makes no allocations and preserves the existing terminal data. |
| TRI-O12 | Forced search lock failure returns null with the injected status. Seed an existing key. |
| TRI-O13 | Forced public lock failure reports the injected status and clears the acquired flag. |
| TRI-O14 | Exact mutex wrapper allocation failure leaves thread safety disabled and lookup usable. |
| TRI-O15 | Repeated enable on an enabled trie makes no new mutex allocation. |
| TRI-O16 | Initialized error-string query returns text for a previously recorded missing key. |
| TRI-O17 | Explicit destroy leaves the caller-owned payload alive. Use a tracked payload that outlives the trie. |
| TRI-O18 | Inserting a missing child into spare edge capacity has no edge-array allocation. Observe the child and terminal allocation attempts separately. |

Prepare caller-owned payloads and baseline keys before observing allocations. For TRI-O08, use one existing root edge and isolate the attempted edge-array grow after the new child object allocation. Confirm the unattached child was freed. For TRI-O09 first create the longer key, then insert a value for its existing nonterminal prefix. Allocation of that terminal is independent of child construction. For TRI-O18 use a bounded sibling fixture that leaves spare edge capacity, count the allocation attempts and verify sibling lookups afterwards. Confirm the test build routes child and mutex `nothrow` new through the selected observer. For lock failures install thread safety before injecting the override, capture status immediately, and restore the override before cleanup.

## Existing evidence and fixture work

- The registered bodies cover null insert keys, normal lookup, stored metadata, all nonzero leading bytes, replacement preserving the record address, a missing branch with `FT_ERR_NOT_FOUND`, and a reachable nonterminal prefix with null and success. The two move bodies call explicit move and cover transfer into U and into an initialized destination with no entries, plus source reinitialization. Diagnostic tests cover U aborts and valid D access.
- TRI-F01 replaces the broad allocation limit in `test_trie_failed_branch_growth_preserves_existing_keys` with an exact observer for the first child-wrapper failure. A first wrapper allocation failure and a later child-edge array allocation failure are distinct. TRI-O08 covers the later site.
- The README advertises removal and prefix traversal, while the public header only declares insert and search for key operations. TPL-O21's removal/compaction item is a documentation discrepancy. This inventory does not assume an additional public API.

## Source decisions and fixture needs

- TRI-H01 tracks U self-move, which checks identity before validating the source.
- TRI-H02 and TRI-H03 track I and D source diagnostic propagation respectively. Move currently replaces the diagnostic with success.
- TRI-H04 and TRI-H05 track inactive unlock for U and D. Resolve whether the cleanup convention or lifecycle guard applies.
- TRI-H06 tracks busy disable deleting the wrapper after unsuccessful mutex destruction. Define safe ownership and retry before testing the failure.
- TRI-H07 tracks old-destination cleanup failure during explicit move once the busy path is safe.
- TRI-H08 tracks native mutex setup failure after successful wrapper allocation. Establish a separate failure fixture.
- TRI-H09 tracks null acquired-flag output to public lock with an installed mutex. Define the ownership reporting contract.
- TRI-H10 tracks partial path creation when terminal allocation or a deeper insertion fails. Nodes are linked before the terminal is committed. Define whether failure must roll back newly attached nonterminal nodes or may retain them for retry.

The 46 accepted cases comprise 28 lifecycle and 18 ordinary cases. One existing fixture repair and ten source or fixture decisions are tracked separately. TPL-L34 and TPL-O21 map to these lifecycle, lookup and insertion allocation cases.
