# HTML writer follow-up cases

[Tree and writer results](html_tree_batch.md) record 74 new verified cases and two strengthened tests. The original audit follows.

The [string writer](../../Modules/HTML/html_string_writer.cpp), [file writer](../../Modules/HTML/html_writer.cpp), and [shared emitter](../../Modules/HTML/html_writer_internal.hpp) establish the output and failure boundaries. Test registration follows the [FT_TEST macro](../../Modules/System_utils/test_system_utils_runner.hpp) and [test source list](../../mk/test/sources.mk). The current [HTML test file](../../Test/Test/test_html.cpp) registers the file writer's exact output, successful short-write retry and zero-progress failure, regardless of which tests older logs recorded. The three basic registered string tests exercise the initial allocation failure, short output and literal attribute bytes.

For allocation failures, choose a bounded fixture and use the [CMA failure controller](../../Test/Test/test_cma_failure_injection.hpp) to prove the exact realloc size and release before cleanup. For writes, use the existing System_utils test hook with a real temporary regular file. Check close from a scoped seam, and reset injection before verifying real file contents or retrying. Reported close-error fixtures close the real descriptor once and then return the synthetic error.

| ID | Independent case | Expected outcome |
|---|---|---|
| HTML-WR-01 | Empty string serialization | Call html_write_to_string with a null list. Assert an allocated empty C string and release it. |
| HTML-WR-02 | First string growth failure | Use a small ordinary node with 65 text bytes. Allow the initial 64-byte buffer, deny the first 128-byte realloc and require null and release of the original allocation. |
| HTML-WR-03 | Null file path | Pass a populated valid node and null path. Require FT_ERR_INTERNAL before open. |
| HTML-WR-04 | Second string growth failure | Use a leaf named `p` with 123 text bytes. The 3-byte opening tag and text require 127 bytes including NUL, so the first realloc grows to 128. Appending `</` then requires 129 bytes including NUL. Deny that 256-byte realloc and require release of the current builder buffer. |
| HTML-WR-05 | Sibling output order | Serialize two independently linked leaf siblings with ordinary text. Verify the complete output bytes and order. |
| HTML-WR-06 | Mixed parent text with children | Serialize a parent containing short text and one child. Verify full opening line, indentation, child order and closing line. |
| HTML-WR-07 | Empty text versus absent text | Serialize a leaf with a non-null empty string. Require explicit opening and closing tags for that leaf. |
| HTML-WR-08 | File writer missing path parent | Use a test-owned nonexistent parent path and an ordinary leaf. Require FT_ERR_INTERNAL and no write hook call. |
| HTML-WR-09 | Empty file serialization | Use a null node list and a real test-owned regular output file with old bytes. Require success, zero write calls and an empty file after close. |
| HTML-WR-10 | Buffered file final flush error | Keep output below 16 KiB so no write occurs until the final flush. Fail its first native write with an ordinary hard error and require FT_ERR_INTERNAL and one close. |
| HTML-WR-11 | Large direct span write error | Use the same bounded long-text shape as the existing writer test. Allow its initial buffered prefix flush, then fail the first native write of the direct span. Require FT_ERR_INTERNAL, no footer write and one close. |
| HTML-WR-12 | Reported file close error | Complete an ordinary small file write, call the real close in a scoped test seam, and report a synthetic close failure. Require FT_ERR_INTERNAL and exact already-written file bytes. |
| HTML-WR-13 | Successful first string growth | Use a valid leaf with short text that exceeds the initial 64-byte output capacity. Require the exact output bytes and observe the expected 128-byte buffer growth. |
| HTML-WR-14 | String capacity exact fit | Choose a valid single-leaf output of length 63 bytes plus NUL. Require exact output and zero reallocations after the initial 64-byte allocation. |
| HTML-WR-15 | Skipped incomplete attribute | Use a short stack-owned fixture with an incomplete attribute followed by a valid one. Require serialization skips the incomplete attribute and retains the valid one. |

The current test named `test_html_write_to_string_escapes_attribute_values` asserts literal punctuation including quotes. It supplies evidence for the current byte behavior. The writer emits attribute/text bytes verbatim, and the two writers disagree on the placeholder for a null tag. A documented policy for literal markup versus escaped text and invalid tags is needed before changing those expectations.

**Count.** 15 ordinary cases. Runtime verification is pending.
