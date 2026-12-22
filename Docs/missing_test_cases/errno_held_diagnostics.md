# Errno held diagnostics: Windows feasibility review

Historical Windows feasibility review. The [diagnostic follow-up](errno_diagnostic_cases.md) now lists the individual production cases under ERD-L01–07. The notes below record the original readiness assessment for ERR-LC-01 and FND-03c.

## ERR-LC-01: production lifecycle diagnostic

**Status: HOLD; zero countable registrations pending a dedicated production-linked child fixture and native runtime proof.**

Evidence from the source/build graph:

- `mk/global_graph.mk` compiles release module objects with `COMPILE_FLAGS`; the parallel test objects and test archives add `-DLIBFT_TEST_BUILD`. `Modules/Errno/errno_internal.cpp` conditionally suppresses diagnostic formatting under that macro, so the existing `Errno_test` archive cannot establish production output.
- `mk/global_test_graph.mk` links the aggregate test executable only with `LIBFT_GLOBAL_TEST_TARGET` (the test archives). It does not link the production release archive into that executable.
- `Test/test_internal.hpp::test_expect_sigabrt_process` is a POSIX `fork`/`waitpid` fixture and redirects child stderr to `/dev/null`. The Windows `test_expect_sigabrt_signal` branch instead catches SIGABRT in-process with `setjmp`/`longjmp` and captures output, but it still calls the test-build implementation where the lifecycle message is compiled out. Neither helper can prove production formatting.
- `Modules/Errno/errno_internal.hpp` exposes `errno_abort_lifecycle` as an internal declaration when `LIBFT_INTERNAL_HEADERS` is enabled. The production implementation writes fragments for `lifecycle error: state=<decimal> method=<name> reason=<reason>\n` and then calls `su_abort()`.
- The repository's Windows cross-process compatibility sources implement descriptor transfer/shared memory/mutex operations; the inspected Windows source and test helpers contain no general `CreateProcess` child runner with stderr capture. The existing child-abort helper is POSIX-only.

**Feasibility:** a clean Windows proof is technically feasible as a separate helper executable compiled/linked against production `Errno` and its release dependencies, invoked by a parent fixture with an inheritable stderr pipe and waited via a Windows process API. Give the child a minimal entry point that calls the internal helper with fixed state/method/reason values; compare the captured bytes and independently confirm abnormal termination. Keep the parent and child fixture setup outside signal/longjmp recovery; the process boundary avoids skipped C++ destructors and does not rely on raw zero-filled object storage.

**What remains unproven:** no such helper target or general Windows process/captured-stderr fixture is in the inspected graph. This source review cannot establish toolchain linkability, inherited-handle behavior, exact CRT/OS bytes, flush visibility at abort, or observed child termination. Keep `ERR-LC-01` HOLD until the production-linked target is built and run on native Windows. It remains excluded from MISSING and active totals.

## FND-03c: `ft_perror` stderr write failure

**Status: PROVISIONAL; one existing test body, zero new registrations.**

`Test/Test/test_errno.cpp::test_errno_perror_reports_write_failure_on_read_only_stderr` already supplies a concrete failure seam: flush and clear `stderr`, create a pipe, save descriptor 2, redirect descriptor 2 to the pipe's **read** end with `dup2`, call `ft_perror`, record `ferror(stderr)`, restore descriptor 2, and assert both a stream error and `FT_ERR_SYSTEM`. The test is in the wildcard `Test/Test/*.cpp` discovery set, is not visibly excluded for Windows, and `Test/test_internal.hpp` maps `pipe` to `_pipe(..., _O_BINARY)` on Windows while supplying Windows descriptor constants/includes. The production writer uses `std::fwrite` and `std::fflush`, so this setup targets the relevant CRT stream failure rather than an unrelated `su_write` hook.

This is an exact deterministic **source-level candidate** for native Windows: the redirected descriptor is a read-only pipe endpoint, so a write through the CRT descriptor should fail. However, source inspection alone cannot prove that the configured Windows CRT accepts this `_dup2` redirection, that `stderr` observes the replaced descriptor as expected, or that its `ferror`/flush behavior matches the assertions. Do not remove the platform caveat based only on the source; keep FND-03c PROVISIONAL until the existing test is run successfully on native Windows. No separate Windows seam appears necessary unless that runtime check fails.

## Count effect

- New registrations: **0**.
- Existing ready Errno MISSING count: **31** across baseline plus the focused inventory.
- `FND-03c`: **1 PROVISIONAL**, already counted as a status row, not a MISSING registration.
- `ERR-LC-01`: **1 HOLD**, excluded from ready and active MISSING totals.
- No changes to the previously documented case totals.
