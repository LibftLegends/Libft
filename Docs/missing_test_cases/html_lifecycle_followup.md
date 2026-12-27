# HTML lifecycle follow-up

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#html_lifecycle_followup-47) lists 47 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Static Windows-workspace review of `Libft/Modules/HTML/html_document.hpp/.cpp`, `Libft/AGENTS.md`, `Libft/Modules/HTML/README.md`, and the actual `FT_TEST` bodies in `Libft/Test/Test/test_html.cpp` and `test_html_document_thread_safety.cpp`. No source, tests, builds, or prior inventory were changed. The free-function HTML tests do not count as assertions on the `html_document` wrapper.

## Count and reconciliation

- **74 lifecycle test cases remain missing:** 70 new cases plus the four accepted HTML-02–05 rows carried forward from [html.md](html.md).
- Five of those cases require source corrections before they can pass: three uninitialized self-source guards, the destroyed enable guard, and moved-from mutex ownership.
- `initialize()` has no ordinary fallible setup in source, so there is no allocation-failure case for the no-argument initializer. The deep-copy body already asserts ordinary clone failure, partial cleanup, unchanged source, and retry; staged clone depths are tracked separately.

HTML-01 repeat destroy is enumerated as HL-54. HTML-06 self-move is split by receiver state below. Node and attribute allocations and the individual selector cases are documented in the [node inventory](html_nodes_followup.md) and [selector inventory](html_selector_followup.md).

The existing outer mutex-allocation failure test uses a cap of 1, which rejects the CMA-backed `new(std::nothrow) pt_recursive_mutex` request. Nested native mutex storage uses `std::malloc` and needs the separate `pt_recursive_mutex_fail_native_allocation_for_test` seam.

## Carried accepted cases

| ID | Method/state | One assertion still missing | Evidence in registered `FT_TEST` bodies |
|---|---|---|---|
| HTML-02 | `get_error()`, uninitialized | Require the concrete object's uninitialized lifecycle abort. | No call to `get_error()` in either HTML `FT_TEST` file. |
| HTML-03 | `get_error_str()`, uninitialized | Require the concrete object's uninitialized lifecycle abort. | No call to `get_error_str()` in either HTML `FT_TEST` file. |
| HTML-04 | `get_error()`, destroyed | Explicitly destroy the object, seed a known class diagnostic, then require that code. | Use the test-visible setter. |
| HTML-05 | `get_error_str()`, destroyed | Explicitly destroy the object, seed a known class diagnostic, then require the mapped message. | Use the test-visible setter and a stable `ft_strerror` mapping. |

## Required-state public methods

Each row is a distinct public-method/state pair. The source uses `errno_abort_if_uninitialised_or_destroyed(...)` for these methods, so both state 0 (uninitialised) and state 1 (destroyed) require the lifecycle abort. No registered HTML `FT_TEST` body exercises either state for any row below. The successful `create_node()` body is state 2 and does not cover these pairs.

| ID | Method/state | One assertion still missing |
|---|---|---|
| HL-01 | `create_node`, U | Require abort before allocation. |
| HL-02 | `create_node`, D | Require abort before allocation. |
| HL-03 | `create_attr`, U | Require abort before allocation. |
| HL-04 | `create_attr`, D | Require abort before allocation. |
| HL-05 | `add_attr`, U | Require abort before mutation. |
| HL-06 | `add_attr`, D | Require abort before mutation. |
| HL-07 | `remove_attr`, U | Require abort before mutation. |
| HL-08 | `remove_attr`, D | Require abort before mutation. |
| HL-09 | `add_child`, U | Require abort before mutation. |
| HL-10 | `add_child`, D | Require abort before mutation. |
| HL-11 | `append_node`, U | Require abort before mutation. |
| HL-12 | `append_node`, D | Require abort before mutation. |
| HL-13 | `write_to_file`, U | Require abort before file work. |
| HL-14 | `write_to_file`, D | Require abort before file work. |
| HL-15 | `write_to_string`, U | Require abort before serialization. |
| HL-16 | `write_to_string`, D | Require abort before serialization. |
| HL-17 | `remove_nodes_by_tag`, U | Require abort before mutation. |
| HL-18 | `remove_nodes_by_tag`, D | Require abort before mutation. |
| HL-19 | `remove_nodes_by_attr`, U | Require abort before mutation. |
| HL-20 | `remove_nodes_by_attr`, D | Require abort before mutation. |
| HL-21 | `remove_nodes_by_text`, U | Require abort before mutation. |
| HL-22 | `remove_nodes_by_text`, D | Require abort before mutation. |
| HL-23 | `find_by_tag`, U | Require abort before searching. |
| HL-24 | `find_by_tag`, D | Require abort before searching. |
| HL-25 | `find_by_attr`, U | Require abort before searching. |
| HL-26 | `find_by_attr`, D | Require abort before searching. |
| HL-27 | `find_by_text`, U | Require abort before searching. |
| HL-28 | `find_by_text`, D | Require abort before searching. |
| HL-29 | `find_by_selector`, U | Require abort before searching. |
| HL-30 | `find_by_selector`, D | Require abort before searching. |
| HL-31 | `count_nodes_by_tag`, U | Require abort before counting. |
| HL-32 | `count_nodes_by_tag`, D | Require abort before counting. |
| HL-33 | `clear`, U | Require abort before clearing. |
| HL-34 | `clear`, D | Require abort before clearing. |

