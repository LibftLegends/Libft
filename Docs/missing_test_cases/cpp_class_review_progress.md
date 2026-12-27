# CPP_class broader review progress

[CPP_class file owners draft registrations](cpp_class_file_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class stream mutexes draft registrations](cpp_class_stream_mutexes_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string transfers draft registrations](cpp_class_string_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer diagnostics draft registrations](cpp_class_data_diagnostics_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data records and proxies draft registrations](cpp_class_data_records_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer lifecycle and locks draft registrations](cpp_class_data_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class data buffer ownership draft registrations](cpp_class_data_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file stream copy draft registrations](cpp_class_stream_copy_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file output streams draft registrations](cpp_class_output_streams_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file operations draft registrations](cpp_class_file_operations_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class file lifecycle draft registrations](cpp_class_file_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string input streams draft registrations](cpp_class_string_input_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class descriptor input streams draft registrations](cpp_class_fd_input_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class base input streams draft registrations](cpp_class_input_streams_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string buffers draft registrations](cpp_class_string_buffers_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class number owners and queries draft registrations](cpp_class_number_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class number formatting and serialization draft registrations](cpp_class_number_formatting_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class number arithmetic draft registrations](cpp_class_number_arithmetic_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class number arithmetic locks draft registrations](cpp_class_number_arithmetic_locks_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class number proxies draft registrations](cpp_class_number_proxies_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class bitset draft registrations](cpp_class_bitset_followup_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string proxies draft registrations](cpp_class_string_proxies_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string ownership draft registrations](cpp_class_string_ownership_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string mutation results draft registrations](cpp_class_string_mutation_results_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string boundaries draft registrations](cpp_class_string_boundaries_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string accessors draft registrations](cpp_class_string_accessors_drafts.md) are awaiting compilation and execution. The original audit follows.

The broader source and registered-test review is complete for the 14 sources and 12 headers in the [build manifest](../../mk/modules/CPP_class.mk). The inventories document the accepted tests, existing fixture work, and unresolved implementation or contract decisions.

| Manifest family | Evidence and progress |
|---|---|
| `cpp_class_string_constructors.cpp`, `cpp_class_string_methods.cpp`, `class_string.hpp` | [Ownership and initialization](cpp_string_ownership_followup.md), [mutation guards](cpp_string_mutation_guards.md), [mutation outcomes](cpp_string_mutation_followup.md), [accessors](cpp_string_accessor_followup.md), [member proxy forwarding](cpp_string_proxy_forwarding_remaining.md), and [conversion and free forwarding](cpp_proxy_conversion_and_free_forwarding.md). |
| `cpp_class_nullptr.cpp`, `../Basic/class_nullptr.hpp` | [Conversion review](cpp_nullptr_followup.md). Both missing conversions already belong to Basic. Compile-time support cases also retain their existing accounting. |
| `cpp_class_bitset.cpp`, `bitset.hpp` | [Earlier bitset follow-up](cpp_bitset_followup.md) and [remaining operations](cpp_bitset_remaining.md). The latest pass adds 27 cases for other source/destination states, teardown, direct lock validation and each guarded operation's error path. |
| `cpp_class_big_number.cpp`, `cpp_class_big_number_serialization.cpp`, `class_big_number.hpp` | [Earlier review](cpp_big_number.md), [serialization](cpp_big_number_serialization_followup.md), [formatting](cpp_big_number_formatting_followup.md), [ownership](cpp_big_number_owner_followup.md), [public guards](cpp_big_number_public_guards.md), [arithmetic](cpp_big_number_arithmetic_followup.md), [arithmetic locks](cpp_big_number_arithmetic_locks.md), and [proxy conversion and free forwarding](cpp_proxy_conversion_and_free_forwarding.md). |
| `cpp_class_file.cpp`, `cpp_class_file_stream.cpp`, `class_file.hpp`, `class_file_stream.hpp` | [File ownership](file_owner.md), [file streams](cpp_file_streams.md) and [file copying](cpp_file_copy_data_buffer_followup.md). [Owner operations](cpp_file_method_followup.md) and [copy helper follow-up](cpp_file_stream_followup.md) specify ownership, formatter, short-write and release outcomes. |
| `cpp_class_data_buffer.cpp`, `class_data_buffer.hpp` | [DataBuffer](cpp_data_buffer.md), [ownership/recovery](cpp_data_buffer_ownership_recovery.md), [teardown and diagnostics](cpp_data_buffer_diagnostics_followup.md) and [record rollback](cpp_data_buffer_record_followup.md). The checked storage copy cases specify three receiver-specific failure outcomes. Arbitrary custom extractor rollback remains open. |
| `cpp_class_stringbuf.cpp`, `cpp_class_istream.cpp`, `cpp_class_fd_istream.cpp`, `cpp_class_istringstream.cpp`, `cpp_class_ofstream.cpp` and their five headers | [String-buffer I/O](cpp_stringbuf_io.md), [file-descriptor streams](cpp_fd_istream_lifecycle.md) and [stream lifecycle](cpp_stream_lifecycle_followup.md). The [base stream](cpp_istream_method_followup.md), [descriptor methods](cpp_fd_istream_method_followup.md), [output stream](cpp_ofstream_followup.md), [string input stream](cpp_istringstream_followup.md) and [string buffer methods](cpp_stringbuf_method_followup.md) add direct operation and ownership fixtures. |

