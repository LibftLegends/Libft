# HTML broader source and test review

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

[Tree and writer results](html_tree_batch.md) record 74 new verified cases and two strengthened tests. The original audit follows.

The broader review is complete. HTML has 217 independently specified missing cases, including 86 lifecycle and 131 ordinary cases. Three existing bodies need strengthening. Implementation and native Windows verification are pending.

| Slice | Added cases | Lifecycle | Ordinary |
|---|---:|---:|---:|
| [Selectors and traversal](html_selector_followup.md) | 33 | 0 | 33 |
| [Document lifecycle and source states](html_lifecycle_followup.md) | 70 | 70 | 0 |
| [Document operation locks](html_document_lock_followup.md) | 21 | 3 | 18 |
| [Document clone allocation](html_document_clone_followup.md) | 9 | 9 | 0 |
| [Document operations and diagnostics](html_document_operations.md) | 39 | 0 | 39 |
| [Node and attribute ownership](html_nodes_followup.md) | 26 | 0 | 26 |
| [Writers](html_writer_followup.md) | 15 | 0 | 15 |
| **Broader review additions** | **213** | **82** | **131** |

The four earlier [diagnostic lifecycle cases](html.md) complete the total. The registered tests cover the existing outer mutex-object failure and the current file writer's short-write/stall paths. Legacy plain C++ examples with no test registration provide candidate fixtures. No historical MISSING parent was retired in this pass.

## Source corrections

- Validate the copy or move source's uninitialized state before returning early on a self-operation. The contract still permits explicitly destroyed sources for state propagation. The free-function node and attribute arguments are plain linked structures without class lifecycle state. [Lifecycle cases](html_lifecycle_followup.md)
- Reject optional mutex enable on destroyed documents and account for the source mutex when move makes its owner destroyed. The existing move body asserts a null root is readable after the move. Keep that evidence visible when reconciling the receiver policy. [Ownership cases](html_lifecycle_followup.md)
- Set exact per-operation diagnostics, including mutex errors and allocation failures. Use the existing fault hooks to distinguish the initial object allocation, copied strings, and later clone-frame growth. [Operation lock cases](html_document_lock_followup.md) and [clone allocation cases](html_document_clone_followup.md)

The writer's existing assertions encode literal attribute bytes. Escaping and null-tag handling still need a clear public contract before changing those expectations.
