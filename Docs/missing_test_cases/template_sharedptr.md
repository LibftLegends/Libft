# `ft_sharedptr` lifecycle method/state checklist

The [source and test reconciliation](template_sharedptr_followup.md) contains the accepted cases and supersedes this proposal's counts.

## Scope and evidence rules

Native Windows **source-level** checklist for the public lifecycle surface of `ft_sharedptr<T>` in `Libft/Modules/Template/shared_ptr.hpp`. Each row is one behavior and should become one focused `FT_TEST` if missing. A body is **COVERED** only where assertions show that specific method/state outcome. A present body whose central ledger status is **DRAFTED** remains drafted/unrun; presence alone does not mean coverage. This review did not edit source/tests or run tests/builds, and does not establish Windows test-target inclusion.

Public lifecycle methods: `initialize()`, `initialize(pointer, array_type, array_size)`, `initialize(size)`, `initialize(const ft_sharedptr&)`, `initialize(ft_sharedptr&&)`, `destroy()`, and `move(ft_sharedptr&)`. Public copy/move assignment are included because they are ownership-transfer compatibility routes. Constructors are excluded as a replacement for direct `initialize` method coverage.

### Status key

- **COVERED** — inspected test body asserts the behavior.
- **DRAFTED** — inspected actual test body exists, but the central ledger marks it unrun.
- **MISSING** — no equivalent direct assertion found in the reviewed bodies.
- **UNRESOLVED** — Windows target/execution evidence is unavailable; this does not change source-level status.

## Per-method checklist

### `initialize()`

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-I00 | Fresh default object initializes to a valid empty handle (`get()==nullptr`, `use_count()==0`, empty access reports the documented error). | **MISSING.** No direct no-argument `ft_sharedptr::initialize()` call on a fresh handle was found. `test_ft_sharedptr_array_bounds_and_empty_contract` at `test_template_shared_ptr_copy_move.cpp:410-420` covers empty array forms, not this overload. |
| SP-I01 | DESTROYED object can be initialized to empty and reports successful state/error. | **COVERED, partial.** `test_ft_sharedptr_move_constructor_rebuilds_mutex` at `test_template_shared_ptr_copy_move.cpp:366-383` and `test_ft_sharedptr_move_assignment_rebuilds_mutex` at `:386-405` call `initialize()` after move has made the source DESTROYED and assert success and non-thread-safe state; neither checks `get()==nullptr` or `use_count()==0`. |
| SP-I02 | Calling `initialize()` on an already INITIALISED object returns `FT_ERR_INVALID_STATE` and preserves the existing owner/state. | **MISSING.** Guard is `shared_ptr.hpp:397-406`; no duplicate call assertion found. |

### `initialize(pointer, array_type, array_size)`

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-P00 | Adopt a valid scalar raw pointer by direct `initialize(pointer)` and assert pointer/count/value. | **MISSING.** Existing scalar adoption uses the constructor (`test_template_shared_ptr_copy_move.cpp:166`) or injects failure into direct initialize (`:225-269`); constructors do not cover the public method success path. |
| SP-P01 | Initialize a null scalar pointer as empty and check count/access/error. | **MISSING.** The null test uses array mode (`test_template_shared_ptr_copy_move.cpp:418-420`). |
| SP-P02 | Initialize a valid array pointer, preserve extent, and index valid entries. | **COVERED.** The array constructor and index assertions are in `test_template_shared_ptr_copy_move.cpp:408-426`; direct pointer initialize is also exercised in `:432-436` after invalid count. The latter is a one-element array. |
| SP-P03 | Initialize a null array pointer with a positive extent and assert empty-access contract. | **COVERED.** `test_ft_sharedptr_array_bounds_and_empty_contract`, `test_template_shared_ptr_copy_move.cpp:418-420`. |
| SP-P04 | Reject array-count overflow, leave the object retryable/destroyed as contracted, then retry with a valid raw array. | **COVERED.** `test_ft_sharedptr_array_bounds_and_empty_contract`, `test_template_shared_ptr_copy_move.cpp:428-436`, asserts oversized count/error and successful retry, including an invalid and then valid raw-pointer extent. It does not assert internal lifecycle state between failure and retry. |
| SP-P05 | Fail control-block allocation for a non-null raw pointer; assert error, caller retains ownership, failed object state, and direct retry behavior. | **COVERED for failure/error/ownership; MISSING for state/retry assertion.** `test_ft_sharedptr_failed_adoption_respects_caller_and_constructor_ownership`, `test_template_shared_ptr_copy_move.cpp:225-269`, forces allocation failure and confirms no pointee destruction before caller cleanup. It does not retry `initialize` on that same object. |
| SP-P06 | Reject any `initialize(pointer,...)` call on an already INITIALISED object without changing the existing pointer/refcount. | **MISSING.** Guard is `shared_ptr.hpp:413-440`; no second-init assertion found. |

