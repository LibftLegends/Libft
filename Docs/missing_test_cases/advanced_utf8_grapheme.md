# Advanced UTF-8 transform and grapheme coverage audit

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

Native Windows workspace static audit. This supplements `advanced_core.md`, `foundation_baseline.md`, and `basic_text_utf_numeric.md`; it does not duplicate their IDs or the Basic decoder/encoder/conversion cases. Evidence means assertions in an existing `FT_TEST` body, including cross-prefix calls. No source, tests, or builds were modified or run.

## Declaration and body map

Declarations reviewed from `Modules/Advanced/advanced.hpp` and their implementation in `Modules/Advanced/advanced_utf8.cpp`:

| Public declaration | Existing direct body evidence | Coverage finding |
|---|---|---|
| `ft_utf8_case_ascii_lower`, `ft_utf8_case_ascii_upper` | `test_basic_utf8_transform_alloc_lowercase`, `..._uppercase`, `test_basic_utf8_transform_mixed_bytes_and_explicit_null` pass these hooks through transforms. | Hook behavior is covered on ASCII letters; direct assertions for non-ASCII identity and byte-adjacent ASCII boundaries are absent. One compact direct-helper test could assert both helpers. |
| `ft_utf8_is_combining_code_point` | `test_basic_utf8_grapheme_duplicate_combining_mark` indirectly exercises U+0301 in U+0300–U+036F. | Five inclusive ranges are implemented (0300–036F, 1AB0–1AFF, 1DC0–1DFF, 20D0–20FF, FE20–FE2F). The first range's positive behavior is indirectly covered; four separate range branches are not. |
| `ft_utf8_transform` | `test_basic_utf8_transform_mixed_bytes_and_explicit_null` checks mixed ASCII/multibyte/binary-NUL transformation, exact-size output success, and one-byte-short output failure. | Main success and insufficient-capacity path are covered. No direct null-argument or malformed-UTF input body. Failure may leave a written output prefix; no all-or-nothing contract is established. |
| `ft_utf8_transform_alloc` | `test_basic_utf8_transform_alloc_lowercase`, `..._uppercase`, and `..._propagates_hook_error`. | Success and hook-produced invalid code point are covered. CMA allocation failure and malformed UTF-8 are not directly asserted. |
| `ft_utf8_next_grapheme` | No direct call in `test_basic_utf8.cpp`; `test_basic_utf8_grapheme_duplicate_combining_mark` indirectly checks one combining cluster via duplicate. `test_readline_utf8.cpp` exercises ReadLine's neighboring navigation API. | Exact-end and past-end cases are existing baseline IDs FND-04c.1/.2. Other argument/error and segmentation edge outcomes below are not established by these neighboring tests. |
| `ft_utf8_duplicate_grapheme` | `test_basic_utf8_grapheme_duplicate_combining_mark` asserts copied bytes and index advance for `e + U+0301`. | Ordinary success covered. Allocation failure is FND-04e.1; expected index behavior must reflect current source (it advances before `ft_span_dup` can fail). |

`adv_split` is the Advanced token segmentation API already audited in `advanced_core.md` (AC-05 is the empty-input gap). The ReadLine functions `rl_utf8_find_next_grapheme` / `rl_utf8_find_previous_grapheme` are separate internal declarations; `test_readline_utf8_navigation_preserves_combining_and_invalid_byte_boundaries` and `..._cursor_skips_ascii_prefix_without_crossing_combining_marks` cover those consumers, not a substitute for direct Advanced API coverage.

## Missing / strengthen candidates and baseline aliases

