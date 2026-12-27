# YAML broader review

[Reconciled 110 earlier checklist registrations](yaml_reconciliation.md). The 31 earlier lifecycle cases remain separate.

The broader source and registered-test review is complete for the six compiled files in the [YAML manifest](../../mk/modules/YAML.mk). The [initial lifecycle ledger](yaml_document.md) and [ownership follow-up](yaml_owner_broader_followup.md) account for 56 previously accepted cases.

| Follow-up | Additional cases |
|---|---:|
| [Value lock, lifecycle, and allocation handling](yaml_value_lock_and_allocation_followup.md) | 36 |
| [Reader and line helper behaviors](yaml_reader_broader_followup.md) | 3 |
| [Exact reader allocation and I/O checks](yaml_reader_atomic_failures.md) | 16 |
| [Writer and generic serializer](yaml_writer_broader_followup.md) | 14 |
| [DOM import/export and failure handling](yaml_dom_broader_followup.md) | 9 |
| [Native output and scalar round trips](yaml_writer_native_and_roundtrip_cases.md) | 7 |

This pass adds **85 independently specified cases**, including **13 lifecycle cases**, and four existing-body corrections. YAML now has **141 accepted missing cases**, a net increase of **135** over its historical representation. The broader parser allocation row retains unenumerated scope.

Implement initialization of the backend's output string, exact scoped reader and writer fault fixtures, and the supported-value round trips where the reader cannot reconstruct a value emitted by the writer. Confirm the subset's input validation, empty collection representation, and borrowing behavior before implementing assertions that depend on those contracts. No source or tests changed during the inventory pass. Native Windows runtime verification remains pending.
