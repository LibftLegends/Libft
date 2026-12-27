# Map allocation and ownership follow-up

[Template map followup draft registrations](template_map_followup_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed `Modules/Template/map.hpp` against the [map guard census](template_map.md), map lookup and thread-safety registrations, and allocator failure bodies. This intake adds no duplicate of the 67 already accepted map guard cases. U means default-constructed, I initialized, and D explicitly destroyed. Each new ID denotes one registration.

## Lifecycle and transfer

| ID | Isolated expected result | Earlier case |
|---|---|---|
| MPO-L01 | A second initialize on I aborts at the lifecycle guard. | MAP-LC-004 |
| MPO-L02 | After explicit destroy, initialize restores the configured initial capacity without retaining entries. | MAP-LC-003 |
| MPO-L03 | Exact configured backing allocation failure returns `FT_ERR_NO_MEMORY` and makes `is_initialised()` false. | MAP-LC-006/049 |
| MPO-L04 | Same-owner retry after initial backing allocation failure succeeds at the configured capacity. | New recovery case |
| MPO-L05 | Repeated destroy returns success without releasing storage a second time. | MAP-LC-009 |
| MPO-L06 | `move_from(self)` keeps the original entry address and value. | MAP-LC-010 |
| MPO-L07 | `move_from` to an explicitly D owner transfers the original entry allocation. | MAP-LC-013 |
| MPO-L08 | Explicit `move` into I replaces the destination's prior entries with the source entries. | MAP-LC-042 |
| MPO-L09 | `copy_from(self)` preserves the existing allocation and entries. | MAP-LC-019 |
| MPO-L10 | `copy_from` into an explicitly D owner copies the entries independently. | MAP-LC-022 |
| MPO-L11 | `copy_from` with an enabled source and fresh receiver propagates an injected source lock failure and leaves the receiver reusable. | Narrowed MAP-F-012 |
| MPO-L12 | `move_from` with an enabled source and fresh receiver propagates an injected source lock failure and retains source entries. | Narrowed MAP-F-013 |

For MPO-L11/12 leave the receiver's mutex absent. The global override targets the sole real mutex acquisition regardless of operand order. This does not claim coverage of a second failure after an earlier real mutex was acquired.

## Allocation, rollback and lookup

| ID | Isolated expected result | Earlier case |
|---|---|---|
| MPO-O01 | Rvalue insert backing growth failure preserves the caller's rvalue and prior entries. | MAP-F-004 |
| MPO-O02 | Lvalue insertion with spare capacity fails at new key initialization and leaves the record uncommitted. | MAP-F-006 |
| MPO-O03 | Lvalue insertion with spare capacity fails at new mapped-value initialization and destroys the staged key. | MAP-F-007 |
| MPO-O04 | Lvalue insertion after successful growth fails at new key initialization and preserves previous entries. | MAP-F-025 |
| MPO-O05 | Lvalue insertion after successful growth fails at new mapped-value initialization and preserves previous entries. | MAP-F-026 |
| MPO-O06 | Rvalue insertion after successful growth fails at new key initialization and preserves existing entries and the input value. | MAP-F-031 |
| MPO-O07 | Rvalue insertion after successful growth fails at new mapped-value move initialization and destroys the staged record. | MAP-F-032 |
| MPO-O08 | Lvalue insert fails while copying a previously stored key into the growth buffer and preserves the original storage. | MAP-F-048 |
| MPO-O09 | Rvalue insert fails while copying a previously stored key into the growth buffer and preserves the original storage and input. | MAP-F-049 |
| MPO-O10 | Copy into a populated destination fails at replacement-buffer allocation and preserves both maps. | MAP-F-009 |
| MPO-O11 | Copy into a populated destination fails during a key initialization and preserves previous destination entries. | MAP-F-050 |
| MPO-O12 | Copy into a fresh destination fails during key initialization, releases temporary storage and leaves the receiver inactive. | MAP-F-011a |
| MPO-O13 | Non-tail transactional removal fails at replacement allocation, preserving entries and order. | MAP-F-014 |
| MPO-O14 | Transactional removal fails while copying a retained prefix entry and preserves the existing map. | MAP-F-027 |
| MPO-O15 | Insert below capacity uses the existing backing allocation. | Map portion of TPL-O25 |
| MPO-O16 | Updating a duplicate rvalue key at capacity changes the payload without allocating or increasing size. | MAP-F-047 and map portion of TPL-O25 |
| MPO-O17 | Inserting a distinct key after filling capacity makes the expected one backing allocation and retains earlier entries. | Map portion of TPL-O25 |
| MPO-O18 | After failed growth, const lookup of the uncommitted key returns end with the ordinary successful find diagnostic. | Map portion of TPL-O25 |
| MPO-O19 | Const find of an existing key returns its entry and success. | MAP-F-034a |
| MPO-O20 | Const at on a populated map with a missing key reports `FT_ERR_NOT_FOUND`. | MAP-F-042b |
| MPO-O21 | Lvalue insertion lock failure leaves entries and allocation attempts unchanged. | MAP-F-021a |
| MPO-O22 | Rvalue insertion lock failure leaves its input unconsumed. | MAP-F-021b |
| MPO-O23 | `insert_unique` lock failure skips the relocation callback. | MAP-F-020 |
| MPO-O24 | Wrapper allocator failure during enable leaves the map usable and thread safety disabled. | MAP-F-028 |
| MPO-O25 | Native mutex storage failure during enable releases the successfully allocated wrapper and leaves thread safety disabled. | MAP-F-029 |
| MPO-O26 | Retrying enable after the native mutex storage failure succeeds. | Separate recovery from MAP-F-029 |

Capacity-based test setups must observe the initial capacity and seed the required number of entries. Use initialized scalar inputs for the allocation stages. For element initialization failure, use independently tracked key and mapped-value fixtures and a sentinel that only the target element or copy stage matches. Observe the initializer invocation before checking status or preserved data. After successful growth the new capacity may already be committed before a new record fails, so check the existing entries and show that the extra entry was never published. For MPO-O13 disable the optional in-place shift route, and remove an interior record. For native mutex failure use `pt_recursive_mutex_fail_native_allocation_for_test`, assert that it was consumed, and observe wrapper release. This is the exact seam already exercised by the shared-pointer copy initialization body.

## Existing evidence and repairs

- The existing test named `test_ft_map_resize_allocation_failure_sets_errno` uses rvalue insertion and checks size after the broad allocation limit is removed. MPO-F01 corrects it to the lvalue path, uses exact allocation evidence, and asserts the mapped status and earlier entry before reading status-changing queries. MPO-O01 is the independently observed rvalue path with an input that can show moves. Track MAP-F-022/052 here, without counting both postconditions as separate registrations for the same operation.
- `test_ft_map_growth_failure_keeps_existing_entries` injects a mapped-value initialization failure while copying prior entries during growth, for both insertion overloads. Its returned mutex-like status comes from the test element, not from locking. Do not count those existing mapped-copy paths again. The transactional removal body covers failure copying its retained suffix.
- MPO-S01 strengthens `test_map_move_transfers_thread_safety` with a lookup showing the old destination key was removed. It does not enable either map's mutex. Make the test name reflect the behavior it exercises. MPO-S02 strengthens the successful copy retry in `test_ft_map_copy_reports_entry_failure_and_keeps_destination` with the same old-key removal check.
- Existing tests prove mutable duplicate update, mutable missing lookup and full-capacity `insert_unique` failure preserving source payload, old entry and capacity. The map uses entry capacity, so use capacity-minus-one, full capacity, and the next distinct insertion to express the three boundaries, with no guessed percentage load factor.

## Source decisions and remaining scope

- MPO-H01 through MPO-H05 retain the five destroyed-source copy/move/assignment observations from MAP-G31-D–35-D. The general lifecycle contract permits destroyed-source propagation, while the implementation aborts. Resolve source before testing the intended transition.
- MPO-H06 tracks the moved-from state shown by `move_from`: the source is emptied and still marked initialized. Reconcile this with the general destroyed-source-after-transfer convention.
- MPO-H07 tracks destruction on U, which changes state to D despite the no-op requirement.
- MPO-H08 tracks borrowing and lifetime of the pointer returned by lookup, which is an unlocked observation after the internal acquisition is released.
- MPO-H09 tracks copy or move failure at the second real lock when both operands have mutexes. Separately target each method when a selective seam is available.
- MPO-H10 tracks throwing constructors and assignment operators outside the status-returning element convention. Establish supported element semantics independently of the already reachable status-returning paths.
- MPO-H11 tracks missing and lock-failure fallbacks for `at` when no entry exists. The implementation uses the first stored value as its fallback, so an empty map needs an explicit safe access contract before this path is tested.
- The [guard census](template_map.md) still contains scoped visitor, comparison, and inactive assignment contract rows. This intake covers the outstanding grouped move and allocation themes. The remaining Template gate also checks those operation-specific rows and the unordered-map portion of TPL-O25.

The 38 accepted cases comprise 12 lifecycle and 26 ordinary. One fixture repair and two strengthening tasks are tracked separately. TPL-L07 and TPL-O05 are replaced by the guard census and this ownership/rollback intake. TPL-O25 was provisional and its map component is reconciled here.