### `initialize(size)`

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-S00 | Successfully allocate a nonempty array through direct `initialize(size)` and verify extent/content. | **MISSING.** The direct size overload is tested with zero and oversized values only; positive owned array creation uses the size constructor or array constructor. |
| SP-S01 | Size zero succeeds as an empty array handle and empty indexing reports its contract error. | **COVERED.** `test_ft_sharedptr_array_bounds_and_empty_contract`, `test_template_shared_ptr_copy_move.cpp:410-417`. |
| SP-S02 | Array allocation itself fails before object construction; assert error and clean retry. | **MISSING.** No direct shared-pointer `initialize(size)` test forces the first allocation to fail. The failure at `test_template_unique_ptr_move.cpp:220-239` fails the later control-block allocation after the array elements have been constructed. |
| SP-S03 | Array element construction fails at index k; assert partial-element destruction, failed state, and retry. | **COVERED.** `test_ft_sharedptr_array_constructor_failure_releases_partial_array`, `test_template_unique_ptr_move.cpp:206-209`, invokes shared pointer through `check_pointer_array_construction_rollback` at `:157-198`; it fails the second element and asserts partial cleanup and successful retry. |
| SP-S04 | Array allocation succeeds but control-block allocation fails; assert all elements released, DESTROYED/retryable state, and successful retry. | **COVERED for failure cleanup/retry; state between calls not directly asserted.** `test_ft_sharedptr_array_count_failure_releases_all_elements`, `test_template_unique_ptr_move.cpp:220-239`, fails the second allocation, checks three destructions/no remaining tracked slots, then retries and destroys successfully. |
| SP-S05 | Reject a second `initialize(size)` while already INITIALISED and preserve the original owner. | **MISSING.** Guard is `shared_ptr.hpp:446-473`; no duplicate-size initialization assertion found. |

### `destroy()`

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-D00 | Destroy a default UNINITIALISED handle; assert success/no-op and stable uninitialized guard semantics. | **MISSING.** `destroy()` returns success without changing state when not INITIALISED (`shared_ptr.hpp:549-558`); no direct call on a default handle found. |
| SP-D01 | Destroy an INITIALISED empty/null handle and assert DESTROYED state, then error query/reuse behavior. | **MISSING.** Empty/null array tests only inspect access (`test_template_shared_ptr_copy_move.cpp:410-420`); no direct destroy case. |
| SP-D02 | Destroy an owned, unlocked handle and assert pointer/refcount are cleared and later destroy is idempotent. | **COVERED, partial.** `test_ft_sharedptr_busy_destroy_keeps_handle_until_unlock`, `test_template_shared_ptr_copy_move.cpp:272-287`, asserts a later successful destroy and successful `get_error()`, but does not assert cleared pointer/count or repeat destroy. |
| SP-D03 | Destroy an already DESTROYED handle a second time; assert success and no double release. | **MISSING.** No direct repeated-destroy assertion found. |
| SP-D04 | Destroy one of multiple aliases; remaining owner stays alive and count decrements exactly once. | **MISSING.** `test_ft_sharedptr_unique_counts_owners_and_self_reset_preserves_them`, `test_template_shared_ptr_copy_move.cpp:161-180`, exercises alias release via `reset()`, not explicit `destroy()`. |
| SP-D05 | Destroy while own recursive mutex is held; return `FT_ERR_THREAD_BUSY`, preserve pointer/count, then succeed after unlock. | **COVERED.** `test_ft_sharedptr_busy_destroy_keeps_handle_until_unlock`, `test_template_shared_ptr_copy_move.cpp:272-287`, asserts busy error, owner count/value preserved, then successful retry. |