| Proposed case | Status | Independent setup and expected assertion | Exact source/body reason |
|---|---|---|---|
| ADV-UTF-01 | STRENGTHEN-existing | Directly assert lower/upper helper output for ASCII letters, punctuation, and a non-ASCII scalar. | Existing transform bodies cover representative ASCII mappings and uppercase preserves an emoji. This direct-helper assertion strengthens the indirect evidence; no separate missing behavior is proposed. |
| ADV-UTF-02a (FND-04b.p1 alias) | MISSING | `ft_utf8_transform` with one stray continuation byte `0x80` and explicit length 1; assert `FT_ERR_INVALID_ARGUMENT`. | Existing transform tests contain valid UTF-8 only. Decoder rejects this invalid leading byte and transform propagates the exact status. No assertion about a partially written output prefix without contract. |
| ADV-UTF-02b | MISSING | `ft_utf8_transform` with truncated lead byte `0xC3` and explicit length 1; assert `FT_ERR_OUT_OF_RANGE`. | Decoder sees a valid 2-byte lead whose sequence extends beyond the span; distinct status/branch from 02a. |
| ADV-UTF-03a | MISSING | `ft_utf8_transform(nullptr, 0, valid_output, capacity, hook)` returns `FT_ERR_INVALID_POINTER`; output sentinel unchanged. | Explicit first pointer guard; no matching body. |
| ADV-UTF-03b | MISSING | `ft_utf8_transform(valid_input, 0, nullptr, 0, hook)` returns `FT_ERR_INVALID_POINTER`. | Output-buffer null guard; no matching body. |
| ADV-UTF-03c (FND-04b.p2 alias) | MISSING | `ft_utf8_transform(valid_input, 0, sentinel_output, capacity, nullptr)` returns `FT_ERR_INVALID_POINTER`; output unchanged. | Hook null guard; FND-04b.p2 is this transform candidate. Status is explicit in the API implementation; no body. |
| ADV-UTF-04a | STRENGTHEN-existing | Directly assert true at endpoints and false adjacent to the U+0300–U+036F range. | The existing duplicate test already exercises one positive point from this range through `ft_utf8_next_grapheme`; boundary assertions strengthen it. |
| ADV-UTF-04b | MISSING | Assert positive range endpoints and neighboring negatives for U+1AB0–U+1AFF. | Separate explicit source range branch; no existing body reaches it. |
| ADV-UTF-04c | MISSING | Assert positive range endpoints and neighboring negatives for U+1DC0–U+1DFF. | Separate explicit source range branch; no existing body reaches it. |
| ADV-UTF-04d | MISSING | Assert positive range endpoints and neighboring negatives for U+20D0–U+20FF. | Separate explicit source range branch; no existing body reaches it. |
| ADV-UTF-04e | MISSING | Assert positive range endpoints and neighboring negatives for U+FE20–U+FE2F. | Separate explicit source range branch; no existing body reaches it. |
| ADV-UTF-05 | MISSING | Force the next CMA allocation to fail for `ft_utf8_transform_alloc("a", &output, hook)`; assert `FT_ERR_NO_MEMORY` and output sentinel unchanged. | One ASCII scalar gives code-point count 1 and allocation size 5; CMA failure is directly reachable before transform. Existing hook-error test covers post-allocation cleanup, not this allocation site. |
| ADV-UTF-06 | MISSING; output postcondition held | Malformed input to `ft_utf8_transform_alloc`; use stray `0x80` and assert `FT_ERR_INVALID_ARGUMENT`. | `ft_utf8_count` rejects malformed input before allocation and the exact status returns. Source leaves output pointer unchanged, but hold that postcondition until API contract review. This is separate from FND-04b.p1, which maps to transform itself (02a). |
| ADV-UTF-06a | MISSING | `ft_utf8_transform_alloc(nullptr, &output, hook)` returns `FT_ERR_INVALID_POINTER`. | Explicit input guard; no body. |
| ADV-UTF-06b | MISSING | `ft_utf8_transform_alloc(valid_input, nullptr, hook)` returns `FT_ERR_INVALID_POINTER`. | Explicit output-pointer guard; no body. |
| ADV-UTF-06c | MISSING | `ft_utf8_transform_alloc(valid_input, &output, nullptr)` returns `FT_ERR_INVALID_POINTER`. | Explicit hook guard; no body. |
| ADV-UTF-07 | MISSING (FND-04c.1 alias) | `ft_utf8_next_grapheme` starting exactly at `string_length`; expect `FT_ERR_OUT_OF_RANGE`, unchanged index and grapheme-length sentinel. | Explicit early guard; no direct body. |
| ADV-UTF-08 | MISSING (FND-04c.2 alias) | Same API starting past `string_length`; expect `FT_ERR_OUT_OF_RANGE`, unchanged index and grapheme-length sentinel. | Same guard (`index >= string_length`); distinct input boundary retained as existing baseline row, not a second count. |
| ADV-UTF-09 | MISSING | `ft_utf8_next_grapheme` with one stray `0x80` byte at first grapheme; assert `FT_ERR_INVALID_ARGUMENT` and unchanged index/length sentinels. | Initial `ft_utf8_next` error returns before output writes; no direct body. |
| ADV-UTF-10 | HELD semantics | Malformed sequence immediately after a valid first code point; first call currently returns success for the valid prefix and leaves index/length at that prefix. | Lookahead decode errors are swallowed by `break`; decide whether to test this as deliberate segmentation behavior or correct implementation before counting. |
| ADV-UTF-11 | STRENGTHEN-existing / possible semantic gap | Leading combining mark followed by a base character; lock down the current cluster boundary. | The algorithm always starts a grapheme with the code point at the current index, then absorbs following combining code points; it does not special-case orphan combining marks. No body establishes desired segmentation semantics. |
| ADV-UTF-12 (FND-04e.1 alias) | MISSING | Force `ft_span_dup` allocation failure on a valid grapheme; expect `FT_ERR_NO_MEMORY` and null output pointer. | Existing duplicate body covers success only. Source nulls output first, advances caller index via `ft_utf8_next_grapheme`, then allocates. Correct source behavior is an advanced index after allocation failure; do not assert rollback. |
| ADV-UTF-13a | MISSING | `ft_utf8_duplicate_grapheme` on a one-byte string, index 1 (exact end), live output sentinel; expect out-of-range, output reset to null, index remains 1. | Wrapper clears output before invoking next-grapheme; no direct duplicate failure-input body. |
| ADV-UTF-13b | MISSING | Same one-byte string, index 2 (past end), live output sentinel; expect out-of-range, output reset to null, index remains 2. | Distinct boundary input; no matching direct body. |
| ADV-UTF-14a | MISSING | `ft_utf8_next_grapheme(nullptr, 0, &index, &length)` returns `FT_ERR_INVALID_POINTER`; outputs unchanged. | Null string guard; no direct body. |
| ADV-UTF-14b | MISSING | Null `index_pointer` with valid string/length pointer returns `FT_ERR_INVALID_POINTER`. | Null index guard; no direct body. |
| ADV-UTF-14c | MISSING | Null `grapheme_length_pointer` with valid string/index returns `FT_ERR_INVALID_POINTER`. | Null length-output guard; no direct body. |
| ADV-UTF-14d | MISSING | `ft_utf8_duplicate_grapheme(nullptr, 0, &index, &output)` returns `FT_ERR_INVALID_POINTER`; index/output sentinels unchanged. | Null string guard occurs before output is cleared; no direct body. |
| ADV-UTF-14e | MISSING | Null `index_pointer` with valid string/output pointer returns `FT_ERR_INVALID_POINTER`; output sentinel unchanged. | Null index guard precedes output clear; no direct body. |
| ADV-UTF-14f | MISSING | Null `grapheme_pointer` with valid string/index returns `FT_ERR_INVALID_POINTER`; index unchanged. | Null output-pointer guard; no direct body. |

