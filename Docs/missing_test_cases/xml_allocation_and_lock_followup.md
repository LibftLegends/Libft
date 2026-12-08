# XML exact allocation failures and lifecycle checks

The [implementation](../../Modules/XML/xml_document.cpp), [node mutex helpers](../../Modules/XML/xml_node_thread_safety.cpp), and [registered parser tests](../../Test/Test/test_xml.cpp) show the allocation and ownership order. Use only bounded valid XML. A selected fault must be evidenced by the recorded request or exact operation stage, the returned error, and the cleanup state.

## Parsing and cloning stages

| ID | Independent test |
|---|---|
| XAF-01 | Deny the root attribute-map storage allocation after construction of the root node has succeeded. Require allocation error, no published root, and release of the root storage. |
| XAF-02 | Deny the root's copied full name after its containers initialize. Verify container and node cleanup. |
| XAF-03 | Use a qualified root with a real namespace binding. Deny only its prefix copy after the full name is copied, then verify both node and name cleanup. |
| XAF-04 | Deny copying the local name of an otherwise valid unqualified root after the full name is copied. |
| XAF-05 | Deny the outer allocation for the root's optional node mutex after name and attribute-map initialization. Require exact allocation status and full cleanup. The parser currently maps the helper failure to invalid state. |
| XAF-06 | Deny native backing allocation within the selected node mutex helper. Enable native failure at the node-mutex call boundary after the attribute-map mutex has been created. Require the no-memory status and complete cleanup. |
| XAF-07 | Deny duplication of an ordinary attribute name after root setup completes. |
| XAF-08 | Deny duplication of the corresponding attribute value and verify the previously allocated key is freed. |
| XAF-09 | Deny allocation of a namespace binding entry after the attribute key and value are allocated. Verify both temporaries and the partial node are cleaned up. |
| XAF-10 | Deny the binding's prefix string duplication after its entry is allocated. |
| XAF-11 | Deny the binding's URI duplication after its prefix is allocated. Verify both are cleaned up. |
| XAF-12 | Deny attribute-map insertion growth after a node has parsed both operands of a later attribute. Use a valid small multi-attribute node and prove that the injection reaches map insertion rather than the string duplication. |
| XAF-13 | Deny only the second child node's allocation after the first child is linked. Verify the parent and first child are released. Use the existing child-allocation test as the registration to correct, and retain the root-failure assertion in the separate root test. |
| XAF-14 | Load a root with nine small children. Allow the ninth child to be built, then deny growth of the parent's child vector. Require cleanup of the newly built child, earlier children and parent. |
| XAF-15 | Deny copying text after an ordinary text-only node's opening tag has been parsed. Require no-memory and no retained live allocations. |
| XAF-16 | Clone a node with a single ordinary attribute and deny key cloning. Require destroyed destination and readable, unchanged source. |
| XAF-17 | Clone the same input but deny value cloning after the key allocation succeeds. Verify the copied key and partial tree are freed. |
| XAF-18 | Clone a source with more children than the destination inline vector capacity. Deny only its child-vector reserve after copying the parent names. Require destroyed destination and clean retry. |

Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) around the operation after preparing all input. When two requests have the same size, identify the call ordinal with a successful-control trace, or instrument only that allocation call. The existing `test_xml_propagates_child_allocation_failure` cap of 16 rejects the root object's allocation before a child is parsed. The registration should verify an allocation failure after one built child. The separate cap-1 load test covers initial root allocation only. For XAF-06, a first-native-allocation override armed at the start of the parse selects the attribute map's mutex instead of the node mutex. No retry or release assertion should be credited before the selected stage is confirmed.

## Lifecycle and lock cases

| ID | Independent test |
|---|---|
| XLC-01 | Destroy a separate initialized XML document by leaving scope. Seed the calling thread's XML diagnostic after both documents initialize, then require the original diagnostic to survive the peer destructor. The destructor currently calls `destroy()` without restoring it. |
| XLC-02 | Copy-initialize a fresh destination from a synchronized source and inject the first source mutex acquisition error. Require exact error, destroyed destination, and source intact. |
| XLC-03 | Copy the same source while denying destination document-mutex initialization after the new root is built. Use the document-mutex initialization stage after node clone allocations, verify release of all staged ownership, and retry. |
| XLC-04 | Deny the outer allocation in document safety enable. Require no published mutex and retained root. |
| XLC-05 | Deny nested native backing allocation in document safety enable. Require temporary outer allocation cleanup before valid retry. |
| XLC-06 | Deny outer allocation while enabling a standalone node mutex. |
| XLC-07 | Deny nested native backing allocation while enabling a standalone node mutex. |
| XLC-08 | Copy-initialize an uninitialized document from itself. The uninitialized-source guard must precede the self-copy no-op. Use a real child-process fixture. |
| XLC-09 | Rvalue-initialize an uninitialized document from itself and require the uninitialized-source guard. |
| XLC-10 | Call named self-move on an uninitialized document and require the uninitialized-source guard. |
| XLC-11 | Inject node lock failure on an initialized parsed root with a real mutex. Require the exact status and `lock_acquired == FT_FALSE`, then clear the hook and verify the node can be locked and unlocked. |

XLC-08–10 follow the source-before-self ordering in the [Libft lifecycle rules](../../AGENTS.md). Use the [native child fixture](errno_diagnostic_cases.md) to verify source state and method context. XLC-02 and XLC-03 exercise two different stages of copy cleanup. The existing long-child-text copy test targets a different allocation.

**Count.** 29 new or corrected stage specifications in the two tables. Ten are lifecycle cases. XAF-13 requires replacing the existing misleading child-failure fixture; count its exact stage once among the 29 cases.
