# Encoding module missing-test ledger

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

Count-only, native-Windows source-to-test audit of the public `Encoding` functions and the three internal caller-buffer helpers declared by `encoding_internal.hpp`. Scope is ordinary invalid arguments, representable size boundaries, output/error state, and deterministic CMA allocation failures. It excludes exploit-oriented huge-memory conditions and does not infer a failure merely because a different codec has a similar test.

| Scope category | Functions counted |
|---|---|
| Public allocating codec APIs | Base64, Base32, Base64url, Hex, Percent encode/decode. |
| Public UTF-8 / diagnostics | `encoding_utf8_validate`, `encoding_utf8_next_codepoint`, `encoding_get_error`, `encoding_get_error_str`. |
| Internal caller-buffer helpers (not public header API) | `encoding_base64url_encode_into`, `encoding_base64url_decode_into`, and `encoding_hex_encode_into`; kept distinct from allocating public wrappers in the case ledger. |

No source or test files were changed. No builds or tests were run. Exact FT_TEST bodies in `Libft/Test/Test/test_encoding.cpp` and `test_encoding_base32.cpp` were reviewed; symbol search across `Libft/Test/Test` found no other direct calls to these Encoding APIs. `test_basic_utf8.cpp` exercises `ft_utf8_next` directly, which is not evidence for the Encoding wrapper’s thread-local error state or output guarantees.

## Public surface and existing body evidence

| API group | Implementation | Exact current FT_TEST evidence |
|---|---|---|
| Base64 and Base64url allocating encode/decode | Shared `encoding_base64_encode_internal`, `encoding_base64_decode_internal` plus public wrappers in `encoding.cpp` | `test_encoding_base64_roundtrip`, `test_encoding_and_compression_base64_agree_on_binary_payloads`, `test_encoding_base64url_without_padding`, `test_encoding_base64url_mixed_full_groups_and_short_tails`, `test_encoding_base64url_decode_rejects_standard_alphabet`, `test_encoding_base64_rejects_non_ascii_and_excess_padding` |
| Base64url caller-buffer encode/decode | Internal APIs in `encoding_internal.hpp`; `encoding_base64url_encode_into` and `encoding_base64url_decode_into` | `test_encoding_base64url_caller_buffer_checks_capacity` covers short/exact encode capacity, short/exact decode capacity, output-size reset on capacity failure, guard preservation, and URL alphabet rejection |
| Base32 allocating encode/decode | Public wrappers in `encoding.cpp` | `test_encoding_base32_roundtrip`, `test_encoding_base32_decode_rejects_invalid_character`, `test_encoding_base32_roundtrip_full_groups_and_each_tail`, `test_encoding_base32_lowercase_unpadded_and_invalid_tail_bits` |
| Hex allocating encode/decode | Public wrappers in `encoding.cpp` | `test_encoding_hex_roundtrip`, `test_encoding_hex_decode_rejects_invalid_input` |
| Hex caller-buffer encode | Internal API in `encoding_internal.hpp` | `test_encoding_hex_caller_buffer_checks_capacity` covers short/exact capacity, unchanged short-buffer output, and success under CMA cap |
| Percent encode/decode | Public wrappers in `encoding.cpp` | `test_encoding_percent_roundtrip`, `test_encoding_percent_decode_rejects_short_escape`, `test_encoding_percent_decode_preserves_literal_and_escaped_binary_bytes` |
| UTF-8 validate / next codepoint | Public wrappers around Basic helpers | `test_encoding_utf8_validate_accepts_valid_text`, `test_encoding_utf8_validate_rejects_invalid_text`, `test_encoding_utf8_validate_keeps_span_and_error_contract`, `test_encoding_utf8_next_codepoint_iterates` |
| Module error state | `encoding_get_error`, `encoding_get_error_str`; `g_encoding_error` is thread-local | Many tests assert `encoding_get_error`; no test body calls `encoding_get_error_str` or verifies per-thread isolation. |

## Independently runnable MISSING cases

Each row is one proposed standalone FT_TEST behavior. Related assertions within that case may verify return value, module error, output-size reset, unchanged output, and a valid retry. Shared helper rows should invoke each listed public wrapper so delegation is verified without duplicating one implementation branch.

