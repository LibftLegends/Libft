# CSV broader review

[Reconciled 124 earlier checklist registrations](csv_reconciliation.md). The 42 earlier lifecycle cases remain separate.

The broader review is complete for the declarations and implementation in the [CSV build manifest](../../mk/modules/CSV.mk). The [initial lifecycle ledger](csv_document.md), [destructor diagnostic](csv_owner_broader_followup.md), and [ordinary format cases](csv_format_broader_followup.md) account for 90 previously accepted cases.

| Follow-up | Additional cases |
|---|---:|
| [Copy, move, parser and allocation cases](csv_allocation_and_copy_followup.md) | 25 |
| [Accessors and typed getters](csv_accessor_followup.md) | 26 |
| [Writer, sink and file paths](csv_io_failure_followup.md) | 11 |
| [Numeric range and diagnostic cases](csv_numeric_and_diagnostic_followup.md) | 14 |

This pass adds **76 independently specified cases**, including **17 lifecycle cases**. CSV now has **166 accepted missing cases**, a net increase of **158** from the historical representation. The existing named-field not-found diagnostic is already asserted. The previously grouped writer candidates remain split by selected branch.

The copy initializer reaches duplicate initialization of a live member vector and has a separate destroyed-source inconsistency. Signed conversion currently saturates silently when the value is outside its type. Double conversion currently publishes a parsed prefix before rejecting the field. The failure cases distinguish transient reader storage, field copies, row-offset allocation, row-length allocation, serialized output, and sink assignment. Confirm deterministic allocation points on native Windows during implementation. Decimal underflow policy and failures in later move-member stages remain contract or fixture work.

No source or test files were changed, and no builds or tests were run in this pass.
