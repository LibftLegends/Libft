# CSV regression batch

[Reconciled 124 earlier checklist registrations](csv_reconciliation.md). The 42 earlier lifecycle cases remain separate.

130 new registrations. Some strengthen cases already counted in the [module review](csv_module_review.md). The [previous 42 lifecycle checks](lifecycle_implementation_batch_2000.md#csv_document-42) remain in the runner.

| File | Count | Coverage |
|---|---:|---|
| [Accessor diagnostics](../../Test/Test/test_csv_accessor_diagnostics.cpp) | 15 | CSVA-01–10, CSVD-11–15 and CSVIO-05 |
| [Typed accessors](../../Test/Test/test_csv_typed_accessors.cpp) | 27 | CSVA-11–27 and CSVD-01–10 |
| [Document reuse](../../Test/Test/test_csv_document_reuse.cpp) | 28 | CSVG-040/042, default and repeated teardown, destructor diagnostics and storage, content and memory source replacement, failed setup and uninitialized move guards |
| [Copy transitions](../../Test/Test/test_csv_copy_transitions.cpp) | 9 | CSVL-31–33/35, CVC-01/02/07–09 |
| [Move transitions](../../Test/Test/test_csv_move_transitions.cpp) | 14 | Self-copy, self-move, rvalue and named move across destination states |
| [Format and I/O](../../Test/Test/test_csv_format_io.cpp) | 18 | CSVB-01–05, CSVL-17/18 and CSVIO-01/03/04/06/07/09–11 |
| [Allocation rollback](../../Test/Test/test_csv_allocation_rollback.cpp) | 19 | CSVL-21/36/37, CVC-03–06, CVP-01–10 and CSVIO-02/08 |

## Reproduced defects

The original numeric getters accepted overflow and published a parsed double before rejecting a bad suffix. Query and writer diagnostics could retain a stale value. Copying initialized member vectors twice, aborting during live copies or reuse after destroyed-source copies. Move did not publish the initialized destination state. The updated implementation initializes each copied member once, cleans up partial copies, marks successful moves live and saves the source diagnostic before replacing a destination.

The CMA backend treats null-buffer growth as allocation. The sink test fails the first actual reallocation of existing storage, checks pointer and bytes before retry, then verifies all controller slots were released. A zero request-size argument in the failure helper selects attempt and cleanup checks without assuming a direct malloc marker.

## Verification

197/197 passed in the MinGW C++17 focused Windows runner with all CSV tests and the CMA controller test. Current CSV, fixed-width parsing, string, CMA and runner objects were linked with the cached Windows archive for other dependencies. Decimal underflow and explicitly spelled non-finite inputs retain the existing conversion policy.
