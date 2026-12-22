# Basic text, UTF, predicate, and numeric follow-up

**Linux verification, 2026-12-18** — BTXT-01–15 (15 new tests) passed. Strengthened BTXT-16. [Run details](../review_checkpoint.md#basic-test-progress)

This is a nonoverlapping static census supplement. It does not duplicate IDs from [`basic_errno.md`](basic_errno.md), [`basic_remaining.md`](basic_remaining.md), the FND Basic rows, or arithmetic IDs BR-17 onward. Test body evidence is cited by exact `FT_TEST` name; no tests/builds were run and no code changed. Native source inclusion is from the global wildcard graph; execution on Windows is not asserted.

## Review basis and security scope

[`security_audit_workflow.md`](../security_audit_workflow.md) directs coverage toward accepted null/zero-length contracts, malformed and binary inputs, integer arithmetic boundaries, and parser end-state outputs. [`system_security_hardening.md`](../system_security_hardening.md) calls for exact/one-over length and parse boundaries. `mk/global_test_graph.mk` discovers `Test/Test/*.cpp`; this verifies the focused tests are in the source set, not that they compiled or ran on a native Windows job.

## Text predicates and case-insensitive comparisons

Already mapped in earlier Basic sheets: `ft_strcasecmp`, `ft_strncasecmp`, `ft_str_starts_with`, `ft_str_ends_with`, `ft_str_contains`, `ft_strstr`, `ft_strnstr`, `ft_strrchr`, `ft_strnlen`, `ft_strtok`, `ft_striteri`, `ft_to_lower`, and `ft_to_upper` have representative ASCII, bounds, null, or callback bodies. The isolated null-operand omissions are BR-01..06; they are not duplicated here.

| ID | API and single uncovered outcome | Existing body evidence | Status |
|---|---|---|---|
| BTXT-01 | `ft_strcasecmp`: high-bit bytes compare as unsigned, unchanged by ASCII folding | [`test_basic_string_predicates.cpp`](../../Test/Test/test_basic_string_predicates.cpp) asserts ASCII case/order and nulls; no high-bit body. Source [`basic_string_predicates.cpp`](../../Modules/Basic/basic_string_predicates.cpp) explicitly casts bytes to unsigned and folds only A–Z. | MISSING. Use bytes 0x80/0xFF and assert the sign/order result. |
| BTXT-02 | `ft_strncasecmp`: high-bit bytes compare as unsigned within a positive bound | Same file tests bound only with ASCII. Source applies the same unsigned conversion inside its bounded loop. | MISSING. Keep this independently runnable from BTXT-01 because it checks a separate public call and bounded loop. |

## UTF validation, encoding, and counted conversions

Existing FND-02a/b CMA failures, BR-13/14/15/16a/b, and FND-04 transform/grapheme rows remain authoritative and are excluded here. Existing focused bodies include `test_basic_utf8_validate`, `test_basic_utf8_validate_ascii_and_multibyte_boundaries`, `test_basic_utf8_next_*`, `test_basic_utf8_encode_*`, and `test_basic_utf8_to_utf16/32_*` in [`test_basic_utf8.cpp`](../../Test/Test/test_basic_utf8.cpp), [`test_basic_utf8_validate.cpp`](../../Test/Test/test_basic_utf8_validate.cpp), and [`test_basic_wstrlen.cpp`](../../Test/Test/test_basic_wstrlen.cpp).

| ID | API and single uncovered outcome | Existing body evidence | Status |
|---|---|---|---|
| BTXT-03 | `ft_utf8_validate`: isolated continuation byte 0x80 returns `FT_ERR_INVALID_ARGUMENT` | `test_basic_utf8_validate` covers overlong C0 AF and null-positive; boundary test covers truncated C3. No isolated continuation input body found. Decoder [`basic_utf8_decode.cpp`](../../Modules/Basic/basic_utf8_decode.cpp) rejects continuation bytes as an invalid leading byte. | MISSING. |
| BTXT-04 | `ft_utf8_validate`: overlong three-byte form E0 80 80 returns `FT_ERR_INVALID_ARGUMENT` | Existing invalid test uses the two-byte overlong C0 AF, while valid/truncated cases do not hit the three-byte minimum-code-point check. | MISSING. This is a separate decoder range branch from the existing two-byte case. |
| BTXT-05 | `ft_utf8_next`: scalar above U+10FFFF (F4 90 80 80) returns exact invalid-argument result and preserves index/code-point outputs | `test_basic_utf8_next_rejects_surrogate` and `..._detects_truncated_sequence` assert only non-success and index unchanged; neither checks >U+10FFFF. Source rejects decoded values above the Unicode maximum in `basic_utf8_decode.cpp`. | MISSING. Include sentinel code-point output and assert exact error/index preservation. |
| BTXT-06 | `ft_utf8_encode`: code point U+110000 returns `FT_ERR_OUT_OF_RANGE` without modifying buffer or encoded-length sentinel | `test_basic_utf8_encode_rejects_surrogate` covers surrogate error; no >U+10FFFF input body. Source `basic_utf8_encode.cpp` rejects out-of-range before writing bytes or length. | MISSING. This does not duplicate BR-15’s exactly-full output capacity case. |
| BTXT-07 | `ft_utf8_to_utf16`: empty nonnull input with inferred length zero returns one zero code unit and output length zero | `test_basic_utf8_to_utf16_null_input_with_zero_length` covers null/zero; round trip covers nonempty inferred length. No empty nonnull input body. Source [`advanced_wide.cpp`](../../Modules/Advanced/advanced_wide.cpp) distinguishes null from empty nonnull before allocation. | MISSING. |
| BTXT-08 | `ft_utf8_to_utf32`: empty nonnull input with inferred length zero returns one zero code point and output length zero | `test_basic_utf8_to_utf32_null_input_with_zero_length` covers null/zero; nonempty roundtrip covered. No empty nonnull input body. | MISSING. |
| BTXT-09 | `ft_utf8_to_utf16`: explicit counted span containing embedded U+0000 preserves it as an interior code unit and reports the full counted length | Current `test_basic_utf8_to_utf16_round_trip` input is NUL-terminated and passes `input_length=0`; it does not assert counted embedded NUL preservation. `advanced_wide.cpp` iterates the explicit length and writes ASCII NUL as a code unit. | MISSING. |
| BTXT-10 | `ft_utf8_to_utf32`: explicit counted span containing embedded U+0000 preserves it as an interior code point and reports full length | Current `test_basic_utf8_to_utf32_round_trip` passes inferred length and has no embedded-NUL span. Source writes each counted code point and a separate final terminator. | MISSING. |
| BTXT-11 | `ft_utf8_is_leading_byte(0xF5)` returns false at the upper invalid 4-byte prefix boundary | `test_basic_utf8_byte_classification` in [`test_basic_ascii_utf8_trim.cpp`](../../Test/Test/test_basic_ascii_utf8_trim.cpp) asserts F4 true, C0 false and continuation values; no F5 assertion. Source `basic_ascii_utf8_helpers.cpp` caps four-byte lead at F4. | MISSING. |

`ft_utf8_to_utf16/32` source initializes a nonnull output-length pointer to zero before validation/allocation; BR-16a/b already cover invalid-input output reset and FND-02a/b cover CMA failure. They are intentionally not recounted.

## Numeric conversion and parse cursor boundaries

The existing bodies in [`test_basic_atoi.cpp`](../../Test/Test/test_basic_atoi.cpp), [`test_basic_atol.cpp`](../../Test/Test/test_basic_atol.cpp), [`test_basic_strtol.cpp`](../../Test/Test/test_basic_strtol.cpp), [`test_basic_strtoul.cpp`](../../Test/Test/test_basic_strtoul.cpp), and `test_basic_parse_{uint32,uint64,int64}.cpp` cover signed values, limits/overflow, bases, whitespace, end cursors, invalid inputs, and output rollback. Existing BR-09..12 already cover fixed-parser pointer omissions and are not duplicated.

| ID | API and single uncovered outcome | Existing body evidence | Status |
|---|---|---|---|
| BTXT-12 | `ft_strtol` base 0 input `"09"` parses octal zero and leaves `end_pointer` at `9` | `test_basic_strtol_octal_auto` covers `"011"`; `test_basic_strtol_base_two_rejects_invalid_digit` uses an explicit base. No base-0 invalid-octal-digit body. Source `basic_strtol.cpp` selects base 8 after leading zero. | MISSING. |
| BTXT-13 | `ft_strtoul` base 0 input `"09"` returns zero and leaves `end_pointer` at `9` | `test_basic_strtoul_base0` covers hex; `..._base_eight_rejects_invalid_digit` covers explicit base 8. No base-0 `09` body. Source `basic_strtoul.cpp` has the same leading-zero base choice. | MISSING. |
| BTXT-14 | `ft_strtol` explicit base 16 input `"0x"` with no following digit reports no conversion and sets `end_pointer` to the input start | Existing base-16 test has valid `0x1a`; invalid/no-digit test uses `xyz`; no prefix-only input. Source skips prefix, then restores end pointer to original start if no digit was processed. | MISSING. |
| BTXT-15 | `ft_strtoul` explicit base 16 input `"0x"` reports no conversion and sets `end_pointer` to input start | Existing base-16 test has valid digits; no prefix-only input. Source [`basic_strtoul.cpp`](../../Modules/Basic/basic_strtoul.cpp) has the same prefix skip/no-digit return contract. | MISSING. |
| BTXT-16 | Strengthen existing `ft_parse_uint32("-1", &end, &value)` assertion with input-start cursor and unchanged value | [`test_basic_parse_uint32.cpp`](../../Test/Test/test_basic_parse_uint32.cpp) already calls this exact negative-input case and asserts `FT_ERR_INVALID_ARGUMENT`, but passes `end_pointer=nullptr` and does not check the value sentinel. Shared helper sets end pointer to input start before parsing and returns before changing value. | STRENGTHEN-EXISTING; not a new registration. |

### Source-contract risk, not counted as a test gap

[`basic_atol.cpp`](../../Modules/Basic/basic_atol.cpp) accumulates decimal digits directly in signed `int64_t` without range checking. The valid input `"-9223372036854775808"` first accumulates the positive magnitude before applying the negative sign; that magnitude is not representable in `int64_t`, so the implementation can invoke signed-overflow undefined behavior instead of reliably returning `INT64_MIN`. The concrete regression expectation for this representable value is `FT_LLONG_MIN`. Out-of-range strings also lack defined overflow handling, but their expected result needs a contract decision. Keep both outside current count intake pending the source-fix phase; do not infer a wrapped/saturated result from current tests.

## Reconciliation

This sheet contributes **15 ordinary missing registrations**: BTXT-01 through BTXT-15. BTXT-16 is one strengthen-existing task, not a new registration. It does not duplicate BR, FND-02, or FND-04 cases. The `ft_atol` `INT64_MIN` regression candidate and undefined out-of-range policy remain outside current intake pending source fix. No source, tests, builds, or security-audit status files were changed.