## Held implementation/contract questions

- `ft_utf8_transform` uses `input_length == 0` as a request to infer length with `ft_strlen_size_t`, so it cannot express an explicit empty counted span separately. Its null-argument status is source-defined as `FT_ERR_INVALID_POINTER`; its buffer write/rollback contract is not documented by these tests.
- `ft_utf8_transform_alloc` checks input, output pointer, and hook before counting. After allocation it runs the transform and frees the allocation on failure, but does not initialize caller output pointer on any early failure. Exact return statuses for null inputs are source-defined; only output-pointer state after non-null malformed input is held for contract review.
- Both transform APIs perform all required null checks before touching caller output storage. The new null-guard cases assert invalid-pointer status; they do not imply a broad rollback guarantee for later transform errors.
- `ft_utf8_next_grapheme` and `ft_utf8_duplicate_grapheme` each have three separately reachable null-argument guards. `duplicate_grapheme` validates all three pointers before setting `*grapheme_pointer` to null, so null-guard tests should preserve an output sentinel.
- `ft_utf8_next_grapheme` treats a malformed lookahead as a boundary, while a malformed first scalar is an error. This split is reachable and should be resolved as intended behavior before adding assertions.
- This implementation's “grapheme” grouping is a limited combining-mark rule, not full Unicode grapheme-cluster segmentation: only the five explicit combining ranges are absorbed. ZWJ emoji sequences, regional-indicator pairs, variation selectors outside those ranges, and Unicode-version completeness are outside the demonstrated contract; hold such expectations rather than treating them as straightforward missing cases.
- `ft_utf8_duplicate_grapheme` advances the index before allocating; on CMA failure, source leaves it advanced and resets output pointer to null. Revise FND-04e.1's generic “index contract” to assert the advanced index, or hold only that postcondition pending contract review.

## Count boundary

New, non-aliased missing registrations proposed here: **ADV-UTF-02a/b, ADV-UTF-03a/b/c, ADV-UTF-04b-e, ADV-UTF-05, ADV-UTF-06/06a-c, ADV-UTF-09, ADV-UTF-13a/b, ADV-UTF-14a-f** (**23**). ADV-UTF-07/.08 alias FND-04c.1/.2; ADV-UTF-12 aliases FND-04e.1; the aliases add **zero**. ADV-UTF-01/.04a strengthen existing coverage. FND-04b.p1 maps to ADV-UTF-02a; FND-04b.p2 maps to ADV-UTF-03c. ADV-UTF-10/.11 remain held for segmentation semantics; ADV-UTF-06 output-pointer postcondition is held. These are static findings only; source, tests, and builds were untouched.
