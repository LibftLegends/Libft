# Encoding remaining uncounted outcomes

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

Supplemental read-only audit of Encoding outcomes that were not included in the accepted case set in `encoding.md`. Keep these entries separate: this file does not revise the accepted ledger’s 55 MISSING / 1 PROVISIONAL totals or any historical module matrix. The listed MISSING-ADDENDUM cases need owner decision before promotion into an authoritative subtotal.

The audit used the native Windows source tree. No source/tests/builds were changed or run. Exact direct Encoding calls were found only in `test_encoding.cpp` and `test_encoding_base32.cpp`; Basic UTF-8 test bodies exercise lower-level functions, not Encoding TLS.

## Public allocating APIs: documented empty input

The README describes these as binary/text codecs and the source accepts null input when size is zero. Empty behavior is currently absent from exact Encoding test bodies. Each row is a separate public API outcome; it should assert a nonnull returned allocation, success TLS, zero decoded size where applicable, the empty encoded C string for encoders, and `cma_free` cleanup.

| ID | Status | One-test behavior / expected body assertions | Source path and dedup note |
|---|---|---|---|
| ER-M01 | MISSING-ADDENDUM | `encoding_base64_encode(nullptr, 0)` succeeds and returns an empty C string. | Shared encoder computes size 0, allocates terminator storage, and writes `output[0]`; distinct public wrapper from Base64url. |
| ER-M02 | MISSING-ADDENDUM | `encoding_base64url_encode(nullptr, 0, FT_FALSE)` succeeds and returns an allocated empty C string. | EBF-M06 owns the distinct padded call. |
| ER-M03 | MISSING-ADDENDUM | `encoding_base32_encode(nullptr, 0)` succeeds and returns an empty C string. | Zero remainder skips all input reads; encoder allocates one byte for terminator. |
| ER-M04 | MISSING-ADDENDUM | `encoding_hex_encode(nullptr, 0, FT_FALSE)` succeeds and returns an empty C string. | Null is allowed for zero length, and `encoding_hex_write` writes the terminator without reading input. |
| ER-M05 | MISSING-ADDENDUM | `encoding_percent_encode(nullptr, 0)` succeeds and returns an empty C string. | Pointer guard accepts zero length; scan/copy loops are skipped and the terminator is written. |
| ER-M06 | MISSING-ADDENDUM | `encoding_base64_decode(nullptr, 0, &decoded_size)` succeeds with a nonnull return and `decoded_size == 0`. | Shared decode helper accepts null/zero, allocates its one-byte minimum, and processes no input. |
| ER-M07 | MISSING-ADDENDUM | `encoding_base64url_decode(nullptr, 0, &decoded_size)` succeeds with a nonnull return and `decoded_size == 0`. | Distinct public URL wrapper to shared decoder; no empty-input body. |
| ER-M08 | MISSING-ADDENDUM | `encoding_base32_decode(nullptr, 0, &decoded_size)` succeeds with a nonnull return and `decoded_size == 0`. | Decoder allocates its one-byte minimum, skips loops, and stores the terminal zero byte. |
| ER-M09 | MISSING-ADDENDUM | `encoding_hex_decode(nullptr, 0, &decoded_size)` succeeds with a nonnull return and `decoded_size == 0`. | Zero length passes pointer/parity guards and allocates one byte. Do not assert decoded byte contents when size is zero. |
| ER-M10 | MISSING-ADDENDUM | `encoding_percent_decode(nullptr, 0, &decoded_size)` succeeds with a nonnull return and `decoded_size == 0`. | `ft_memchr(nullptr, '%', 0)` returns null before pointer conversion/read (`basic_memchr.cpp` checks zero size first); no input is copied or read. |

## Allocating decoders: omitted optional output size

The public signatures make `output_size` optional; each body skips only the size write and still decodes. Existing direct bodies always pass a size pointer. Use one-byte valid input and assert returned bytes plus `encoding_get_error() == FT_ERR_SUCCESS`; free the allocation. These are separate wrapper behaviors even where implementations share a helper.

| ID | Status | One-test behavior / exact body result | Source path |
|---|---|---|---|
| ER-M11 | MISSING-ADDENDUM | `encoding_base64_decode("Zg==", 4, nullptr)` returns bytes `{'f'}` and succeeds. | Shared Base64 decoder skips output-size assignment when pointer is null. |
| ER-M12 | MISSING-ADDENDUM | `encoding_base64url_decode("Zg==", 4, nullptr)` returns bytes `{'f'}` and succeeds. | Distinct public URL wrapper to shared decoder. |
| ER-M13 | MISSING-ADDENDUM | `encoding_base32_decode("MY======", 8, nullptr)` returns bytes `{'f'}` and succeeds. | Base32 decoder conditionally writes final size. |
| ER-M14 | MISSING-ADDENDUM | `encoding_hex_decode("66", 2, nullptr)` returns bytes `{'f'}` and succeeds. | Hex decoder conditionally writes final size. |
| ER-M15 | MISSING-ADDENDUM | `encoding_percent_decode("%66", 3, nullptr)` returns bytes `{'f'}` and succeeds. | Percent decoder conditionally writes final size. |

Do not duplicate these with empty-input rows: omitted size and empty input are separate public-call conditions, and these rows intentionally use nonempty valid data to prove successful decoding without the optional output.

