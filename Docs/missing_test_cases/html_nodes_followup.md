# HTML free-function node construction and cleanup cases

[Tree and writer results](html_tree_batch.md) record 74 new verified cases and two strengthened tests. The original audit follows.

The [node implementation](../../Modules/HTML/html_node.cpp), [cleanup](../../Modules/HTML/html_cleanup.cpp), and [HTML test bodies](../../Test/Test/test_html.cpp) establish the cases below. Every row specifies a separate ordinary `FT_TEST`. Existing tests cover deep iterative cleanup, nested removals, and appending a child chain. The old plain-function create-node example has no registration.

## Exact allocation origin

The global [nothrow C++ allocation overload](../../Modules/CMA/cma_global_overloads.cpp) sends each node or attribute object request to CMA before the [string duplication](../../Modules/Advanced/advanced_strdup.cpp) requests. A tiny cap that blocks the object cannot reach its later string request. Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) to deny ordinary allocation one, two or three as given. Prepare valid short caller inputs before injection, check the attempt count and requested size, and compare live slots before ending the fixture. Retry through the same public name after resetting the failure.

| ID | Independent case | Expected outcome |
|---|---|---|
| HTML-ND-01 | Create node with null tag | Pass ordinary text and null tag. Require null and zero allocator attempts. |
| HTML-ND-02 | Create a node without text | Check its copied tag, null text, and empty attributes, children and next links. Free it and verify release. |
| HTML-ND-03 | Node tag duplication failure | Fail ordinary allocation two, the tag buffer of length plus one. Require null and release of the previously allocated node object. |
| HTML-ND-04 | Node text duplication failure | Fail ordinary allocation three, the text buffer of length plus one. Require null and release of both the tag and node allocations. |
| HTML-ND-05 | Free a populated attr-bearing tree | Build a root with text, a child and a sibling, with an attribute on each. Require exact release of object, tag/text and attribute allocations before the test controller ends. |
| HTML-ND-07 | Append linked chain at tail | Use a test-owned linked chain b→c and an existing list a. Require a→b→c, with cleanup through the single head. |
| HTML-ND-08 | Add child with null parent | Pass a caller-owned child through the null-parent guard. Require the child unchanged and still safe to free through its original owner. |
| HTML-ND-09 | Create node with copied tag and text | Use mutable short caller buffers, then change their bytes after creation. Require the node retains the original strings and allocated them independently. |
| HTML-ND-10 | Node object allocation failure | Fail ordinary allocation one at sizeof(html_node). Require null, one attempt, no string requests and no live allocation. |
| HTML-ND-11 | Add null child | Pass an existing parent and null child. Require the existing children and links unchanged. |
| HTML-ND-12 | Append through null head pointer | Pass a caller-owned chain and null head-slot pointer. Require the original chain unchanged and caller-owned. |
| HTML-ND-13 | Append null node | Pass a nonempty head slot and null new node. Require head and sibling links unchanged. |
| HTML-ND-14 | Append first node to empty list | Pass a valid empty head slot and a detached node. Require exact head identity and a usable singly owned list. |
| HTML-AT-01 | Create attribute with null key | Pass null key and a normal value. Require null and zero allocator attempts. |
| HTML-AT-02 | Create attribute with null value | Pass a normal key and null value. Require null and zero allocator attempts. |
| HTML-AT-03 | Attribute key duplication failure | Fail ordinary allocation two, the key buffer. Require null and release of the previously allocated attribute object. |
| HTML-AT-04 | Attribute value duplication failure | Fail ordinary allocation three, the value buffer. Require null and release of the key and attribute allocations. |
| HTML-AT-06 | Attribute object allocation failure | Fail ordinary allocation one at sizeof(html_attr). Require null, one attempt, no string requests and no live allocation. |
| HTML-AT-07 | Add attribute with null target | Pass a caller-owned attr and null target. Require unchanged attr, then attach it to a valid cleanup owner and free the tree. |
| HTML-AT-08 | Add null attribute | Pass a live node with a prior attribute and a null new attribute. Require the existing chain unchanged. |
| HTML-AT-09 | Remove attribute with null target | Call with null target and valid key. Require normal return and no allocations or frees. |
| HTML-AT-10 | Remove attribute with null key | Pass a populated node and null key. Require the original attribute and chain unchanged. |
| HTML-AT-11 | Remove absent attribute key | Pass a populated node and a different key. Require the original attribute and chain unchanged. |
| HTML-RM-01 | Remove matching top-level node by tag | Remove a top-level target with a child and surviving later sibling. Assert only the selected subtree is released and the head points to the surviving sibling. |
| HTML-RM-02 | Remove matching top-level node by attribute | Remove a top-level target with an exact owned attribute and later surviving sibling. Assert only the selected subtree is released and survivor identity is preserved. |
| HTML-RM-03 | Remove matching top-level node by text | Remove a top-level node carrying exact text. Assert its owned text and descendant allocations are released while the surviving sibling remains. |

## Existing-body checks

- **HTML-ND-06.** Add a live allocation check to `test_html_free_nodes_deep_tree` for the allocated nodes on its sibling chains. That body already executes the continuation from descendants into siblings.
- **HTML-AT-05.** Add immediate allocation-release evidence to `test_html_add_child_appends_chain_and_remove_attr_unlinks_first_match`. Check that removing an attribute frees the key, value and attribute object while preserving the later matching attribute. The current body checks unlinking.

**Count.** 26 additional ordinary cases and two existing-body corrections. The former provisional HTML-09 and HTML-10 rows are enumerated by the six constructor allocation cases above.

