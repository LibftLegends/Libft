# Errno public contract completion inventory

**Linux verification, 2026-12-18** — ERR-MAC-01–06 (05a/b), ERR-REG-01–15, ERR-STD-01/02, ERR-LC-02, ERR-O-01, ERR-O-02a/b and ERR-O-03b/c/d passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

Native Windows source review only. No tests/builds were run and no source/test code was changed. Scope covers callable declarations in `Modules/Errno/errno.hpp`, documented public macros, `ft_strerror` registry behavior, public `ft_perror` stderr output, `ft_exit`, and the documented internal lifecycle-abort helper contract in `errno_internal.hpp`. Private writer helpers are included only as implementation paths reached through those public/helper contracts; no standalone unused-helper cases are proposed.

## Public callable APIs and test evidence

| Surface | Inspected FT_TEST evidence | Current status / count handling |
|---|---|---|
| `ft_strerror` common registry | `test_errno_registry.cpp:test_ft_strerror_covers_documented_codes` loops 54 values and asserts each result is nonnull. | Covers presence for listed values only; does not assert expected text. Strengthen this existing body to compare its expected messages. No added registration for these already exercised codes. |
| `ft_strerror` exact sparse and boundary lookup | `test_errno_registry.cpp:test_errno_lookup_handles_dense_edges_gaps_and_sparse_codes` checks SSL syscall, RW-lock capacity, HTTP/API sparse values, code `1`, `INT32_MIN`, and `ERRNO_OFFSET + 2`; filesystem cases have their own exact text body. | Covered for those exact cases. `INT32_MAX` is already missing as FND-03f in the foundation baseline. |
| `ft_perror` null and custom prefixes | `test_errno.cpp:test_ft_perror_null_message_resets_errno`, `..._prefixes_custom_message_resets_errno`, `test_errno_perror_preserves_long_prefix_and_final_newline` assert captured bytes/status; ERR-O-02a/b are already active baseline cases. | Existing baseline owns ERR-O-02a/b; do not duplicate. Historical FND-03d/f/g are aliases in an older census and are excluded from this incremental count. The 700-byte prefix covers a fragment larger than the writer's 512-byte buffer, not the exact/crossing boundary. |
| `ft_perror` write failure | `test_errno_perror_reports_write_failure_on_read_only_stderr` checks `ferror` and `FT_ERR_SYSTEM`. | Existing host test is evidence for its host only; native Windows failure behavior stays provisional (FND-03c). |
| `ft_exit` | No direct isolated child-process test found. Source captures system `errno`, maps it, conditionally calls `ft_perror`, then exits. | Active baseline cases are ERR-O-01 and ERR-O-03b/c/d. ERR-O-03a is an alias of ERR-O-01. The three diagnostic branch cases remain distinct MISSING behaviors but need a child runner that captures stderr and verifies nonzero exit status before they are ready as runnable FT_TEST registrations. See [errno_native_windows.md](errno_native_windows.md). Do not retain one broad ERR-O-03 provisional row. |

Active `ft_exit` child-process cases, all already counted elsewhere and not new registrations here:

| ID | Child setup / outcome | Status / deduplication |
|---|---|---|
| ERR-O-01 | Request a chosen exit status; assert the child status. | MISSING; canonical for exit-status behavior. |
| ERR-O-03a | Same requested-status assertion through the optional-diagnostic review. | Alias of ERR-O-01; zero added count. |
| ERR-O-03b | Nonnull message with zero system `errno`; capture prefix and newline, assert requested child exit status. | MISSING; tests the message-present branch and success-code `ft_perror` call; child-runner readiness pending. |
| ERR-O-03c | Null message with nonzero system `errno`; capture mapped error text/newline and requested child exit status. | MISSING; tests system-errno mapping plus null-message diagnostic path; child-runner readiness pending. |
| ERR-O-03d | Nonnull message with nonzero system `errno`; capture prefix and mapped error text/newline, assert requested child exit status. | MISSING; tests the combined prefix/error branch; child-runner readiness pending. |
| Lifecycle abort helpers | `test_errno_lifecycle_abort.cpp` has separate abort cases for uninitialized/destroyed states and explicit acceptance cases for initialized common guard and destroyed uninitialized-only guard. | Existing cases cover these observed abort/state outcomes; see additional missing acceptance and production-diagnostic rows below. |

## New missing registrations

### Public macro behavior

