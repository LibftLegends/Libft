# Basic UTF-8 boundaries and exact output assertions

**Implemented and passed on Linux, 2026-12-18** — BUB-01–32 (32 tests). [Test registrations](../../Test/Test/test_basic_utf8_boundaries.cpp) · [Focused run](../review_checkpoint.md#basic-test-progress)

This pass adds 32 independent runtime cases, ten corrections to existing bodies, and one compile-only check. No historical MISSING parent is retired. Earlier accepted cases remain in the [text and numeric ledger](basic_text_utf_numeric.md) and [Basic declaration census](basic_declaration_census.md).

## New runtime cases

| ID | Independent test case |
|---|---|
| BUB-01 | Pass null as the index output to `ft_utf8_next` with valid input and valid remaining output pointers. Verify INVALID_POINTER and unchanged code-point and sequence-length sentinels. |
| BUB-02 | Pass null as the required code-point output to `ft_utf8_next`. Verify INVALID_POINTER and unchanged index and sequence length. |
| BUB-03 | Pass an index strictly beyond a live input span to `ft_utf8_next`. Verify OUT_OF_RANGE with all output sentinels preserved. BR-13 owns the distinct index-equals-length boundary. |
| BUB-04 | Decode U+0800 starting at a nonzero index in a span with exactly three bytes remaining. Verify the three-byte result, sequence length and index at the exact end. |
| BUB-05 | Decode a counted embedded NUL via `ft_utf8_next` with a null optional sequence-length pointer. Verify U+0000 and index advanced by one. |
| BUB-06 | Decode the four UTF-8 bytes for U+10FFFF. Verify the maximum valid scalar, exact step and sequence length. |
| BUB-07 | Give `ft_utf8_next` a supported starter followed by an invalid continuation in a complete-length span. Verify INVALID_ARGUMENT and all outputs unchanged. |
| BUB-08 | Give `ft_utf8_next` a full-width four-byte representation of a value below U+10000. Verify INVALID_ARGUMENT and all outputs unchanged. The existing overlong-next body uses two bytes. |
| BUB-09 | Give `ft_utf8_next` an invalid starter outside the recognized lead-byte classes. Verify INVALID_ARGUMENT and all outputs unchanged. |
| BUB-10 | Encode U+007F into exact capacity for one byte and its terminator. Verify bytes and payload length. |
| BUB-11 | Encode U+0080 into exact capacity for two bytes and its terminator. Verify bytes and payload length. |
| BUB-12 | Encode U+07FF. Verify the upper two-byte boundary and an untouched sentinel beyond the terminator. |
| BUB-13 | Encode U+0800 into exact capacity for three bytes and its terminator. Verify bytes and payload length. |
| BUB-14 | Encode U+10000 with a null optional encoded-length output. Verify the lower four-byte boundary and terminator. |
| BUB-15 | Encode U+10FFFF and verify the maximum valid scalar's exact bytes, terminator and payload length. |
| BUB-16 | Encode a valid scalar with null buffer and positive capacity. Verify INVALID_POINTER and unchanged encoded length. |
| BUB-17 | Encode a valid scalar into a live buffer with declared capacity zero. Verify OUT_OF_RANGE, no writes and unchanged encoded length. BR-15 owns the three-byte payload with insufficient terminator capacity. |
| BUB-18 | Validate a null pointer with an empty span via `ft_utf8_validate`. Verify SUCCESS for the empty range. |
| BUB-19 | Validate a non-null empty span before a malformed byte. Verify the byte outside the requested span is ignored. |
| BUB-20 | Validate a span containing embedded NUL followed by malformed UTF-8. Verify INVALID_ARGUMENT so a scan that incorrectly ends at NUL cannot succeed. The existing embedded-NUL validation case has only valid bytes after it. |
| BUB-21 | Count an empty NUL-terminated string via `ft_utf8_count`. Verify SUCCESS replaces a nonzero count sentinel with zero. |
| BUB-22 | Count a string with valid nonempty prefix, NUL terminator and malformed bytes after it. Verify only the prefix is counted. |
| BUB-23 | Count a valid prefix followed by an invalid continuation in a complete-length sequence. Verify INVALID_ARGUMENT and preserve the original count. The existing prefixed invalid count case is truncated and returns OUT_OF_RANGE. |
| BUB-24 | Pass a negative `int32_t` whose low byte is an accepted UTF-8 starter to `ft_utf8_is_leading_byte`. Verify false to prove range checking precedes byte conversion. |
| BUB-25 | Pass a value greater than 255 whose low byte is an accepted UTF-8 starter to `ft_utf8_is_leading_byte`. Verify false. |
| BUB-26 | Pass a negative value whose low byte is a valid continuation to `ft_utf8_is_trailing_byte`. Verify false. |
| BUB-27 | Pass a value greater than 255 whose low byte is a valid continuation to `ft_utf8_is_trailing_byte`. Verify false. |
| BUB-28 | Call `ft_wstrlen` on an empty non-null wide string. Verify zero. |
| BUB-29 | Call `ft_wstrlen` on a wide array containing an interior terminator followed by a live nonzero code unit. Verify the result stops at the terminator. |
| BUB-30 | Convert nonempty counted input with `ft_utf8_to_utf16` while omitting its optional length output. Verify the expected surrogate pair and terminator, then free the result. |
| BUB-31 | Convert nonempty counted input with `ft_utf8_to_utf32` while omitting its optional length output. Verify the expected scalar and terminator, then free the result. |
| BUB-32 | Encode U+0000 and assert one payload byte plus the separate terminator. Verify both zero bytes, payload length one, and any trailing sentinel unchanged. |

Use explicit unsigned byte values in fixtures to keep expected bytes independent of the platform's plain `char` signedness.

## Existing-body corrections

| Registration | Correction |
|---|---|
| `test_basic_utf8_next_multibyte` | Check exact index progression after each successful call, including after the final multibyte call. |
| `test_basic_utf8_next_four_byte_sequence` | Check the exact step after the four-byte call and the final index after the suffix. |
| `test_basic_utf8_next_invalid_sequence_sets_errno` | Assert INVALID_ARGUMENT and unchanged index and code-point sentinel for the existing overlong sequence. Correct the name to match status behavior. |
| `test_basic_utf8_count_null_pointer_sets_errno` | Assert INVALID_POINTER instead of generic failure. Retain the existing count-sentinel assertion. |
| `test_basic_utf8_count_invalid_sets_errno` | Assert OUT_OF_RANGE and unchanged count. The existing two-byte slice starts a three-byte sequence and reaches truncation. |
| `test_basic_utf8_next_rejects_surrogate` | Assert INVALID_ARGUMENT and preserve nonzero code-point and sequence-length sentinels in addition to the index. |
| `test_basic_utf8_next_detects_truncated_sequence` | Assert OUT_OF_RANGE and preserve the code-point and sequence-length sentinels in addition to the index. |
| `test_basic_utf8_next_null_pointer_guard` | Assert INVALID_POINTER for its null input and preserve every non-null output sentinel. |
| `test_basic_utf8_encode_rejects_surrogate` | Assert INVALID_ARGUMENT and byte-for-byte unchanged buffer and encoded length for the existing surrogate input. |
| `test_basic_utf8_validate` | Require exact INVALID_ARGUMENT for its existing overlong input. |

BR-15 already owns the small-buffer body correction, so it is excluded from these ten new tasks. BR-16a/b still own wide-conversion validation failure with a non-null output-length sentinel. The existing two wide round-trip bodies pass counts to their consumers, so a separate terminator assertion is included in BUB-30/31, which use the missing optional-output form.

## Header check and allocation evidence

- **BUB-C01** is compile-only. Include `Modules/Basic/utf8.hpp` first in a translation unit and verify all three declarations are usable. The header includes integer headers but does not bring in the definition of `ft_size_t`. Current includes seen in production follow another project header. This check is outside the runtime count.
- `ft_utf8_to_utf16` and `ft_utf8_to_utf32` are declared in Basic and implemented in Advanced. FND-02a.1/b.1 remain their forward-direction allocation cases. Use valid text and arm the CMA hook after fixture setup so the operation reaches its one destination allocation. Verify the request and a zeroed output-length sentinel rather than accepting a validation failure. The reverse-direction allocation tests in `test_basic_wstrlen.cpp` exercise different entry points.
- Decoder, encoder, validate and count allocate no memory. No allocation-failure cases are assigned to these paths. A failure during the second pass of a wide converter is unreachable with unchanged input once the first pass validated that same input, so it is excluded from the count.
