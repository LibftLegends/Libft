# Filesystem walk and temporary-path failure cases

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

This static review adds 19 cases, including three output lifecycle cases. It supplements the [walk and temporary-path evidence](filesystem_walk_temp_followup.md) and [prior API inventory](filesystem_api_coverage.md). Keep previously accepted callback and argument cases under their current IDs.

## Walk ownership and return precedence

Use ordinary fixture directories with a scoped observation at the compatibility enumeration boundary. The prefix-allocation case must observe a successful directory open before arming the allocator. Record opens and closes for the same streams and avoid forcing host permission failures.

| ID | Independent fixture and required outcome |
|---|---|
| FSAPI-P02 | Open a directory successfully, then deny the first path-prefix owner allocation. Require `FT_ERR_NO_MEMORY`, zero callbacks and a real close of the opened stream. The current wrapper returns `FT_ERR_INVALID_STATE` on this branch despite handling allocation failure. |
| FST-01 | Allow open, prefix construction and reading an ordinary child entry, then fail storage allocation for its child path. Require the exact allocation error, no callback for that entry, and release of the prefix and opened stream. |
| FST-02 | Allow one entry and successful callback, then have the adapter report an enumeration error. Require the exact read error, no further callback and one close. Keep the end-of-directory status distinct from a native read error. |
| FST-03 | Enumerate normally to completion, then report a close failure at the adapter boundary after closing the fixture stream. Require the close error with the complete callback set recorded. |
| FST-04 | Return a callback error and make cleanup report a distinct close failure. Require the callback error, no further callbacks and one close attempt on the same stream. |
| FST-05 | Allow the root open and a directory callback for a real child, then deny the child's open through the test seam. Require `FT_ERR_FILE_OPEN_FAILED`, no descendant callbacks and release of the parent's already acquired stream. |
| FST-06 | Walk an empty regular directory. Require success, zero callbacks after ignoring dot entries, and a single close. |

Callbacks that throw exceptions and symlink descent policy remain open. No callback-throw or native reparse fixture is assumed by these cases.

## Temporary path construction and adoption

Use a private fixture-temporary-directory provider. Track allocations by phase and operation. The API returns a candidate name, so verify failure and success without creating a file at the candidate path.

| ID | Independent fixture and required outcome |
|---|---|
| FST-07 | Deny initial prefix storage for a one-byte prefix and verify the three-byte reallocation attempt. Require `FT_ERR_NO_MEMORY`, prior output intact and no directory discovery attempted. |
| FST-08 | Allow initial storage for the same prefix and fail the subsequent suffix growth. Observe the reallocation started from the existing prefix buffer, with no directory discovery attempted. Require the allocation error and release of the prefix storage. |
| FST-09 | Use a long extension including its leading dot. Allow prefix and token construction, then fail allocation during extension append. Identify this append in the fixture because token length depends on time, process ID and counter. Require unchanged output, release of temporary storage and no directory lookup. |
| FSAPI-M08 | Let the compatibility provider select a directory, then deny duplication of its returned string. Verify the provider's exact request failed, `FT_ERR_NO_MEMORY` propagates through the public wrapper, no join occurs and the caller output stays intact. The direct compatibility case CPATH-20 stays separate. Native directory lookup fallback behavior is owned by Compatebility. |
| FST-10 | Allow the directory provider to return its owned native path and then fail allocation of the normalized directory owner during joining. Verify the native directory buffer and temporary name are freed and caller output is unchanged. The current wrapper maps this null result to invalid state. Require the allocation-specific error after fixing the status. |
| FST-11 | Complete all temporary-path construction, then fail the lock for moving the finished path into the existing thread-safe output string. Require the exact lock error and release of the temporary path and directory storage, with no generated path published. |
| FST-12 | Pass an extension that aliases the initialized output string. Use an ordinary separate prefix. Verify the returned basename retains the expected extension after output replacement. The existing alias test covers the prefix instead. |
| FST-L01 | Generate a temp path into a previously destroyed output string. Verify successful transition to initialized with an owned candidate path. The current parallel test already covers fresh output strings. |

## Split output publication

| ID | Independent fixture and required outcome |
|---|---|
| FST-13 | Begin with two distinct populated outputs, then fail normalization's heap allocation in `filesystem_split_path`. Require `FT_ERR_NO_MEMORY`, both original outputs intact and no new outstanding allocations. |
| FST-14 | Allow normalization of a path with a nonempty basename, then deny the separate basename storage request. Require both caller outputs intact and release of the normalized directory object. |
| FST-L02 | Split a normal two-component path into two distinct fresh strings. Require both to become initialized with the independently expected parent and basename. |
| FST-L03 | Split the same path into two distinct previously destroyed strings. Require both to reinitialize and own the expected values. |

The split wrapper currently ignores errors reported while destroying either old output before replacement. The expected two-output failure policy and a safe teardown seam remain open. No runtime tests, source fixes or test implementations were performed.
