# JSON document ownership cases

[JSON document lifecycle draft registrations](json_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source and test review](json_owner_broader_followup.md) traces detached factories, borrowed queries, and node removal. These are the accepted new cases from that review. Use one or two ordinary nodes and verify cleanup via the CMA backend controller where ownership is the point of the assertion.

| ID | Independent test |
|---|---|
| JOWN-01 | Create a detached group tree using an initialized document, but leave the group out of the root list. Confirm the document root is empty, the finished detached tree is readable, and explicit detached-tree cleanup releases it. |
| JOWN-04 | Copy a document, destroy the source, then verify the copied names and values remain valid until destination cleanup. The existing copy body only checks independence while both owners are live. |
| JOWN-07a | Find a linked group by its name and require identity with the original live group pointer. |
| JOWN-07b | Find an item through the group and require identity with the original live item pointer. |
| JOWN-07c | Query the document root list and require identity with the first inserted group. |
| JOWN-08 | Remove one item from a two-item group. Require the targeted key to be absent and the unrelated item pointer and group identity to remain live. |
| JOWN-09 | Remove one group of a two-group document. Require the targeted group to be absent and the other group's existing item to remain readable. |
| JOWN-10 | Clear a populated document and insert a fresh tree. Require an empty root before rebuilding and normal lookup after, with the old tree's tracked allocations gone. |
| JOWN-11 | Resolve a stored value by pointer and verify it shares the item's current text storage. Update through the document and resolve again to verify the new value. Treat the previously borrowed text as expired. |

JOWN-02 supplies the controlled resource fixture for existing JDL-05. JOWN-05/06 map to the existing rvalue and named-move rows JDL-13/16. JOWN-12 maps to JOWN-08. The registered update fixture already verifies that a live item pointer remains valid during a value update. JOWN-03 can extend the existing copy-body checks to group names and key storage within the existing JDL-12 correction if the implementation changes that body.

Document transfer on successful insertion and the lifetime of borrowed pointers in the implementation phase. Keep ownership tests to valid, singly owned node trees.

**Count.** Nine ordinary cases.
