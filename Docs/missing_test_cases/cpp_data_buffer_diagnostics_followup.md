# DataBuffer teardown, transfer and diagnostics

[CPP_class data buffer diagnostics draft registrations](cpp_class_data_diagnostics_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer ownership draft registrations](cpp_class_data_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

These are fourteen lifecycle and four ordinary cases, one registration per row. Review evidence is the [owner implementation](../../Modules/CPP_class/cpp_class_data_buffer.cpp), [nested vector](../../Modules/Template/vector.hpp), [lifecycle contract](../../AGENTS.md), and [earlier coverage and ownership inventory](cpp_data_buffer_ownership_recovery.md). U, I and D denote uninitialised, initialised and destroyed.

## Lifecycle

For teardown failures, add a scoped test-only seam to the recursive mutex destroy path that reports a scripted error for a selected mutex immediately after its real successful release. Enable backing vector synchronization through test-visible state where required. Record call order and pointer identity and retire the seam before retry or further public calls. Force backing storage onto the heap before arming the seam and inspect tracked live allocations before controller teardown. The seam tests owner cleanup after an error report without leaking or destroying a locked native mutex.

| ID | Operation | Exact result |
|---|---|---|
| DBN-X03 | Copy I into populated I. Inject receiver outer teardown failure. | Return the injected error, finish receiver vector teardown, leave receiver D, and never acquire or change the source. |
| DBN-X04 | Copy D into populated I. Inject receiver outer teardown failure. | Return the injected error instead of reporting successful D propagation. Both stay D; receiver vector cleanup is complete. |
| DBN-X05 | Move I into populated I. Inject receiver outer teardown failure. | Return the injected error. Receiver is D with ownership released. Source still owns its original storage and cursor and can be moved after resetting the seam. |
| DBN-X06 | Move D into populated I. Inject receiver outer teardown failure. | Return the injected error, leave both D and release receiver storage. |
| DBN-X07 | Destroy I. Report distinct errors after successful outer and nested mutex releases. | Observe both in outer-then-nested order. Return and record the outer error. Both mutexes and heap storage are released, cursor resets, and both lifecycle states are D. Resolves DB-T07. |
| DBD-L01 | Let a live buffer with owned storage leave scope after a peer buffer records an invalid seek. | Cleanup succeeds, all departing resources are released, and the peer still observes the preexisting class TLS diagnostic. Snapshot immediately after scope exit. |
| DBD-L02 | Move a live source that has a nonzero cursor and a recorded invalid seek into a U receiver. | Success transfers storage identity, cursor and failure state. Assert the receiver's test-visible `_ok`, per-owner diagnostic and class TLS error before ordinary queries can change them. Source is D. |
| DBD-L03 | Call `disable_thread_safety()` directly with an injected outer teardown error. | Return and record the exact error, release and clear only the outer mutex, and leave the I receiver's backing storage and nonzero cursor available. |
| DBD-L04 | Destroy I. Outer release succeeds, nested release reports an injected error. | Return and record the nested error. Observe the outer release first, release both mutexes and heap storage, and leave both lifecycle states D. |
| DBD-L05 | Let a live buffer leave scope with an injected teardown error after real outer release. | Destructor still releases nested resources. The peer buffer observes its prior class TLS diagnostic immediately after scope exit. |
| DBD-L06 | Copy a live source that has heap-backed storage, a nonzero cursor and a recorded invalid seek into a U receiver. | Success creates independent storage with identical bytes and preserves source ownership. Assert the receiver's transferred cursor, false `_ok`, per-owner error and class TLS error before ordinary queries can change them. Current copy resets diagnostics with `set_operation_error(copy_error)` even when the copy succeeds. |
| DBD-L07 | Copy I into U and receive a failed source-storage status from the corrected checked copy operation. | Return and record the lock error, mark receiver and its nested vector D, retain source identity, contents and cursor, and retry successfully. |
| DBD-L08 | Copy I into D and receive the same checked source-storage failure. | Return and record the lock error. Receiver and nested vector remain D. Source stays unchanged and retry works. |
| DBD-L09 | Copy I into populated I and receive the same checked source-storage failure after destination teardown. | Return and record the lock error, verify the old receiver heap allocation was freed, leave receiver and its nested vector D, preserve source and retry. |

## Ordinary operations

Each case creates a new live buffer and causes a bounded invalid seek. A successful status query should publish success to class TLS while preserving the previous per-owner operation result that it is querying. The current three status methods overwrite that result before returning it.

| ID | Operation | Exact result |
|---|---|---|
| DBD-O01 | `good()` after the failed seek. | Returns false and leaves the per-owner error intact. |
| DBD-O02 | `bad()` after the failed seek. | Returns true and leaves the per-owner error intact. |
| DBD-O03 | Explicit conversion to `ft_bool` after the failed seek. | Returns false and leaves the per-owner error intact. |
| DBD-O04 | Perform a valid seek on live B after live A fails a seek in the same thread. | A's `get_operation_error()` remains `FT_ERR_INVALID_ARGUMENT`. Its `get_error()` sees the success published to class TLS by B. |

DBD-L07–09 replace the two proposed source observations DBN-X01/X02 with one coherent checked storage operation for each receiver state. The [vector copy API](../../Modules/Template/vector.hpp) demonstrates how to keep source size and data access under the same lock and report an error before copying. Preserve the existing logical-size-based growth and allocation behavior if using or adapting it. Test the returned failure of the corrected checked storage operation before any byte copy. Verify receiver diagnostics before state-mutating queries.
