# HTML document operation and diagnostic cases

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

These initialized-receiver cases exercise [public document methods](../../Modules/HTML/html_document.cpp) independently of direct free-function behavior and operation-lock faults. The [registered document tests](../../Test/Test/test_html_document_thread_safety.cpp) already establish successful node creation, appending, and root use in copy/move fixtures. The remaining operations below lack direct assertions for the listed inputs or diagnostic outcomes.

Use initialized documents, bounded singly owned fixtures and an independent FT_TEST per row. Call `get_error()` immediately after the selected operation, before any readback updates it. Seed a stale error through the test-visible setter where the case checks clearing on success. The error-handling rule comes from [AGENTS.md](../../AGENTS.md#_last_error-contract). Where the current pointer or void API returns a fallback for invalid input, the expected diagnostic correction uses `FT_ERR_INVALID_ARGUMENT`. For controlled allocation failure use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) and record the request before verifying cleanup.

| ID | Public method | Independent outcome |
|---|---|---|
| HTML-DO-01 | `create_node()` | Pass a null tag with valid text. Require null, no allocation and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-02 | `create_attr()` | Pass a null key with valid value. Require null, no allocation and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-03 | `create_attr()` | Pass a valid key with null value. Require null, no allocation and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-04 | `add_attr()` | Use a null target and a detached attribute. Require retained caller ownership and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-05 | `add_attr()` | Pass a null attribute to a live node. Require no link change and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-06 | `remove_attr()` | Use a null target and ordinary key. Require FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-07 | `remove_attr()` | Use a null key with a live node. Require unchanged attributes and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-08 | `add_child()` | Pass a null parent and a detached child. Require retained caller ownership and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-09 | `add_child()` | Pass a null child to an existing parent. Require unchanged descendants and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-10 | `append_node()` | Pass null to a populated document. Require unchanged root and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-11 | `write_to_file()` | Use a null path with a populated document. Require FT_ERR_INVALID_ARGUMENT before open and matching diagnostic. |
| HTML-DO-12 | `remove_nodes_by_tag()` | Pass a null tag. Require preserved tree and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-13 | `remove_nodes_by_attr()` | Pass null key and valid value. Require preserved tree and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-14 | `remove_nodes_by_attr()` | Pass valid key and null value. Require preserved tree and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-15 | `remove_nodes_by_text()` | Pass a null text argument. Require preserved tree and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-16 | `find_by_tag()` | Pass a null tag. Require null result and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-17 | `find_by_attr()` | Pass null key and valid value. Require null result and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-18 | `find_by_attr()` | Pass valid key and a null value. The wrapper currently rejects this combination. Require null and FT_ERR_INVALID_ARGUMENT for that branch. |
| HTML-DO-19 | `find_by_text()` | Pass a null text argument. Require null result and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-20 | `find_by_selector()` | Pass a null selector. Require null result and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-21 | `count_nodes_by_tag()` | Pass a null tag. Require zero and FT_ERR_INVALID_ARGUMENT. |
| HTML-DO-22 | `create_node()` | Fail the final text allocation for a valid tag/text leaf. Require null, zero residual owned allocation and FT_ERR_NO_MEMORY on the document. |
| HTML-DO-23 | `create_attr()` | Fail the final value allocation for a valid attribute. Require null, zero residual owned allocation and FT_ERR_NO_MEMORY on the document. |
| HTML-DO-24 | `write_to_string()` | With a populated document, deny the first 64-byte builder allocation. Require null, preserved document and FT_ERR_NO_MEMORY. |
| HTML-DO-25 | `write_to_file()` | Use an ordinary output path and populated document. Require exact successful bytes and success diagnostic after seeding a stale error. |
| HTML-DO-26 | `write_to_string()` | Use a populated document. Require exact output bytes and success diagnostic after seeding a stale error. Free the returned buffer. |
| HTML-DO-27 | `clear()` | Use an owned root with descendants and attributes. Require null root and release of the complete tree before the I receiver is reused. |
| HTML-DO-28 | `find_by_tag()` | Find a live matching node by tag and record success diagnostic. |
| HTML-DO-29 | `find_by_attr()` | Find a live matching node by exact key/value and record success diagnostic. |
| HTML-DO-30 | `find_by_text()` | Find a live matching node by text and record success diagnostic. |
| HTML-DO-31 | `find_by_selector()` | Find a live matching node with a single selector and record success diagnostic. |
| HTML-DO-32 | `count_nodes_by_tag()` | Verify the wrapper returns the full nested count and records success diagnostic. |
| HTML-DO-33 | `get_root()` | Verify borrowed identity and a success diagnostic from an initialized populated document. |
| HTML-DO-34 | `add_attr()` | Attach a detached attribute to an owned node. Verify identity, take ownership once, and record success diagnostic. |
| HTML-DO-35 | `remove_attr()` | Remove a present attribute from an owned node. Verify immediate release and success diagnostic. |
| HTML-DO-36 | `add_child()` | Attach a detached child to a live parent. Verify identity and success diagnostic before clearing the document. |
| HTML-DO-37 | `remove_nodes_by_tag()` | Remove a selected root-level node with a surviving sibling. Verify ownership release and success diagnostic. |
| HTML-DO-38 | `remove_nodes_by_attr()` | Remove the exact key/value match with a surviving sibling. Verify ownership release and success diagnostic. |
| HTML-DO-39 | `remove_nodes_by_text()` | Remove the exact text match with a surviving sibling. Verify ownership release and success diagnostic. |

**Count.** 39 ordinary cases. Runtime verification is pending.
