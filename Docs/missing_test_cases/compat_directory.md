# Compatebility directory enumeration

See [implementation and verification results](compat_directory_batch.md) for the current status of this original plan.

This review adds **20 ordinary MISSING cases** and **two existing-body corrections**, with no historical MISSING retirements. The [directory backends](../../Modules/Compatebility/Compatebility_file_dir.cpp) were matched to the [direct directory bodies](../../Test/Test/test_file_directory.cpp), [mutex-failure bodies](../../Test/Test/test_compatebility_mutex_failure.cpp), and [File adapter](../../Modules/File/file_opendir.cpp).

Use native-call recording scoped to an ordinary fixture directory. Failure fixtures should verify the intended acquisition or operation ran and identify the specific resource released. Linux cases now have Ubuntu execution evidence. CDR-16 still needs a non-Linux POSIX run.

## Open and rollback

| ID | Test and assertion |
|---|---|
| CDR-01 | On Windows, open a path ending with a forward slash. Assert the native search receives the unchanged prefix plus a single wildcard. |
| CDR-02 | On Windows, open a path ending with a backslash. Assert the native search receives the unchanged prefix plus a single wildcard. |
| CDR-03 | Fail Windows search with zero last error after a successful search-path allocation. Assert invalid argument and release of the temporary path. |
| CDR-04 | Obtain a Windows search handle, then fail allocation of the directory stream. Verify the stream-allocation site was reached, the handle was closed exactly once, and no stream is returned. |
| CDR-05 | On Linux, acquire the directory descriptor and allocate the outer stream before failing the enumeration-buffer allocation. Assert no-memory, closure of the descriptor, and release of the outer stream. Use a call-specific fixture if a size limit would also deny the earlier allocation. |
| CDR-06 | Reach mutex initialization after acquiring native directory resources and allocating all directory storage. Use the plain `pt_mutex_fail_native_allocation_for_test` hook. Assert that it is consumed, the mutex error reaches the caller, and the backend releases all acquired resources. |
| CDR-07 | Fail the native directory-open operation with a known error distinct from missing path. Assert the mapped status and no live stream. Use a backend-specific native stub so allocation failure cannot satisfy the assertion. |

**CDR-S01** strengthens the existing allocation-failure body. A one-byte CMA cap fails the temporary search-path allocation on Windows and the outer stream allocation after native open on POSIX. Verify the reached site on each backend, verify ownership cleanup where acquisition occurred, and clear the cap before assertions can exit. The original body checked only the null result and no-memory status.

## Read and status

| ID | Test and assertion |
|---|---|
| CDR-08 | Read from a properly constructed fixture stream with its mutex still uninitialized. Assert invalid state and no native enumeration. |
| CDR-09 | Read from a fixture stream with an initialized mutex and its closed flag set. Assert invalid state and no native enumeration. Keep the fixture object alive for this check. |
| CDR-10 | On Windows, make the first search yield a known entry. Assert the first wrapper read produces that entry without advancing the native search. |
| CDR-11 | On Windows, successfully consume the cached first entry, then fail the native next-entry call with a non-exhaustion error. Assert the mapped error and null result. |
| CDR-12 | On Windows, successfully consume the cached first entry, then fail native next-entry with zero last error. Assert invalid argument and null result. |
| CDR-13 | On Linux, return a valid batch of two entries from one native refill. Assert the first two wrapper reads deliver both entries without a second refill. |
| CDR-14 | On Linux, fail an actual refill path with a known nonzero errno. Assert the mapped error, null result, and availability of the mutex for a subsequent read. |
| CDR-15 | On Linux, consume a complete valid batch and then return end of stream from a second native refill. Assert successful exhaustion without returning a stale entry. |
| CDR-16 | On non-Linux POSIX, fail native `readdir` with a known nonzero errno. Assert the mapped error and null result. |

The existing end-of-directory integration checks public EOF translation and repeated EOF. CDR-15 verifies the Linux refill boundary directly. The existing Windows reparse test covers link classification and the full-length-name body covers reading the longest stored name. **CDR-S02** makes the read-lock-failure body prove that native enumeration did not advance and that retry reaches the original first entry after clearing the lock override.

The Linux reader currently trusts the native record extent and only explicitly checks for a zero record length. Review defensive bounds checks for each header, record, and name within the returned byte count. The current review covers valid buffered records and syscall failures.

## Close and existence

| ID | Test and assertion |
|---|---|
| CDR-17 | Call the internal close helper with a null stream and a live error output. Assert the return and output both report invalid argument. The File wrapper rejects null before delegation. |
| CDR-18 | Call close with a properly constructed fixture stream whose mutex has never been initialized. Assert invalid state without native close. |
| CDR-19 | Call close on a live fixture object with an initialized mutex and its closed flag set. Assert invalid state and no second native close. Never reuse a pointer that a successful close already freed. |
| CDR-20 | Use an existing fixture directory and omit the optional existence output. Assert success and a reset error output. |

All three close paths discard native close status and later overwrite an unlock error with success. Confirm what the function should report and whether it consumes the stream on each failure before specifying exact error and retry tests. Directory streams are allocated as raw CMA storage and zeroed even though they embed a `pt_mutex` with a constructor and destructor. Start and end the object lifetime explicitly around the existing initialize/destroy operations. The returned entry also points to mutable storage inside the stream. The existing concurrent body uses two streams, so it only proves independent buffers and supplies no evidence about sharing or closing a single stream concurrently.
