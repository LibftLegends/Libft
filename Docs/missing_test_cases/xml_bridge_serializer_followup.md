# XML bridge and serializer follow-up

Static Windows-source inventory of `Modules/XML/xml_dom_bridge.hpp/.cpp`, `xml_serializer.cpp`, and the exact bridge and serializer `FT_TEST` bodies. No builds, test runs, or source/test changes were made.

Current bridge coverage in `Test/Test/test_parser_dom.cpp`:

- `test_xml_dom_bridge_round_trip` checks a populated element with one attribute and child text, then round trips it.
- `test_xml_dom_bridge_preserves_quoted_attributes_mixed_content_and_namespaces` checks imported mixed text, quoted attribute content, namespace propagation, and document thread-safety preservation across export.
- `test_xml_dom_bridge_keeps_existing_destinations_when_conversion_fails` checks invalid namespace import and bounded allocation failures preserve both prior destination roots, followed by a successful import retry.

Current serializer coverage in `Test/Test/test_xml_serializer.cpp`:

- `test_xml_serializer_to_string_and_from_string` checks one successful string callback pair.
- `test_xml_serializer_rejects_null_callbacks` checks null string-serialize and string-deserialize callbacks.

## Independently runnable cases

| ID | Case | Bounded setup and assertion | Disposition |
|---|---|---|---|
| XBS-01 | Empty XML document export | Initialize an XML document with no root and an initialized DOM holding a known root. Call `xml_document_to_dom`; assert `FT_ERR_INTERNAL` and the old DOM root pointer remains current. | MISSING. The bridge rejects a missing source root and commits only through `replace_root` after conversion. No empty-source bridge case is present. |
| XBS-02 | Empty DOM import | Initialize a DOM with no root and an XML destination holding a known root. Call `xml_document_from_dom`; assert `FT_ERR_INTERNAL` and the prior XML root remains current. | MISSING. Existing import failures use malformed namespace and allocation exhaustion; no absent-root case. |
| XBS-03 | Ordinary string serializer callback failure preserves output | Initialize output to a short sentinel. Use a callback that returns one chosen ordinary error without mutating output; assert the exact status and sentinel content. | MISSING. Current string test covers success and null callback only. Callback error is returned before output serialization begins. |
| XBS-04 | Ordinary backend serializer callback failure leaves sink untouched | Use an initialized sink whose existing short bytes can be inspected. Callback returns a chosen ordinary error; assert exact status and unchanged sink bytes. | MISSING. No XML backend serializer case is present; callback failure returns before `write_to_backend`. |
| XBS-05 | String deserialization rejects null content before callback | Supply a nonnull counting callback and null content; assert `FT_ERR_INVALID_ARGUMENT` and zero callback invocations. | MISSING. Null callback is covered, but the distinct null-content guard is not. |
| XBS-06 | String deserialization allocation failure prevents callback | Supply a short valid document, deny the first root-node allocation, and require the exact no-memory status and zero callback invocations. | MISSING. This is the generic adapter's forwarding and callback-order contract. |
| XBS-07 | Backend deserialization propagates source error before callback | Use an initialized source configured to return one ordinary I/O error; assert exact status and zero callback invocations. | MISSING. No XML backend deserialization case is present. |
| XBS-08 | Backend deserialization rejects null callback before reading | Use an initialized source with a read counter, pass null callback, and assert `FT_ERR_INVALID_ARGUMENT` and zero reads. | MISSING. Null callback coverage currently exercises only string deserialization. |
| XBS-09 | Backend serialize success | Fill an ordinary document in the callback and require the initialized memory sink receives exact serialized output. | MISSING. This tests adapter sequencing and sink output through the public generic API. |
| XBS-10 | Backend deserialize success | An initialized memory source provides a valid document. The callback observes the parsed root and returns success. | MISSING. The generic adapter is distinct from direct XMLIO-01. |
| XBS-11 | Null backend serialize callback | Supply an initialized counting sink and null callback. Require invalid argument before a sink call. | MISSING. |
| XBS-12 | String deserialize callback failure | Read valid XML, then have the callback observe its root and return a chosen error. Require exact propagated status and cleanup of the temporary document. | MISSING. |
| XBS-13 | Backend deserialize callback failure | Read valid XML from an initialized source and return a chosen error only from the deserialize callback. Require its exact status. | MISSING. |

## Holds and overlap

- Covered; do not duplicate: populated XML-to-DOM round trip, mixed content and quoted attribute handling, namespace propagation, conversion/allocation failure preservation, and retry.
- Keep fault injection bounded to one normal allocation or I/O failure per case. Avoid unbounded allocation sweeps and malformed XML byte-cut matrices; the XML document ledger already records parse-boundary holds.
- Do not inspect root pointers after a successful replacement or document destruction. Assert current destination content through its owning document instead.
- XBS-04 uses the initialized memory sink with prior bytes in its backing string. XBS-07 uses a counting source that returns a chosen status from `read_all`, or the existing initialized memory-source checked error for null data with nonzero length.

**Count.** 13 ordinary cases.
