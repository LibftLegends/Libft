# Parser DOM path and node behavior cases

[Parser DOM operations draft registrations](parser_dom_drafts.md) are awaiting compilation and execution. The original audit follows.

[DOM path traversal](../../Modules/Parser/parser_dom_find_path.cpp), [node methods](../../Modules/Parser/parser_dom_node.cpp) and [root replacement](../../Modules/Parser/parser_dom_document.cpp) establish the outcomes below. Coverage was checked in the [DOM test bodies](../../Test/Test/test_parser_dom.cpp) and [YAML DOM tests](../../Test/Test/test_yaml.cpp). Each row is an independent ordinary test using initialized related objects and singly owned children.

| ID | Case | Evidence and expected outcome |
|---|---|---|
| PDOM-PN-01 | Two-segment traversal | Build root → child → leaf. Query `child/leaf` and assert success and exact leaf identity. |
| PDOM-PN-02 | Missing second segment | Use the same valid tree. Query `child/missing` with a preseeded output and assert `FT_ERR_NOT_FOUND` and a cleared output. |
| PDOM-PN-03 | Null root | Pass a valid path and preseeded output with a null root. Assert `FT_ERR_INVALID_ARGUMENT` and unchanged output because the argument check precedes the reset. |
| PDOM-PN-04 | Null output pointer | Pass a valid root and path with a null output pointer. Assert `FT_ERR_INVALID_ARGUMENT`. |
| PDOM-PN-05 | Explicit slice match | Pass the first five bytes of `child-extra` with children named `child` and `childish`. Assert identity of `child`. |
| PDOM-PN-06 | Explicit slice prefix miss | Pass length four with children `child` and `childish`. Assert null. |
| PDOM-PN-07 | String lookup exact match | Use initialized `ft_string` with `child` and children `childish` followed by `child`. Assert identity of the second child. |
| PDOM-PN-08 | String lookup miss | Use initialized `ft_string` containing only a proper prefix of a stored child name. Assert null. |
| PDOM-PN-09 | Type setter round trip | Set a non-null valid DOM node type and read back that type. |
| PDOM-PN-10 | C-string name round trip | Set a short nonempty name and read back its exact bytes. |
| PDOM-PN-11 | C-string value round trip | Set a short nonempty value and read back its exact bytes. |
| PDOM-PN-12 | Null C-string name | Seed the name, call the C-string name overload with a typed null pointer, then assert `FT_ERR_INVALID_ARGUMENT` and the old name. |
| PDOM-PN-13 | Null C-string value | Seed the value, call the C-string value overload with a typed null pointer, then assert `FT_ERR_INVALID_ARGUMENT` and the old value. |
| PDOM-PN-14 | Null C-string attribute key | Pass a typed null key and valid value. Assert `FT_ERR_INVALID_ARGUMENT` with the original attribute pair and count retained. |
| PDOM-PN-15 | Null C-string attribute value | Pass a valid existing key and typed null value. Assert `FT_ERR_INVALID_ARGUMENT` with the original attribute pair and count retained. |
| PDOM-PN-16 | Counted attribute replacement | Update one existing key through the `ft_string` overload, using a value with an embedded NUL. Assert both vector sizes remain one and the new stored value contains every byte. |
| PDOM-PN-17 | Present attribute | Call `has_attribute()` with an initialized key equal to a stored key and assert true. |
| PDOM-PN-18 | Absent attribute | Call `has_attribute()` with an initialized key absent from a populated node and assert false. |
| PDOM-PN-19 | Absent attribute lookup | Call `get_attribute()` with an initialized key absent from a populated node. Assert a non-null initialized empty result and release it. |
| PDOM-PN-20 | Same-root replacement | Install a live heap root, then call `replace_root()` with that same pointer. Assert success, unchanged identity and root content, and no release before document teardown. |

The current path tests establish one-segment success, first-segment miss, and empty or malformed separators. The current attribute growth body already asserts C-string key replacement after successful insertion. Counted name and value success is already exercised by the YAML regression that seeds embedded NUL bytes and checks the retained values. Successful clearing after a failed lock is checked in PDL-19. PAR-90 still tracks remaining range and depth questions.

**Count.** 20 ordinary cases. Runtime verification is pending.
