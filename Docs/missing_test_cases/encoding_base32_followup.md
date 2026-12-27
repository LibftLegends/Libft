# Base32 follow-up inventory

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The [third implementation batch](lifecycle_implementation_batch_2000.md#encoding_base32_followup-18) lists 18 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Focused comparison of Base32 registrations against the exact `FT_TEST` bodies in `Libft/Test/Test/test_encoding_base32.cpp` and the existing Encoding ledgers. This file records only distinct Base32 gaps not already registered in `encoding.md` or `encoding_remaining.md`. No source, test, or build files were changed or run.

## Newly identified registrations

The existing bodies reach the two-symbol branch without padding and all four supported tail widths with padding. The unpadded trailing-block path enters decoding under a different condition and has no direct success test at widths four, five and seven.

| ID | Single call | Required observation |
|---|---|---|
| EBT-01 | `encoding_base32_decode("MZXQ", 4, &size)` | Owned bytes `"fo"`, size two, trailing zero and successful TLS status. |
| EBT-02 | `encoding_base32_decode("MZXW6", 5, &size)` | Owned bytes `"foo"`, size three, trailing zero and successful TLS status. |
| EBT-03 | `encoding_base32_decode("MZXW6YQ", 7, &size)` | Owned bytes `"foob"`, size four, trailing zero and successful TLS status. |

## Existing registrations verified against test bodies

The following inventory rows remain uncovered by the actual Base32 bodies:

| Existing ID | Exact fixture / operation | Verification |
|---|---|---|
| EN-M14 | `encoding_base32_encode(nullptr, 1U)` | No Base32 encoder body supplies null with positive length. |
| EN-M15 | `encoding_base32_encode(&sentinel, FT_SYSTEM_SIZE_MAX)` for a one-byte sentinel | No size-boundary body; the source range guard returns before reading the sentinel. |
| EN-M16 | Base32 encode of a valid nonempty fixture while CMA allocation is capped to fail | No Base32 encoder allocation-failure body. |
| EN-M17 | `encoding_base32_decode(nullptr, 1U, &decoded_size)` | No Base32 decoder null-input body; current malformed input is nonnull. |
| EN-M18 | Base32 decode of a valid nonempty fixture while CMA allocation is capped to fail | No Base32 decoder allocation-failure body. |
| EN-M19 | `encoding_base32_decode("M=0=====", 8U, &decoded_size)` | No body reaches rejection of a non-padding symbol after padding has started. |
| EN-M20 | `encoding_base32_decode("M=======", 8U, &decoded_size)` | No body reaches the padded tail-width rejection. |
| EN-M21 | `encoding_base32_decode("MY=====", 7U, &decoded_size)` | No body reaches the padded block-width/count mismatch. |
| EN-M22 | Mutate a four-symbol valid tail so its last Base32 value has nonzero low four bits; for example decode `"MZXR===="` | Existing invalid-tail body exercises only the two-symbol tail low-bit guard. |
| EN-M23 | Mutate a five-symbol valid tail so its last Base32 value has nonzero low bit; for example decode `"MZXW7==="` | No body reaches the five-symbol tail low-bit guard. |
| EN-M24 | Mutate a seven-symbol valid tail so its last Base32 value has nonzero low three bits; for example decode `"MZXW6YR"` | No body reaches the seven-symbol tail low-bit guard. |
| EN-M25 | `encoding_base32_decode("M", 1U, &decoded_size)` | No body reaches the unsupported unpadded final-width fallback. |
| ER-M03 | `encoding_base32_encode(nullptr, 0U)` | No empty Base32 encode call; test encoder calls use nonempty buffers. |
| ER-M08 | `encoding_base32_decode(nullptr, 0U, &decoded_size)` | No empty Base32 decode call. |
| ER-M13 | `encoding_base32_decode("MY======", 8U, nullptr)` | No Base32 decode body omits the optional size pointer. |

Rows EN-M14–EN-M25 are already registered in `encoding.md`; ER-M03, ER-M08, and ER-M13 are already registered in `encoding_remaining.md`. They are listed here for Base32-only verification, not as new count rows.

## Covered behaviors checked

- `test_encoding_base32_roundtrip` round-trips six bytes (`"foobar"`) and checks the expected padded encoding.
- `test_encoding_base32_decode_rejects_invalid_character` rejects a non-Base32 character (`0`) after a valid full block and checks null result, invalid-argument error, and zero output size.
- `test_encoding_base32_roundtrip_full_groups_and_each_tail` covers a full eight-symbol group and valid final data widths 2, 4, 5, and 7 via source input lengths 5 through 9.
- `test_encoding_base32_lowercase_unpadded_and_invalid_tail_bits` covers lowercase unpadded decode and rejects nonzero unused bits for the two-symbol tail (`"MZXW6YTBOJ======"`), checking the error and zero output size.

## Unresolved items

The sample malformed-tail strings in EN-M22–EN-M24 are fixture candidates for the separately registered low-bit cases. Their decoder result should be null with `FT_ERR_INVALID_ARGUMENT` and zero output size. The source indicates distinct tail-width guards, and the actual test bodies cover only the two-symbol low-bit branch.

Strengthen `test_encoding_base32_decode_rejects_invalid_character` by seeding nonzero output size and recording the single result-buffer allocation and its cleanup before the controller ends. The valid preceding block ensures the test checks rollback after decoding has already begun.

**Three new ordinary registrations and one existing-body correction.**
