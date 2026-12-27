# JSON tree cleanup and lock cases

[JSON tree helpers and free I/O draft registrations](json_tree_drafts.md) are awaiting compilation and execution. The original audit follows.

The [source and test review](json_free_tree_followup.md) inventories the free tree API and mutex helpers. These rows are the accepted case count. Track exact owned CMA allocations rather than comparing process-wide totals across unrelated work. For a failed nested native mutex allocation, require the one-shot failure to be consumed and verify the tracked outer object is removed before ending the controller.

| ID | Independent test |
|---|---|
| JFT-01 | Free a two-item chain and verify both item nodes, text buffers, and native mutex allocations are released. Exercise ordinary item-list ownership without freeing another tree. |
| JFT-02 | Free a two-group tree with one item per group and verify group and item cleanup through the nested free entry point. |
| JFT-03a | Call the item free helper with a null list, with no resources in scope, and verify an ordinary no-op. |
| JFT-03b | Call the group free helper with a null list and verify the separate no-op. |
| JTS-01 | Disable the mutex of a constructed group, then deny the nested native allocation during re-enable. Verify no published mutex and a successful retry. |
| JTS-02 | Deny the nested native mutex allocation of a constructed item during re-enable. |
| JTS-03a | Deny the nested native mutex allocation when enabling a valid schema. |
| JTS-03b | Deny the nested native mutex allocation when enabling one valid schema field. |
| JTS-04 | In an isolated fixture process, deny the global group-list mutex's native allocation. Require no publication, a no-op manual lock/unlock, then a successful enable/disable. |
| JTS-05a | Call `json_group_lock` on an ordinary group with its mutex disabled. Require the exact invalid-state status. |
| JTS-05b | Call `json_item_lock` on an ordinary item with its mutex disabled. Require the exact invalid-state status. |
| JTS-06a | Deny the outer allocation when creating a group mutex after setup. Require exact allocation error and intact group ownership. |
| JTS-06b | Deny the outer allocation when creating an item mutex after setup. |
| JTS-06c | Deny the outer allocation when creating a schema mutex after setup. |
| JTS-06d | Deny the outer allocation when creating a schema-field mutex after setup. |
| JTS-06e | Deny the outer allocation when enabling the global group-list mutex in an isolated process. |
| JTS-07 | Fail a linked group's recursive lock while `json_document::add_item` attempts to link a detached ordinary item. Keep the document's own optional lock disabled. Require no link, unchanged caller ownership, propagated status, and a normal retry after restoring the hook. The wrapper currently reports success after its void helper returns without inserting. |
| JTS-08 | With the global group-list mutex enabled and document safety disabled, fail the group-list lock during `json_document::append_group`. Require the detached group to remain caller-owned, old root unchanged, and the same error to reach the document diagnostic. |

Use the [recursive mutex's native initialization seam](../../Modules/PThread/pthread_recursive_mutex.cpp) for the nested cases, and the [CMA allocation controller](../../Test/Test/test_cma_failure_injection.hpp) for the outer cases. A returned allocation error alone cannot prove which stage failed. Clear lock or allocation overrides before normal teardown. Avoid double-cleanup assertions based on repeated frees of the same memory; the source commit status is the ownership oracle.

**Count.** Eighteen ordinary resource and status cases for the C node/mutex helper family. The document receiver's lifecycle and first-lock tests retain their separate status.
