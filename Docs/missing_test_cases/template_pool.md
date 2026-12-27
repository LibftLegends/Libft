# Object pool test inventory

[Template pool draft registrations](template_pool_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_pool-13) lists 13 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Reviewed `Modules/Template/pool.hpp`, its two vector owners and the three registered direct test files. U means default-constructed, I initialized, and D explicitly destroyed for the pool owner. `Pool<T>::Object` defaults to an initialized empty handle and has distinct move operations. Each ID denotes one registration.

Pool growth resizes the slot-pointer and free-index vectors. It does not construct an array of `T` objects. Only acquire allocates and constructs a `T`. The resize and acquire fixtures therefore target different operations.

## Pool receiver guards

For D, initialize successfully and explicitly destroy a pool with no outstanding handles. For U, use ordinary default construction. Attribute termination to the selected lifecycle guard using the diagnostic when supported by the Windows child runner.

| U ID | D ID | Operation that must abort |
|---|---|---|
| POL-G01U | POL-G01D | `resize(new_size)` |
| POL-G02U | POL-G02D | `acquire(args...)` |
| POL-G03U | POL-G03D | `enable_thread_safety()` |
| POL-G04U | POL-G04D | `is_thread_safe()` |
| POL-G05U | — | `lock(&acquired)` |
| POL-G06U | — | `get_error()` |
| POL-G07U | — | `get_error_str()` |

## Pool lifecycle

| ID | Expected result |
|---|---|
| POL-L01 | A second initialize on I aborts. |
| POL-L02 | Destroy on U succeeds and the owner can initialize. |
| POL-L03 | Repeated destroy on D releases no additional vector storage. |
| POL-L04 | Same-owner reinitialize after explicit destroy permits resize and acquisition, with no inherited free slots before resizing. |
| POL-L05 | Initialize creates both usable empty vectors without a CMA allocation. |
| POL-L06 | Destructor on I with allocated vectors and no outstanding handles releases both vectors. |
| POL-L07 | Destructor on D does not release previously destroyed vector storage again. |
| POL-L08 | Destructor on U completes normally and preserves a same-specialization peer's prior diagnostic. |
| POL-L09 | Move from a distinct U source aborts. |
| POL-L10 | I self-move preserves free-slot availability and creates no allocation. |
| POL-L11 | D self-move succeeds and preserves valid destroyed diagnostic access. |
| POL-L12 | Move from explicitly D to U makes the destination D. Immediate diagnostic access distinguishes it from U. |
| POL-L13 | Move from explicitly D into an I owner with reserved storage releases that old storage and leaves the destination D. |
| POL-L14 | Move from I to D with only free slots transfers the exact available slot count. |
| POL-L15 | Disable thread safety on U returns `FT_ERR_INVALID_STATE`. |
| POL-L16 | Disable thread safety on D with no mutex succeeds. |

## Handle lifecycle and ownership

Keep the owning pool alive until all handles are released in these cases. Use nonthrowing tracked objects and distinguish object destructor counts from the storage free count.

| ID | Expected result |
|---|---|
| POL-HL01 | Default empty handle's direct arrow returns null and records `FT_ERR_INVALID_HANDLE`. |
| POL-HL02 | Default empty handle's boolean conversion returns false and records `FT_ERR_INVALID_HANDLE`. |
| POL-HL03 | Destructor of a live handle destroys its object exactly once and makes its slot available. |
| POL-HL04 | Move construction from a live handle transfers the original object address and invalidates the source handle. |
| POL-HL05 | Move construction from an empty initialized handle leaves the new handle empty without releasing a pool slot. |
| POL-HL06 | Move assignment from empty into live releases the destination object and frees exactly its old slot. |
| POL-HL07 | Move assignment from live into live on the same pool releases the old destination slot and preserves the incoming object address. |
| POL-HL08 | Move assignment from live into live across two pools returns the previous slot to its original owner. |
| POL-HL09 | Live self-move assignment keeps the original address and does not destroy the object. |
| POL-HL10 | Empty self-move assignment leaves the handle empty. |
| POL-HL11 | Assignment from an already moved-from handle releases a live destination and leaves it empty. Use a moved-from handle whose original owning pool remains alive. |
| POL-HL12 | Moved-from diagnostic query remains valid after its direct arrow records `FT_ERR_INVALID_HANDLE`. |

## Allocation and operational failures

