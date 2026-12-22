# Basic, Errno, and Advanced test fixture review

**Linux verification, 2026-12-18** — FND-03d.1, FND-03f.1 and FND-03g.1 passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

Each row specifies one missing `FT_TEST` registration. The evidence comes from the current implementations and existing test bodies. Native Windows compilation and execution remain pending.

## Basic conversion allocation failures

The conversion implementations in [advanced_wide.cpp](../../Modules/Advanced/advanced_wide.cpp) reset the output length before scanning and make one direct CMA result allocation after the scan. [test_basic_wstrlen.cpp](../../Test/Test/test_basic_wstrlen.cpp) tests successful conversion, invalid input, and null input. Its reverse-direction allocation failures call different APIs.

| Case ID | Operation and controlled failure | Assertions |
|---|---|---|
| FND-02a.1 | Call `ft_utf8_to_utf16` on a counted one-byte `A` with an output-length sentinel. Set the CMA allocation cap to `(2 * sizeof(char16_t)) - 1`. | The result is null and output length is zero. The CMA record shows a `2 * sizeof(char16_t)` request, the selected cap, `FT_ERR_NO_MEMORY`, and phase `allocation limit`. After restoring the cap, retry and assert the resulting `A`, terminating zero, and length 1. |
| FND-02b.1 | Call `ft_utf8_to_utf32` with the same counted input and a cap of `(2 * sizeof(char32_t)) - 1`. | The result is null and output length is zero. The record shows a `2 * sizeof(char32_t)` request, the selected cap, `FT_ERR_NO_MEMORY`, and phase `allocation limit`. The uncapped retry returns `A`, terminating zero, and length 1. |

Clear `g_cma_malloc_failure_for_test` immediately before each capped call, copy the record immediately after it, and reset the cap to zero before assertion or cleanup code. Free any returned owned buffer. Run these cases serially under the existing process-wide CMA cap fixture pattern.

## Errno lookup and output

The [registry test](../../Test/Test/test_errno_registry.cpp) asserts `INT32_MIN` and a small system code. [test_errno.cpp](../../Test/Test/test_errno.cpp) asserts null, normal, and long prefixes. None of those bodies asserts these three inputs.

| Case ID | Operation | Assertions |
|---|---|---|
| FND-03f.1 | Call `ft_strerror(INT32_MAX)`. Snapshot the result from `cmp_system_strerror(INT32_MAX)` before the public call because that helper can return runtime-managed storage. | The public result matches the platform fallback text by value, or `Unrecognized error code` if the helper returned null. Use the same native runtime for both calls without hard-coding localized Windows or C runtime text. See [errno_strerror.cpp](../../Modules/Errno/errno_strerror.cpp) and [Compatebility_system.cpp](../../Modules/Compatebility/Compatebility_system.cpp). |
| FND-03d.1 | Capture `ft_perror("", FT_ERR_IO)` using the existing in-process stderr descriptor pattern. | Success and an exact `: ` prefix followed by the error text and one newline. A nonnull empty string goes through the nonnull-prefix branch. |
| FND-03g.1 | Capture `ft_perror("first\nsecond", FT_ERR_IO)` in its own case. | Success and exact `first`, newline, `second: `, error text, final newline. Normalize platform newline representation for both line endings. |

For `ft_perror`, flush and save stderr, redirect to a small pipe, record the return code, restore the descriptor and close the writer before checking assertions or reading to EOF. These are in-process calls. The separate `ft_exit` cases still need their own Windows subprocess fixture.

## Advanced grapheme operations

[advanced_utf8.cpp](../../Modules/Advanced/advanced_utf8.cpp) checks `index >= length` before updating either output. [test_basic_utf8.cpp](../../Test/Test/test_basic_utf8.cpp) covers successful duplication of a combining sequence.

| Case ID | Operation | Assertions |
|---|---|---|
| FND-04c.1 | Call `ft_utf8_next_grapheme` with the counted one-byte `A`, start index 1, and a distinct grapheme-length sentinel. Also tracked as ADV-UTF-07. | Return `FT_ERR_OUT_OF_RANGE`, preserve index 1, and preserve the length sentinel. |
| FND-04c.2 | Repeat in an independent registration with start index 2. Also tracked as ADV-UTF-08. | Return `FT_ERR_OUT_OF_RANGE`, preserve index 2, and preserve the length sentinel. |
| FND-04e.1 | Call `ft_utf8_duplicate_grapheme` on counted `A` from index 0 with a live output sentinel and CMA cap 1. Also tracked as ADV-UTF-12. | Return `FT_ERR_NO_MEMORY` and clear output to null. The CMA record shows that `ft_span_dup` made the selected 2-byte request for one grapheme byte and a terminator. Restore the cap, retry from a fresh index 0, and assert copied bytes and index advance on success. |

The final case checks the allocation result and ownership. On allocation failure, the implementation has already advanced the caller's index in `ft_utf8_next_grapheme`. The README describes index advance and gives no failure-state guarantee. The historical rollback wording remains a contract question and adds no standalone registration.

Eight ordinary cases replace seven historical entries. Both boundary inputs are retained as independent cases. All one-for-one replacements preserve the total backlog, and splitting FND-04c adds one. Existing alias IDs add zero.
