# XML broader review

[Reconciled 95 earlier checklist registrations](xml_reconciliation.md). The 27 earlier lifecycle cases remain separate.

The broader source and registered-test review is complete for the four compiled files in the [XML manifest](../../mk/modules/XML.mk). The [document ledger](xml_document.md) and [ownership follow-up](xml_owner_broader_followup.md) account for 51 prior cases.

| Follow-up | Additional cases |
|---|---:|
| [Parser allocation and lifecycle checks](xml_allocation_and_lock_followup.md) | 29 |
| [Document and node lock failures](xml_operation_lock_followup.md) | 11 |
| [DOM bridge and serializer](xml_bridge_serializer_followup.md) | 13 |
| [Backend and file wrappers](xml_io_broader_followup.md) | 5 |
| [Parser and writer format](xml_format_followup.md) | 2 |
| [Output commit, native I/O, and diagnostics](xml_output_and_native_io_cases.md) | 11 |

This pass adds **71 independently specified missing behaviors**, including **11 lifecycle cases**. XML now has **122 accepted missing cases**, a net increase of **118** over the historical representation. The existing child-allocation fixture should be corrected to select its stated stage. Its cap currently denies root allocation, which is already covered by a separate test.

The parser currently replaces the root before successful parsing, the ordinary writer omits attributes and namespace declarations, and its node lock path can replace the original lock error with invalid state. The writer omission is asserted by an existing fixture. Review callers and settle those format and root-retention contracts before implementation. The scope of native failure fixtures is ordinary scoped allocation or system-call failure and exact cleanup verification. Tests and builds remain pending on native Windows.
