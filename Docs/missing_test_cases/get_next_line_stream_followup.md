# GetNextLine stream inventory follow-up

[29 additional file and descriptor cases](get_next_line_file_batch.md) passed on Windows and Linux. The report includes the fix for GNL-FOWN-P01 and FND-09l5.

This supplement reconciles `gnl_stream` source/header behavior with the current stream test bodies and the existing `get_next_line.md`, `get_next_line_file_ownership.md`, and `get_next_line_thread_safety_failure.md` ledgers. It is a read-only audit; no tests/builds were run and no source or test files were changed. It adds only atomic cases or corrections that do not double count accepted child IDs.

## Inventory result

The public header declares 11 lifecycle/source/read methods in addition to construction/destruction. The implementation uses state `UNINITIALISED` at construction, requires `INITIALISED` for guarded operations, and permits `destroy()` as a successful no-op in both uninitialized and destroyed states. `move()` requires an initialized source, returns success for self-move, propagates a destroyed source as a destroyed destination, and leaves a successfully moved-from source initialized but empty. A source lock failure leaves the destination destroyed; the destination may be uninitialized, destroyed, or initialized per the Libft lifecycle contract.

The existing test inventory contains no test body invoking `gnl_stream::move()`. The stream suite does cover uninitialized aborts for `init_from_fd`, `init_from_file`, `init_from_callback`, `reset`, and `read`; duplicate initialize abort; read after destroy abort; successful reinitialize; and destroy no-op/idempotence. It does not cover the initialized-only abort methods `enable_thread_safety`, `disable_thread_safety`, or `is_thread_safe` after destroy. These method/state outcomes are already represented by `FND-09s1`, `FND-09s2`, and `FND-09p3`; retain those IDs and do not add them here.

## New atomic case

The existing `FND-09l2` row combines propagation from a destroyed source without fixing destination state. The destination's initialized state adds an independent cleanup action before propagation: `move()` first calls `destroy()` on an initialized destination, then resets it to the destroyed state because its source is destroyed. No existing body invokes `move()`, and FND-09k5 tests an initialized destination with an *initialized* source, so this exact state combination is not covered.

| ID | Independent case and expected assertions | Existing evidence | Status |
|---|---|---|---|
| GNL-STREAM-MOVE-DST-INIT-01 | Initialize and configure a destination with a resource whose cleanup can be observed; initialize then destroy the source; call `destination.move(source)`. Assert success, destination is destroyed (a guarded operation aborts), and the previous destination resource was released. Avoid calling `is_thread_safe()` on the destroyed destination because that is itself a lifecycle abort. | No GNL test body invokes `gnl_stream::move()`. Existing `FND-09l2` does not specify an initialized destination, and `FND-09k5` uses an initialized source. | MISSING, +1 |

This case refines, rather than duplicates, `FND-09l2`. Keep `FND-09l2` as the destroyed-source-to-uninitialized-destination case; use the new ID for the initialized-destination branch. No other accepted ID is superseded.

## Lifecycle abort and fixture corrections

- `test_gnl_stream_uninitialised_destroy_returns_invalid_state` is misnamed: its body asserts `FT_ERR_SUCCESS`. This matches `Libft/AGENTS.md`, which requires `destroy()` to return success in uninitialized or destroyed state. Preserve the existing covered row; do not describe it as an abort or invalid-state return.
- The helper `gnl_stream_noop_callback` returning zero in `test_get_next_line_stream_uninitialized_abort.cpp` is only passed to an uninitialized `init_from_callback` call. The abort happens before callback invocation. It is not evidence for callback EOF; `FND-10a1` remains MISSING.
- `test_gnl_stream_destroy_twice_succeeds` verifies both initialized destroy and repeated destroy do not abort. It is evidence for success/idempotence, not a lifecycle failure fixture.
- `test_gnl_stream_destroy_lock_failure` sets the recursive-mutex lock override but then `destroy()` disables/destroys that mutex before it calls `reset()`. Its asserted success is not a destroy-lock-failure outcome. It already untracks the mutex allocations to permit teardown; retain the existing held/unestimated teardown-failure treatment and do not count this fixture as a lock failure.
- `test_gnl_stream_read_lock_failure` asserts before clearing the process-wide override. If an assertion exits early, the override can leak into later tests. The thread-safety supplement already records this as fixture cleanup strengthening, not a new behavior case; keep it there.
- Callback failure fixture `test_gnl_stream_read_unlocks_mutex_callback_failure` returns `-1` immediately. It proves raw read error and mutex release (`FND-10b1` COVERED), but not positive-data-then-error (`FND-10b2` MISSING), EOF (`FND-10a1` MISSING), or callback invocation on an uninitialized stream.

## Reconciled statuses and counts

Keep the existing accepted ledger rows as written, with these cross-document reconciliations:

| Existing row(s) | Reconciled status |
|---|---|
| `FND-09a..j` | Existing covered lifecycle outcomes; `destroy()` on uninitialized/destroyed returns success, not invalid state. |
| `FND-09k1..k5`, `FND-09l1`, `FND-09l3..l4` | MISSING, once each; there are no `move()` test bodies. |
| `FND-09l2` | Refine to destroyed source → uninitialized destination; add only `GNL-STREAM-MOVE-DST-INIT-01` for destroyed source → initialized destination. |
| `FND-09l5` | UNDECIDABLE / held: destination destroy failure has no deterministic GNL seam and rollback contract remains unresolved. |
| `FND-09m1`, `FND-10b1`, `FND-10g1` | COVERED; do not recount. |
| `FND-09n3`, `FND-09p3`, `FND-09s1..s5` | MISSING destroyed-state guard cases already counted in the main ledger; do not re-add. |
| `FND-10c1`, `FND-10f2`, `GNL-FOWN-U01`, `GNL-FOWN-P01` | Retain unresolved/held statuses; no new expected behavior or deterministic failure fixture was established here. |
| `FND-10h1`, `FND-10h2` | MISSING as already counted in the main ledger; `FND-10h2` has a specific nested native-mutex allocation hook and is not the same site as h1. |

The main ledger's **36** missing cases become **37** after this one atomic destination-state split, with the lifecycle/state subtotal increasing by one. The FILE ownership supplement remains **11 MISSING + 1 PROVISIONAL**, with its existing covered and undecidable rows unchanged. The thread-safety supplement remains one additional documented case (`FND-10h2`) already included in the main 36 and receives no extra count from this follow-up. No tests were run.
