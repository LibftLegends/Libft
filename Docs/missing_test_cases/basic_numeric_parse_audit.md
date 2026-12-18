# Basic numeric conversion and fixed-parser audit

**Linux verification, 2026-12-18** — BNUM-01 (1 new tests) passed. [Run details](../review_checkpoint.md#basic-test-progress)

See the [numeric boundary and body audit](basic_numeric_boundary_bodies.md) for additional accepted cases, including exact `ft_atol` signed endpoints, and corrections to the direct Basic validation bodies.

Native Windows static declaration/body audit of Basic numeric text conversion APIs (ft_atoi, ft_atol, ft_strtol, ft_strtoul, ft_validate_int, ft_parse_uint32, ft_parse_uint64, ft_parse_int64). This supplements existing Basic ledgers and does not duplicate their IDs. Source and FT_TEST bodies only; no source, tests, builds, or global tracker changed.

## Public declaration coverage

| Declaration | Stable input/result behaviors and exact test-body evidence | Status / fixture |
|---|---|---|
| ft_atoi | test_basic_atoi.cpp: ordinary/signed conversion, plus sign, leading whitespace, trailing suffix stop, zero, null/no digits, signed limits and modulo-2^32 wraparound (test_basic_atoi_handles_signed_limits_and_wraparound). | COVERED. Tests use direct string literals and public calls; no allocation/native failure seam. README documents modulo behavior. |
| ft_atol | test_basic_atol.cpp: ordinary/signed conversion, plus, leading whitespace, suffix stop, null/no digits. | COVERED for documented cases. Extreme INT64_MIN remains a source-contract risk already recorded in basic_text_utf_numeric.md, not a test gap to count against current code. |
| ft_strtol | test_basic_strtol.cpp: decimal prefix/end cursor, exact signed minimum/maximum, base-0 octal/hex and uppercase prefix, explicit base-16 prefix, signs/whitespace, invalid base endpoints 1/37, no digits and sign-only cursor reset, base 2 invalid digit, mixed/custom bases 20/36, suffix stopping, and positive/negative overflow saturation with cursor at input end. | COVERED for listed stable branches. The already-accepted BTXT-12/14 cases remain separate IDs for base-0 09 and explicit base-16 prefix-only 0x; not duplicated here. |
| ft_strtoul | test_basic_strtoul.cpp: decimal/hex/base-0, whitespace, negative modulo-width values, signed/unsigned limits, overflow saturation and suffix cursor, invalid bases 1/37, sign-only/null cursor reset, base-8 invalid digit, mixed-case custom bases 17/36, suffix stopping. | COVERED for listed stable branches. Existing BTXT-13/15 base-0 09 and explicit base-16 0x IDs remain authoritative. |
| ft_validate_int | test_basic_validate_int.cpp: signed range endpoints, optional plus/minus and leading zeroes, null/empty, whitespace, malformed digits/signs, and overflow status. | COVERED for enumerated syntax/range. No output pointer or allocation branch exists. |
| ft_parse_uint32 | test_basic_parse_uint32.cpp: max success with suffix and end pointer; overflow/negative/no-digit status and value preservation. Existing BR-09 and BR-12a cover null output and null input. | COVERED for result codes; strengthen existing test bodies as listed below. |
| ft_parse_uint64 | test_basic_parse_uint64.cpp: exact maximum/suffix, negative input with input-start cursor and unchanged value, overflow with cursor at first overflowing digit and unchanged value. Existing BR-10 and BR-12b cover null output/input. | MISSING BNUM-01: no-digits input with non-null end pointer should return FT_ERR_INVALID_ARGUMENT, leave the cursor at input start, and preserve the value sentinel. Existing invalid-negative case reaches a different early branch and is not evidence for the no-digit branch. |
| ft_parse_int64 | test_basic_parse_int64.cpp: exact signed minimum/maximum and plus sign, success suffix cursor, positive/negative overflow and no-digit/invalid results with value preservation. Existing BR-11 and BR-12c cover null output/input. | COVERED for result/value; strengthen existing test bodies as listed below. |

## Existing branch IDs and deduplication

- Fixed-parser pointer registrations BR-09..BR-12c remain canonical. This audit adds no duplicate null-input or null-output cases.
- ft_strtol/ft_strtoul base-prefix gaps are already represented by BTXT-12..15 in basic_text_utf_numeric.md; their bases, exact expected end pointers, and source branch mapping remain there.
- The numeric conversion/base variant inventory in basic_remaining.md and basic_scalar_string_errno.md remains the parent ledger. This supplement adds only BNUM-01 and the explicit strengthening items below.
- “sets error” wording in several strtol/strtoul test names refers to a zero/no-conversion return plus end pointer; implementations do not write C or library errno. No errno behavior is inferred or counted.

## Existing test-body strengthenings

| Existing FT_TEST body | Assertion to add | Historical alias/status |
|---|---|---|
| test_basic_parse_uint32 | On the existing -1 call, use a non-null cursor and sentinel value; assert input-start cursor and unchanged value. | Same target is already BTXT-16 STRENGTHEN-EXISTING; use BTXT-16 as canonical and do not duplicate it here. |
| test_basic_parse_uint32_preserves_output_on_failure | Assert overflow cursor at first overflowing digit and no-digits cursor at input start. | One existing-body strengthening task. |
| test_basic_parse_int64 | Assert positive overflow cursor at the first overflowing digit. | One existing-body strengthening task. |
| test_basic_parse_int64_preserves_output_on_failure | Assert negative overflow cursor at the first overflowing digit and no-digits cursor at input start. | One existing-body strengthening task. |

## Native and security observations

- These parsers use caller-provided NUL-terminated strings and optional output cursors; production paths allocate no memory. No native allocator-failure seam or OS-specific path exists.
- The fixed decimal parsers return before assigning the value on invalid/overflow input. Their end pointer is intentionally advanced to the offending overflow digit, but reset to the original input on no conversion. BNUM-01 targets the uncovered latter result for ft_parse_uint64.
- ft_atol accumulates into signed int64_t without overflow checks. "-9223372036854775808" can overflow its positive intermediate magnitude before applying the sign, so current-source behavior is not a stable test expectation. This concern is already called out in basic_text_utf_numeric.md; do not add a regression count until the implementation/contract is resolved.
- No separate security finding is asserted from this static audit.

## Count

- 1 new missing registration: BNUM-01 (ft_parse_uint64 no-conversion cursor/output preservation).
- 4 existing-body strengthening targets are identified above; the uint32 negative-input target aliases BTXT-16, leaving 3 incremental strengthen-existing tasks in this supplement. Strengthenings do not add registration count.
- No other numeric conversion branch adds a new case after cross-ledger deduplication.




