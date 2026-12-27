# HTML document clone allocation cases

[HTML documents draft registrations](html_document_drafts.md) are awaiting compilation and execution. The original audit follows.

The [document clone](../../Modules/HTML/html_document.cpp) and [node constructors](../../Modules/HTML/html_node.cpp) allocate each node and its owned strings in order. The [vector](../../Modules/Template/vector.hpp) holds eight inline deferred sibling frames. The current [deep-copy test](../../Test/Test/test_html_document_thread_safety.cpp) checks cleanup after the first frame allocation is denied by a size cap. It does not independently select the node, attribute, or later vector requests.

Use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) on an otherwise idle test. Allocate the source tree before enabling failure. Confirm each exact ordinal and request size, then check no live clone allocations remain before ending the fixture. The failed destination must be D with no root, the exact error must be `FT_ERR_NO_MEMORY`, and the source tree must remain unchanged. After recording failure, reset the hook and verify the same destination can be initialized with an independent copy. Use real owned nodes and short ordinary names.

| ID | Stage in copy initialization | Exact failure origin |
|---|---|---|
| HTML-DC-01 | Root object | Fail ordinary allocation one at sizeof(html_node) before any fields are duplicated. |
| HTML-DC-02 | Root tag | Fail ordinary allocation two at the tag byte count plus NUL. The root object has been allocated. |
| HTML-DC-03 | Root text | Fail ordinary allocation three at the text byte count plus NUL. The root object and tag must be released. |
| HTML-DC-04 | Root attribute object | Give the root nonempty tag and text and one attribute. Fail ordinary allocation four at sizeof(html_attr). The cloned root is already linked. |
| HTML-DC-05 | Root attribute key | With the same populated root, fail ordinary allocation five at the key byte count plus NUL. Both the temporary attr object and linked partial clone must be released. |
| HTML-DC-06 | Root attribute value | Fail ordinary allocation six at the value byte count plus NUL. The attribute key must be released along with the attr object and partial clone. |
| HTML-DC-07 | Child object after a populated root | Use a root with six successful constructor and attribute requests as above, one child, and no deferred sibling. Fail ordinary allocation seven at the first child object and require release of the complete cloned root. |
| HTML-DC-08 | Deferred sibling object | Use an owned root with a nonempty tag, a child with a nonempty tag, and a root sibling. Omit text and attributes. One inline deferred-sibling frame is pushed. Fail ordinary allocation five at the resumed sibling object after both root and child were cloned. |
| HTML-DC-09 | Second deferred-sibling vector growth | Use a bounded ordinary tree with a deferred sibling at each of 17 successive ancestor levels. Observe the 8→16 frame allocation succeed and deny only the 16→32 frame allocation. Verify release of the original heap vector and the entire partial cloned tree. |

**HTML-DC-S01.** Strengthen the existing first-growth test with the precise rejected frame-vector request and a direct no-live-clone-allocation check. Keep its actual successful deep copy and sibling traversal assertions. This is one existing-body correction.

**Count.** Nine copy-initialization lifecycle cases and one existing-body correction. Each row asserts failed ownership through the document initializer, while the free-function allocation cases assert cleanup before an individual node or attribute returns.
