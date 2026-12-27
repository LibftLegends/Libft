# HTML selectors and traversal cases

[Tree and writer results](html_tree_batch.md) record 74 new verified cases and two strengthened tests. The original audit follows.

These independently runnable cases target [HTML search](../../Modules/HTML/html_search.cpp) and the [documented free-function API](../../Modules/HTML/README.md). The [existing HTML tests](../../Test/Test/test_html.cpp) already register bracketed presence, quoted values, exact nonmatches and missing closing bracket under an allocation cap. Several old search examples are plain C++ functions. They have no `FT_TEST` registration or call sites in the repository. The direct registered cases below cover the missing behaviors at those public entry points.

Use normally allocated trees with a single owner and bounded depth. Compare pointer identity for each successful search. The tag and attribute APIs use exact string comparison, and traversal visits the current node, descendants and then siblings.

| ID | Independent case | Expected outcome |
|---|---|---|
| HTML-SL-01 | Direct tag lookup | Find a matching child under a differently named parent. |
| HTML-SL-02 | Tag lookup document order | Place a matching descendant of the first sibling before a later matching sibling. Assert the descendant identity. |
| HTML-SL-03 | Tag lookup case comparison | Use a normal lowercase tag and search with a different case. Assert null under the current exact comparison. |
| HTML-SL-04 | Tag lookup null name | Pass a populated tree and a null name. Assert null. |
| HTML-SL-05 | Tag lookup null tree | Pass a null tree and a normal name. Assert null. |
| HTML-SL-06 | Direct attribute value | Find a nested node with an exact id value. |
| HTML-SL-07 | Direct attribute presence | Pass a null value and valid key. Assert identity of the first node with that key. |
| HTML-SL-08 | Direct attribute mismatch | Seed the key with a different value. Assert null for the requested value. |
| HTML-SL-09 | Direct attribute null key | Pass a populated tree, null key and valid value. Assert null. |
| HTML-SL-10 | Direct attribute null tree | Pass a null tree, valid key and valid value. Assert null. |
| HTML-SL-11 | Direct exact text lookup | Place the text on a nested node and assert exact identity. |
| HTML-SL-12 | Direct text only partially matches | Search for a proper prefix of a stored text string. Assert null. |
| HTML-SL-13 | Direct text null search | Pass a populated tree and null text. Assert null. |
| HTML-SL-14 | Direct text null tree | Pass a null tree and valid text. Assert null. |
| HTML-SL-15 | Count tag across ancestors and siblings | Put the same tag on a root, a child and a later sibling, with one different tag between. Assert count three. |
| HTML-SL-16 | Count tag no matches | Count a different valid tag in a populated tree. Assert zero. |
| HTML-SL-17 | Count tag null name | Pass a null tag with a populated tree. Assert zero. |
| HTML-SL-18 | Count tag null tree | Pass a null tree and valid tag. Assert zero. |
| HTML-SL-19 | Tag through html_query_selector | Find a child by its tag through the direct query entry point. |
| HTML-SL-20 | ID through html_query_selector | Find an exact id with a # selector through the direct query entry point. |
| HTML-SL-21 | Class through html_query_selector | Find an exact class with a dot selector through the direct query entry point. |
| HTML-SL-22 | Null html_query_selector selector | Pass null with a populated tree. Assert null. |
| HTML-SL-23 | Empty html_query_selector selector | Pass an empty string on a tree with ordinary nonempty tag names. Assert null. |
| HTML-SL-24 | Tag through html_find_by_selector | Find a child by its tag through the attribute-capable entry point. |
| HTML-SL-25 | ID through html_find_by_selector | Find an exact id with a # selector through the attribute-capable entry point. |
| HTML-SL-26 | Class through html_find_by_selector | Find an exact class with a dot selector through the attribute-capable entry point. |
| HTML-SL-27 | Null html_find_by_selector selector | Pass null with a populated tree. Assert null. |
| HTML-SL-28 | Empty html_find_by_selector selector | Pass an empty string on a tree with ordinary nonempty tag names. Assert null. |
| HTML-SL-29 | Attribute selector with null tree | Pass a null tree and a normal bracketed attribute selector. Assert null. |
| HTML-SL-30 | Unquoted attribute value match | Use a normal attribute and selector with an unquoted exact value. Assert identity of the matching node. |
| HTML-SL-31 | Empty quoted attribute value match | Store the empty string as an attribute value and select it using matching double quotes. Assert identity of the matching node. |
| HTML-SL-32 | Attribute selector document order | Give the same attribute value to a descendant of the first sibling and to the next top-level node. Assert identity of the former. |
| HTML-SL-33 | Quoted value containing an ordinary equals sign | Store label a=b and select it with matching quotes. Assert an exact match including the equals sign. |

The old grouped HTML-13 proposal now has specific null, empty and ordinary bracket cases. Compound selectors and whitespace normalization need an explicit grammar decision before defining their behavior, since the current API documents a single tag, ID, class or attribute selector. Do not equate exact class strings with CSS token-list matching.

**Count.** 33 additional ordinary cases. Runtime verification is pending.
