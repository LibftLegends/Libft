# XML regression implementation

[Reconciled 95 earlier checklist registrations](xml_reconciliation.md). The 27 earlier lifecycle cases remain separate.

Added 115 FT_TEST registrations and corrected the existing child-allocation case. The 27 existing lifecycle guards remain separate. The original review remains a historical inventory. Do not subtract these counts directly because several cases overlap or extend the ledger.

| New file in Test/Test | Cases | Coverage |
|---|---:|---|
| test_xml_serializer_boundaries.cpp | 16 | Empty DOM conversions, callback outcomes and source/sink errors |
| test_xml_document_reload.cpp | 18 | Prior root preservation, memory and file sources, whitespace, output reuse |
| test_xml_document_owner_transitions.cpp | 28 | Destruction, self operations, destination states and error lifetime |
| test_xml_document_lock_failures.cpp | 13 | Document and node mutex failures, copy, import and retry |
| test_xml_document_allocation_failures.cpp | 28 | Node, map, namespace, attribute, vector, clone and mutex allocations |
| test_xml_document_file_stages.cpp | 7 | File-size fallback, seek, tell, rewind, read, write and close |
| test_xml_document_output_ownership.cpp | 5 | Final output buffer, caller allocation and standalone node synchronization |

The MinGW Windows run of XML, CLI, CSV, selected file-read and recursive-mutex names passed 583/583. The XML stages include a successful allocation trace for calibration. A plain parsed node used seven allocations in this build. The second child test selects request 15, requires sizeof(xml_node), checks cleanup and retries. The test-specific mutex target leaves the unrelated attribute map and cleanup mutexes operational. Native file tests close real streams before simulating close failure.

The parser now commits a replacement only after complete input validation. The writer returns the original lock error. File length errors and mutex preparation errors retain their causes. The source lifecycle guard runs before the self no-op, and query, disable and destructor diagnostics follow the project contract.

The existing canonical writer still omits attributes and namespace declarations. An existing test explicitly requires that output, so this batch preserves that format. Native Windows MinGW is the only toolchain exercised. Allocation ordinals should be checked when container storage changes.
