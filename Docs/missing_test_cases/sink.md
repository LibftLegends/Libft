# Sink module test-case census

[Verified Sink results and case index](sink_implementation_batch.md) cover the 13 planned Sink cases. Labels below reflect the original review.

Initial source/body census. The [broader review](sink_module_review.md) supersedes this note's held transfer and allocation cases. One ordinary case is accepted locally: recording and retrieving a zero-length counted message. This module is a process-global record sink, not a lifecycle class. Its lifecycle-like boundary is the explicit `sink_clear()` reset.

## Evidence inspected

- `Modules/Sink/sink.hpp`, `Modules/Sink/sink.cpp`, and `Modules/Sink/README.md`.
- Complete registered bodies in `Test/Test/test_sink.cpp`.
- Historical SNK rows in `Docs/missing_test_case_count.md` and the Sink row in `Docs/missing_test_scope_matrix.md`.

## Existing coverage

| Case | Status | Evidence |
|---|---|---|
| Record and retrieve messages in insertion order, including level/text/count | COVERED | `test_sink_record_message_and_retrieve` |
| Empty clear, repeated clear, record after clear, and clear back to empty | COVERED | `test_sink_clear_is_idempotent_and_reusable` covers these transitions and post-clear out-of-range lookup. Historical SNK-L1 is covered. |
| Null message; null count/output pointer; lookup out of range | COVERED | `test_sink_rejects_null_message`, `test_sink_reports_invalid_arguments_and_out_of_range` (historical SNK-O1) |
| Counted copy independent from caller mutation; existing message pointer survives buffer growth; huge length rejected | COVERED | `test_sink_copies_counted_messages_and_keeps_existing_pointers_stable` (historical SNK-O2) |
| Concurrent writers yield unique indexed records and correct totals | COVERED | `test_sink_indexes_records_from_concurrent_writers` |

## Lifecycle / reset

No additional lifecycle case accepted. The registered clear/reuse body covers the public reset and reuse sequence. There is no per-instance initialize/destroy/destructor state machine in this module.

## Ordinary operation and failure cases

| Proposed case | Status | Source-backed expectation and evidence |
|---|---|---|
| Allocation failure for combined record/message allocation | HELD / unsafe seam | `sink_record_message(level,message,length)` returns `FT_ERR_NO_MEMORY` if `malloc` fails. No deterministic allocator seam or body assertion was found. Do not reproduce by exhausting memory or replacing global allocation behavior. |
| `pt_buffer_push` failure after record allocation | HELD / unsafe seam | Source frees the newly allocated record and returns the push error. No deterministic buffer-allocation failure seam/body exists; do not force process-wide allocation failure. A future focused seam must check prior records/count/pointers and retry behavior. |
| Mutex lock failure in record/count/get/clear | HELD / unsafe platform path | Functions return `FT_ERR_INTERNAL` where they can return; `sink_clear` silently returns. The mutex is a static initialized native mutex and no test seam exists. Do not induce native mutex corruption or assert an unreachable platform failure. |
| Counted message span containing embedded NUL | PROVISIONAL contract | The overload copies exactly `length` bytes and appends NUL, but public `sink_record.message` is a C string and README describes formatted log messages. Clarify whether embedded NUL is supported before specifying comparison/observable bytes. Historical SNK-O3 stays provisional. |
| SNK-S01: zero-length counted message | ACCEPTED-MISSING | The counted overload accepts a non-null message with `length == 0`, allocates the record plus terminator, writes `storage[0] = '\0'`, and appends it. No body calls the counted overload with zero length. A test can retrieve the record and assert one entry with an empty C string, then clear. The README explicitly promises an added terminator for exactly `length` copied bytes, which supports the empty span. |
| C-string overload with `""` | COVERED-ALIAS / no separate count | It calls `ft_strlen_size_t(message)` then delegates to the counted overload with length zero. The public behavior is the same empty message; SNK-S01 directly covers the zero-length storage/result path. The null-message test covers only null, not empty. |

## Split and retirement ledger

- Historical **SNK-L1**, **SNK-O1**, and **SNK-O2** are covered and must not be retired into new missing rows.
- Historical **SNK-O3** is an actual historical MISSING row in `missing_test_case_count.md`, but remains **HELD-MISSING** in this hybrid census pending the embedded-NUL contract decision. Keep that old M visible in the hybrid baseline; do not promote it to accepted or retire it here.
- Historical **SNK-O4** allocation-failure row remains held: no safe deterministic seam was found, so it is not an accepted runnable case.
- SNK-S01 adds one accepted ordinary case, so the local delta is **+1 overall / +0 lifecycle**. No preexisting MISSING parent is retired. The global rollup and historical count table were not changed.

## Holds

- Do not add allocator exhaustion, invalid mutex-state, or concurrency teardown race reproductions without a deterministic supported test seam and a settled observable contract.
- `sink_get_record` returns a borrowed `message` pointer valid until `sink_clear`; coordinating use with concurrent clear is not specified. Do not assert pointer validity across a concurrent clear.
- No changes to sources, tests, builds, or global count/rollup were made.