| ID | Behavior for one FT_TEST | Source branch and why not already covered |
|---|---|---|
| EN-M01a | `encoding_base64_encode` rejects null input with positive length and returns null; `encoding_get_error()` is `FT_ERR_INVALID_ARGUMENT`. | `encoding_base64_encoded_size`; no Base64 null-input body. |
| EN-M01b | `encoding_base64url_encode` rejects null input with positive length and returns null; `encoding_get_error()` is `FT_ERR_INVALID_ARGUMENT`. | Same shared helper through the URL wrapper; no Base64url allocating null-input body. |
| EN-M02a | `encoding_base64_encode` rejects input length above the encoded-size arithmetic bound, returns null, and sets `FT_ERR_OUT_OF_RANGE` before reading input. | Shared size helper; a valid one-byte sentinel is safe because the null check and size bound both precede any input read. |
| EN-M02b | `encoding_base64url_encode` rejects input length above the encoded-size arithmetic bound, returns null, and sets `FT_ERR_OUT_OF_RANGE` before reading input. | Same shared size helper via URL wrapper; bound precedes the codec write. |
| EN-M03a | CMA failure in `encoding_base64_encode` returns null and sets `encoding_get_error()` to `FT_ERR_NO_MEMORY`. | Shared allocating implementation; use nonempty fixture and set cap after fixture setup. |
| EN-M03b | CMA failure in `encoding_base64url_encode` returns null and sets `encoding_get_error()` to `FT_ERR_NO_MEMORY`. | Same shared allocation site via distinct public wrapper; no returned-buffer encoder allocation failure is tested. |
| EN-M04 | `encoding_base64url_encode_into` rejects a null output pointer with invalid-argument error. | Dedicated output-pointer guard at function entry; no current caller-buffer test supplies null output. |
| EN-M05 | `encoding_base64url_encode_into` rejects null input with positive length and leaves output unchanged. | Shared size helper null-input guard; no caller-buffer null-input assertion. |
| EN-M06 | `encoding_base64url_encode_into` rejects an input-size overflow with out-of-range error and leaves output unchanged. | Shared size helper arithmetic guard; use nonnull output and a valid one-byte input sentinel. The output-pointer check, null-input check, and range check all precede any input read; existing caller-buffer case only checks ordinary short capacity. |
| EN-M07a | `encoding_base64_decode` rejects null input with positive length, sets output size to zero, and sets invalid-argument error. | Shared validator; current Base64 decode error bodies use nonnull malformed data. |
| EN-M07b | `encoding_base64url_decode` rejects null input with positive length, sets output size to zero, and sets invalid-argument error. | Same shared validator via URL wrapper; no null-input body. |
| EN-M08a | `encoding_base64_decode` rejects input length congruent to 1 modulo 4, resets output size, and reports invalid argument. | `encoding_base64_validate_input` length guard; no malformed-length test found. |
| EN-M08b | `encoding_base64url_decode` rejects input length congruent to 1 modulo 4, resets output size, and reports invalid argument. | Same length guard via URL wrapper; no malformed-length test found. |
| EN-M09 | Standard Base64 decoder rejects an invalid ASCII alphabet byte (for example `!`), resets output size, and reports invalid argument. | Validator’s table lookup rejection. Existing malformed Base64 tests cover a non-ASCII byte and excess padding; URL decoder covers standard `+`/`/` rejection, not this standard-alphabet failure. |
| EN-M10a | CMA failure in `encoding_base64_decode` returns null, resets output size, and sets no-memory error. | Shared decode allocation site; no Base64 decoder return-buffer CMA failure test. |
| EN-M10b | CMA failure in `encoding_base64url_decode` returns null, resets output size, and sets no-memory error. | Same allocation site via URL wrapper; use valid URL input and reset cap before checking outputs. |
| EN-M11 | `encoding_base64url_decode_into` rejects null `output_size` with invalid-argument error before writing. | Explicit first guard; existing caller-buffer test always supplies the output-size pointer. |
| EN-M12 | `encoding_base64url_decode_into` rejects null output, resets a valid output-size pointer to zero, and reports invalid argument. | Explicit output guard after output-size reset; no null-output assertion. |
| EN-M13 | `encoding_base64url_decode_into("==", 2, ...)` rejects padding count larger than computed decoded size, resets output size, and returns `FT_ERR_INVALID_ARGUMENT`. | `"==", 2` passes `encoding_base64_validate_input`: length remainder is 2 and its two padding characters do not exceed the validator's maximum of 2. It then reaches the separate `decoded_size < padding_count` check (`1 < 2`). No matching malformed-padding-count test. |
| EN-M14 | Base32 encoder rejects null input with positive length. | `encoding_base32_encode` preflight; no null-input body. |
| EN-M15 | Base32 encoder rejects length beyond its output-size arithmetic bound before reading input. | `encoding_base32_encode` bound; use a valid sentinel pointer and max length to reach the guard safely. |
| EN-M16 | CMA failure in Base32 encoder returns null and sets no-memory error. | Encoder allocation branch; no allocation-failure body. |
| EN-M17 | Base32 decoder rejects null input with positive length, resets output size, and reports invalid argument. | `encoding_base32_decode_internal` preflight; current invalid-input body uses a nonnull invalid alphabet character. |
| EN-M18 | CMA failure in Base32 decoder returns null, resets output size, and reports no-memory. | Decoder allocates before decoding; no allocation-failure body. |
| EN-M19 | Base32 decoder rejects a non-padding character after padding has started, with output size remaining zero. | `padding_started` guard; no such body. |
| EN-M20 | Base32 decoder rejects padding after a disallowed number of data symbols (for example `M=======`), returns null, leaves output size zero, and sets invalid-argument error. | Allowed tail-width guard (`block_index` must be 2, 4, 5, or 7); no matching body. |
| EN-M21 | Base32 decoder rejects a padding count that does not complete the final 8-symbol block (for example `MY=====`). | Separate `block_index + padding_count != 8` branch; no matching body. |
| EN-M22 | Base32 decoder rejects nonzero unused tail bits for the four-symbol tail. | `encoding_base32_decode_block` four-symbol low-bit check; mutate the last symbol of a valid four-symbol tail so its low four bits are nonzero. Current invalid-tail case uses a two-symbol tail. |
| EN-M23 | Base32 decoder rejects nonzero unused tail bits for the five-symbol tail. | Separate five-symbol low-bit check; mutate the last symbol of a valid five-symbol tail so its low bit is nonzero. No matching body. |
| EN-M24 | Base32 decoder rejects nonzero unused tail bits for the seven-symbol tail. | Separate seven-symbol low-bit check; mutate the last symbol of a valid seven-symbol tail so its low three bits are nonzero. No matching body. |
| EN-M25 | Base32 decoder rejects an unpadded final data width unsupported by the decoder (for example a one-symbol tail), resetting output size. | `encoding_base32_decode_block` fallback; current valid/invalid tail tests do not exercise an unsupported width. |
| EN-M26 | Hex encoder rejects null input with positive length and reports invalid argument. | `encoding_hex_encode` null guard; no matching body. |
| EN-M27 | Hex encoder rejects length above `FT_SYSTEM_SIZE_MAX / 2` before reading input. | `encoding_hex_encode` null guard then multiplication bound precede any read; use a valid one-byte sentinel and over-bound length. No size-boundary test. |
| EN-M28 | CMA failure in allocating Hex encoder returns null and reports no-memory. | Hex allocation branch; existing CMA-cap test calls only the allocation-free caller-buffer helper. |
| EN-M29 | `encoding_hex_encode_into` rejects null input with positive length, reports invalid argument, and leaves output unchanged. | Input side of the combined pointer guard; current caller-buffer test uses valid input. |
| EN-M30 | `encoding_hex_encode_into` rejects null output, reports invalid argument. | Output side of the combined pointer guard; current caller-buffer test supplies storage. |
| EN-M31 | `encoding_hex_encode_into` rejects arithmetic-overflow input length before multiplying and reports out-of-range. | With valid nonnull input/output, pointer guard completes first and `input_size > FT_SYSTEM_SIZE_MAX / 2` short-circuits before multiplication or input read. Current test covers ordinary insufficient capacity only. |
| EN-M32 | Hex decoder rejects null input with positive length, resets output size, and reports invalid argument. | `encoding_hex_decode` preflight; current invalid-body uses nonnull `0G`. |
| EN-M33 | Hex decoder rejects odd input length, resets output size, and reports invalid argument. | Separate modulo-2 preflight condition; current invalid-body has even length. |
| EN-M34 | CMA failure in Hex decoder returns null, leaves output size zero, and reports no-memory. | Hex decoder allocation branch; no allocation-failure body. |
| EN-M35 | Percent encoder rejects null input with positive length and reports invalid argument. | `encoding_percent_encode` pointer preflight; no matching body. |
| EN-M36 | Percent encoder rejects `FT_SYSTEM_SIZE_MAX` before reading input and reports out-of-range. | Null guard then explicit max-size guard precede the scan; a valid nonnull one-byte sentinel safely reaches the size check without read or huge allocation. |
| EN-M37 | CMA failure in Percent encoder returns null and reports no-memory. | Percent allocation branch; no allocation-failure body. |
| EN-M38 | Percent decoder rejects null input with positive length, resets output size, and reports invalid argument. | `encoding_percent_decode` preflight; no matching body. |
| EN-M39 | Percent decoder rejects `FT_SYSTEM_SIZE_MAX` before allocation/read and reports out-of-range with output size zero. | Null-input guard precedes explicit max-size guard; use a valid one-byte sentinel and max length, which returns before allocation or read. No boundary body. |
| EN-M40 | CMA failure in Percent decoder returns null, resets output size, and reports no-memory. | Percent decoder allocation branch; no allocation-failure body. |
| EN-M41 | Percent decoder rejects a present escape with a nonhexadecimal high nibble after a valid prefix, frees partial output, leaves output size zero, and reports invalid argument. | The nibble-table branch is distinct from the covered too-short `%` branch. |
| EN-M42a | `encoding_utf8_next_codepoint` rejects null input and sets Encoding error to `FT_ERR_INVALID_POINTER` without changing a valid cursor or output. | Wrapper directly stores `ft_utf8_next` result in module TLS; current wrapper test covers only valid iteration. |
| EN-M42b | `encoding_utf8_next_codepoint` rejects a null index pointer and sets Encoding error to `FT_ERR_INVALID_POINTER` without changing a valid output. | Separate null-parameter reason at delegated `ft_utf8_next` guard; no wrapper body. |
| EN-M42c | `encoding_utf8_next_codepoint` rejects a null codepoint pointer and sets Encoding error to `FT_ERR_INVALID_POINTER` without changing a valid cursor. | Separate null-parameter reason at delegated `ft_utf8_next` guard; no wrapper body. |
| EN-M43 | `encoding_utf8_next_codepoint` with index at or beyond span end reports out-of-range and leaves cursor/codepoint unchanged. | Delegated bounds guard; direct Basic tests do not verify Encoding wrapper error state/output contract. |
| EN-M44a | `encoding_utf8_next_codepoint` on a malformed lead byte returns `FT_ERR_INVALID_ARGUMENT`, stores that in Encoding TLS, and leaves cursor/codepoint unchanged. | Exact safe fixture: one byte `0xFF`, span length 1, index 0. `ft_utf8_detect_sequence` rejects the lead before any continuation read. Wrapper currently has success-only coverage. |
| EN-M44b | `encoding_utf8_next_codepoint` on a malformed continuation returns `FT_ERR_INVALID_ARGUMENT`, stores that in Encoding TLS, and leaves cursor/codepoint unchanged. | Exact safe fixture: two bytes `{0xC2, 'A'}`, span length 2, index 0. Lead declares a two-byte sequence within the span; continuation guard rejects `'A'`. This is a separate Basic source branch from malformed lead. |
| EN-M45 | `encoding_utf8_next_codepoint` on a truncated multibyte sequence returns `FT_ERR_OUT_OF_RANGE`, stores that in Encoding TLS, and leaves cursor/codepoint unchanged. | Exact safe fixture: one byte `0xC2`, span length 1, index 0. The expected two-byte sequence exceeds the supplied span before any continuation read. Wrapper currently has success-only coverage. |
| EN-M46 | `encoding_get_error_str` reflects the current Encoding error and then a subsequent success state. | Public diagnostic getter is declared in `encoding.hpp`, but no exact test body calls it. Assert against `ft_strerror(encoding_get_error())` rather than hardcoding platform text. |