| ID | Independent test behavior | Expected assertions |
|---|---|---|
| ERR-MAC-01 | `FT_ERR_IS_SUCCESS` across negative, zero, positive codes. | True only for `FT_ERR_SUCCESS`. |
| ERR-MAC-02 | `FT_ERR_HAS_ERROR` across negative, zero, positive codes. | False only for success. |
| ERR-MAC-03 | `FT_ERR_IS_CRITICAL` across negative, zero, positive codes. | True for negative values only. |
| ERR-MAC-04 | `FT_ERR_IS_RECOVERABLE` across negative, zero, positive codes. | True for positive values only. |
| ERR-MAC-05a | Legacy alias `FT_SYS_ERR_SUCCESS`. | Assert it equals `FT_ERR_SUCCESS`. |
| ERR-MAC-05b | Legacy alias `FT_SYS_ERR_NO_MEMORY`. | Assert it equals `FT_ERR_SYS_NO_MEMORY`. |
| ERR-MAC-06 | Shared class-state constants. | Assert uninitialized/destroyed/initialized values are respectively 0/1/2 as required by the lifecycle contract. |

### Error registry entries with no direct `ft_strerror(symbol)` assertion

`errno_strerror.cpp` has these registry entries, but the inspected test bodies neither name them in the nonnull table nor assert their exact text. Assign one small test body per independently mapped value; check exact documented text, not merely nonnull:

| ID | Code | Expected registered text |
|---|---|---|
| ERR-REG-01 | `FT_ERR_DATABASE_UNAVAILABLE` | `Database unavailable` |
| ERR-REG-02 | `FT_ERR_SYS_INTERNAL` | `Internal system error` |
| ERR-REG-03 | `FT_ERR_SYS_MUTEX_UNLOCK_FAILED` | `Mutex unlock failed` |
| ERR-REG-04 | `FT_ERR_SYS_MUTEX_NOT_OWNER` | `Thread is not the owner of the mutex` |
| ERR-REG-05 | `FT_ERR_SYS_MUTEX_ALREADY_LOCKED` | `Mutex already locked` |
| ERR-REG-06 | `FT_ERR_SYS_MUTEX_LOCK_FAILED` | `Mutex lock failed` |
| ERR-REG-07 | `FT_ERR_SYS_INVALID_STATE` | `Invalid internal state` |
| ERR-REG-08 | `FT_ERR_SYS_NO_MEMORY` | `System memory allocation failed` |
| ERR-REG-09 | `FT_ERR_FILE_OPEN_FAILED` | `File open failed` |
| ERR-REG-10 | `FT_ERR_NETWORK_CONNECT_FAILED` | `Network connection failed` |
| ERR-REG-11 | `FT_ERR_THREAD_BUSY` | `Thread is currently busy` |
| ERR-REG-12 | `FT_ERR_CRYPTO_INVALID_PADDING` | `Invalid cryptographic padding` |
| ERR-REG-13 | `FT_ERR_TIMEOUT` | `Operation timed out` |
| ERR-REG-14 | `FT_ERR_NOT_INITIALISED` | `Object not initialised` |
| ERR-REG-15 | `FT_ERR_SYSTEM` | `System error encountered` |

### Public stderr output at the fragment-buffer boundary

`errno_write_stderr_fragments` has a 512-byte stack buffer. Existing 700-byte prefix evidence takes its direct-write branch. These two public `ft_perror` cases target the other adjacent paths:

| ID | Independent test setup | Expected assertion |
|---|---|---|
| ERR-STD-01 | Call `ft_perror(prefix_510_bytes, FT_ERR_IO)`. The prefix plus `": "` exactly fills 512 buffered bytes before the error text. | Success status and byte-exact captured prefix, suffix, and final newline (allow platform newline only if the existing contract permits it). |
| ERR-STD-02 | Call `ft_perror(prefix_511_bytes, FT_ERR_IO)`. The prefix plus `": "` crosses the 512-byte capacity by one. | Success status and byte-exact complete output; confirms buffered-prefix flush before continuing the remaining fragments. |

## Shared lifecycle-abort helper contract

