# UTF-8 Encoding wrapper follow-up inventory

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The [third implementation batch](lifecycle_implementation_batch_2000.md#encoding_utf8_followup-9) lists 9 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Scope is limited to direct `encoding_utf8_validate` and `encoding_utf8_next_codepoint` registrations. The existing `encoding.md` rows EN-M42a–EN-M45 and `encoding_remaining.md` ER-M21 are excluded. Basic-only calls in `test_basic_utf8.cpp` do not count as Encoding wrapper evidence. Source and direct wrapper bodies were reviewed; no files outside this inventory were changed, and no builds or tests were run.

## Distinct uncovered registrations

Each row is one input/operation and one proposed FT_TEST registration. Error assertions should include the return value, `encoding_get_error()`, and unchanged cursor/codepoint for next-codepoint cases.

| ID | Wrapper and exact fixture | Expected result and uncovered behavior | Count |
|---|---|---|---:|
| EUF-M01 | `encoding_utf8_validate` on `{0xC2, 'A'}`, length 2 | `FT_ERR_INVALID_ARGUMENT`; invalid continuation byte. The current validator rejection body uses overlong `{0xC0, 0xAF}` and does not reach this distinct continuation rejection. | 1 |
| EUF-M02 | `encoding_utf8_validate` on `{0xED, 0xA0, 0x80}`, length 3 | `FT_ERR_INVALID_ARGUMENT`; decoded scalar is a surrogate and is rejected by `ft_utf8_next`. Existing validator invalid fixture does not reach the surrogate-range check. | 1 |
| EUF-M03 | `encoding_utf8_validate` on `{0xF4, 0x90, 0x80, 0x80}`, length 4 | `FT_ERR_INVALID_ARGUMENT`; decoded scalar exceeds `0x10FFFF`. Existing validator invalid fixture does not reach the maximum-codepoint check. | 1 |
| EUF-M04 | `encoding_utf8_next_codepoint` on `{0xC0, 0x80}`, length 2, index 0 | `FT_ERR_INVALID_ARGUMENT`; leave index 0 and sentinel codepoint unchanged. Covers overlong scalar rejection through the public Encoding wrapper, beyond the planned malformed-lead/continuation/truncated cases. | 1 |
| EUF-M05 | `encoding_utf8_next_codepoint` on `{0xED, 0xA0, 0x80}`, length 3, index 0 | `FT_ERR_INVALID_ARGUMENT`; leave index 0 and sentinel codepoint unchanged. Covers surrogate rejection through the wrapper. | 1 |
| EUF-M06 | `encoding_utf8_next_codepoint` on `{0xF4, 0x90, 0x80, 0x80}`, length 4, index 0 | `FT_ERR_INVALID_ARGUMENT`; leave index 0 and sentinel codepoint unchanged. Covers above-maximum scalar rejection through the wrapper. | 1 |
| EUF-M07 | `encoding_utf8_next_codepoint` with the three-byte UTF-8 encoding of U+20AC | Store U+20AC, advance the cursor by three and clear a previously set Encoding error. The current successful cursor body covers one- and two-byte code points. | 1 |
| EUF-M08 | `encoding_utf8_next_codepoint` with the four-byte UTF-8 encoding of U+1F642 | Store U+1F642, advance the cursor by four and report success in TLS. The existing validator accepts this input but does not publish the decoded value. | 1 |
| EUF-M09 | `encoding_utf8_next_codepoint` at an embedded NUL in a valid three-byte span | Store U+0000, advance the index by one and report success in TLS. Use `{'a', '\0', 'b'}` with initial index one. | 1 |

**Verified uncovered total: nine registrations.** The fixtures are bounded arrays whose declared lengths exactly match their storage. `encoding_utf8_validate` forwards `ft_utf8_validate` errors into Encoding TLS; `encoding_utf8_next_codepoint` forwards `ft_utf8_next` errors into Encoding TLS. Both scalar range checks and continuation validation are visible in `basic_utf8_decode.cpp`.

## Unresolved items

None identified within these two wrapper functions after excluding already inventoried EN-M42a–EN-M45 and ER-M21. This inventory does not audit or count Basic-only helper registrations.