## Provisional or excluded boundary

| ID | Candidate | Reason not counted |
|---|---|---|
| EN-P01 | Resolved in [EHP-10 and EHP-11](encoding_hex_percent_followup.md). | The production preallocation path should share a checked arithmetic helper. Fixtures use scalar counts only, without an input span or attempted allocation. |
| EN-X01 | Source-only HOLD: Base64url caller-buffer capacity proof consistency. | The capacity preflight derives the write count from global padding, while the byte writer derives output bytes from per-group positions. Confirm the preflight proof agrees with the writer and that validation completes before mutation. This note is source-level only; it intentionally contains no triggering input, capacity recipe, or reproduction. It is not a test-count row. |

## Count and lineage

- **MISSING: 55 cases** (EN-M01a/b, EN-M02a/b, EN-M03a/b, EN-M04–EN-M06, EN-M07a/b, EN-M08a/b, EN-M09, EN-M10a/b, EN-M11–EN-M43, EN-M44a/b, EN-M45–EN-M46).
- **Former provisional EN-P01:** resolved by the two checked-size cases in the broader review.
- **Covered behavior is not counted:** current padded Base64 roundtrip and binary agreement; Base64url padded/unpadded tails and URL alphabet rejection; URL caller-buffer capacity and guard checks; Base32 valid input test loops lengths 5–9, covering a full 8-symbol group and valid final data widths 2, 4, 5, and 7, plus lowercase/unpadded decode, invalid alphabet, and invalid low bits for the two-symbol tail (`MZXW6YTBOJ======`); Hex and Percent roundtrips, one invalid Hex digit, short Percent escape, binary percent decoding; UTF-8 validator invalid/success/span semantics and successful codepoint iteration.
- The older grouped rows ENO-O01–O05 correspond to the covered behaviors above. ENO-O06 and ENO-O07 were historically MISSING and are retired as grouped identities: O06 is replaced by wrapper pointer/index/malformed/truncated cursor cases EN-M42a–c, EN-M43, EN-M44a/b, and EN-M45; O07 is replaced by independently runnable allocation cases EN-M03a/b, EN-M10a/b, EN-M16, EN-M18, EN-M28, EN-M34, EN-M37, and EN-M40. Percent-expansion arithmetic follows the two pointer-free tests that replace EN-P01. ENO-O08 was historically PROVISIONAL, so it contributes no subtraction to the MISSING subtotal; its former capacity-matrix uncertainty has been reviewed and the current capacity cases are covered, while pointer/overflow gaps are MISSING EN-M04–M06, EN-M11–M13, and EN-M29–M31. Source-only HOLD EN-X01 is separate and does not change arithmetic. ENO-O01–O05 are covered parent IDs, not additional tests. This focused ledger is not an edit to the historical module-count matrix.

## Evidence reviewed

- Sources: `Libft/Modules/Encoding/encoding.hpp`, `encoding_internal.hpp`, `encoding.cpp`, `README.md`; delegated UTF-8 validation/cursor behavior in `Libft/Modules/Basic/utf8.hpp`, `basic_utf8_validate.cpp`, and `basic_utf8_decode.cpp`.
- Exact Encoding tests: `Libft/Test/Test/test_encoding.cpp` and `test_encoding_base32.cpp`.
- Cross-prefix search: `rg` across `Libft/Test/Test` for Encoding API symbols; no additional direct Encoding API FT_TEST bodies were found. Basic UTF-8 tests call the lower-level Basic API and do not establish wrapper TLS assertions.

The [broader Encoding review](encoding_module_review.md) reconciles this initial slice with the public/internal addenda and the exact allocation fixtures.
