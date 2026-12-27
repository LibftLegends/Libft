# API connection pool lifecycle and argument follow-up

[API pool allocation failures draft registrations](api_pool_allocations_drafts.md) are awaiting compilation and execution. The original audit follows.

[API pool transfers draft registrations](api_pool_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

[API pool guards draft registrations](api_pool_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

Inventory of `api_connection_pool_handle`, its pool helper entry points, and the directly relevant registered bodies. Scope is native Windows and cooperative fixture-owned sockets. Each row represents one independent behavior. Lifecycle failures use the project's abort helper convention; do not write object state fields directly.

## Existing evidence and exceptions

Relevant implementation is in `Modules/API/api_internal.hpp`, `api_connection_pool_handle.cpp`, and `api_connection_pool.cpp`. Direct registered bodies are in `Test/Test/test_api_connection_pool.cpp`.

Existing bodies cover ordinary reuse over a fixture-owned loopback server, idle liveness and timeout behavior, max-idle eviction order, the `disable_store` HTTP/2 flag reset, key formatting and CMA-limited key building, handle key assignment, copy allocation failure with retry, and live socket transfer via `move()` into an uninitialized destination. The live-move body also checks self-move and moved-from reuse. No body directly covers U/D aborts for public handle/pool operations, destroyed-source propagation, replacement of an initialized destination, self-copy/rvalue self initialization, `initialize(T&&)` as its named entry point, or live transfer into D/I destinations.

`api_connection_pool_handle::lock(ft_bool *lock_acquired)` intentionally writes `FT_FALSE` to a nonnull output before its lifecycle abort check. Preserve this output initialization exception: for U/D receiver tests, assert a live output becomes false before abort; a null output is explicitly accepted and has no observable write. Other methods below must abort before ordinary work. The pool helper functions call `handle.lock()` first, so valid arguments still reach the handle lifecycle guard.

The current key allocation tests prove failed/successful key-build outcomes and a one-allocation cold key build. They do not prove the `mark_idle` entry-allocation rollback path. `mark_idle` uses `new (std::nothrow)` for an entry and then copies the key; deterministic tests must target one failure site at a time and verify the live handle socket is evicted/closed, with no pool entry retained. The existing loopback thread fixture checks `joinable()` and waits for readiness but has no deterministic native thread-launch failure seam; no launch-failure test is counted here.

## Missing tests

### Handle receiver-state checks

For `U`, use a fresh handle; for `D`, call `initialize()` then `destroy()`. Use a separate FT_TEST per aborting call. The `lock` output behavior is the intentional exception described above.

| ID | Owner/method | State and argument fixture | Expected assertion |
|---|---|---|---|
| API-POOL-H01 | `enable_thread_safety` | U | Abort. |
| API-POOL-H02 | `enable_thread_safety` | D | Abort. |
| API-POOL-H03 | `disable_thread_safety` | U | Abort. |
| API-POOL-H04 | `disable_thread_safety` | D | Abort. |
| API-POOL-H05 | `lock` | U; nonnull initialized output flag initially true | Output becomes false, then abort. |
| API-POOL-H06 | `lock` | D; nonnull initialized output flag initially true | Output becomes false, then abort. |
| API-POOL-H07 | `lock` | U; null output pointer | Abort; null output is accepted and cannot be written. |
| API-POOL-H08 | `lock` | D; null output pointer | Abort; null output is accepted and cannot be written. |

### Pool helper handle-state checks

Apply each helper once with a fresh U handle and once with a D handle. For `acquire`, pass valid host/security identity and ordinary port/mode values; also preserve that null host/security identity and zero port are accepted inputs by the key-builder, as covered by the existing complete-key body. `mark_idle`, `evict`, and `disable_store` require no additional arguments. Each child invocation must abort at `handle.lock()` before changing pool state or handle fields.

| ID | Helper | State | Evidence |
|---|---|---|---|
| API-POOL-P01-U | `api_connection_pool_acquire` | U | Abort with valid arguments; verify pool acquire counters/fixture state are unchanged because the handle guard precedes them. |
| API-POOL-P01-D | `api_connection_pool_acquire` | D | Abort with valid arguments; verify pool acquire counters/fixture state are unchanged because the handle guard precedes them. |
| API-POOL-P02-U | `api_connection_pool_mark_idle` | U | Abort before socket ownership or idle-store changes. |
| API-POOL-P02-D | `api_connection_pool_mark_idle` | D | Abort before socket ownership or idle-store changes. |
| API-POOL-P03-U | `api_connection_pool_evict` | U | Abort before descriptor close or handle-field changes. |
| API-POOL-P03-D | `api_connection_pool_evict` | D | Abort before descriptor close or handle-field changes. |
| API-POOL-P04-U | `api_connection_pool_disable_store` | U | Abort before policy flag mutation. |
| API-POOL-P04-D | `api_connection_pool_disable_store` | D | Abort before policy flag mutation. |

Count: **8 missing tests** (4 helpers × U/D).

### Lifecycle source/destination matrix

For source `U`, require lifecycle abort. For source `D`, require destination `D` after successful propagation. Destination states are an actual fresh object, an initialized-then-destroyed object, or an initialized live object; live destinations are initialized with harmless local socket/key state and must be cleaned before replacement. Self cases use one live initialized handle. Use separate registrations for each abort or destination-state outcome.

| ID | Operation | Source/destination state | Required evidence |
|---|---|---|---|
| API-POOL-L01 | `initialize()` | receiver I | Duplicate initialization lifecycle-aborts. |
| API-POOL-L02 | `destroy()` | receiver U | Success; remains U. |
| API-POOL-L03 | `destroy()` | receiver D | Success; remains D. |
| API-POOL-L04 | `initialize()` | receiver D | Success; becomes I with empty key/socket/policy defaults. |
| API-POOL-L05 | copy initialize | source U → destination U | Lifecycle abort. |
| API-POOL-L06 | rvalue initialize | source U → destination U | Lifecycle abort. |
| API-POOL-L07 | `move()` | source U → destination U | Lifecycle abort. |
| API-POOL-L08 | copy initialize | source D → destination U | Success; destination D; source remains D. |
| API-POOL-L09 | copy initialize | source D → destination D | Success; both remain D. |
| API-POOL-L10 | copy initialize | source D → destination I | Destination cleanup honored; destination D; source remains D. |
| API-POOL-L11 | rvalue initialize | source D → destination U | Success; destination D; source remains D. |
| API-POOL-L12 | rvalue initialize | source D → destination D | Success; both remain D. |
| API-POOL-L13 | rvalue initialize | source D → destination I | Destination cleanup honored; destination D; source remains D. |
| API-POOL-L14 | `move()` | source D → destination U | Success; destination D; source remains D. |
| API-POOL-L15 | `move()` | source D → destination D | Success; both remain D. |
| API-POOL-L16 | `move()` | source D → destination I | Destination cleanup honored; destination D; source remains D. |
| API-POOL-L17 | self copy initialize | live receiver | Success no-op; key/policy/socket ownership and state unchanged. |
| API-POOL-L18 | self rvalue initialize | live receiver | Success no-op; key/policy/socket ownership and state unchanged. |
| API-POOL-L21 | copy initialize | live source → destination D | Destination reinitialized with copied key/policy; source retains live socket. |
| API-POOL-L22 | copy initialize | live source → destination I | Existing destination resources cleaned; key/policy copied; source retains live socket. |
| API-POOL-L23 | rvalue initialize | live source → destination U | Socket/key/policy and TLS ownership (when built with OpenSSL) transfer; source becomes D/empty. |
| API-POOL-L24 | rvalue initialize | live source → destination D | D destination receives live ownership; source becomes D/empty. |
| API-POOL-L25 | rvalue initialize | live source → destination I | Existing destination resources cleaned, then source ownership transfers; source becomes D/empty. |
| API-POOL-L27 | `move()` | live source → destination D | Same transfer/source-D evidence as L24. |
| API-POOL-L28 | `move()` | live source → destination I | Same transfer/source-D evidence as L25. |

Count: **25 missing tests**. The existing copy-failure/retry body covers a concrete key allocation failure and destination D/retry outcome. The existing move body first copy-initializes a fresh destination from a live socket owner, then exercises explicit move into U and self-`move()`. These covered cases account for gaps L20, L26 and L19. L23 calls the public rvalue initializer directly.

### Exact `mark_idle` allocation rollback

Use a fixture-owned local listener and live connected handle whose key, socket, `has_socket`, and `should_store` are initialized as in the existing idle-order fixture. Run each allocation fault separately, resetting the CMA allocation limit immediately after the call and before assertions. The ordinary global `new` path is CMA-backed in this test build; confirm the recorded failed request is the intended request, not merely a false pool result.

| ID | Failure site | Required evidence |
|---|---|---|
| API-POOL-A01 | Allocation of `api_pooled_connection` in `mark_idle` | Exactly one targeted allocation failure; no pooled entry; handle is evicted and socket is closed (`has_socket == false`, descriptor unusable). |
| API-POOL-A02 | `entry->key.initialize(handle.key)` / key-copy allocation after entry allocation succeeds | Entry allocation succeeds and the following key allocation fails; no pooled entry; handle is evicted and socket closed; allocation record proves the failed call site. |

Count: **2 missing tests**. Do not combine the two failure sites in one allocation-cap test.

## Counts

- Missing tests: **43** (8 handle U/D method cases + 8 pool-helper U/D cases + 25 lifecycle cases not already covered + 2 exact `mark_idle` allocation failures).
- Existing-body corrections: **0**.
- Retired cases: **0**.
- Test support: **no confirmed native launch-failure seam**; use existing CMA allocation control and cooperative local socket fixtures. The existing pool reuse fixture's readiness/`joinable()` checks remain the deterministic success fixture, not evidence for a launch-failure case.
