# Compatebility system queries and small adapters

See [implementation and verification results](compat_mapped_query_batch.md) for the current status of this original plan.

This review adds **26 ordinary MISSING cases** and **one existing-body correction**, with no historical MISSING retirements. The [system adapters](../../Modules/Compatebility/Compatebility_system.cpp) were matched to the [public sysinfo tests](../../Test/Test/test_system_utils_sysinfo.cpp), [home lookup tests](../../Test/Test/test_system_utils_home.cpp), [system error mapping tests](../../Test/Test/test_compatebility_system_error_mapping.cpp), and [Encryption wipe tests](../../Test/Test/test_encryption_secure_wipe.cpp).

Use narrowly scoped native-call shims and check the exact requested selector, output size, and result. Clear existing test overrides before exercising the native branches. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## CPU and physical memory

The public CPU and memory tests use overrides that return before the native query. Also, `su_get_total_memory` returns the numeric output and does not expose the compatibility return status. Check the latter directly in the new cases.

| ID | Test and assertion |
|---|---|
| CSY-01 | Supply a known processor count through Windows system information. Assert the adapter returns that field. |
| CSY-02 | On macOS, return a valid result for the CPU selector. Assert the native output size and returned count. |
| CSY-03 | Fail the macOS CPU query. Assert the wrapper returns zero. |
| CSY-04 | Return a known online CPU count from POSIX `sysconf`. Assert the correct selector and exact count. |
| CSY-05 | Return a negative result from the POSIX online CPU query. Assert zero. |
| CSY-06 | Pass a null total-memory output. Assert invalid argument and no query. |
| CSY-07 | Return a Windows physical total above the 32-bit range plus a different available-memory value. Assert structure size, success, and the complete physical total. |
| CSY-08 | Fail Windows total-memory query with a known native error. Assert the mapped status and that the previous output is cleared. |
| CSY-09 | Fail Windows total-memory query with zero last error. Assert terminated status and cleared output. |
| CSY-10 | Return a macOS physical memory value above the 32-bit range. Assert the expected selector, eight-byte output request, and full result. |
| CSY-11 | Return nonzero errno on macOS memory query failure. Assert the mapped status and cleared output. |
| CSY-12 | Return zero errno on macOS memory query failure. Assert terminated status and cleared output. |
| CSY-13 | Return known successful POSIX physical-page and page-size readings with a product above the 32-bit range. Assert the exact product and order of native selectors. |
| CSY-14 | Fail POSIX physical-page query with a known errno. Assert mapped status, cleared output, and no page-size query. |
| CSY-15 | Fail POSIX physical-page query with zero errno. Assert terminated status and cleared output. |
| CSY-16 | Succeed in the POSIX physical-page query, then fail page-size query with a known errno. Assert the mapped status and cleared output. |
| CSY-17 | Succeed in the POSIX physical-page query, then fail page-size query with zero errno. Assert terminated status and cleared output. |

The POSIX memory branch multiplies the two readings without checking whether the result fits. The macOS branch does not validate the length returned by the native query. CPU count adapters also lack a common range contract for anomalous native counts. Confirm failure status and output treatment for invalid or unrepresentable values before adding assertions for them.

## Diagnostics, time conversion, and wipe

| ID | Test and assertion |
|---|---|
| CSY-18 | Call the internal system-message adapter with the exact encoding offset. Assert null and no native message lookup. Ordinary Libft error strings are covered through the Errno registry. |
| CSY-19 | Return a Windows message with trailing space, tab, and line endings. Assert the adapter yields the expected trimmed text and a terminator. |
| CSY-20 | Make Windows native formatting fail. Provide known text through the CRT fallback and assert that it receives the decoded code and its text is returned. |
| CSY-21 | Make Windows native formatting succeed with a whitespace-only string. Assert that result is discarded and the CRT fallback text is used. |
| CSY-22 | Pass a null time structure to `cmp_timegm`. Assert the error sentinel and no native conversion. |
| CSY-23 | Seed stale errno, then let native UTC conversion succeed with a known result. Assert errno was clear at the native call and the exact conversion result is returned. |
| CSY-24 | Pass null and a positive length directly to `cmp_secure_memzero`. Assert invalid-pointer. Encryption rejects the input itself with a different status. |
| CSY-25 | Pass valid signed-byte storage and zero length directly to the wipe adapter. Assert success and unchanged bytes. Encryption handles zero length before delegation. |

**CSY-S01** extends the existing Encryption wipe body to wipe an interior range and verify neighboring canaries. Its existing full-buffer check already exercises a successful write to every requested byte. Existing Windows error-message tests assert neighboring threads do not overwrite each other's returned text. Retain the public formatting and lifecycle coverage with Errno.

## Home lookup

| ID | Test and assertion |
|---|---|
| CSY-26 | Supply a controlled Windows profile value and a distinct complete fallback pair. Assert profile takes precedence. The returned environment pointer is borrowed under the current implementation. |

The Windows fallback guards and successful concatenation are covered by registered bodies. The [System_utils process and environment audit](system_utils_process_env.md) already owns the fallback allocation failure and controlled POSIX home value. The documented ownership mismatch remains open. Windows concatenation allocates a new path, while direct profile and POSIX home lookups return borrowed environment storage.