| ID | Expected result |
|---|---|
| POL-O01 | Exact second resize allocation failure, in slot-pointer reserve, leaves the logical free-slot count and existing live object addresses intact. Free-index capacity may already have grown. |
| POL-O02 | After a slot-pointer reserve failure, same-owner resize retry gives precisely the requested number of usable slots. |
| POL-O03 | Shrink to zero with every object released leaves no acquisition slot; an ensuing grow can reuse the owner. |
| POL-O04 | Same-size resize with a live handle makes no allocation and preserves its address. |
| POL-O05 | Successful acquire constructs one object with the supplied forwarded arguments. |
| POL-O06 | Exact acquire storage allocation failure does not call the contained constructor. |
| POL-O07 | Zero-slot acquire returns an empty handle and reports `FT_ERR_EMPTY` without attempting allocation. |
| POL-O08 | Resize lock failure leaves slot availability and live object addresses unchanged. |
| POL-O09 | Acquire lock failure returns an empty handle without allocating or consuming a free slot. |
| POL-O10 | Public pool lock failure reports the injected error and clears the acquired flag. |
| POL-O11 | Public handle lock failure reports the injected error and clears the acquired flag. |
| POL-O12 | Exact pool mutex wrapper allocation failure leaves thread safety disabled. |
| POL-O13 | Exact handle mutex wrapper allocation failure on direct enable leaves the handle usable with thread safety disabled. |
| POL-O14 | Repeated pool enable makes no new mutex allocation. |
| POL-O15 | Repeated handle enable makes no new mutex allocation. |
| POL-O16 | Handle error-string query returns text for an invalid-handle error. |
| POL-O17 | Pool error-string query returns text for an empty acquisition error. |

For staged growth pick a capacity larger than both child vectors' inline capacity, verify the first reserve succeeded and target the second attempt. Seed one existing live object before arming failure. The first reserve may remain committed, so compare logical slots and retained payload ownership independently of backing vector allocation counts. For acquire allocation failure seed a free slot and count one object storage attempt with no constructor call. For mutex wrapper failures confirm the test build routes global `nothrow` new through the allocator observer. Install the specific mutex being tested before setting the lock override. Capture immediate status and restore the override before probing state or allowing handle destruction.

## Existing evidence and fixture work

- The resize body checks successful growth with an outstanding object, exhaustion, shrink rejection when a removed slot is live, successful shrink after release, and arithmetic rejection. POL-S01 strengthens the arithmetic assertion with a zero allocator-attempt check.
- The broad failure limit in `test_pool_failed_growth_and_acquire_leave_free_slot_available` covers the first reserve and subsequent acquire failure with a successful reuse. POL-F01 narrows its growth fixture to the exact first reserve attempt and POL-F02 narrows its acquire fixture to the exact object allocation. These are two fixture repairs to existing outcomes. POL-O01 and POL-O02 specifically cover the second growth allocation.
- The dedicated move bodies perform moves only once all source handles have been released. They establish ordinary pool storage transfer into U and into I, source reuse and mutex behavior. POL-S02 makes the second body's destination-capacity assertion distinguish source slots from old destination slots.
- The handle thread-safety body assigns an acquired handle into an empty handle and exercises ordinary lock/unlock. POL-S03 adds explicit proof that only the destination owns the acquired object after the transfer. Public pool thread-safety bodies already show successful enable, lock and disable.

## Source decisions and fixture needs

- POL-P01 tracks explicit teardown with outstanding handles; POL-P02 tracks implicit teardown. A handle retains a raw owner and payload pointer, and pool teardown releases the payloads. Define a lifetime guarantee before adding a regression that deliberately retains a handle through teardown.
- POL-P03 tracks moving a pool with outstanding handles. Transfer changes the vectors' owner without rebinding handles. Define which owner should accept a later release before testing the scenario.
- POL-P04 tracks stale-handle move assignment after actual owner teardown. It requires the same ownership contract. An ordinary moved-from handle is covered separately in POL-HL11.
- POL-P05 tracks throwing contained construction during acquire. The free index is removed before placement construction and the held lock and storage have no exception rollback. Preserve logical slot ownership and release intermediate storage before writing the regression.
- POL-P06 tracks suppressed failure of automatic handle mutex setup during acquire from a thread-safe pool. Decide whether acquisition should fail or publish a usable unsynchronized handle.
- POL-P07 tracks pool release failure after the handle has already invoked the contained destructor. Establish safe ownership and cleanup semantics first.
- POL-P08 tracks U self-move because identity is checked before source validation.
- POL-P09 and POL-P10 track I and D source diagnostic propagation. Move currently replaces the diagnostic with success.
- POL-P11 tracks D lock guard semantics. Public lock only rejects U. POL-P12 and POL-P13 track U and D unlock behavior, where the guarded convention is unsettled.
- POL-P14 and POL-P15 track busy pool and handle disable respectively. Both detach and delete the wrapper even when mutex destruction reports busy.
- POL-P16 tracks failure during native pool mutex setup. POL-P17 tracks the corresponding native handle mutex failure.
- POL-P18 tracks old-destination destroy failure during pool move after safe busy cleanup is defined.
- POL-P19 tracks a null acquired flag for pool lock with a live mutex. POL-P20 tracks the analogous handle lock.
- POL-P21 tracks moving a failed-init D pool if an internal vector remains U. The current two empty vector initializers do not allocate, so establish a real failure seam before testing their nominal return-error branches. POL-P22 tracks transactional integrity if the second vector move fails after the first has succeeded. Establish a reachable failure seam and ownership-preserving commit.

The 56 accepted cases comprise 39 lifecycle and 17 ordinary. Two fixture repairs, three strengthening tasks and 22 source or fixture decisions are tracked separately. TPL-L22 maps to pool lifecycle and pending handle-owner guarantees, TPL-L23 maps to the explicit handle transfer cases, and TPL-O09 maps to vector allocation and acquire without assuming resize constructs any `T` objects.
