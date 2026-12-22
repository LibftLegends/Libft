# Basic numeric boundaries and exact parser assertions

**Implemented and passed on Linux, 2026-12-18** — BNB-01–20 (20 tests) and three wraparound regressions. [Test registrations](../../Test/Test/test_basic_numeric_boundaries.cpp) · [Focused run](../review_checkpoint.md#basic-test-progress)

This follow-up accepts 20 ordinary runtime cases and eight corrections to existing test bodies. It retires no historical MISSING parent. All eight public numeric conversion entry points were checked against source and the actual registered test bodies. The [numeric conversion audit](basic_numeric_parse_audit.md) retains the prior pointer, cursor, and overflow cases.

## New runtime cases

| ID | Independent test case |
|---|---|
| BNB-01 | Parse the exact signed 64-bit maximum with `ft_atol`. Expect INT64_MAX. Prior direct `ft_atol` tests use small magnitudes. |
| BNB-02 | Parse the exact signed 64-bit minimum with `ft_atol`. Expect INT64_MIN. Unsigned accumulation avoids overflowing a signed intermediate. |
| BNB-03 | Give `ft_atol` a negative sign with no digits after leading whitespace. Expect zero without a conversion. |
| BNB-04 | Give `ft_atoi` an exact positive multiple of 2³². Expect zero under the documented modulo behavior. |
| BNB-05 | Parse a decimal with a nonnumeric suffix using `ft_strtol` base zero and no octal or hex prefix. Verify decimal interpretation and exact suffix address. |
| BNB-06 | Parse a decimal with a nonnumeric suffix using `ft_strtoul` base zero and no octal or hex prefix. Verify decimal interpretation and exact suffix address. |
| BNB-07 | Parse a leading-zero octal value using `ft_strtoul` base zero. Verify the octal result and exact cursor at the first non-octal byte. |
| BNB-08 | Parse an out-of-range positive hexadecimal value with `ft_strtol`, including valid digits after the first overflowing digit and then a suffix. Verify saturation and the exact suffix address. |
| BNB-09 | Parse an out-of-range negative magnitude with `ft_strtoul`. Expect unsigned maximum and a cursor after all valid digits, so the overflow result cannot be negated by the final sign handling. |
| BNB-10 | Parse a prefixed hexadecimal value with `ft_strtoul` and explicit base 16. Verify that the prefix is consumed and the cursor reaches the first non-hex byte. The existing base-16 success test has no prefix. |
| BNB-11 | Pass only whitespace to `ft_strtol` with an end cursor. Verify zero and the original input start. |
| BNB-12 | Pass only whitespace to `ft_strtoul` with an end cursor. Verify zero and the original input start. |
| BNB-13 | Pass a negative value one below INT32_MIN to `ft_validate_int`. Expect OUT_OF_RANGE. The existing negative overflow call is to `math_validate_int`. |
| BNB-14 | Pass a representable value with more than ten decimal characters due to leading zeroes to `ft_validate_int`. Expect SUCCESS. The existing leading-zero call exercises `math_validate_int`. |
| BNB-15 | Parse a leading-plus unsigned decimal with `ft_parse_uint32`. Verify SUCCESS, nonzero value and exact end cursor. |
| BNB-16 | Give `ft_parse_uint32` leading whitespace and a plus sign without any digits. Verify INVALID_ARGUMENT, cursor reset to the original input and preserved value. |
| BNB-17 | Successfully parse a `uint64_t` value using a null optional cursor. Verify the value is stored. |
| BNB-18 | Parse an ordinary negative value distinct from INT64_MIN with `ft_parse_int64`. Verify sign application and exact suffix cursor. |
| BNB-19 | Give `ft_parse_int64` only whitespace followed by a sign and no digits. Verify INVALID_ARGUMENT, end cursor at the original input start and unchanged value. |
| BNB-20 | Use `ft_parse_int64` with a representable prefix already above the multiplication cutoff followed by another digit and a trailing suffix. Expect OUT_OF_RANGE, the cursor at the first overflowing digit and an unchanged value. The existing immediate-overflow fixture exercises equality to the cutoff and a too-large final digit instead. |

Use arrays with known offsets for exact cursor assertions. For cases with signed or unsigned overflow, check the project-specific return policy rather than using the C library as a cursor oracle. The fixed decimal parsers stop at the first overflowing digit, while `ft_strtol` and `ft_strtoul` consume the remaining valid digits.

## Existing-body corrections

| Existing registration | Correction |
|---|---|
| `test_basic_validate_int_range` | Require exact OUT_OF_RANGE from its existing Basic positive overflow call. |
| `test_basic_validate_int_invalid` | Require exact INVALID_ARGUMENT for its existing invalid Basic input. |
| `test_basic_validate_int_nullptr` | Require exact INVALID_POINTER. |
| `test_basic_validate_int_leading_whitespace_fails` | Require exact INVALID_ARGUMENT for the existing Basic leading-space and leading-tab inputs. |
| `test_basic_validate_int_trailing_whitespace_fails` | Require exact INVALID_ARGUMENT for the existing Basic trailing whitespace calls. |
| `test_basic_validate_int_rejects_empty_string` | Require exact INVALID_ARGUMENT from the Basic call. |
| `test_basic_validate_int_allows_plus_signed_limits` | Require exact OUT_OF_RANGE from its existing plus-signed overflow input. |
| `test_basic_strtol_invalid` | Use a known input array and assert the end cursor equals its start before reading any byte through the cursor. An existing first-byte assertion cannot prove the actual position. |

## Source findings and existing IDs

- Resolved on 2026-12-18. UBSan reproduced signed overflow during accumulation and negation at INT64_MIN. `ft_atol` now follows `ft_atoi` using unsigned arithmetic and defined conversion back to the signed range. Positive, negative and full 64-bit wraparound have separate tests.
- The legacy sign-only registrations for `ft_strtol` and `ft_strtoul` assert only the zero result and input-start pointer. The implementations do not write errno, so the legacy names do not establish an errno contract.
- Existing BTXT-12–15 own the base-zero `09` and explicit base-16 prefix-only cases. The new base-selection cases either convert a value or test overflow. Existing BNUM-01 still owns the unsigned 64-bit no-digits failure. BR-09–12c retain the fixed parser pointer-guard cases.
- Some Basic test bodies call both Basic and Math validators. Their Math calls provide call-chain evidence for Math, and cannot credit the corresponding Basic input unless Basic is directly exercised. Prior status and sentinel corrections for the fixed parsers remain in the numeric conversion audit.
