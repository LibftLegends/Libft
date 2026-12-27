# HTML document operation-lock cases

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document implementation](../../Modules/HTML/html_document.cpp) and [registered document tests](../../Test/Test/test_html_document_thread_safety.cpp) establish the initialized success and owner transitions. The current tests inject outer allocation failure for mutex setup. They do not inject the recursive lock error during an operation.

Use a populated I document and the existing recursive mutex override, scoped to one method call. For the final three cases use a real default destination and only the source mutex enabled, so the first effective mutex acquisition is the source. Pick a lock error distinct from `FT_ERR_INTERNAL`. Capture `get_error()` immediately after the failing call and verify the exact diagnostic per [AGENTS.md](../../AGENTS.md#_last_error-contract). The implementation currently returns fallback values without storing the diagnostic in several of these methods. Reset the override before querying unchanged state, verifying allocation paths or running a normal retry.

| ID | Public call | Independent outcome |
|---|---|---|
| HTML-DLK-01 | `create_node` | Pass a valid tag and text. Require null and zero tree-allocation attempts. |
| HTML-DLK-02 | `create_attr` | Pass valid key and value. Require null and zero attribute-allocation attempts. |
| HTML-DLK-03 | `add_attr` | Use a detached attribute and a node with an existing attribute. Require no link change and continued caller ownership of the new attribute. |
| HTML-DLK-04 | `remove_attr` | Select a present attribute. Require the exact old chain and continued ownership by the existing node. |
| HTML-DLK-05 | `add_child` | Use a detached child. Require no change to the parent chain and continued ownership by the caller. |
| HTML-DLK-06 | `append_node` | Use a detached root candidate. Require no change to the document root list and continued caller ownership. |
| HTML-DLK-07 | `write_to_file` | Use a valid temporary path with sentinel bytes. Require the exact returned lock error before opening or truncating the file. |
| HTML-DLK-08 | `write_to_string` | Use a populated root. Require null and zero writer-buffer allocation attempts. |
| HTML-DLK-09 | `remove_nodes_by_tag` | Select an existing tagged child. Require no change to the root and child links. |
| HTML-DLK-10 | `remove_nodes_by_attr` | Select an existing attribute match with valid key and value. Require the original list and attributes. |
| HTML-DLK-11 | `remove_nodes_by_text` | Select an existing node's exact text. Require the original tree and text ownership. |
| HTML-DLK-12 | `find_by_tag` | Use the tag of an existing node. Require null during injection and the exact prior node after reset. |
| HTML-DLK-13 | `find_by_attr` | Use a valid key and value that match a live node. Require null during injection and the exact prior node after reset. |
| HTML-DLK-14 | `find_by_text` | Use an exact existing text value. Require null during injection and the corresponding node after reset. |
| HTML-DLK-15 | `find_by_selector` | Use a matching selector. Require null during injection and the corresponding node after reset. |
| HTML-DLK-16 | `count_nodes_by_tag` | Count a tag known to be present. Require zero during injection and the original nonzero count after reset. |
| HTML-DLK-17 | `get_root` | Use a populated tree in state I. Require null during injection and unchanged root identity after reset. |
| HTML-DLK-18 | `clear` | Require previously owned root and descendants remain present with no frees while the lock fails. |
| HTML-DLK-19 | `initialize(const html_document &)` | Enable only the populated source mutex. Require the exact error, D destination with no owned tree, and the unchanged source. |
| HTML-DLK-20 | `initialize(html_document &&)` | Enable only the populated source mutex. Through the public rvalue initializer require the exact error, D destination and unchanged source. |
| HTML-DLK-21 | `move(html_document &)` | Enable only the populated source mutex. Require the exact injected error, D destination and unchanged source. The current implementation maps the error to FT_ERR_INTERNAL. |

Companion node and attribute fixtures must be live and singly owned. For an unsuccessful adoption keep the caller's cleanup active until a retried call succeeds. Test the normal D transition when a copy or move setup fails. An initialized destination releases its old tree before the source is locked, so the lock failure assertion should require an empty destination in that variant.

**Count.** 18 ordinary lock-path cases and three copy or move lifecycle lock cases.
