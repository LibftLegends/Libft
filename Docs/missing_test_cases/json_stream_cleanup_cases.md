# JSON stream initialization cleanup cases

[JSON streaming draft registrations](json_stream_drafts.md) are awaiting compilation and execution. The original audit follows.

The callback reader allocates its optional mutex during initialization, then allocates the input buffer. Four convenience wrappers create a local C reader and return directly when initialization fails. A failed buffer allocation therefore needs an explicit cleanup rule. These cases distinguish first initialization, replacement of an existing reader, and wrapper-local ownership.

| ID | Independent test |
|---|---|
| JSI-01 | Deny initial buffer allocation on a fresh direct callback reader after its mutex is created. Require the precise buffer failure and no live owned allocation after the applicable reader cleanup contract. JSR-02 selects replacement of a live reader. |
| JSI-02 | Deny the same input buffer allocation through the free callback parser wrapper on ordinary valid input. Require null result and no retained temporary reader mutex. |
| JSI-03 | Deny the same allocation through the free file parser wrapper with an existing valid temporary file. Require null result, no retained reader mutex, and the caller's file still open. |
| JSI-04 | Deny the same allocation through the callback event wrapper. Require a failing status, zero event callbacks, and no retained temporary reader mutex. |
| JSI-05 | Deny the same allocation through the file event wrapper. Require a failing status, zero event callbacks, no retained temporary reader mutex, and caller file ownership. |
| JSI-06 | Deny the recursive mutex's native allocation during direct callback-reader initialization. Require exact native hook consumption, no published buffer or mutex, outer allocation cleanup and valid retry. |
| JSI-07 | Initialize a callback reader and fail the next reader lock during direct traversal. Require a failing status, no read or event callbacks, and callable traversal after clearing the override. |
| JSI-08 | Initialize a callback reader and fail the reader lock during direct tree parsing. Require a null result without reading bytes. Restore the hook and verify the buffer remains usable for a valid parse. |

Use the [CMA test controller](../../Test/Test/test_cma_failure_injection.hpp) and verify the actual input-buffer request after mutex allocation. Its size must be distinct from the ordinary mutex allocation sizes if a size filter is used. A live allocation balance assertion must happen before controller teardown. The file wrapper takes a caller-owned `FILE *`; verify its usability before closing it in the test. The [stream implementation](../../Modules/JSon/json_stream_reader.cpp) provides the source evidence, and the [stream behavior inventory](json_stream_broader_followup.md) covers separate refill, allocation growth, and reader replacement.

**Count.** Eight cases, including six lifecycle and owned-initialization cases.