### `initialize(const ft_sharedptr&)`

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-C00 | Copy an INITIALISED source into a fresh UNINITIALISED destination; both alias one owner and count increments. | **COVERED.** `test_ft_sharedptr_unique_counts_owners_and_self_reset_preserves_them`, `test_template_shared_ptr_copy_move.cpp:161-180`; also proxy/concurrency test at `:115-143`. |
| SP-C01 | Copy an INITIALISED source into a DESTROYED destination and assert success/value/refcount. | **COVERED.** Failure/retry test makes `copy` DESTROYED after failed mutex setup then retries: `test_ft_sharedptr_copy_mutex_failure_keeps_source_available_for_retry`, `test_template_shared_ptr_copy_move.cpp:290-307`. |
| SP-C02 | Copy an INITIALISED source into an already INITIALISED destination through `initialize(copy)`; assert old destination owner released and new refcount/value. | **MISSING.** Existing replacement coverage is via copy assignment (`:337-364`), not this overload. |
| SP-C03 | Self-copy initialize is a success/no-op and retains pointer/count/mutex/state. | **MISSING.** Implementation self branch `shared_ptr.hpp:489-490`; no `handle.initialize(handle)` assertion found. |
| SP-C04 | Source in UNINITIALISED state triggers lifecycle abort and destination remains safe. | **MISSING.** Implementation guard `shared_ptr.hpp:483-488`; no direct abort test found. |
| SP-C05 | DESTROYED source initializes destination to DESTROYED, including fresh and previously INITIALISED destinations. | **MISSING.** Implementation branch `shared_ptr.hpp:497-506`; no direct destroyed-source copy-init assertion found. |
| SP-C06 | Source mutex lock failure returns exact error and does not increment source count/change destination; retry succeeds. | **MISSING.** The mutex-allocation failure path is tested, but not a lock failure while acquiring the source in `initialize(copy)` (`shared_ptr.hpp:508-511`). The retained-visit lock failure at `test_template_shared_ptr_copy_move.cpp:74-92` exercises a different method. |
| SP-C07 | Copy’s wrapper-mutex allocation/native initialization failure preserves source refcount and permits retry. | **COVERED.** `test_ft_sharedptr_copy_mutex_failure_keeps_source_available_for_retry`, `test_template_shared_ptr_copy_move.cpp:290-307`, asserts native allocation was reached, failure/error match, source count unchanged, then retry succeeds and increments count. |
| SP-C08 | Copy initialization into a destination whose mutex cannot be disabled/destroyed because it is busy preserves both original owners and allows retry. | **MISSING.** Busy `destroy()` is tested separately (`test_template_shared_ptr_copy_move.cpp:272-287`); no copy-init call with a locked destination was found. |

### `initialize(ft_sharedptr&&)` and `move(ft_sharedptr&)`

