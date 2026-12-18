# Errno registry and Windows diagnostic fixture follow-up

**Linux verification, 2026-12-18** — ERC-O01–06, ERC-C01–05 and the five existing-body corrections passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

This pass adds six independent runtime cases, five existing-body corrections and five compile-only assertions. It retires no historical MISSING parent. All runtime work remains pending the implementation and verification phases.

## Registry reconciliation

`errno.hpp` declares the signed `PTErrorCode` values directly. `ft_strerror` resolves a registered code before asking the platform for error text. Only the platform fallback decodes values above `ERRNO_OFFSET`. For example, 2006 and 2007 are reserved by the explicitly registered HTTP and API errors and resolve to those messages. The [registry](../../Modules/Errno/ERROR_CODE_REGISTRY.md) now reflects the header's current values. No enum or runtime behavior changed.

Compile-only compatibility assertions against the current published values:

| ID | Assertion |
|---|---|
| ERC-C01 | The underlying type of `PTErrorCode` is `int32_t`. |
| ERC-C02 | `ERRNO_OFFSET` equals 2000. |
| ERC-C03 | `FT_ERR_NO_MEMORY` equals −1. |
| ERC-C04 | `FT_ERR_SYSTEM` equals −2. |
| ERC-C05 | `FT_ERR_SSL_SYSCALL_ERROR` equals −15. |

These compile assertions record the published values of the specific symbols. They add no runtime registrations and do not imply that changing any enum value is permitted.

## New runtime cases

| ID | Independent test case |
|---|---|
| ERC-O01 | Pass precisely `ERRNO_OFFSET` to `ft_strerror`. Expect the library's unrecognized-code message. The existing native fallback assertion uses `ERRNO_OFFSET + 2` and the existing unknown-code check uses 1. |
| ERC-O02 | Call `ft_perror("", FT_ERR_SUCCESS)` while capturing stderr. Verify SUCCESS and a single newline with no additional bytes. FND-03d covers the empty custom prefix paired with a non-success code. |
| ERC-O03 | Call `ft_perror` with a 512-byte prefix and a non-success code. Verify exact prefix, separator, error text and final newline. The prefix fragment itself equals the writer's buffer size, unlike the accumulated-fragment boundary in ERR-STD-01/02 or the existing 700-byte direct write. |
| ERC-O04 | Call `errno_write_stderr("")` against clean captured stderr. Verify SUCCESS and no emitted bytes. ERD-O01 passes a null pointer and expects INVALID_POINTER. |
| ERC-O05 | Exercise a flush-only failure in the single-string writer. Record that its full `fwrite` succeeded, then fail its flush and verify FT_ERR_SYSTEM. |
| ERC-O06 | Exercise a flush-only failure through `ft_perror` using a short output record. Record that the accumulated fragment write succeeded in full before failing flush, and verify FT_ERR_SYSTEM. |

For ERC-O05/06 use a test-build-only, scoped adapter at the writer's own stdio calls so the fixture can witness the successful write and targeted flush failure independently. Let the write use the real CRT against a safe capture destination and have the injected flush return a failure. The resulting tests prove Errno's flush-return handling. They do not prove that a particular native descriptor configuration isolates the same CRT stage. Keep the existing read-only stderr fixture for native I/O failure confirmation. Reset any adapter and restore stderr before invoking assertions.

## Existing-body corrections

| Registration | Required correction |
|---|---|
| `test_ft_strerror_sets_success_errno` | Compare the project error against its registered text instead of asserting equality with the process CRT's potentially localized `strerror(EINVAL)`. Check no invented errno side effect. Rename the registration to reflect the actual assertion. |
| `test_ft_perror_null_message_resets_errno` | Assert the entire diagnostic record and normalized terminal newline instead of substring presence. Capture status during redirection and assert only after restoring stderr. |
| `test_ft_perror_prefixes_custom_message_resets_errno` | Assert a single record with the exact prefix, separator, text and terminal newline, after restoring stderr. |
| `test_errno_perror_preserves_long_prefix_and_final_newline` | Handle capture setup and cleanup without assertions while stderr remains redirected. Retain the complete-record check after restoration. |
| `test_ft_errno_is_thread_local` | The current body checks a thread computes a string length. Rename or replace that body during the fixture correction phase. It supplies no thread-local error-state evidence. Any TLS error-state coverage must name a real thread-local diagnostic API. |

## Native fixture integration notes

- Place the child entry point outside `Test/Test/*.cpp`. Build it with the release configuration and the root release archive, represented by `LIBFT_GLOBAL_TARGET` in the Makefile. The aggregate test executable links `LIBFT_GLOBAL_TEST_TARGET`, which suppresses lifecycle formatting. Use distinct child paths or targets as needed to prevent accidentally proving output against test objects.
- Give the child a benign successful control to prove selection, separate stderr capture and the process exit observation before testing product behavior. Diagnostics and terminal status should be independently asserted. In the lifecycle modes, a child-only SIGABRT handler can use the separate exit status design in the [diagnostic cases](errno_diagnostic_cases.md). Keep the untouched stderr bytes available for triage and normalize CRLF only for record comparison.
- Parent cleanup must cover capture setup, launch failure and timeout, with the read stream drained independently from child completion. Reuse the runner across the existing four `ft_exit` and seven production lifecycle cases. Neither the in-process Windows abort helper nor the test-build archive proves those outputs.
- FND-03c already has a descriptor fixture in `test_errno.cpp`. Verify that body on the configured Windows CRT before treating the native path as established. Its stream-error flag does not distinguish short write from a failing flush, which is why ERC-O05/06 are separately specified.
