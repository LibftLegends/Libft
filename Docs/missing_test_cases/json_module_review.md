# JSON broader review

The broader source and registered-test review is complete for the 13 compiled files in the [JSon manifest](../../mk/modules/JSon.mk). The [document lifecycle](json_document_contract_followup.md), [lock](json_document_lock_followup.md), [ownership](json_document_ownership_cases.md), and [I/O](json_document_io_followup.md) inventories account for 149 previously accepted cases.

| Follow-up | Additional cases |
|---|---:|
| [Schema and migration](json_schema_broader_followup.md) | 24 |
| [Stream behavior](json_stream_broader_followup.md) | 20 |
| [DOM bridge and serializer](json_bridge_serializer_broader_followup.md) | 16 |
| [Free tree and locking](json_free_tree_atomic_cases.md) | 18 |
| [Free parser and writer](json_free_parser_writer_cases.md) | 14 |
| [Stream initialization and cleanup](json_stream_cleanup_cases.md) | 8 |

This pass adds **100 independently specified cases**, including **13 lifecycle cases**, and two existing-body corrections. The stream cases replace the grouped PAR-10 entry. JSON now has **249 accepted missing cases**, a net increase of **240** from the historical representation.

Implementation remains open for document lifecycle and backend error propagation, stream initialization cleanup, string escaping in the free writer, and ownership transfer status when an underlying insertion fails. The cases use valid data and scoped fault stages. PAR-17 retains remaining parser-allocation scope after the specified stages. PAR-18 and PAR-19 retain unresolved boundary and input-validation work. The native Windows fixtures and full test execution remain pending.
