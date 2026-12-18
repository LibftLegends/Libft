# SCMA typed accessor and proxy behavior

**Implemented and passed on Linux, 2026-12-18** — SAC-G01–11 in both states, SAC-L01, SACC-L11/L43/L45 and SAC-O01–35. [Results and fixes](../review_checkpoint.md#scma-accessor-tests) supersede the historical findings below.

This pass adds 61 individual runtime cases, comprising 26 lifecycle and 35 ordinary cases, plus three corrections to existing bodies. No historical MISSING parent is retired. The [accessor lifecycle ledger](scma_accessor.md) retains its seven previously accepted cases. The earlier ACC entries are broad aliases and do not add registrations.

## Lifecycle guards and rollback

Each cell containing an ID is a separate registration. Create an actual object for the uninitialized case and successfully initialize then destroy an object for the destroyed case. Supply an otherwise valid argument so the assertion proves the intended guard. For the accessor's proxy-producing operators the abort occurs in the accessor's indexed read, which the proxy constructor enters.

| Uninitialized ID | Destroyed ID | Method that must abort |
|---|---|---|
| SAC-G01U | SAC-G01D | `read_struct` |
| SAC-G02U | SAC-G02D | `write_struct` |
| SAC-G03U | SAC-G03D | `read_at` |
| SAC-G04U | SAC-G04D | `write_at` |
| SAC-G05U | SAC-G05D | `get_count` |
| SAC-G06U | SAC-G06D | Mutable accessor dereference |
| SAC-G07U | SAC-G07D | Const accessor dereference |
| SAC-G08U | SAC-G08D | Mutable accessor arrow |
| SAC-G09U | SAC-G09D | Const accessor arrow |
| SAC-G10U | SAC-G10D | Mutable accessor subscript |
| SAC-G11U | SAC-G11D | Const accessor subscript |

| ID | Independent test case |
|---|---|
| SACC-L11 | Force the mutex acquisition to fail during explicit destroy on an initialized bound accessor. Verify the initial mutex error is returned, lifecycle state is destroyed and the binding is cleared under the AGENTS cleanup rule. The borrowed allocator handle remains live. The implementation currently returns before cleanup. |
| SACC-L43 | Self-move a constructed uninitialized accessor. Require the uninitialized-source abort before the self-move path. The current source checks self first. |
| SACC-L45 | Force destruction of the initialized move destination to encounter a lock failure. Verify the error, destroyed destination and unchanged initialized source and handle. The implementation currently returns with the destination still initialized. |
| SAC-L01 | Force the lock failure through `initialize(handle)` using an independently valid live handle. Verify the failure propagates, the accessor ends destroyed, and the borrowed handle is still live. The existing SACC-L04 case targets zero-argument initialization. |

Use the deterministic recursive-lock override with thread safety enabled and no held operation. Reset it before assertions and cleanup. SACC-L44 still needs an explicit rule for the prior diagnostic value on destroyed self-move. The general lifecycle rule and current source do agree that the guard requires a constructed receiver.

## Ordinary accessor operations

| ID | Independent test case |
|---|---|
| SAC-O01 | Bind a new live handle while already bound. Verify the binding now reports the new index and generation and the original borrowed handle is still live. |
| SAC-O02 | Attempt to bind a stale handle while already bound to another live handle. Verify INVALID_HANDLE and preservation of the prior binding. |
| SAC-O03 | Force lock acquisition failure in `bind` with a valid new handle. Verify failure and retained prior binding. |
| SAC-O04 | Force lock acquisition failure in `is_bound` on a bound accessor. Verify a false result and the exact lock diagnostic. |
| SAC-O05 | Force lock acquisition failure in `get_handle` on a bound accessor. Verify the exact invalid-handle sentinel and lock diagnostic. |
| SAC-O06 | Enable thread safety through an initialized accessor while global synchronization is disabled. Verify global mode and the accessor status. |
| SAC-O07 | Disable synchronization through an initialized accessor. Verify global mode and the accessor status. |
| SAC-O08 | Query thread safety after enabling global SCMA synchronization. Verify the accessor reports enabled. |
| SAC-O09 | Query thread safety after disabling global SCMA synchronization. Verify the accessor reports disabled. |
| SAC-O10 | Read a struct through an accessor whose bound block is too small for the type. Verify OUT_OF_RANGE in the accessor and an unchanged destination. |
| SAC-O11 | Write a struct through an accessor whose bound block is too small for the type. Verify OUT_OF_RANGE in the accessor and unchanged original block bytes. |
| SAC-O12 | Force a lock failure on `read_struct` while the binding and destination are otherwise valid. Verify the lock diagnostic and unchanged output. |
| SAC-O13 | Force a lock failure on `write_struct` while the binding and value are otherwise valid. Verify the lock diagnostic and unchanged backing bytes. |
| SAC-O14 | Force a lock failure on `read_at` with a valid binding and index. Verify the exact returned error and unchanged destination. |
| SAC-O15 | Force a lock failure on `write_at` with a valid binding and index. Verify the exact returned error and unchanged backing bytes. |
| SAC-O16 | Force a lock failure on `get_count` with a nonempty bound block. Verify the zero result and lock diagnostic. |
| SAC-O17 | Call `read_at` directly at the first index past a valid block. Verify OUT_OF_RANGE in the accessor and unchanged destination. |
| SAC-O18 | Call `write_at` directly at the first index past a valid block. Verify OUT_OF_RANGE in the accessor and unchanged backing bytes. |
| SAC-O19 | Call `read_at` for a type and index beyond the multiplication bound. Verify INVALID_ARGUMENT in the accessor and unchanged output. Use the existing checked-size boundary and no out-of-range storage access in the fixture. |
| SAC-O20 | Call `write_at` for a type and index beyond the multiplication bound. Verify INVALID_ARGUMENT in the accessor and unchanged backing data. |
| SAC-O21 | Request an indexed read through a bound non-trivially-copyable type. Verify UNSUPPORTED_TYPE and unchanged destination. |
| SAC-O22 | Request an indexed write through a bound non-trivially-copyable type. Verify UNSUPPORTED_TYPE and unchanged backing bytes. |
| SAC-O23 | Query count for a bound type whose block has a trailing partial element. Verify only complete elements count. |

Existing indexed range tests sometimes assert INVALID_STATE from the method and OUT_OF_RANGE from its diagnostic. Struct helpers can return SUCCESS despite recording failure. Preserve the exact diagnostic and data assertions above, and settle the return-code contract before changing existing expectations. The successful write currently returns zero, matching `FT_ERR_SUCCESS`, so callers must compare against that value.

## Ordinary proxy operations

| ID | Independent test case |
|---|---|
| SAC-O24 | Assign through a named mutable proxy and query storage before the proxy is destroyed. Verify the write committed immediately, the proxy and accessor report success, and no deferred write remains armed from an earlier arrow use. Demonstrate the last point by writing through a second accessor before the proxy's scope ends and verifying the later value survives. |
| SAC-O25 | With a named mutable proxy already populated, force a lock failure only around assignment. Verify the proxy reports the underlying write failure and that backing data is unchanged. |
| SAC-O26 | Edit through a mutable proxy's arrow, then cause the lock to fail only during its destructor's deferred write. Verify the parent reports the write failure and unchanged storage. Reset injection after scope exit. |
| SAC-O27 | Modify through mutable proxy dereference and let the proxy leave scope. Verify the value is stored after scope exit. Existing deferred-write evidence uses arrow. |
| SAC-O28 | Read through a valid const proxy's arrow. Verify the returned snapshot identifies the seeded mapped value and reports success. |
| SAC-O29 | Read through dereference of a valid const proxy. Verify the exact seeded value and success. |
| SAC-O30 | Dereference an invalid const proxy without writing to fallback storage. Verify INVALID_STATE and unchanged backing bytes. |
| SAC-O31 | Copy-construct from a mutable proxy with a pending edit. Verify the copy can read the snapshot and its destruction does not commit the edit. The original still commits when its own scope ends. |
| SAC-O32 | Move-construct from a mutable proxy with a pending edit. Verify the source is invalidated and the destination commits at scope exit. An intervening independent write after destination destruction must survive destruction of the moved-from proxy. |
| SAC-O33 | Copy-construct a valid const proxy and verify value, status and source validity. |
| SAC-O34 | Move-construct a valid const proxy and verify value and status transfer and the source's invalid state. |
| SAC-O35 | Convert an invalid const proxy to its value type. Verify the fallback value and INVALID_STATE recorded by conversion. |

`test_scma_accessor_array_indexing` and `test_scma_accessor_float_array_semantics` already reach successful assignments using temporaries. Their bodies cannot distinguish immediate assignment from a second write during destruction. The assignment code uses `!write_at(...)`; a successful write returns zero and takes the branch that skips clearing the deferred-write flag. An unsuccessful write can instead fall through and record success. SAC-O24 and SAC-O25 target the two observable outcomes.

The existing `test_scma_accessor_dereference_reads_value` directly covers successful indexed conversion from a const proxy. ACC-27's broad provisional label is therefore resolved into this covered conversion and the different const-proxy operations listed above. Proxies borrow their parent and accessors borrow handles. No case should access a proxy after its parent has been destroyed.

## Existing-body corrections

| Registration | Required correction |
|---|---|
| `test_scma_accessor_initialize_invalid_handle_sets_error_and_unbinds` | Assert the failed handle initialization leaves DESTROYED before retry. The older evidence table incorrectly described it as initialized/unbound. |
| `test_scma_proxy_invalid_chain_arrow_returns_safe_pointer` | Read the exact proxy diagnostic after arrow and avoid writing into static fallback storage. Retain the backing-value preservation assertion. |
| `test_scma_accessor_shared_handle_binding_semantics` | Read into a distinct seeded output object after the successful write rather than reusing the object that already holds the expected result. The existing assertions could pass if the final read never updates the output. |