The rvalue initialize overload is exactly a delegation to `move` (`shared_ptr.hpp:542-546`). The rows below describe method behaviors once; direct `initialize(ft_move(source))` call-form remains separately identified.

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-M00 | Move an INITIALISED source into a fresh UNINITIALISED destination; transfer pointer/refcount/mutex and leave source DESTROYED/reusable. | **COVERED via `move`.** `test_ft_sharedptr_move_constructor_rebuilds_mutex`, `test_template_shared_ptr_copy_move.cpp:366-383`, asserts transfer, mutex, value, then source no-argument initialize. |
| SP-M01 | Move an INITIALISED source into an already INITIALISED destination; destination's old owner is released and source ownership transfers. | **COVERED via move assignment.** `test_ft_sharedptr_move_assignment_rebuilds_mutex`, `test_template_shared_ptr_copy_move.cpp:386-405`, starts with both owned values and asserts destination gets source value/mutex and source can reinitialize. |
| SP-M02 | Move an INITIALISED source into a DESTROYED destination. | **MISSING.** No explicit prior `destination.destroy()` then `destination.move(source)` path found. |
| SP-M03 | Move from an UNINITIALISED distinct source; assert lifecycle abort. | **MISSING.** Guard `shared_ptr.hpp:566-571`; no `ft_sharedptr` abort test found. A unique-pointer uninitialized self-move is not evidence for this class or distinct-source branch. |
| SP-M04 | Move self while INITIALISED; assert success/no-op and pointer/refcount/mutex intact. | **MISSING.** Self branch `shared_ptr.hpp:572-573`; no self-move assertion found. |
| SP-M05 | Move self while UNINITIALISED; because source-state guard precedes identity check, assert lifecycle abort. | **MISSING.** Same guard ordering at `shared_ptr.hpp:566-573`; no direct shared-pointer test found. |
| SP-M06 | Move self while DESTROYED; assert documented no-op/error-state behavior. | **MISSING.** A self-move would reach DESTROYED-source branch after identity check (`shared_ptr.hpp:572-585`); no test found. |
| SP-M07 | Move a DESTROYED source into a fresh destination; assert success and destination becomes DESTROYED/empty. | **MISSING.** Implementation `shared_ptr.hpp:581-585`; no direct source-destroyed move found. |
| SP-M08 | Move a DESTROYED source into an INITIALISED destination; assert old destination is released and destination becomes DESTROYED/empty. | **MISSING.** Same implementation branch; no direct test found. |
| SP-M09 | Source wrapper mutex reports lock failure; assert exact error, source ownership/value unchanged, destination unchanged, and retry succeeds. | **COVERED.** `test_ft_sharedptr_move_source_lock_failure_can_retry`, `test_template_unique_ptr_move.cpp:288-291`, instantiates shared pointer via helper `check_pointer_move_lock_failure` at `:250-280`, which asserts injected lock failure, source value, thread-busy self-owned lock, then successful retry. |
| SP-M10 | Destination is INITIALISED and its mutex is busy during replacement; move reports busy and leaves source and destination owners intact, then retry works. | **MISSING.** `move` first destroys destination (`shared_ptr.hpp:575-579`); busy destroy itself is covered at `test_template_shared_ptr_copy_move.cpp:272-287`, but no move-replacement retry assertion exists. |
| SP-M11 | Call the rvalue overload directly as `destination.initialize(ft_move(source))` from an INITIALISED source; assert transfer/source state. | **MISSING.** Only `move(source)` and move assignment syntax are directly tested; `initialize(ft_sharedptr&&)` delegation at `shared_ptr.hpp:543-545` has no direct body assertion. |
| SP-M12 | Direct rvalue initialize with DESTROYED source and self-rvalue initialize state match delegated `move` branches. | **MISSING.** No direct rvalue initialize call form was found. Avoid counting branch behavior again under SP-M07/M08 or SP-M04/M06; this row is only call-form/API routing. |

### Copy and move assignment (compatibility ownership paths)