## Internal caller-buffer variants

These are internal APIs from `encoding_internal.hpp`, kept separate from public allocating wrappers. Accepted `encoding.md` already counts null/size/capacity guards and `==` padding-count rejection; this section adds only outcomes not represented there.

| ID | Status | One-test behavior / exact body result | Source and dedup note |
|---|---|---|---|
| ER-M16 | MISSING-ADDENDUM | `encoding_base64url_encode_into(nullptr, 0, FT_FALSE, output, 1)` succeeds and writes only the C-string terminator. | Empty input is accepted by the shared size helper; output capacity 1 is sufficient. Distinct from existing nonempty exact-fit caller-buffer test. |
| ER-M17 | MISSING-ADDENDUM | `encoding_base64url_decode_into(nullptr, 0, output, 0, &decoded_size)` succeeds and sets `decoded_size` to zero without changing the caller buffer. | Unlike allocating decoders, this helper requires nonnull output and output-size pointers. Its zero decoded size fits capacity zero; validator and byte writer process no bytes. |
| ER-M18 | MISSING-ADDENDUM | `encoding_hex_encode_into(nullptr, 0, FT_FALSE, output, 1)` succeeds and writes only the terminator. | Null/zero input passes pointer guard; one-byte capacity exceeds required encoded bytes and terminator. |
| ER-M19 | MISSING-ADDENDUM | `encoding_base64url_decode_into(nullptr, 1, output, sizeof(output), &decoded_size)` returns `FT_ERR_INVALID_ARGUMENT`, sets Encoding TLS to the same status, zeroes size, and leaves output unchanged. | Dedicated caller-buffer wrapper validation outcome. Allocating URL decoder’s EN-M07b tests the shared validator but not caller-buffer mutation/size contract. |
| ER-M20 | MISSING-ADDENDUM | `encoding_base64url_decode_into("A", 1, output, sizeof(output), &decoded_size)` returns `FT_ERR_INVALID_ARGUMENT`, sets matching Encoding TLS, zeroes size, and leaves output unchanged. | The length-mod-4 validator branch through this internal wrapper. Allocating URL decoder’s EN-M08b does not assert caller-buffer result-state. |
| ER-S01 | STRENGTHEN-EXISTING | Extend `test_encoding_base64url_caller_buffer_checks_capacity` after its `"+/8="` failure: assert return and `encoding_get_error()` are `FT_ERR_INVALID_ARGUMENT`, decoded size is zero, and all output bytes remain unchanged. | The existing body already calls this exact decode-into alphabet-rejection path. `encoding_base64url_decode_into` validates then invokes `encoding_base64_decode_bytes`; the URL alphabet check rejects before output writes. Do not count as a separate MISSING input case. |

Hex caller-buffer null pointer and arithmetic-overflow outcomes are already accepted as EN-M29–M31; Base64url caller-buffer output-pointer, null-size-pointer, output-capacity, and padding-count guard outcomes are already EN-M04/M11/M12/M13. No duplicate rows are added here.

## Encoding error TLS isolation

| ID | Status | One-test behavior / exact status and synchronization | Source and body evidence |
|---|---|---|---|
| ER-M21 | MISSING-ADDENDUM | Prove `g_encoding_error` is isolated per thread without assertion races: main calls valid validation to establish `FT_ERR_SUCCESS`; one worker calls `encoding_utf8_validate(nullptr, 1)`, stores its returned status and `encoding_get_error()` into worker-owned fields, then leaves that failure as its final Encoding call and exits. Main joins, captures its own `encoding_get_error()` into a local before any reset, then may call valid validation to restore main TLS. Afterward assert worker result/getter are `FT_ERR_INVALID_ARGUMENT` and the captured main getter is `FT_ERR_SUCCESS`. The negative oracle is explicit: with process-global error storage, main's pre-reset captured getter would be `FT_ERR_INVALID_ARGUMENT`. | `encoding.cpp` defines `static thread_local int32_t g_encoding_error`. No exact Encoding test starts a worker and checks wrapper TLS. Worker writes result fields only; main reads after `join()`. Thread exit discards worker TLS naturally; resetting before join/capture would mask a process-global regression and is prohibited. |

## Source-only security HOLD

`EN-X01` remains the only security/source HOLD and is already recorded in `encoding.md`: caller-buffer capacity preflight derives write count from global padding, while the byte writer derives output bytes from per-group positions. Verify agreement and validation-before-mutation from source review only. Do not add a trigger, capacity recipe, executable input, or reproduction. This HOLD changes no case totals.

## Reconciliation boundary

- **MISSING addendum: 21 independently counted cases** (ER-M01–ER-M21), separate from the accepted `encoding.md` base subtotal of 55.
- **STRENGTHEN addendum: 1 existing body** (ER-S01), also separate from the base ledger.
- The addendum subtotal is not reconciled into `encoding.md` or `missing_test_case_count.md` arithmetic.
- The rows are independent outcomes not duplicated by accepted encoding IDs, except ER-S01, which is an assertion-strengthening note for an already exercised path.
- Exact existing direct Encoding bodies were reviewed in `test_encoding.cpp` and `test_encoding_base32.cpp`; no empty input, absent optional size, or Encoding TLS isolation assertions were found.
