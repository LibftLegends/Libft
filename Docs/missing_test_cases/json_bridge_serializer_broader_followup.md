# JSon bridge and serializer follow-up

[JSON bridge and serialization draft registrations](json_bridge_drafts.md) are awaiting compilation and execution. The original audit follows.

## Scope and evidence

Static Windows-source inventory of `Modules/JSon/json_dom_bridge.hpp/.cpp`, `json_serializer.cpp`, `json.hpp`, and exact `FT_TEST` bodies. The JSon module manifest (`mk/modules/JSon.mk`) compiles both implementations. The bridge has three registered tests in `Test/Test/test_parser_dom.cpp`; the generic serializer has four in `Test/Test/test_json_serializer.cpp`.

Current bridge tests:

- `test_json_dom_bridge_round_trip` checks a populated object tree, text and scalar values, the `json:type=big_number` marker, and round-trip of a large positive big number.
- `test_json_dom_bridge_rejects_non_object_root` checks a value root is rejected and leaves the prior JSON destination readable.
- `test_json_dom_bridge_keeps_negative_numbers_and_failed_conversion_destinations` checks negative large-number text, empty-group import, export/import failure under CMA allocation cap, preservation of old export root and import destination, and successful retry.

Current serializer tests:

- `test_json_serializer_to_string_and_from_string` checks one successful string serialize/deserialize callback pair.
- `test_json_serializer_rejects_null_callbacks` checks null serialize and string-deserialize callbacks.
- `test_json_serializer_uses_one_output_allocation_and_preserves_output_on_failure` checks the successful exact output and one-allocation result, output retention and usability after an injected allocation failure, and retry with thread-safe output.
- `test_json_serializer_backend_writes_the_complete_buffer` compares successful backend serialization bytes with string serialization.

Implementation facts used below: export builds a fresh DOM tree and replaces the target root only after conversion succeeds; import builds a detached JSON group list and replaces the document only after conversion succeeds. Export tags big-number item nodes and renders their decimal representation. Import interprets that exact marker, normalizes marked integer text, and treats unmarked items as ordinary strings. Serializer wrappers initialize a local JSON document, propagate callback/read/write status, and commit serialized string output only after document serialization succeeds. These facts do not themselves establish all public ownership or error contracts.

## Independently runnable cases

| ID | Case | Bounded setup and assertion | Current disposition |
| --- | --- | --- | --- |
| JBS-01a | Empty export | Export an initialized empty JSON document to DOM. Require object root named `json` and zero children. | MISSING. |
| JBS-01b | Empty import | Import a DOM with a valid empty object root into an initialized JSON destination with one prior group. Require success and an empty group list. | MISSING. |
| JBS-02a | Exported nodes are independent | Export a short group/item, mutate the still-live JSON item, and require the old value in the exported DOM. | MISSING. |
| JBS-02b | Imported nodes are independent | Import a short DOM group/item into JSON, mutate the still-live DOM item, and require the old value in the imported JSON. | MISSING. |
| JBS-03 | Array root rejection preserves destination | Build a valid initialized DOM with an `FT_DOM_NODE_ARRAY` root; import into a destination containing one known item; assert the ordinary error result and unchanged destination. | MISSING. A value root is covered; the distinct array enum path is not. |
| JBS-04a | Normalize marked integral text | Import a short marked integer with leading zeros and enough digits to require the big-number representation. Require canonical integer text without leading zeros. | MISSING. |
| JBS-04b | Preserve unmarked ordinary text | Import an unmarked short value such as `007`. Require the exact text. | MISSING. |
| JBS-05 | String serialization propagates callback error without replacing output | Initialize output to a sentinel string; callback adds a small valid node then returns a chosen ordinary error. Assert that exact status is returned and output remains the sentinel. | MISSING. Existing allocation-fault test covers a later commit failure, not callback failure. |
| JBS-06 | Backend serialization propagates callback error | Use an initialized memory sink and a callback that returns a chosen error; assert status propagation and that sink storage retains its pre-call bytes. | MISSING. Existing backend test covers only successful complete-buffer writing. |
| JBS-07a | Stop on a read-stage failure | Deny the first parser allocation while deserializing a valid one-group string. Verify the denied request, exact no-memory status, and zero deserialize-callback calls. | MISSING. |
| JBS-07b | Propagate the string deserialize callback error | Supply valid content; require callback sees the expected field and returns a chosen status. Assert the exact status and release of its temporary document. | MISSING. |
| JBS-08a | Backend deserialization succeeds | Read valid one-group input from an initialized memory source after the backend reader initialization fix. Require the registered callback sees the complete value and returns success. | MISSING. |
| JBS-08b | Backend source error prevents callback | Use an initialized source that returns a chosen ordinary I/O error. Require exact propagated status and zero callback invocations. | MISSING. |
| JBS-09 | Null string content is rejected before callback | Call string deserialization with null content and a nonnull counting callback. Require invalid argument and zero callback calls. | MISSING. |
| JBS-10 | Backend serialize null callback | Call the backend serializer with an initialized sink and null callback. Require invalid argument and zero sink calls. | MISSING. |
| JBS-11 | Backend deserialize null callback | Call the backend deserializer with an initialized source and null callback. Require invalid argument without reading the source. | MISSING. |

## Holds and count

- **Count.** 16 ordinary cases. The read-stage fault uses a valid document and a scoped allocator denial.
- **Covered; do not duplicate:** populated bridge round trip and big-number marker; value-root rejection with destination retention; negative large-number import, empty-group import, allocation-failure preservation/retry; serializer null callbacks; string success; single-allocation output and injected output-commit failure; backend serialization success.
- **Hold:** no test should assert that old `ft_string::c_str()` storage stays valid after a successful replacement, or dereference DOM/JSON raw pointers after replacement or destruction. Test values while their owners remain valid and treat replaced storage as expired.
- **Hold:** do not propose malformed marked-number edge behavior (sign-only strings, non-digit suffixes, extreme-length input) as normal conversion coverage. The converter's fallback normalization is not a public validity contract. Keep numeric cases short and valid.
- **Hold:** do not test repeated insertion of the same raw DOM node, shared child ownership, or cross-document node reuse. Those setups exercise ambiguous ownership and can create double deletion rather than an independently runnable ordinary case.
- Suggested scale: at most two groups and three items, short valid UTF-8 names/values, initialized lifecycle objects, and a single deterministic status/fault per test. The existing allocation-cap test already covers transactional preservation under bridge conversion failure.
