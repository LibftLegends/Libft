# Filesystem path and glob follow-up

[Verified Filesystem cases and current results](filesystem_implementation_batch.md) are recorded separately from this audit.

This static review compares the [public path wrappers](../../Modules/Filesystem/filesystem_path.cpp), [glob implementation](../../Modules/Filesystem/filesystem_glob.cpp), and [path](../../Test/Test/test_filesystem_path_helpers.cpp) and [glob tests](../../Test/Test/test_filesystem_glob.cpp). It adds 20 ordinary cases beyond the existing FPH and FSAPI entries.

## Path-result allocation

Record the reached allocation operation and its request size before ending the CMA controller. Check release of allocations made by that call. A size cap alone cannot isolate small storage allocations after allocating their larger heap string owner.

| ID | Independent failure | Fixture and required outcome |
|---|---|---|
| FPG-M01 | Initial normalization storage allocation | Normalize a six-byte single component. Allow the heap owner, then deny the first reallocation of null storage, which requests nine bytes. Require null and owner release. |
| FPG-M02 | Later normalization segment growth | Normalize two components of six and five bytes. The first buffer has capacity eight, and the separator fits before appending the second component. Deny the subsequent 17-byte reallocation. Require null and release of the original storage. |
| FPG-M03 | Right operand normalization owner allocation | Join two ordinary single components. Verify the left owner and buffer succeed, then deny the right owner allocation. Require no partial result and release of the left object and its buffer. |
| FPG-M04 | Growth while joining the normalized right operand | Use two ten-byte components. Allow both 17-byte normalization requests, then deny the 33-byte reallocation when appending the right component. Require null and both normalized paths released. FPH-27 owns the separate safe-join entrypoint. |
| FPG-M05 | Basename span duplication | Allow normalization of an ordinary multi-component path, then deny the exact basename-length-plus-one allocation before creating the final string owner. |
| FPG-M06 | Dirname normalization owner | Fail the first heap owner allocation through the dirname wrapper. Its implementation trims and returns the normalized string in place. There is no separate dirname span duplication in this wrapper. |
| FPG-M07 | Extension span duplication | Use a path with a nonempty extension. Fail the exact extension-length-plus-one allocation after normalization and confirm release of temporary storage. |
| FPG-M08 | Stem span duplication | Use an ordinary filename with an extension. Deny the basename-span allocation that the stem routine trims in place. Require null and release of the temporary normalized path. |
| FPG-M14 | Basename final owner allocation | Allow basename duplication, then deny the string owner in the owned-buffer adapter. Require release of the already allocated basename. |
| FPG-M15 | Extension final owner allocation | Allow extension duplication, then deny the string owner in the owned-buffer adapter. Verify the duplicated extension is freed. |
| FPG-M16 | Stem final owner allocation | Allow basename duplication and stem trimming, then deny the string owner. Verify release of the duplicated buffer. |

## Ordinary glob and allocation boundaries

| ID | Independent call or fixture | Expected result |
|---|---|---|
| FPG-M09 | Match a nonnull pattern against a null path. | False. The existing null case passes a null pattern and valid path. |
| FPG-M10 | Match an empty pattern against an empty path. | True. |
| FPG-M11 | Use a question-mark token where the path has a forward slash. | False. The token must consume a nonseparator character. |
| FPG-M12 | Match a literal filename whose path has a trailing forward slash. | True under the current trailing-separator rule. |
| FPG-M13 | Match 511 'a' bytes followed by 'Z' against *a*Z and fail the DP-row allocation. | The residual path remains 512 bytes after the leading-star dispatch. Observe the 1,026-byte allocation failure and false result. Removing the fault must restore the successful match. |
| FPG-M17 | Match an empty pattern against a nonempty ordinary filename. | False. |
| FPG-M18 | Use a question-mark token where the path has a backslash. | False. This exercises the second separator spelling independently. |
| FPG-M19 | Match a literal filename whose path has a trailing backslash. | True under the same trailing-separator rule. |
| FPG-M20 | Match 510 'a' bytes followed by 'Z' against *a*Z. Arm the allocation observer for the 511-byte residual path. | True with no heap allocation. This checks the stack-row boundary immediately below FPG-M13. |

The existing 1,025-byte glob body checks successful matching and a near miss. A failed allocation is reported as false by the boolean API, so FPG-M13 requires the exact allocation evidence in addition to the result.
