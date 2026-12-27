# Math roll helper follow-up

[Math roll expressions and helpers draft registrations](math_roll_boundaries_drafts.md) are awaiting compilation and execution. The original audit follows.

Static inventory of the current registered bodies in `test_math_roll.cpp`, `test_math_roll_validate.cpp`, `test_math_roll_validate_utils.cpp`, and `test_math_roll_utilities.cpp`, compared with `math_internal.hpp`, roll parser/validation utilities, `math_roll_ordinary_remaining.md`, and `math_roll_allocation_followup.md`. Native Windows source inspection only. No source/test changes or builds were made. Fixtures below are bounded, valid C strings; no result depends on an unbounded allocation or random distribution.

## Direct helper coverage already registered

- `math_roll_check_number_next`: next digit, signed digit, invalid character, sign without digit.
- `math_roll_check_number_previous`: digit at index 1 and non-digit at index 1.
- `math_roll_check_character`: supported arithmetic/NUL tokens and rejected `d`, paren, letter, digit.
- `math_check_string_number`: unsigned, negative signed, invalid suffix, sign only.
- `math_roll_convert_previous`: adjacent digits, unary negative, skipped non-digit start, overflow.
- `math_roll_convert_next`: following digits and overflow.
- `math_roll_itoa`: sequential positive then negative output.
- `math_free_parse`: releases two allocated strings and the sentinel array.
- `math_roll_validate`: punctuation rejection only.

No registered body directly calls `math_is_unary_sign`, `math_process_sign`, `math_roll_replace_number`, `math_roll_parse_brackets`, or the staged execute helpers. These are parser implementation routes; their ordinary observable behavior is already exercised through public roll cases. They are not listed as independent helper gaps here. The ordinary-remaining ledger already identifies several distinct public grammar/evaluation cases, and the allocation ledger owns allocation/failure observations.

## Distinct direct helper cases

Each row is one proposed independently registered helper test. Assertions should target the helper's return/output state, not duplicate a public `math_roll` result.

| ID | Helper | Bounded fixture and expected observation | Why distinct |
|---|---|---|---|
| MRHF-01 | `math_check_string_number` | `""` returns `0`. | Empty string is a separate initial-character boundary from the current sign-only `"-"` case. |
| MRHF-02 | `math_check_string_number` | `"+678"` returns `1`. | Current direct signed case covers only minus; this helper explicitly accepts either leading sign. |
| MRHF-03 | `math_roll_convert_previous` | On `"+3d4"` with index `1`, error `0`, returns `3` and leaves index `0` (the plus sign). | Complements the existing unary-negative conversion, exercising plus-sign scanning and the same index contract. |
| MRHF-04 | `math_roll_convert_previous` | On `"-2147483648d1"` with index `10`, error `0`, returns `INT32_MIN` and leaves index `0`. | Existing overflow coverage uses positive magnitude overflow; the accepted asymmetric negative limit is a different numeric boundary. |
| MRHF-05 | `math_roll_convert_next` | On `"d-3+1"` at index `1`, error `0`, returns `-3`. | Directly exercises the reader's signed-next operand path; current next tests only unsigned values. |
| MRHF-06 | `math_roll_convert_next` | On `"d+3"` at index `1`, error `0`, returns `3`. | Plus sign is distinct from the existing negative-conversion and unsigned next cases. |
| MRHF-07 | `math_roll_itoa` | With a buffer of 16 bytes and index `0`, appending `INT32_MIN` returns `0`, advances index to 11, and writes `"-2147483648"` followed by NUL preinitialized sentinel. | Existing direct formatter checks only `42` and `-7`; this is the maximum-width signed output boundary. |
| MRHF-08 | `math_free_parse` | Passing `ft_nullptr` is a no-op. | Existing direct case only checks freeing an allocated sentinel-terminated list; null is an explicit helper guard. |
| MRHF-09 | `math_free_parse` | Passing a one-slot array containing only `ft_nullptr` frees the array exactly once. | Exercises an empty owned list without element frees; current two-element case does not cover the sentinel-at-zero path. |
| MRHF-10a | `math_is_unary_sign` | `"-3+4"` at index 0 returns 1. | Start-of-input sign. |
| MRHF-10b | `math_is_unary_sign` | `"-3+4"` at index 2 returns 0. | Digit immediately before sign. |
| MRHF-10c | `math_is_unary_sign` | `"1+-2"` at index 2 returns 1. | Binary operator immediately before sign. |
| MRHF-11 | `math_is_unary_sign` | `"(-3)"` at index 1 returns 1. | Opening parenthesis immediately before sign. |
| MRHF-12 | `math_is_unary_sign` | `"(3)-4"` at index 3 returns 0. | Closing parenthesis immediately before sign. |

**Counted total: 14 ordinary direct-helper cases.** Each sign-classifier case records a single input boundary.

## Policy holds

- Direct `math_roll_validate` empty/sign-only, excess-close, and per-punctuation tests remain held: the ordinary ledger notes corresponding public behavior and helper-only assertions would largely duplicate externally visible rejection. The present direct punctuation body is retained as existing coverage, not a basis for expanding all rejection spellings.
- Do not assert `math_roll_replace_number` behavior independently until its internal buffer/index/length contract is defined. The public parser currently exercises replacement through dice and arithmetic reduction.
- Do not add direct staged execute/parser helper tests solely to mirror public precedence, nesting, and dice coverage. Those implementation routes are covered through the public outcomes; allocation unwind is already separated in the allocation follow-up.
- Signed dice count/face grammar, whitespace policy, and parenthesized dice operands remain policy holds in `math_roll_ordinary_remaining.md`.
- RNG distribution/seed properties and allocation injection remain excluded here and stay in their respective inventories.

