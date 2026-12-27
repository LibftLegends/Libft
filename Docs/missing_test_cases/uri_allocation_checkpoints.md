# URI allocation checkpoints

[Verified URI results and case index](uri_implementation_batch.md) cover all 93 accepted cases. The review below records the original findings.

These are exact fixtures for existing allocation case IDs. The source allocates component copies through [`uri_assign_component`](../../Modules/URI/uri_internal.cpp). The parser handles failures after component reset, and normalization has no additional allocation before the assembled output. Use the ordinary one-shot operation in [the CMA test controller](../../Test/Test/test_cma_failure_injection.hpp).

| Existing case | Input and operation | Ordinary allocation attempt and requested bytes |
|---|---|---|
| URI-L03 | Parse `"https://user@example.test:8443/a?x=1#end"` and fail scheme. | 1st, six bytes. |
| URI-L04 | Same valid URI, fail userinfo. | 2nd, five bytes. |
| URI-L05 | Same valid URI, fail conventional host with an explicit port. | 3rd, 13 bytes. |
| URI-L06 | Same valid URI, fail port. | 4th, five bytes. |
| URI-L07 | Same valid URI, fail path. | 5th, three bytes. |
| URI-L08 | Same valid URI, fail query. | 6th, four bytes. |
| URI-L09 | Same valid URI, fail fragment. | 7th, four bytes. |
| URI-R04 | Parse `"https://user@[::1]:8443/a"` and fail bracketed host. | 3rd, six bytes. |
| URI-R05 | Same bracketed URI, fail bracketed port. | 4th, five bytes. |
| URI-R21 | Normalize `"http://example.test/a"` and fail the parser's path allocation. | 3rd, three bytes. No normalized result allocation is attempted. |
| URI-O05 | Normalize `"http://example.test/a"` and fail the assembled result after successful parse. | 4th, 22 bytes. The three parser component allocations succeeded before this attempt. |
| URI-O09 | Encode the single byte `' '` with slash preservation off. | 1st, four bytes. |
| URI-O17 | Decode `"%20"` with a nonzero decoded-size sentinel. | 1st, four bytes. |
| UPN-L06 | Parse `"https://example.test/path"` and fail the conventional no-port host branch. | 2nd, 13 bytes. |

Set up the input and controller before arming `TEST_CMA_FAILURE_ALLOCATE`. Record the callback sequence and requested sizes with a preallocated observer at callback entry because the stock controller counts attempts but stores sizes only for live blocks. Capture status, output state and live slots before teardown. For parse failure require all fields null, and for decode failure require decoded size reset to zero. A valid retry should return the specified components or result, which must be released while the controller is active.

The existing `test_uri_normalize_reuses_path_storage` uses input `"/foo/bar/.."`. Observe allocations of 12 bytes for the parser's path and five for the result `"/foo"`. Only the result may remain live after normalization. After releasing it the controller must return to the original baseline. This verifies storage reuse without inferring it from a size cap.

In the existing query allocation failure, key `"last"` selects `"value"`. Observe one six-byte attempt at the decoder allocation and zero live blocks on failure. Observe zero allocation attempts during the separate has-key call. Keep the existing return/error assertions, but capture them before running any later URI calls.

This sheet refines fixtures for 13 earlier cases and UPN-L06. It does not add registrations beyond the IDs in their owning inventories.
