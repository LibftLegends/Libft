# Sink broader source and test review

[Verified Sink results and case index](sink_implementation_batch.md) cover the 13 planned Sink cases. Labels below reflect the original review.

The broader review is complete. Sink has 13 independently specified missing ordinary cases. The earlier [Sink inventory](sink.md) supplies the counted zero-length case. This follow-up adds 12. Sink has process-global storage and accepts raw byte spans, a numeric level and a plain result struct. It has no class lifecycle arguments.

The [Sink implementation](../../Modules/Sink/sink.cpp) owns native record allocations and a [PThread buffer](../../Modules/PThread/pt_buffer.hpp) of record pointers. The [registered bodies](../../Test/Test/test_sink.cpp) assert empty lookup, clear/reuse, ownership across successful growth, and concurrent append. The [counted API contract](../../Modules/Sink/README.md) promises an exact byte copy plus a terminator. That supports the embedded-NUL case with a byte comparison while the borrowed pointer is valid.

Add narrowly scoped test-build seams at the actual Sink record allocator, Sink index-buffer push and native mutex acquisition boundaries. A buffer allocation fault must target its specific `realloc`, not simply force an arbitrary write status. Confirm native attempts and release counts with a per-case observer, then remove injection before normal cleanup and retry. For the detachment case use a bounded fixture barrier and never read pointers to the records being freed.

| ID | Independent case | Exact outcome |
|---|---|---|
| SNK-BR-01 | Counted overload null message | Pass null with a small positive length. Require FT_ERR_INVALID_ARGUMENT and no record allocation. |
| SNK-BR-02 | Positive out-of-range index | Record one message. Query index one with a seeded output record, then assert FT_ERR_OUT_OF_RANGE and unchanged output. |
| SNK-BR-03 | Embedded NUL counted payload | Submit the three bytes a, NUL, b. Inspect exactly four bytes at the borrowed message while the record is live. Require all three input bytes and the extra terminator. |
| SNK-BR-04 | Record allocation failure | Deny the single sink-local malloc for sizeof(sink_record) plus payload plus terminator. Require FT_ERR_NO_MEMORY with unchanged count and earlier record identities. |
| SNK-BR-05 | First index allocation failure | Start with an empty sink, allow the record allocation and deny the subsequent first index buffer allocation. Require an empty sink, exactly one record release, and a successful retry. |
| SNK-BR-06 | Populated index growth failure | Fill the initial four-slot pointer buffer. Deny only its next realloc, require FT_ERR_NO_MEMORY, release of the detached candidate record, and unchanged count, bytes and pointers for existing records. |
| SNK-BR-07 | Record lock failure after allocation | Allow the candidate record allocation, then inject failure on the append lock. Require FT_ERR_INTERNAL, immediate candidate release and unchanged stored records. |
| SNK-BR-08 | Count lock failure | Seed a caller count and inject failure on the count lock. Require FT_ERR_INTERNAL and unchanged caller output. |
| SNK-BR-09 | Get lock failure | Seed a caller record and use a valid index. Inject failure on the lookup lock, then require FT_ERR_INTERNAL and unchanged output. |
| SNK-BR-10 | Clear lock failure | Populate the sink and inject failure before the clear lock acquires. Require no detach or frees, unchanged records, and successful subsequent clear. |
| SNK-BR-11 | Clear releases all owned blocks | Track each allocation for a small populated buffer. Clear, then require release of every record allocation and the detached pointer buffer exactly once. |
| SNK-BR-12 | Append after detachment during clear | Pause the clearing worker with a scoped observation after detachment and unlock but before freeing the detached records. Append from another thread and release the barrier. After both calls complete, require only the new record at index zero. |

SNK-BR-03 replaces historical MISSING SNK-O3. The provisional allocation-failure proposals now have exact record and index stages. The cumulative Sink delta is +12. Source changes and native verification remain pending.
