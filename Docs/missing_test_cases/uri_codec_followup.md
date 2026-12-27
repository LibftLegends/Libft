# URI percent codec wrapper follow-up

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

## Scope and evidence

This focused review compares `uri_percent_encode_component` and `uri_percent_decode_component` with their direct `FT_TEST` bodies and the decoder call through `uri_query_get_value`. The direct tests are `test_uri_percent_encode_component_encodes_reserved_bytes` and `test_uri_percent_decode_component_decodes_escaped_bytes`; the query wrapper delegates its matched value to the decoder with `output_size == ft_nullptr`.

The original ledger already records the missing slash-preservation, encoder argument/size/allocation failures, decoder malformed escape inputs, embedded NUL, decoder argument/size/allocation failures, and malformed decoded query value (`URI-O06`–`URI-O17`, `URI-O22`). These rows are not repeated. The successful query-get test exercises the decoder through its wrapper, but it does not assert decoder behavior when its optional size output is null. No source, tests, or builds were changed or run.

## Distinct uncovered cases

| ID | Status | Input / operation | Exact assertion fixture | Evidence |
|---|---|---|---|---|
| URI-CF01 | MISSING | `uri_percent_decode_component` with `output_size == ft_nullptr` on empty input | Call `uri_percent_decode_component("", 0U, ft_nullptr)`; assert non-null result, result byte zero is `0`, and `uri_get_error() == FT_ERR_SUCCESS`; free with `cma_free`. This asserts the zero-byte decode path with no optional length destination. | Direct test only supplies a non-null `ft_size_t *`. Wrapper success calls with null output size, but only with a nonempty value. Decoder allocates one byte, terminates it, and conditionally skips the size write. |
| URI-CF02 | MISSING | Encode explicit bytes containing NUL and a byte above ASCII | Use `{0x00, 0xFF, 'a'}` with slash preservation off. Require `"%00%FFa"`, final NUL and success. | The existing ASCII reserved-byte fixture does not include binary data or an embedded NUL. |
| URI-CF03 | MISSING | Encode a null pointer with zero length | Require an allocated empty result and success. The only existing null guard candidate uses a positive length. |
| URI-CF04 | MISSING | Encode a live byte pointer with zero length | Require an allocated empty result and success. The available byte is outside the supplied extent. |
| URI-CF05 | MISSING | Decode a null pointer with zero length and a size output | Require a nonnull one-byte allocation, decoded size zero from a nonzero sentinel, a terminal zero and success. |
| URI-CF06 | MISSING | Decode nonempty escaped text with omitted output size | Decode `"%61"` with null size, assert bytes `{'a', '\0'}` and success. The direct positive body passes a size output; query-wrapper success delegates through a distinct public entry point. |
| URI-CF07 | MISSING | Decode an explicit literal binary span with an embedded NUL | Use `{'a', '\0', '+', 'b'}` and length four. Require the exact four bytes, size four, plus a separate terminator and success. |

## Existing fixture reconciliation

The original query allocation failure is already directly covered by `test_uri_query_lookup_requires_no_allocations_for_keys` and is not an additional registration. The [allocation checkpoint sheet](uri_allocation_checkpoints.md) records how to tighten that body and the encoder/decoder failure cases. Keep normal result ownership and error cleanup separate.

**Seven ordinary registrations.**
