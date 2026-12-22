# Errno diagnostic and writer cases

**Linux verification, 2026-12-18** — ERD-L01–07 and ERD-O01–03 passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

The public API inventory is in [Errno public contracts](errno_public_contracts.md). This review accounts for the production lifecycle diagnostics and the internal single-string writer used by Voxel. The entries describe missing coverage. Native execution and the production-linked fixture are still pending.

## Production lifecycle diagnostics

The normative behavior comes from the lifecycle abort contract in [AGENTS.md](../../AGENTS.md). Output fields, defaults and state conversion are implemented in [errno_internal.cpp](../../Modules/Errno/errno_internal.cpp). The six existing bodies in [test_errno_lifecycle_abort.cpp](../../Test/Test/test_errno_lifecycle_abort.cpp) check state acceptance and termination under the test build. Its production-only diagnostic code is compiled out, so those bodies provide no output evidence. This set expands the previously held ERR-LC-01 and adds one case per behavior.

Run each row as a separate child invocation of a small helper linked against the normal release objects, with no `LIBFT_TEST_BUILD`. Assert the first stderr record exactly, normalizing Windows CRLF to LF and checking that the record ends in a newline. The production implementation of [su_abort](../../Modules/System_utils/System_utils_abort.cpp) writes its own subsequent diagnostics. Keep those bytes available for troubleshooting.

| Case | Child action | Expected first stderr record |
| --- | --- | --- |
| ERD-L01 | Call `errno_abort_lifecycle(0, "audit::explicit", "fixture reason")`. | `lifecycle error: state=0 method=audit::explicit reason=fixture reason` |
| ERD-L02 | Call `errno_abort_lifecycle(0, nullptr, "fixture reason")`. | `lifecycle error: state=0 method=unknown reason=fixture reason` |
| ERD-L03 | Call `errno_abort_lifecycle(0, "audit::explicit", nullptr)`. | `lifecycle error: state=0 method=audit::explicit reason=unknown` |
| ERD-L04 | Call the formatting entry point with state `UINT8_MAX`, method `audit::explicit` and reason `fixture reason`. | `lifecycle error: state=255 method=audit::explicit reason=fixture reason`. The output checks all three decimal digits. |
| ERD-L05 | Call `errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_UNINITIALISED, "audit::common")`. | `lifecycle error: state=0 method=audit::common reason=called while object is uninitialised or destroyed` |
| ERD-L06 | Call `errno_abort_if_uninitialised_or_destroyed(FT_CLASS_STATE_DESTROYED, "audit::common")`. | `lifecycle error: state=1 method=audit::common reason=called while object is uninitialised or destroyed` |
| ERD-L07 | Call `errno_abort_if_uninitialised(FT_CLASS_STATE_UNINITIALISED, "audit::uninitialised_only")`. | `lifecycle error: state=0 method=audit::uninitialised_only reason=called while object is uninitialised` |

### Child fixture requirements

- On native Windows, use a real child process with a dedicated inherited stderr handle and an explicit timeout. Close the parent copy of the write handle after launch, drain the stream without waiting on a potentially blocked writer, and check the child exit status separately. Keep launch failure, timeout and normal return distinguishable from a checked `SIGABRT` observation. Avoid hardcoding an unverified CRT abort exit code. One fixture design is a child-only signal handler that records the observation via a distinct reserved exit status. Check handler installation and keep a different status for unexpected return. That design proves the signal was delivered and the preceding stderr was emitted.
- Put the helper entry point outside the aggregate FT_TEST wildcard or explicitly exclude it and build it with the release link graph. Provide a successful control invocation to check that the driver selects the requested case and captures stderr. Verify routine exit status and stderr separately for the four `ft_exit` cases already in [the native fixture ledger](errno_native_windows.md).
- Guard acceptance stays with its existing bodies and ERR-LC-02. ERD-L05–07 verify the production diagnostic data passed by the guards. The Windows signal, link and capture path still needs runtime verification.

## Internal single-string stderr writer

`errno_write_stderr` is declared in [errno_internal.hpp](../../Modules/Errno/errno_internal.hpp) and called directly by Voxel's diagnostic code in [voxel_data.cpp](../../Modules/Voxel/voxel_data.cpp). The existing perror write-failure tests call the separate fragment writer. The test build retains the single-string writer, so these rows can use the regular test binary.

| Case | Input and fixture | Expected result |
| --- | --- | --- |
| ERD-O01 | Pass null while capturing stderr. | `FT_ERR_INVALID_POINTER` and zero bytes from the call. |
| ERD-O02 | Pass `"first line\n"` to a captured stderr descriptor. | `FT_ERR_SUCCESS` and the exact message with one native newline. Successful return includes a flush, so capture must see the record before process exit. |
| ERD-O03 | Pass a nonempty string with stderr redirected onto a pipe's read end, following the descriptor pattern in `test_errno_perror_reports_write_failure_on_read_only_stderr`. | `FT_ERR_SYSTEM` and the CRT stream error flag. Restore and clear stderr before assertions. The native CRT must be verified to honor descriptor redirection. This checks the public status of the internal helper and does not assign the error to a particular libc stage. |

The [fixture and registry follow-up](errno_fixture_and_registry_followup.md) specifies isolated flush-return cases and records the corrected registry values. FND-03c remains native execution work for an existing read-only descriptor test. Its final return and stream-error flag cannot distinguish the write from the flush.

## Count

Ten new missing cases comprise seven lifecycle diagnostics requiring the child harness and three ordinary internal writer cases. ERR-LC-01 was held outside the prior totals and is now represented by ERD-L01 through ERD-L07. No prior accepted or historical missing entry is retired.