| ID | Behavior to assert | Status and inspected evidence |
|---|---|---|
| SP-A00 | Copy assignment between initialized source and initialized destination replaces destination; retains aliases, counts, and each object's wrapper-mutex behavior. | **COVERED.** `test_ft_sharedptr_copy_assignment_recreates_mutex`, `test_template_shared_ptr_copy_move.cpp:337-364`; array/alias follow-up `test_ft_sharedptr_alias_assignment_preserves_shared_array_and_wrapper_mutex`, `:145-159`. |
| SP-A01 | Copy assignment to self is no-op preserving owner/refcount. | **MISSING.** Self-guard at `shared_ptr.hpp:331-332`; no direct self-assignment test found. Self-reset is a different API. |
| SP-A02 | Copy assignment from empty INITIALISED source clears destination and releases previous owner. | **MISSING.** Source-state branch is `shared_ptr.hpp:353-359`; no assignment-from-empty body found. |
| SP-A03 | Copy assignment from DESTROYED source empties destination while keeping destination INITIALISED. | **MISSING.** Same `else` branch (`shared_ptr.hpp:353-359`) also handles destroyed source; no direct assertion distinguishes it. |
| SP-A04 | Copy assignment to uninitialized/destroyed destination with initialized source establishes destination ownership. | **COVERED for default/uninitialized destination after explicit initialize first; direct assignment-to-fresh is MISSING.** Existing tests initialize destination before assignment (`test_template_shared_ptr_copy_move.cpp:145-159,337-364`). Pair test `:6-41` initializes destination through constructor. |
| SP-A05 | Injected source/destination lock failure in copy assignment preserves both pointers/values/counts; retry assigns correctly. | **DRAFTED.** Actual body `test_template_shared_ptr_copy_assignment_lock_failure_preserves_values_and_counts` at `test_template_shared_ptr_pair_operations.cpp:6-41`; central ledger `TPL-O27` marks it DRAFTED/unrun. |
| SP-A06 | Move assignment self-assignment is a no-op, including initialized self and source state. | **MISSING.** Self guard `shared_ptr.hpp:376-377`; no `p = ft_move(p)` test found. |
| SP-A07 | Move assignment from initialized source into fresh and initialized destinations transfers owner and leaves source DESTROYED. | **COVERED** for initialized destination (`test_template_shared_ptr_copy_move.cpp:386-405`) and explicit `move` into fresh (`:366-383`); direct move-assignment syntax into fresh remains **MISSING**. |
| SP-A08 | Move assignment from DESTROYED source into fresh/initialized destination. | **MISSING.** No direct test found. |
| SP-A09 | Move assignment failure due busy destination or source mutex preserves both ownership states and permits retry. | **MISSING.** Direct `move` source lock failure is covered (SP-M09); move assignment ignores move's return and no failed-assignment test was found. |

## Targeted failure and ownership evidence

