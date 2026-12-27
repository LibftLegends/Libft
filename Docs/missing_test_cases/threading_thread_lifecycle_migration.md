# Thread owner explicit lifecycle migration

[Threading thread lifecycle draft registrations](threading_thread_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

The [thread wrapper](../../Modules/Threading/thread.hpp) owns a native thread, a heap payload and an optional mutex. [AGENTS.md](../../AGENTS.md) therefore places it under the lifecycle contract even though its current interface uses constructors and a joinable flag. The [thread and pool argument audit](threading_thread_and_pool_argument_followup.md) correctly found no currently reachable explicit U or D state on this class. Those states become reachable after the required migration.

Use explicit initialization for an empty initialized wrapper or a wrapper that starts a callable. Call sites using a default wrapper as an empty destination for a move can still use that state for the explicit initialization or move operation. Preserve valid join, detach and payload-retirement behavior. The [original thread owner tests](thread_owner_barrier_cancel.md) and [startup and transfer cases](threading_thread_start_and_transfer.md) retain their ordinary ownership outcomes. Replace constructor-based setup in those fixtures during migration.

| ID | Independent case and expected result |
|---|---|
| TH-MIG-01 | Default construct the owner and verify U, no allocations, no OS create call and no owned mutex or payload. TCO-L01 already covers default inertness; this row owns the allocation-and-state requirement and supersedes that baseline case. |
| TH-MIG-02 | Explicitly initialize an empty owner. Require I, no startup allocations, and an initialized but nonjoinable wrapper. |
| TH-MIG-03 | Initialize a D owner that previously started and joined a real worker. Require a second successful worker startup and exactly one invocation of the new callable. |
| TH-MIG-04 | Initialize an already initialized empty owner through the empty initializer. Require lifetime abort. |
| TH-MIG-05 | Initialize an already initialized empty owner through the callable initializer. Require lifetime abort before allocating startup state or requesting a native thread. |
| TH-MIG-06 | Explicitly destroy a U owner. Require success, retained U and no native thread operation or allocation. |
| TH-MIG-07 | Explicitly destroy an already D owner. Require success, retained D and no repeated OS release. |
| TH-MIG-08 | Explicitly destroy an I owner after normal join. Require D and no second native operation on the consumed handle. |
| TH-MIG-09 | Explicitly destroy an I owner with a gated live worker. Require one native detach, D state and the worker retaining its own live payload until it exits. TCO-L14 separately covers the destructor's delegation. |
| TH-MIG-10 | Leave scope on a U owner. Require no abort and no native thread handle call. |
| TH-MIG-11 | Leave scope on a D owner. Require no abort and no native thread handle call following earlier explicit cleanup. |
| TH-MIG-12 | Ask whether a U receiver is joinable. Require lifecycle abort. |
| TH-MIG-13 | Ask whether a D receiver is joinable. Require lifecycle abort. |
| TH-MIG-14 | Join a U receiver. Require lifecycle abort. Keep TCO-L08 as the no-op for a separately initialized empty owner. |
| TH-MIG-15 | Join a D receiver. Require lifecycle abort. |
| TH-MIG-16 | Detach a U receiver. Require lifecycle abort. Keep TCO-L12 as the no-op for a separately initialized empty owner. |
| TH-MIG-17 | Detach a D receiver. Require lifecycle abort. |
| TH-MIG-18 | Enable thread safety on U. Require lifecycle abort before allocation. |
| TH-MIG-19 | Enable thread safety on D. Require lifecycle abort before allocation. |
| TH-MIG-20 | Disable optional thread safety on U. Require success, retained U and no release. |
| TH-MIG-21 | Disable optional thread safety on D. Require success, retained D and no release. |
| TH-MIG-22 | Query optional thread safety on U. Require lifecycle abort. |
| TH-MIG-23 | Query optional thread safety on D. Require lifecycle abort. |
| TH-MIG-24 | Call the public lock operation on U with valid acquisition-result storage. Require lifecycle abort. |
| TH-MIG-25 | Call the public lock operation on D with valid acquisition-result storage. Require lifecycle abort. |
| TH-MIG-26 | Call public unlock with false acquisition on U. Require lifecycle abort before the acquisition flag bypass. |
| TH-MIG-27 | Call public unlock with false acquisition on D. Require lifecycle abort before the acquisition flag bypass. |
| TH-MIG-28 | Call explicit move from a distinct U source into a U destination. Require source-state abort. |
| TH-MIG-29 | Call explicit move from a U source into a destination owning a live worker. Require source-state abort before the existing worker is detached. |
| TH-MIG-30 | Call explicit move from a U source into a D destination. Require source-state abort before destination mutation. |
| TH-MIG-31 | Call explicit move on a U owner with itself as the source. Require source-state abort. |
| TH-MIG-32 | Move from a D source into a U destination. Require success, D on both objects and no thread startup. |
| TH-MIG-33 | Move from a D source into a live I destination. Release the old owner's worker once before propagating D, leaving the source D. |
| TH-MIG-34 | Move from a D source into a D destination. Preserve both in D without native thread operations. |
| TH-MIG-35 | Self-move a D owner. Require success with D unchanged. |
| TH-MIG-36 | Move a live synchronized I owner into a D destination. Require successful reuse of the destination's object storage, transfer exactly once and D in the source. The mutex transfer and release assertions from TH-OW-07–10 apply to their separately listed destinations. |

Use [the lifecycle child fixture](errno_diagnostic_cases.md) for all abort assertions. For ownership cleanup, observe the last access to the payload before releasing probe storage. For TCO-L10, replace the prior moved-from join no-op expectation with the D behavior in TH-MIG-15. An I owner can be empty or have a worker that was joined, so those existing ordinary no-op cases remain.

**Count.** 36 explicit lifecycle specifications, replacing TCO-L01 and TCO-L10 for **34 net new lifecycle cases**. The C++ API and caller migration and native execution are pending.
