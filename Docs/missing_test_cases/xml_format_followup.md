# XML parser and serializer format follow-up

Static Windows source and test audit only. Compared `Modules/XML/xml_document.cpp`, `Modules/XML/xml_serializer.cpp`, `Modules/XML/xml.hpp`, and XML FT_TEST bodies in `Test/Test/test_xml.cpp`, `test_xml_document.cpp`, `test_xml_copy_move_deleted.cpp`, and `test_xml_serializer.cpp`, plus `Docs/missing_test_cases/xml_document.md` and `xml_owner_broader_followup.md`. No builds, source changes, or test changes were made. This note is limited to ordinary in-memory parser/serializer format behavior; it excludes file/backend wrappers and the DOM bridge.

## Independently runnable candidates

| ID | Status | Case | Evidence and bounded assertions |
|---|---|---|---|
| XMLFMT-01 | MISSING | Parse whitespace around attribute separators | `xml_parse_attributes` skips XML whitespace before and after `=` and accepts either quote delimiter (`Modules/XML/xml_document.cpp:327–363`). Existing simple parse checks a quoted value containing `>` (`test_xml_document_load_from_string_success_and_roundtrip`); the long-span test uses a single-quoted attribute but neither asserts spacing around `=`. Load `<root data = 'value'/>`; assert success, root name, and the `data` value. This is a valid standalone in-memory case and does not rely on entity decoding. |
| XMLFMT-02 | MISSING | Serialize an empty-element input in the writer's canonical shape | `parse_node` accepts the self-closing form and `write_node` always emits an opening and closing tag (`xml_document.cpp:595–611`, `1244–1271`). Existing tests load `<root/>` for failure-path setup but do not assert its successful string output; current exact round-trip uses nonempty paired tags. Load `<root/>`, call `write_to_string()`, and assert `<root></root>\n`, then free the returned CMA string. This is only the ordinary document string serializer, not a file/backend path. |

## Compatibility holds

| ID | Status | Boundary | Why held |
|---|---|---|---|
| XMLFMT-H01 | HOLD | Round-trip attributes or namespace declarations through the ordinary writer | `write_node` emits qualified element names, text, and children but does not iterate `node->attributes` or emit namespace bindings (`xml_document.cpp:1244–1271`). The large writer test already verifies namespace declaration omission in output, and this ledger should not propose a duplicate. The current API has no documented attribute-writing contract; do not make a round-trip-preservation test until that contract is decided. |
| XMLFMT-H02 | HOLD | XML declaration, comments, CDATA, and entity-decoded text as parser expectations | `parse_node` starts by requiring `<` at the document root and its body only traverses element tags and plain text spans (`xml_document.cpp:542–730`). The string API is described as parsing XML, but these constructs are not demonstrated as supported by its implementation/tests. Defer claims of accepted/decoded behavior until support is specified; do not encode them as ordinary compatibility cases now. |

## Existing overlap checked

- `test_xml_parse_simple` already checks nested element order and the exact serializer shape for a nonempty document.
- `test_xml_document_load_from_string_success_and_roundtrip` already checks a quoted attribute containing `>` and ordinary element text.
- `test_xml_document_loads_long_file_spans_and_rejects_invalid_input` checks single-quoted attributes and prefixed namespace resolution, but is a file-wrapper test and is not proposed here.
- `test_xml_document_copy_preserves_attributes_and_namespace_ownership` checks multiple attributes, prefixed/default namespaces, and local prefix rebinding on the parser/copy path; no duplicate namespace parse case is listed.
- `test_xml_document_writers_preserve_bytes_and_fail_atomically_on_buffer_growth` already asserts that writer output omits namespace declarations. This note does not add another omission assertion.