## Lifecycle transitions and state-specific methods

U/D/I mean uninitialised, destroyed, and initialised. Each row specifies one assertion. “Fix first” means current source contradicts the authoritative lifecycle rule, so the expected behavior belongs after a source correction rather than as an assertion of current behavior.

| ID | Method/state | One behavior to assert or resolve | Source and FT_TEST evidence |
|---|---|---|---|
| HL-35 | `initialize()`, D | Reinitialization succeeds and yields an empty initialized document. | Source accepts D; only U initialization is asserted. |
| HL-36 | `initialize()`, I | Already-initialized call aborts. | Source calls `errno_abort_lifecycle`; no abort body exists for HTML. |
| HL-37 | `initialize(copy)`, source U | Uninitialized source aborts. | Source has the guard; no copy-source abort assertion exists. |
| HL-38 | `initialize(copy)`, source D | Destination propagates D with no root. | Source implements this branch; no destroyed-source copy body exists. |
| HL-39 | `initialize(copy)`, destination I/source I | Existing destination tree is released, then replaced by an independent deep copy. | The deep-copy body uses a default destination and a D retry destination; the I-destination replacement branch is not asserted. |
| HL-40 | self `initialize(copy)`, I | Success leaves the live root and lifecycle state unchanged. | Source returns success before work; no self-copy assertion exists. |
| HL-41 | self `initialize(copy)`, U | **Fix first:** source-U guard must precede the self no-op, so this misuse aborts. | Current source returns success because `this == &other` is checked first; AGENTS requires uninitialized sources to abort. |
| HL-42 | `initialize(move)`, source U | Uninitialized source aborts through this public overload. | Source has a guard, but no rvalue-initialize body exists. |
| HL-43 | `initialize(move)`, source D | Destination propagates D with no root. | It delegates to `move`; the overload itself is untested. |
| HL-44 | `initialize(move)`, destination U/source I | This public overload transfers the root and leaves source D. | No rvalue-initialize body exists; the named `move` body does not cover this overload. |
| HL-45 | self `initialize(move)`, I | Success preserves the live document. | Source returns success; no self-rvalue assertion exists. |
| HL-46 | self `initialize(move)`, U | **Fix first:** source-U guard must precede the self no-op, so this misuse aborts. | Current source returns success before checking source state. |
| HL-47 | `move`, source U | Uninitialized source aborts. | Source has the guard; no abort body exists. |
| HL-48 | `move`, source D | Destination also ends D with no root. | Source implements this branch; no destroyed-source move body exists. |
| HL-49 | `move`, destination U/source I | Root ownership transfers and source becomes D. | Existing move body uses an initialized destination only. |
| HL-50 | `move`, destination D/source I | Destroyed destination becomes initialized and receives the source root. | Existing body does not use a destroyed destination. |
| HL-51 | self `move`, I | Success leaves root and state unchanged. | Source has the no-op; no self-move assertion exists. |
| HL-52 | self `move`, U | **Fix first:** source-U guard must precede the self no-op, so this misuse aborts. | Current source returns success before checking source state. |
| HL-53 | `destroy()`, U | Returns success without changing uninitialized-ready state. | No direct destroy-on-U assertion exists. |
| HL-54 | `destroy()`, D | Repeated destroy returns success. This resolves provisional HTML-01. | Existing thread-safety body destroys once from I, after explicitly disabling safety. |
| HL-55 | `destroy()`, I with safety enabled | First disables safety, then frees the tree and ends D. | Existing body disables safety before destroy; automatic teardown is not asserted. |
| HL-56 | destructor, U | Scope exit completes without abort and preserves a diagnostic seeded through an initialized peer. | Default objects exist in tests, but no body isolates/asserts the U destructor outcome. |
| HL-57 | destructor, D | Scope exit completes without abort, repeated release, or overwriting a diagnostic seeded after explicit destroy. | No explicit destroyed-object destructor assertion exists. |
| HL-58 | destructor, I with safety enabled | Scope exit releases the tree and optional mutex and preserves a diagnostic seeded after setup. | Existing tests rely on scope cleanup without asserting destructor resource release. |
| HL-59 | `enable_thread_safety()`, U | Lifecycle aborts. | Source currently guards U; no abort body exists. |
| HL-60 | `enable_thread_safety()`, D | **Fix first:** destroyed state must be rejected before allocating a mutex. | Source only rejects U. On D it can allocate `_mutex` while leaving state D; `destroy()` then returns early, and the destructor nulls the pointer without deleting it. |
| HL-61 | `enable_thread_safety()`, I and already enabled | Repeated enable succeeds without replacing/duplicating the owned mutex. | Source returns success when `_mutex` is non-null; current body enables only once. |
| HL-62 | `get_root()`, U | Lifecycle aborts. | Source uses the U-only abort helper; no uninitialized query is asserted. |
| HL-63 | move from I with source safety enabled | **Fix ownership first:** moving must transfer or release the source mutex so a D source does not retain an owned resource that its `destroy()` no-ops over. | `move()` leaves `other._mutex` untouched when it marks `other` D. `destroy()` immediately no-ops for D; the destructor later writes `_mutex = nullptr`, losing the pointer. Existing move body uses no safety mutex. Specify whether the destination inherits source safety or source disables it, then assert no stranded ownership. |
| HL-64 | `disable_thread_safety()`, U | No mutex is present. Require success and unchanged U state. | Source permits the no-mutex outcome. |
| HL-65 | `disable_thread_safety()`, D | No mutex is present after ordinary destroy. Require success and unchanged D state. | Existing body disables only in I. |
| HL-66 | `disable_thread_safety()`, I with no mutex | Require success and unchanged initialized tree. | Existing body disables a present mutex only. |
| HL-67 | `is_thread_safe()`, U | Require false on a default receiver. | Source directly checks mutex presence. |
| HL-68 | `is_thread_safe()`, D | Require false on an ordinarily destroyed receiver with no mutex. | Source directly checks mutex presence. |