The helper tests in `test_errno_lifecycle_abort.cpp` call `test_expect_sigabrt_signal`. `Libft/Test/test_internal.hpp` maps Windows `sigsetjmp`/`siglongjmp` to `setjmp`/`longjmp`; this catches abort in-process. The Linux helper instead forks and redirects child stderr to `/dev/null`. The lifecycle helper itself compiles out its formatted diagnostic under `LIBFT_TEST_BUILD`. Thus current tests establish abort outcomes but cannot verify the production diagnostic string/path. These helper-only callbacks own no lifecycle object, so the current simple abort checks do not themselves skip an owned object's destructor; avoid reusing this pattern for callbacks with live owning C++ locals.

| ID | Independent helper behavior | Expected assertion / fixture constraint |
|---|---|---|
| ERR-LC-01 | Production `errno_abort_lifecycle` formats the state, method, and reason on stderr before aborting. | Expanded into ERD-L01–07 in the [diagnostic follow-up](errno_diagnostic_cases.md). Production-linked child integration and native runtime proof remain pending. |
| ERR-LC-02 | `errno_abort_if_uninitialised` accepts initialized state. | Missing positive assertion. Existing test covers uninitialized abort and destroyed-state acceptance, but not initialized acceptance. |

For future class lifecycle abort tests, keep a real constructed object outside the jump scope with explicit cleanup after a caught abort, or use a subprocess whenever the operation captures/owns objects. The `_uninitialised` helper in `test_internal.hpp` zero-fills raw storage and reinterprets it as `TypeName` without running the constructor on both platforms; this is not valid evidence for default-constructor lifecycle behavior. A direct search found 16 `Test/Test` source files using that helper (a source-file count, not a count of affected test cases); examples include C++ class string, Buffer, GetNextLine, and Template tests. Add a genuine constructed-object fixture before reusing this helper for class-lifecycle proof. If abort output must be verified, use production helper code and preserve stderr rather than the test helper's `/dev/null` child redirection.

## Registry contract and completion bound

- The [fixture and registry follow-up](errno_fixture_and_registry_followup.md) reconciles the documentation with the signed values declared in `errno.hpp` and records numeric assertions as compile-only work. The platform fallback applies `ERRNO_OFFSET` only after lookup of registered project codes.
- `ft_strerror(FT_ERR_SYSTEM)` is explicitly mapped by `errno_strerror.cpp` to `System error encountered` and is a missing direct assertion, ERR-REG-15. Platform fallback phrases for unknown/system errors are not fixed-string requirements.
- `ERRNO_OFFSET` is exercised by the existing `ERRNO_OFFSET + 2` system-error mapping assertion. The `PTErrorCode` values and documented registered texts are source-inventoried, but the table test's nonnull-only checks should be strengthened to exact expected text for every enumerated value already present there.
- The four `FT_ERR_IS_*` macros and two `FT_SYS_ERR_*` aliases are documented in the Errno README but have no direct tests. The aliases are separate IDs because each macro is independently asserted. These are counted above because they are declared/documented public macros, not internal unused helpers.

## Counts and deduplication

- New ready MISSING registrations in this inventory: **25** — ERR-MAC-01..06 with ERR-MAC-05 split as 05a/05b (**7**), ERR-REG-01..15 (**15**), ERR-STD-01/02 (**2**), and ERR-LC-02 (**1**). The production lifecycle rows are listed in the [diagnostic follow-up](errno_diagnostic_cases.md) and excluded from this original slice subtotal.
- Existing active baseline missing IDs retained, not added: **6** — ERR-O-01, ERR-O-02a/b, ERR-O-03b/c/d. ERR-O-03a aliases ERR-O-01. Historical FND-03d/f/g entries are excluded from this incremental count and should not be added again.
- `test_ft_strerror_covers_documented_codes` is a **STRENGTHEN-EXISTING** item: assert each existing table entry's expected exact registered text, not just a nonnull pointer. Adds zero registrations.
- Existing provisional exclusions: native-Windows stderr failure FND-03c; its existing read-end pipe redirection is a source-level candidate, pending native runtime proof. The ERD-L successor cases need a production-linked child harness and runtime proof.
- The baseline and this slice account for **31 MISSING** (25 here and six existing), plus one provisional native fixture check (FND-03c). The separate diagnostic review and additional FND cases brought the module to 44. The fixture and registry follow-up adds six runtime cases, for **50**. Its compile-only assertions are outside that total.
- Native Windows source/build discovery only: `mk/global_test_graph.mk` compiles the wildcard `Test/Test/*.cpp` set. No test/build execution or production-helper diagnostic integration was performed.
