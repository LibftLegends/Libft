# Compatebility temporary path and comparison follow-up

See [implementation and verification results](compat_directory_batch.md) for the current status of this original plan.

This follow-up adds **10 ordinary MISSING cases** and no historical MISSING retirements. It supplies test designs for the Windows fallback previously grouped under CPATH-22. The native test hooks are now available in test builds.

The [path adapter](../../Modules/Compatebility/Compatebility_file_path.cpp) was matched to the [direct translation tests](../../Test/Test/test_compatebility_path_translation.cpp), [direct slash tests](../../Test/Test/test_compatebility_file_path.cpp), [File path comparison tests](../../Test/Test/test_file_path_equal.cpp), and [existing canonicalization inventory](compat_path_canonicalization.md).

## Windows temporary directory

Use a narrow shim for the Windows system call and fixture-controlled environment lookups. Setting the process environment alone cannot prove that the fallback ran, because the Windows API may itself read the environment before returning. Verify the values observed at each lookup. For each success seed the caller's output with a borrowed sentinel before invoking the adapter, assert the returned text and its terminator, and free only the returned CMA allocation.

| ID | Test and assertion |
|---|---|
| CPT-01 | Make the native query return zero with all three alternate variables nonempty. Assert `TMPDIR` wins and the two later variables are not queried. |
| CPT-02 | Make the native query return zero and `TMPDIR` return an empty string. Assert nonempty `TEMP` wins over `TMP`. |
| CPT-03 | Make the native query return zero with `TMPDIR` absent and `TEMP` empty. Assert nonempty `TMP` is selected. |
| CPT-04 | Make the native query return zero with all alternates absent. Assert the default is `.`. |
| CPT-05 | Return a valid native path while each alternate is nonempty. Assert the native path wins with zero environment lookups. |
| CPT-06 | Return a valid native path at the maximum accepted length. Assert all bytes and the terminator are copied with no fallback. |
| CPT-07 | Make the native query report an insufficient buffer by returning a required length above the accepted maximum. Assert it reaches the first available environment fallback and does not publish contents from the rejected buffer. |
| CPT-08 | Reach the Windows environment fallback, then fail allocation of the selected nonempty string. Assert no-memory, null output, and no attempt to use a lower-priority alternate. CPATH-20 stays with the ordinary selected-path allocation failure before any Windows fallback. |

## Direct comparisons

These are checks of the low-level string comparison. File normalizes paths before calling it, and those normalization cases stay with File.

| ID | Test and assertion |
|---|---|
| CPT-09 | Compare one non-null path with a proper prefix of that path. Assert false through the ending-length check. |
| CPT-10 | On Windows, compare strings that differ only by a slash direction. Assert false at this layer. Native and portable path translation is already covered separately by the translation matrix. |

The Windows translation tests explicitly expect a leading separator to be removed before translation to native form. Several native file adapters use this transform before opening or modifying a path. Confirm the intended root, drive, and network-share path contracts at those call sites before changing the transform or adding new ownership assertions. On POSIX, the canonical adapter currently returns not-found for every native `realpath` failure. Keep the error contract and literal-backslash output work open under the canonicalization review.
