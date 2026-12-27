# System_utils file-copy and permission helpers

[Verified cases and platform coverage](system_utils_implementation_batch.md#file-copy-and-permissions) are recorded separately from this original audit.

This review adds **18 ordinary MISSING cases** and **one existing-body correction**, with no historical MISSING retirements. The [file helper implementation](../../Modules/System_utils/System_utils_file_utils.cpp) was matched to the [direct file helper tests](../../Test/Test/test_system_utils_file_utils.cpp), [copy error tests](../../Test/Test/test_system_utils_file_copy_errors.cpp), and [compatibility preflight audit](compat_file_io.md).

Use ordinary disposable fixture files and directories. Record failure by operation and descriptor or directory-stream identity. Cleanup should run before assertions can exit. POSIX behavior is source-reviewed under the current Windows-only execution requirement.

## Descriptor copy

Existing bodies cover ordinary binary copying, a transfer larger than one regular-file buffer, a nonregular destination, and alias preflight. The [descriptor I/O inventory](system_utils_file_io.md) owns the lower-level short-write and retry rules. The cases below verify what the copy caller does after setup or transfer fails.

| ID | Test and assertion |
|---|---|
| SUF-01 | Pass null destination with a valid source. Assert failure without opening the source. |
| SUF-02 | Open an ordinary source successfully and fail opening the destination. Assert failure and exactly one close of the source. |
| SUF-03 | Copy a shorter ordinary source over a longer existing destination. Assert the exact new bytes and EOF with no stale tail. The analogous File caller uses a different public entry point and transfer loop. |
| SUF-04 | Let both opens and destination preparation succeed, then fail a native read after a completed chunk. Assert failure, no additional write, and closure of both descriptors. |
| SUF-05 | Read one complete chunk and then fail its native write. Assert the read happened, no next read is attempted, and both descriptors close. |
| SUF-06 | Finish the copy successfully and fail the source close. Assert failure and that destination close is still attempted. |
| SUF-07 | Finish the copy and close the source successfully, then fail destination close. Assert failure and the destination-close attempt. |

Use real short input and fake late errors, or an exact syscall shim. An injected error at the higher-level return that never opens the descriptors cannot prove their ownership or cleanup. Regular destination preparation truncates before copying. A later copy error can leave the destination partially written. Establish whether the helper should document that behavior or provide a stronger preservation guarantee.

## Directory copy

The current tests cover copying a nested structure, merging with existing subtrees, preserving unrelated files, and rejecting a target inside the source. These cases isolate additional cleanup and allocation paths.

| ID | Test and assertion |
|---|---|
| SUF-08 | Pass a null destination with a valid directory source. Assert failure before source inspection, separately from the null-source guard. |
| SUF-09 | Supply an ordinary file as the source. Assert failure and verify the destination root was never created. |
| SUF-10 | Let source validation succeed and fail destination root creation. Assert failure before opening the source for enumeration. |
| SUF-11 | Permit source child-prefix construction and fail allocation during destination child-prefix construction. Assert both strings release on return and no enumeration handle is opened. |
| SUF-12 | Prepare both prefixes and then fail opening a verified source directory for enumeration. Assert failure, no directory reads, and no close of an unopened stream. |
| SUF-13 | Open enumeration successfully and fail appending a child name to a path after a valid directory entry is read. Assert failure, closure of the source stream, and no attempted copy of that child. |
| SUF-14 | Report a terminal enumeration error after successful stream open. Assert failure with one close and no subsequent entry processing. |
| SUF-15 | Encounter a child directory but fail creating or reusing its destination directory. Assert the parent stream is released and no recursive enumeration begins for that child. |
| SUF-16 | Complete successful enumeration and report a close error through the compatibility boundary. Assert directory copy fails. The compatibility adapter still needs policy for forwarding some native close errors. |

The directory copy preflight checks the destination root and its ancestors. When it sees entries of an unknown or link type during recursion, it can follow the path to decide whether to descend. Review the intended link policy and tracking of visited directories. The current review covers ordinary directories and controlled errors.

## Permission adapters

| ID | Test and assertion |
|---|---|
| SUF-17 | Ask the public permission-inspection helper to read a missing fixture path with a populated output sentinel. Assert failure and unchanged output. |
| SUF-18 | Change permissions through the public chmod wrapper on a disposable file. Verify the observable native result for that platform. On Windows check the supported read/write attribute behavior. |

**SUF-S01** extends the existing permission-inspection success test to check permission bits against an independent native setting. Its current assertion checks only the file type. Detailed permission-set validation and native status mapping remain with the [compatibility metadata audit](compat_file_metadata.md).
