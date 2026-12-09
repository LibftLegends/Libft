# Basic ASCII classification declaration audit

Native Windows static audit of the public character-classification declarations in `Modules/Basic/basic.hpp` and their production implementation. These declarations are grouped as one coherent family and are summarized collectively in `basic_remaining.md`; this file pins each declaration to direct `FT_TEST` body evidence and checks for novel gaps. No code, tests, or builds changed or run.

## Declaration-to-body map

| Declaration | Production rule | Direct registered FT_TEST outcomes | Disposition |
|---|---|---|---|
| `ft_isdigit` | True for `'0'..'9'`, false otherwise. | `test_basic_isdigit_true`: `'0'`, `'5'`, `'9'`; `..._false`: `'a'`, `'/'`, `-1`; `..._extended_ascii`: `0xC8`, `0xFF`. | COVERED. The exact numeric interval and negative/high-byte rejection are asserted. |
| `ft_isalpha` | True for ASCII `A-Z` or `a-z`. | `test_basic_isalpha`: `'a'`, `'Z'` true; digit, punctuation, and `-1` false. `..._high_bit`: `0xC0`, `0xFF` false. | COVERED for both ranges and non-ASCII rejection; no allocation or platform branch. |
| `ft_isalnum` | True when `ft_isdigit` or `ft_isalpha` is true. | `test_basic_isalnum`: letter and digit true, punctuation and `-1` false. `..._extended_ascii`: `0xC0`, `0xFF` false. `..._space_not_alphanumeric`: space false. | COVERED; test calls public function and distinguishes both positive categories and exclusions. |
| `ft_isascii` | True only for integer values 0 through 0x7f inclusive. | `test_basic_isascii` in `test_basic_ascii_utf8_trim.cpp`: 0 and 0x7f true; -1 and 0x80 false. | COVERED at both endpoints and adjacent outside values. |
| `ft_isprint` | True for 32 through 126 inclusive. | `test_basic_isprint`: space and `'A'` true; newline, 127 and -1 false. `..._extended_ascii`: 0x80, 0xA0 false. `..._recovers_errno_after_control_input`: tab false and `'~'` true. | COVERED at lower and upper printable boundary, control/delete and high-byte rejection. No errno contract is declared or implemented; the test name does not assert errno. |
| `ft_islower` | True for `a-z` inclusive. | `test_basic_islower`: `'a'`, `'z'` true; `'A'`, `'0'`, -1 false. `..._rejects_adjacent_ascii`: backtick, `{`, 0xe1, underscore false. | COVERED at both ends and adjacent ASCII values. |
| `ft_isupper` | True for `A-Z` inclusive. | `test_basic_isupper`: `'A'`, `'Z'` true; `'a'`, `'1'`, -1 false. `..._rejects_adjacent_ascii`: `@`, `[`, 0xc0, `{` false. | COVERED at both ends and adjacent ASCII values. `..._clears_errno_after_digit` checks only classifier returns and makes no errno assertion; no errno contract applies. |
| `ft_isspace` | True for space, form feed, newline, carriage return, tab, and vertical tab only. | `test_basic_isspace`: space/newline/tab true; `'a'`/NUL false. `..._additional_controls`: form feed/carriage return/vertical tab true; backspace and 0xa0 false. | COVERED for all six accepted values and representative rejected controls/non-ASCII. |
| `ft_isxdigit` | True for ASCII decimal digits and `A-F`/`a-f`. | `test_basic_isxdigit`: `'0'`, `'9'`, `A/F`, `a/f` true; `'g'`, -1, 0x80 false. | COVERED for all three accepted intervals, endpoints, and an adjacent lowercase rejection. |
| `ft_ispunct` | True for graph characters excluding alphanumeric. | `test_basic_ispunct`: `!`, `_`, `~` true; `A`, space, 127, 0x80, -1 false. | COVERED for punctuation, alphanumeric/space exclusions, and control/high-byte input. |
| `ft_isgraph` | True for 0x21 through 0x7e inclusive. | `test_basic_isgraph`: space false, `!` and `~` true, 127/0x80/-1 false. | COVERED at both endpoints and immediately outside printable ASCII. |
| `ft_iscntrl` | True for 0..0x1f or 0x7f. | `test_basic_iscntrl`: 0 and 0x1f true, 0x20 false, 0x7f true, `A`/negative/high-byte false. | COVERED at both control ranges and separating printable boundary. |
| `ft_isblank` | True only for space and horizontal tab. | `test_basic_isblank`: space/tab true; newline, `A`, -1, 0x80 false. | COVERED for both accepted values and distinct nonblank classes. |

## Source and coverage observations

- The public `ft_isxdigit`, `ft_ispunct`, `ft_isgraph`, `ft_iscntrl`, and `ft_isblank` implementations are in `basic_ascii_classification.cpp`; `ft_isascii` is in `basic_ascii_utf8_helpers.cpp`; the remaining direct routines each have their corresponding `basic_is*.cpp` implementation.
- `ft_isalnum` intentionally composes `ft_isdigit` and `ft_isalpha`; its tests call the public composition and assert letter, digit, and rejected input outcomes.
- The relevant tests directly call these public declarations. There is no allocation or injectable native-resource branch in this family; all outcomes are integer classification results, so the existing bodies reach the intended predicates directly.
- Names containing “errno” in the `isalpha`, `isdigit`, `isprint`, and `isupper` test suite do not establish an errno side effect: their bodies only assert classifier results, and these production functions do not access errno. Do not count errno behavior from names alone.
- No source behavior in this family processes memory ranges, pointers, or secrets. This audit found no security issue and no platform-specific expected result.
- `test_basic_isascii` and all `test_basic_is*.cpp` bodies are in the global `Test/Test/*.cpp` discovery set. This audit does not claim that tests were executed.

## Count and historical deduplication

**New missing cases: 0.** All 13 public declarations in this slice have direct body evidence for the implementation's representative and boundary outcomes described above. Keep this as detail behind the collective classification inventory in `basic_remaining.md`; do not add another Basic total or duplicate IDs from `foundation_baseline.md`, `basic_byte_memory.md`, or other Basic ledgers.