The first pass added 148 cases, including 93 lifecycle, and five existing-body corrections. The file and stream pass adds **127 cases**, including **64 lifecycle**, and two existing-body corrections. The new cases are 38 file-owner, nine copy-helper, 11 base-stream, five descriptor-stream, 24 output-stream, 23 string-input-stream and 17 string-buffer cases.

The DataBuffer and Big Number pass adds **22 cases**, including **12 lifecycle**, and one existing-body correction. Four proposed record registrations match existing IDs. Two prior allocation assertions now distinguish workspace allocation, output-buffer allocation and result-object allocation.

The arithmetic and guard pass adds **137 cases**, including **93 lifecycle**, and five existing-body corrections. The 12 reconciled Big Number guard rows keep prior accounting.

The final broader review pass adds **63 cases**, including **three lifecycle**, for **714 accepted CPP_class cases**. The module has known source and contract work before implementation and native Windows verification:

| Follow-up | Current evidence and implementation boundary |
|---|---|
| Inactive assignment receivers | The general lifecycle rule requires explicit initialization. Big Number README explicitly describes implicit initialization by assignment and existing callers use it. String has similar implementation behavior across assignment overloads. Reconcile the public behavior and caller migration before freezing a guard or error oracle for these rows. [Big Number](cpp_big_number.md) [String](cpp_string_lifecycle.md) |
| Error state | String stores a per-object diagnostic where the general rule describes class TLS. Decide the migration and copy/move publication ordering before adding source-diagnostic tests held in the lifecycle ledger. DataBuffer's per-operation result is separate from its class TLS status and its accepted cases specify both. [String diagnostics](cpp_string_lifecycle.md) [DataBuffer diagnostics](cpp_data_buffer_diagnostics_followup.md) |
| Lock teardown and failed release | Big Number and bitset document retained owners after busy teardown where the general lifecycle language requires continued cleanup. Retain the distinction between busy native ownership and a post-release error report. Arithmetic and stream unlock-return behavior also needs a release-error policy before any test freezes it. [Big Number](cpp_big_number.md) [Bitset](cpp_bitset_remaining.md) [Arithmetic locks](cpp_big_number_arithmetic_locks.md) |
| Record rollback and publication | DataBuffer now has separately specified nested setup, extractor status and checked source copy outcomes. Rollback of a custom extraction after the extractor mutates output, and a fallible preserving `ft_string` publication, still need explicit semantics. [Record rollback](cpp_data_buffer_record_followup.md) |
| Windows fixture reliability | Repair existing raw-storage and callback-local guard fixtures through the native abort harness. Add scoped allocation and mutex injection and monitor actual ownership before controller cleanup. [Abort fixtures](test_abort_helper_windows_reliability.md) |
