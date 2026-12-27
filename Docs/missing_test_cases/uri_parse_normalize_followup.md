# URI parse, normalize and component ownership

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

The [parser](../../Modules/URI/uri_parse.cpp) resets the output, identifies the optional scheme and authority, and allocates C strings for the component fields. The [normalizer](../../Modules/URI/uri_normalize.cpp) transforms private copies and allocates the assembled output separately. The [existing parse tests](../../Test/Test/test_uri_parse.cpp) cover a fully populated absolute URI and a relative path with a query. The [existing normalize tests](../../Test/Test/test_uri_normalize.cpp) cover ordinary mixed normalization and successful path buffer reuse. Earlier absence, bracket, and allocation cases retain [their existing IDs](uri.md).

## Aggregate ownership

| ID | Single public operation | Required observation |
|---|---|---|
| UPN-L01 | Destroy a previously destroyed component set again. | All pointers remain null, the allocator observer sees no new work, and the previous live-slot baseline remains restored. Keep the first destroy as setup and retain URI-L02 for its own release assertions. |
| UPN-L02 | Parse a new relative URI into a component set after its prior result was destroyed. | Publish only the new path and query for the new input, with all absent fields null and no allocations retained from prior contents. Destroy the new result and verify the backend baseline before teardown. |
| UPN-L03 | Destroy a successful relative parse containing only a path. | Free the one owned path, reset all fields and restore the allocator baseline. The established URI-L02 fixture owns all seven fields. |
| UPN-L04 | Call `uri_components_reset(nullptr)` with a known URI diagnostic and tracked allocator. | No allocation or deallocation calls and diagnostic unchanged. Record the observed no-op without supplying an invalid object. |
| UPN-L05 | Call `uri_components_destroy(nullptr)` with a known URI diagnostic and tracked allocator. | No allocation or deallocation calls and diagnostic unchanged. |
| UPN-L06 | Parse a conventional host without a port and fail the host allocation after successful scheme allocation. | Return and store `FT_ERR_NO_MEMORY`, all seven fields null, and no live slots before backend teardown. Unlike URI-L05, the simple authority branch returns straight from host assignment. |

Use the test controller across the operation and explicit cleanup. To validate no deallocation calls, add a preallocated observer at the deallocation entrypoint because the current controller reports allocation attempts and slots. Retain every original owner alias when testing the documented non-owning reset operation in URI-L01. The parse destination requirement is still a contract hold for already populated input.

## Component publication

Use explicit lengths and compare all seven fields, checking null for absent components and an allocated zero-length string for any present empty component. Release successful results before asserting fixture cleanup.

| ID | Single parse call | Required selected fields |
|---|---|---|
| UPN-01 | `"urn:"` | Scheme `"urn"`, empty path, absent host and tail fields. |
| UPN-02 | `"https://example.test"` | Scheme and bare host, empty path, absent userinfo and port. |
| UPN-03 | `"A+1.-:asset"` | Scheme `"A+1.-"` and path `"asset"`. Parsing preserves scheme case. |
| UPN-04 | `"/folder:name"` | No scheme. Leading slash keeps the colon in the path. |
| UPN-05 | `"folder/item:name"` | No scheme. A slash in the candidate scheme scan makes the full input a path. |
| UPN-06 | Parse only the first three bytes of an array `{'a','b','c','?','q'}`. | Path `"abc"`, absent query and fragment. The actual storage contains the later delimiter but the declared span ends before it. |
| UPN-07 | `"//example.test/path"` | Absent scheme, host `"example.test"`, path `"/path"`. |
| UPN-08 | `"?mode=fast"` | Empty path, query `"mode=fast"` and absent fragment. |
| UPN-09 | `"#notes"` | Empty path, absent query and fragment `"notes"`. |
| UPN-10 | Null pointer with zero input length. | Success and an owned empty path; all other fields null. |
| UPN-11 | Non-null pointer with zero input length. | Success and an owned empty path without reading available bytes outside the supplied extent. |
| UPN-12 | `"https://user:pass@example.test/path"` | Userinfo `"user:pass"`, host `"example.test"`, absent port and path `"/path"`. |
| UPN-13 | `"/path?"` | Query is allocated and empty; fragment is null. URI-R09 checks the separate normalization entry point. |
| UPN-14 | `"/path#"` | Fragment is allocated and empty; query is null. URI-R10 checks normalization. |

## Normalized output

| ID | Independent input | Expected output or property |
|---|---|---|
| UPN-15 | `"HTTP://User@Example.TEST:80/Asset?Key=Value#Top"` | `"http://User@example.test:80/Asset?Key=Value#Top"`. Only scheme and host change case. Keep the explicit port and other component bytes. |
| UPN-16 | `"//Example.TEST/Asset"` | `"//example.test/Asset"`. Lowercase the host and preserve the absence of a scheme. |
| UPN-17 | `"/a%3fb"` | `"/a%3Fb"`. Uppercase the retained escape and preserve it as part of the path. |
| UPN-18 | `"a/./b"` | `"a/b"`. Check removal of a middle single-dot segment from a relative path. |
| UPN-19 | `"./asset"` | `"asset"`. Remove the leading single-dot segment without adding a slash. |
| UPN-20 | `"https://example.test/./"` | `"https://example.test/"`. The current root-preservation path can duplicate the trailing separator. |
| UPN-21 | `"https://example.test/a//b/"` | Preserve both empty path segments and the trailing slash. This checks non-dot separators. |
| UPN-22 | `"HTTP://Example.TEST/a?word=%7e#%6d"` | `"http://example.test/a?word=%7e#%6d"`. Percent normalization applies to the path. |

## Existing fixture correction and contract questions

Strengthen `test_uri_normalize_reuses_path_storage` by observing exact path and result allocations and live slots before controller cleanup. Its current cap permits both intended allocations and would also permit additional smaller temporaries. The [allocation checkpoint sheet](uri_allocation_checkpoints.md) records the expected sequence.

Keep embedded NUL, malformed percent text as a parse input, bracket-content grammar, empty authority/port, and ownership of an already populated output in the source-contract review. Normalization should preserve component boundaries and should have a documented policy for reserved delimiters and dot-segment ordering. Verify the policy and the length accounting from source before deriving additional fixtures.

**28 independent cases, six lifecycle and 22 ordinary, plus one existing-body correction.**
