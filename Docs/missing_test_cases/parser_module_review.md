# Parser broader source and test review

The broader review is complete. Parser has 414 independent missing cases, including 291 lifecycle and 123 ordinary cases. Four existing test bodies need strengthening. Implementation and native Windows verification are pending.

| Slice | New cases | Lifecycle | Ordinary |
|---|---:|---:|---:|
| [Node and document public lifecycle](parser_dom_guard_broader_followup.md) | 75 | 75 | 0 |
| [Node and document operation locks](parser_dom_lock_broader_followup.md) | 19 | 0 | 19 |
| [Path and node behavior](parser_path_node_cases.md) | 20 | 0 | 20 |
| [Schema and report lifecycle and direct records](parser_schema_lifecycle_atomic_cases.md) | 19 | 14 | 5 |
| [Schema and report method guards and faults](parser_schema_method_cases.md) | 52 | 40 | 12 |
| [Schema validation branches](parser_schema_report_broader_followup.md) | 2 | 0 | 2 |
| [Local backends and base owners](parser_local_backends_broader_followup.md) | 53 | 48 | 5 |
| [HTTP backends with the fixture transport](parser_http_backend_broader_followup.md) | 40 | 26 | 14 |
| [Local I/O and assignment fault paths](parser_io_fault_cases.md) | 25 | 0 | 25 |
| [Lifecycle-class arguments](parser_argument_lifecycle_cases.md) | 43 | 43 | 0 |
| **Broader review and argument additions** | **348** | **246** | **102** |

The earlier [public API audit](parser_module.md), [owner and state follow-up](parser_followup.md), [allocation and I/O cases](parser_allocation_and_io_cases.md), and [initial DOM ownership cases](parser_dom_owner_broader_followup.md) account for the other 66 accepted cases. Six historical grouped parents were already retired. The cumulative Parser delta is +408.

## Corrections to verify

- Enforce each schema and report method's receiver-state contract at the public entry point. The affected methods currently check only the uninitialized state. The error getters have a separate contract and remain valid on a destroyed receiver. [Schema and report method cases](parser_schema_method_cases.md)
- Roll back the copied path if direct initialization of a validation error record fails while copying its message. Assert release before the destination record leaves scope. [Record fault cases](parser_schema_method_cases.md)
- Preserve an existing counted attribute value when backing-buffer allocation fails. Assert the exact allocation attempt and both attribute vectors after failure, then run a normal retry. [Assignment fault case](parser_io_fault_cases.md)
- Add a test-build seam for local seek, read and close failures. Verify actual progress and cleanup before comparing error status and saved output. [Local I/O cases](parser_io_fault_cases.md)

The historical PAR-88–90 rows retain unresolved allocation sweep, transfer boundary and size/depth scope. This review records bounded tests for the individual Parser paths that were verified. The format-specific JSON, XML and YAML bridge cases are tracked in their owning modules.