`get_root()` in D is deliberately not proposed as a missing abort case: the existing `test_html_document_move_releases_previous_tree` asserts `source.get_root() == ft_nullptr` after `move()` has made source D. This is direct compatibility evidence for the current destroyed-state read. Whether the broader lifecycle contract should preserve this exception or change the test/API contract is held open; do not silently count it as a new abort gap.

## Nested mutex initialization and retry

| ID | Method/stage | One new assertion | Evidence / seam |
|---|---|---|---|
| HO-01 | `enable_thread_safety()`, nested `pt_recursive_mutex::initialize()` failure | Force the native storage allocation to fail; require `FT_ERR_NO_MEMORY`, `is_thread_safe()==false`, and no published mutex. | Use `pt_recursive_mutex_fail_native_allocation_for_test`; the HTML body's CMA limit does not target `std::malloc` in `pthread_recursive_mutex.cpp`. |
| HO-02 | Retry after HO-01 | Clear/confirm consumption of the one-shot failure and require a subsequent enable to succeed, followed by disable. | `enable_thread_safety()` deletes the failed candidate and should be retryable; the existing HTML body does not retry enable. |

Ordinary failure evidence already present: `test_html_document_copies_deep_tree_and_resumes_siblings` directly checks one failed clone, equal clone-allocation/free deltas, source-root preservation, and a successful retry. The no-argument `initialize()` itself allocates nothing and has no ordinary failure branch. Lock-fault cases and additional clone-allocation depths are intentionally left to the separate HTML lock/allocation inventory.

## Contract corrections to carry with the inventory

- The authoritative `_last_error` rule requires public methods to set the thread-local diagnostic on each exit, but `html_document.cpp` calls `set_error()` only from no-argument `initialize()` (setting success). Other public methods leave it stale. This is a source contract fix, not evidence that error-query cases are covered. In addition, `set_error()` is static while test-exposed, so use the test-only seam for the carried destroyed-query rows rather than attributing non-success diagnostic writes to a public HTML operation.
- Move ownership must account for `_mutex` as well as `_root`, or otherwise explicitly dispose of the source mutex before setting source D. The current source/destroy/destructor sequence can orphan it, as detailed in HL-63.
- The source follows required lock helper usage in document operations and `html_document_lock_two` orders two mutex pointers ascending and unlocks in reverse. No HTML `FT_TEST` body sets `pt_recursive_mutex_lock_override_error_code`; lock-failure assertions are outside this follow-up per the separate lock inventory.