| Failure/ownership behavior | Status and actual body | Limitation |
|---|---|---|
| Raw adoption control-block allocation fails; caller still owns pointee and can clean it. | **COVERED:** `test_ft_sharedptr_failed_adoption_respects_caller_and_constructor_ownership`, `test_template_shared_ptr_copy_move.cpp:225-269`. | Does not explicitly assert object state is DESTROYED or retry same object's `initialize(pointer)`. Constructor-failure branch is a separate constructor behavior. |
| `initialize(size)` array element construction throws at index 2; already constructed element is destroyed, then retry succeeds. | **COVERED:** `test_ft_sharedptr_array_constructor_failure_releases_partial_array`, `test_template_unique_ptr_move.cpp:206-209`, uses shared-pointer instantiation of helper `check_pointer_array_construction_rollback` at `:157-198`. | This is element-constructor failure; not initial array-allocation failure. |
| `initialize(size)` array storage allocated, then reference-count/control-block allocation fails; all elements released and retry succeeds. | **COVERED:** `test_ft_sharedptr_array_count_failure_releases_all_elements`, `test_template_unique_ptr_move.cpp:220-239`. | Test does not inspect `_initialised_state` between failed call and retry. |
| Copy initialize source wrapper-mutex native setup fails; source use count stays one and retry creates second alias. | **COVERED:** `test_ft_sharedptr_copy_mutex_failure_keeps_source_available_for_retry`, `test_template_shared_ptr_copy_move.cpp:290-307`. | Does not inject failure acquiring source mutex lock. |
| Move source lock fails and retry transfers only once. | **COVERED:** `test_ft_sharedptr_move_source_lock_failure_can_retry`, `test_template_unique_ptr_move.cpp:288-291`, helper `:250-280`. | Distinguishes injected lock failure and self-owned/busy source mutex in a single existing body; no separate FT_TEST per failure source yet. |
| Reset control-block allocation failure preserves old owner and retry succeeds. | **COVERED:** `test_ft_sharedptr_failed_reset_preserves_existing_owner_and_can_retry`, `test_template_shared_ptr_copy_move.cpp:184-223`. | This is reset, not initialize or copy/move lifecycle; do not use it to mark an initialize path covered. |
| Busy destroy preserves live shared owner until unlock then succeeds. | **COVERED:** `test_ft_sharedptr_busy_destroy_keeps_handle_until_unlock`, `test_template_shared_ptr_copy_move.cpp:272-287`. | The body contains two attempts for one busy-destroy/retry behavior; do not infer busy move-replacement coverage. |
| Copy assignment lock failure preserves both operands and retry works. | **DRAFTED:** `test_template_shared_ptr_copy_assignment_lock_failure_preserves_values_and_counts`, `test_template_shared_ptr_pair_operations.cpp:6-41`; central ledger `TPL-O27`. | Present in source; not run per ledger. |
| Swap lock failure preserves both operands and retry swaps values/counts. | **DRAFTED:** `test_template_shared_ptr_swap_lock_failure_preserves_values_and_counts`, `test_template_shared_ptr_pair_operations.cpp:43-81`; central ledger `TPL-O28`. | Non-lifecycle pair operation; do not count as lifecycle coverage. |

## Deduplicated rollup guidance

- The grouped Template ledger already has `TPL-L16` (shared-pointer lifecycle states), `TPL-L17` (control-block/allocation and copy-refcount failures), `TPL-O10` (pointer allocation/deleter/alias lifetime), `TPL-O27` (copy-assignment lock failure), and `TPL-O28` (swap lock failure). This checklist decomposes and corrects those candidates; do not add another shared-pointer subtotal on top of them.
- Existing `initialize(size)` tests cover element-construction cleanup and post-array-allocation control-block failure/retry. Therefore the central ledger claims that smart-pointer allocation-failure injection is wholly absent are stale. The distinct first-array-allocation failure, direct raw-adoption retry/state, and copy-init source-lock failure remain uncovered.
- `TPL-O27` and `TPL-O28` each have an actual test body but remain **DRAFTED**, not COVERED. No claim is made here that they were run.
- Source-level evidence was reviewed on 2026-12-05 for native Windows. Whether each `.cpp` is in the Windows test manifest and runtime registration remains **UNRESOLVED**.

## Count summary

- Lifecycle/API behaviors listed: **54** rows across direct initialize overloads, copy/rvalue initialization, destroy/move, and assignment routes.
- **COVERED:** 19 rows. Rows marked “partial” identify a narrower tested outcome and still leave a separate invariant/state assertion outstanding.
- **DRAFTED:** 1 lifecycle row (copy-assignment lock-failure body). Swap lock failure is also DRAFTED, but it is outside lifecycle and is documented above, not included in this method-row subtotal.
- **MISSING:** 34 rows, including missing distinct sub-behaviors called out inside partial rows.
- This atomic checklist is not itself a net-new rollup: its grouped overlaps remain assigned to `TPL-L16`, `TPL-L17`, `TPL-O10`, `TPL-O27`, `TPL-O28`. Resolve the central grouped statuses with the bodies and limitations above before importing any new atomic counts.
