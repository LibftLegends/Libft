# DataBuffer ownership, recovery and proxy cases

[CPP_class data records and proxies draft registrations](cpp_class_data_records_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer ownership draft registrations](cpp_class_data_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

Reviewed [DataBuffer implementation](../../Modules/CPP_class/cpp_class_data_buffer.cpp), [inline operators and proxy](../../Modules/CPP_class/class_data_buffer.hpp), [nested vector](../../Modules/Template/vector.hpp), [existing lifecycle bodies](../../Test/Test/test_cpp_class_data_buffer_lifecycle.cpp), [cross-prefix lifecycle cases](../../Test/Test/test_cpp_class_lifecycle_methods.cpp), and [record failure bodies](../../Test/Test/test_cpp_class_data_buffer_record_failures.cpp). Each case denotes one registration. U is default constructed, I is initialized and D follows checked explicit destruction. This follow-up adds cases beyond the accepted DB and CDB rows. Define DB-L18 and DB-L29 as the U receiver variants so the I and D variants below do not duplicate them.

Use actual initialized objects and bounded record values. Establish buffer identity, cursor and ownership before injecting a failure. Compare resource ownership through the existing test-only fields and CMA controller before tearing the controller down. For lock failures use the recursive mutex error override after initial setup and restore it before reading any state through operational methods. Observe operation diagnostics before queries that overwrite them.

## Lifecycle and ownership

| Case | Action | Expected outcome |
| --- | --- | --- |
| DBN-L01 | Fresh destruction exits normally | Construct a real U object in a scope and observe successful scope exit. This specifies prior provisional DB-L08. |
| DBN-L02 | Copy D source over D receiver | Returns success and preserves outer D with no active payload. Both were explicitly destroyed before the call. |
| DBN-L03 | Move D source over D receiver | Returns success and preserves both outer D states and leaves the receiver reusable. |
| DBN-L04 | Self-copy D | Success leaves outer state D and a subsequent plain initialize succeeds. |
| DBN-L05 | Self-move D | Success leaves outer state D and a subsequent plain initialize succeeds. |
| DBN-L06 | Self-copy U | Aborts at the source check before self handling. |
| DBN-L07 | Self-move U | Aborts at the source check before self handling. |
| DBN-L08 | Copy into I when source outer mutex lock fails | Populate receiver and source with different records. Inject at source owner lock after receiver destruction. Assert failure, destination D and prior destination storage released. Source remains usable unchanged. |
| DBN-L09 | Copy into D when source outer mutex lock fails | Use an explicitly destroyed receiver. Inject on the only actual outer lock in this call. Destination stays D and source remains unchanged. |
| DBN-L10 | Move into I when source outer mutex lock fails | Populate the receiver so the old owned storage must be destroyed first. Inject at the source's outer mutex and assert failed transfer and destination D with source ownership intact. |
| DBN-L11 | Move into D when source outer mutex lock fails | Use an explicitly destroyed receiver and enabled source safety. Verify failure and unchanged source storage and cursor. |
| DBN-L12 | Move into D when source vector mutex lock fails | Enable only the source vector's test-visible synchronization, leaving outer mutexes absent. Inject at the vector lock. Destination and its vector are D, source unchanged, and retry transfers normally. |
| DBN-L13 | Enable safety with outer mutex allocation denied | Use a cap that denies sizeof(pt_recursive_mutex) only while enabling. Assert exact CMA denial, FT_ERR_NO_MEMORY, absent pointer and successful retry. Resolves DB-T05. |
| DBN-L14 | Enable safety with nested native allocation denied | Arm the one-shot native recursive allocation flag. Confirm it was consumed after the outer allocation, the candidate was released, safety is still disabled and retry succeeds. Resolves DB-T06. |

## Proxy and record operations

| Case | Action | Expected outcome |
| --- | --- | --- |
| DBN-O01 | Default proxy error | A real default proxy reports FT_ERR_SUCCESS and has no buffer association. |
| DBN-O02 | Proxy copy from a valid buffer | Copy preserves the exact buffer association and error value. |
| DBN-O03 | Proxy move from an error result | Destination keeps the exact association and injected error. Source becomes unbound and clears its error. |
| DBN-O04 | Write using an unbound success proxy | Returns FT_ERR_INVALID_ARGUMENT without serializing the value. |
| DBN-O05 | Read using an unbound success proxy | Returns FT_ERR_INVALID_ARGUMENT and preserves the caller output. |
| DBN-O06 | Read chain skips after the first error | Provide an ordinary short nonnumeric record followed by a valid integer record. A failed integer extraction returns the same error through the following proxy read and preserves that output and cursor. After recovery the later valid record can still be read. |
| DBN-O07 | Successful write chain uses the same buffer | Write two small values with multi-call syntax through an intermediate proxy and read them back in order. |
| DBN-O08 | Successful read chain uses the same buffer | Read two preexisting integer records via the public proxy and verify exact values and end cursor. |
| DBN-O09 | Integer parse rejects a trailing character | Use an ordinary string record containing a decimal prefix followed by a letter. Expect FT_ERR_INVALID_ARGUMENT and preserve the cursor/output. Distinct from DB-R14's no-digit parse failure. |
| DBN-O10 | Integer parse accepts the minimum int32 value | Read exact decimal minimum and assert value and cursor advancement. |
| DBN-O11 | Integer parse accepts the maximum int32 value | Read exact decimal maximum and assert value and cursor advancement. |
| DBN-O12 | Header backing-storage allocation fails | Fill the inline vector exactly before starting a new record. Call the test-visible record writer with a valid payload and cap the next growth request. Verify the denied request precedes payload append, prior records/size remain and retry succeeds. Resolves DB-R06. |

## Source and fixture follow-up

[The teardown checklist](cpp_data_buffer_diagnostics_followup.md) accepts X03–X07 and replaces X01/X02 with receiver-specific tests for a coherent checked storage operation. [The record checklist](cpp_data_buffer_record_followup.md) accepts the bounded X08 test and the X09 allocation checkpoint under their original DB-R17/16 IDs.

| Pending case | Expected behavior when the failure can be targeted safely |
| --- | --- |
| DBN-X01 | Copy propagates failed source vector begin observation, discards staged storage, and preserves source ownership. |
| DBN-X02 | Copy propagates failed source vector size observation independently, discards staged storage, and preserves source ownership. |
| DBN-X03 | Copy from I into I reports the first destination cleanup failure, finishes allowed cleanup, and does not transfer from the source. |
| DBN-X04 | Copy from D into I separately reports destination cleanup failure while propagating the destroyed-source contract. |
| DBN-X05 | Move from I into I reports destination cleanup failure and preserves source ownership. |
| DBN-X06 | Move from D into I separately reports destination cleanup failure. |
| DBN-X07 | If explicit destroy encounters an owner cleanup error, it still attempts nested storage cleanup and returns the first reported error. |
| DBN-X08 | Propagate nested source error from custom stream extraction and restore the record cursor. DB-R17 already identifies the ignored result. |
| DBN-X09 | Fail the nested input stream setup after the record string itself is allocated successfully. Keep DB-R16 separate from earlier string allocation failure and require an independently proven stage. |

The implementation calls source vector begin and size within the append expression and does not check their individual statuses. Validate the copy result only after those access errors can be captured independently, or change the copy to use one coherent nested storage operation. If that combines the two observations, map X01/X02 to the resulting exact failure branch rather than duplicating a test. With valid starting states, the receiver's outer mutex is already absent before copy/move acquisition. DB-L19 and DB-L30's two actual outer acquisition sequence is unsupported. Plain vector initialize also has no allocation stage here. Destination cleanup errors require a safe release-failure seam with a defined ownership outcome.

## Existing evidence correction

The eleven U receiver accessor tests in [the cross-prefix abort file](../../Test/Test/test_cpp_class_uninitialized_abort_methods.cpp) use the raw-storage helper rather than constructing a real DataBuffer. They are already tracked by the [raw-storage fixture index](raw_storage_low_level_evidence_index.md). Treat them as existing evidence repairs and preserve their registrations. New abort fixtures should construct a real U receiver and route cleanup outside a Windows signal jump. DB-L26 remains the existing populated self-move improvement.

## Count

This ledger accounts for 26 individual missing cases (14 lifecycle and 12 ordinary). The follow-ups account for the subsequently accepted cases in the census.
