# Base64 and Base64url follow-up inventory

[Windows verification and case index](encoding_implementation_batch.md) covers all 105 planned cases and five earlier test corrections. The inventory below records the original review.

The [third implementation batch](lifecycle_implementation_batch_2000.md#encoding_base64_followup-4) lists 4 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Native-Windows, inventory-first review of the public Base64 and Base64url overloads and their output/error-state paths. This file records only distinct outcomes not already listed in `encoding.md` or `encoding_remaining.md`. Existing test bodies were read directly; no builds or tests were run and no source or test files were changed.

## Additional independently runnable cases

Each row is one public input/operation. Assert the decoded bytes, returned allocation, output size, and `encoding_get_error() == FT_ERR_SUCCESS`; free returned buffers with `cma_free`.

| ID | One-test behavior / exact fixture | Why uncovered |
|---|---|---|
| EBF-M01 | `encoding_base64_decode("Zg", 2, &decoded_size)` returns `{'f'}` with size 1. | Standard Base64 decoder accepts an unpadded two-symbol tail; the existing standard decoder roundtrip and binary-agreement bodies decode encoder-produced padded strings. |
| EBF-M02 | `encoding_base64_decode("Zm8", 3, &decoded_size)` returns `{'f', 'o'}` with size 2. | Standard Base64 decoder accepts an unpadded three-symbol tail; the existing standard decoder bodies do not pass an unpadded value. This is a separate final-width branch from EBF-M01. |
| EBF-M03 | `encoding_base64url_decode("-_8=", 4, &decoded_size)` returns `{0xFB, 0xFF}` with size two. | The allocating URL decoder's positive bodies use unpadded data. ER-M12 uses a padded input made solely from the common alphabet and omits the output-size pointer. The existing `decode_into` test is a separate caller-buffer API. |
| EBF-M04 | `encoding_base64url_encode_into` with bytes `{0xFB, 0xFF}`, padded output and five writable bytes. | Require `"-_8="`, the terminator, an unchanged guard and success. The existing caller-buffer encoder passes `FT_FALSE`. |
| EBF-M05 | `encoding_base64url_decode_into("-_8", 3, output, 2, &decoded_size)` with three bytes of storage. | Require the two decoded bytes, size two and an intact guard. The existing body uses the unpadded input only for capacity rejection and padded input for success. |
| EBF-M06 | `encoding_base64url_encode(nullptr, 0, FT_TRUE)`. | Require an allocated empty C string and success. ER-M02 retains the independent unpadded call. |

For EBF-M04 and EBF-M05, check the return and Encoding TLS status and use a CMA observer to check zero allocation attempts. The allocating cases own their returned allocations and free them after capturing the result.

## Unresolved items

None identified within the requested Base64/Base64url public-overload and ordinary output/error-state scope. Existing missing cases and source-only HOLD remain tracked in the two parent inventories; this follow-up does not duplicate or reconcile their counts.

## Count

- **MISSING follow-up: six independently counted cases** (EBF-M01–EBF-M06).
