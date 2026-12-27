# CrossProcess public mapping cleanup and local write boundaries

**All cases on this page passed.** See the [CrossProcess results](cross_process_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The [reader](../../Modules/CrossProcess/CrossProcess_receive_memory.cpp) and [writer](../../Modules/CrossProcess/CrossProcess_write_memory.cpp) call Compatibility for mapping and lock operations. The [Compatibility ledger](compat_cross_process.md) owns isolated native setup, call progress and platform cleanup tests. These public cases add assertions about the caller-facing result and cooperative mapped data. The [existing Windows integration](../../Test/Test/test_cross_process_memory_windows.cpp) verifies consumed and committed output after a synthetic unlock error. The [POSIX writer suite](../../Test/Test/test_cross_process_write.cpp) covers zero-length input, no error field, lock timeout and native owner recovery on supported targets.

Use only a private fixture mapping with its own local mutex and message generated for that fixture. To report a cleanup error without leaking resources, first let the real fixture operation release its resource once, then return the synthetic status from the scoped module seam. Capture exactly which stage consumed a fault and compare result fields and affected data before cleanup can mask the result.

| ID | Independent case and expected result |
|---|---|
| CP-MC-01 | Receive a valid record, let the real mutex unlock and mapped-view close finish, then report a synthetic close failure. Require the exact close status, consumed true and both strings published from the same record. |
| CP-MC-02 | Write a valid local record, then report a failure after the actual mapping release. Require exact cleanup status and inspect the committed payload and error slot through the owner's separate view. |
| CP-MC-03 | During receive, report a distinct lock-acquisition error and a later synthetic close error after real cleanup. Require the first status, consumed false and previous output strings unchanged. |
| CP-MC-04 | During write, report a lock-acquisition failure and a different cleanup status after real close. Require the first error and unchanged owner-side data. |
| CP-MC-05 | During receive of an otherwise valid descriptor, report the ordinary owner-recovered mutex result, then report a synthetic error after the real unlock. Require the original unusable-state status, no result publication and unchanged fixture contents. |
| CP-MC-06 | On Windows write a zero-length payload to a valid mapping with an error slot. Require success, zeroed writable payload area and the specified error value in its slot. |
| CP-MC-07 | On Windows write exactly to the end of a valid payload span with no error slot. Require exact data from the private owner view without writing a phantom error slot. |

Preserve the first failure if a later resource-release error follows it. The current public close path replaces earlier errors unconditionally. Keep the existing documented consumed behavior after successful payload transfer.

**Count.** Seven independent cases (five ownership and two ordinary). Native Windows execution is pending.
