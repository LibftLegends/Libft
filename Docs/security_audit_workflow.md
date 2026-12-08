# Security Audit

Before implementing regression tests, consult the [missing-test inventory](missing_test_inventory.md), which records the reviewed gaps and their current evidence status.

Start with the code that owns memory, opens files, or accepts lengths and bytes from callers. Libft combines C-style APIs with C++ internals, including custom allocators, ft_string, and platform-specific file handling. Audit the public contract and the implementation together. Use local tools and ordinary CI so the workflow runs independently of Daybreak.

First pass. Review CMA and SCMA ownership and size calculations, then trace filesystem path and temporary-file call sites through to the OS operations. Preserve the existing filesystem tests and run them on Linux and Windows/MinGW.

## Evidence and finding status

The evidence in this section comes from the supplied audit notes and discussion.

The filesystem notes report 159,201 safe-join comparisons matched and a focused 152/152 test run passed. The excerpt adds tests for normalized joins and rejected paths, 256 candidate names across eight threads, and a prefix that aliases the output string. These results cover the recorded cases. The notes describe filesystem_temp_path as a candidate-name generator and document file_secure_temp_file for exclusive creation. The recent audit discussion identified stale SCMA handle rejection after slot reuse or compaction as a regression test to add or verify.

Confirmed vulnerabilities in the supplied material: none established. The checklist contains review targets. Use these statuses in the audit log.

| Status | Evidence required |
| --- | --- |
| Potential risk | A concern from code review, a tool alert, or a gap in coverage. Record the exact contract or assumption that needs checking. |
| Confirmed defect | A supported call or relevant failure path demonstrably violates the contract. Record the commit, platform, expected behavior, and observed behavior. |
| Confirmed vulnerability | Evidence establishes a reachable security boundary violation and a concrete effect, such as memory corruption, unauthorized file access, disclosure, or service exhaustion. Record who controls the input and what conditions must hold. |
| Fixed and regression covered | The fix restores the contract, the focused test passes, and the affected CI jobs pass. Link the fix, test, and results. |

## Prioritized audit checklist

### P0 Memory and trust boundaries

CMA and SCMA lifetimes. Trace ownership across allocate, resize, move, free, reuse, and compaction. Check double free, use after free, underflow, overflow, alignment, and reads of uninitialized or newly reused storage. For CMA, audit borrowed raw-pointer lifetimes. For SCMA, require a freed handle to stay invalid after reuse and compaction while live handles still work and preserve their data. Check generation rollover if handles use generation counters.

Integer arithmetic. Review element count × element size, length + terminator, header + payload, offsets, alignment rounding, growth, and signed-to-unsigned or narrowing conversions. Check bounds before arithmetic, allocation, or pointer movement. Use the actual destination type's limit and review ft_size_t conversions at system API boundaries. Test zero, exact fit, one beyond the limit, and the largest representable arguments with checked helpers or stubs so boundary tests stay small.

Input contracts. Define what each public API accepts for null and zero-length arguments, overlap, aliasing, and failure-state outputs. For parsers, validate lengths against remaining bytes before reading, copying, or allocating. Cover empty, truncated, oversized, malformed, and binary inputs. Add explicit limits on sizes, nesting, and retry work where callers can supply untrusted data.

Filesystem containment. Check lexical behavior for both separator styles, root boundaries, drive-relative and UNC paths, and normalization. Trace which callers use filesystem_safe_join_path or filesystem_is_inside_root to authorize an actual open, create, or rename. Verify the OS-level containment contract separately wherever symbolic links, junctions, or concurrent path changes can affect resolution. Linux directory-descriptor-relative resolution is one platform-specific option. Linux openat2 documentation

Temporary-file creation. Trace sensitive callers to file_secure_temp_file and check exclusive creation, restrictive access, bounded retries, and cleanup. Retain the candidate-name concurrency and aliasing tests. Add a controlled existing-file test that asserts the existing file is unchanged and the helper follows its error or retry contract. Check the Windows creation disposition in its native job. Microsoft CreateFileW documentation

### P1 Failure paths and resource ownership

Cleanup and rollback. Inventory heap blocks, file descriptors, Windows handles, sockets, locks, and mappings. For each acquisition, identify the owner and release path. Inject allocation failures and I/O failures where practical, including short reads or writes and interrupted I/O where supported. Assert the documented error, a valid output state, and balanced resource counts. Check C++ exception paths where they can occur.

File replacement. Exercise write, close, rename, and sync failure paths according to the API's contract. Check that temporary files are cleaned up and the destination has the expected state before and after the replacement point. Check atomic visibility for filesystem_atomic_write and verify the separate crash-durability contract of file_replace_safe on each supported platform.

Concurrency and limits. Review shared allocator state and documented thread-safe APIs under contention. Bound resource growth for very large messages and repeated failures. Match each thread test to the concurrency guarantee it checks.

### P2 Coverage across builds

Run native Linux and Windows/MinGW tests for platform-sensitive code, plus a supported narrower-width build if applicable. Exercise feature variants when they affect the changed path.

Review optimized builds for changes to copy routines, pointer aliasing, custom allocation, and cleanup. Track sanitizer suppressions and exclusions with a reason and a review owner.

## Tools and CI cadence
### Clang ASan and UBSan

On each change, instrument the library and test executable at compile and link time. Start with -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=undefined. Use supported leak detection. Add focused unsigned-integer-overflow and implicit-integer-conversion checks for size and offset code and triage intentional wrap. ASan · UBSan

### Clang Static Analyzer and compiler warnings

Review changed C/C++ paths with scan-build and enable targeted warnings such as -Wall -Wextra -Wconversion -Wsign-conversion. Triage new findings against the API contract. Clang Static Analyzer

### Clang TSan

In a separate Linux build, run allocator and filesystem concurrency tests with -fsanitize=thread. Run on relevant changes and in the scheduled suite. TSan

### Valgrind Memcheck

Use a separate Linux debug build for periodic leak and uninitialized-read checks. Check whether CMA and SCMA need memory-pool annotations. Add per-slot assertions or allocator-aware instrumentation because backing allocations can hide internal lifetime and bounds errors from general-purpose tools. Memcheck memory pools

### LLVM libFuzzer

Run short, time-bounded smoke tests for changed targets in CI and longer runs on a schedule. Instrument Libft itself and link the harness with ASan and UBSan. LLVM libFuzzer

## Fuzz targets and regression tests
Start with isolated targets for path normalization and safe joins, parsing and protocol framing, and allocator operation sequences. Feed deterministic harnesses with synthetic data. Bound input length, operation count, time, and memory, and keep filesystem tests inside a disposable test directory. Seed with valid examples, malformed or truncated inputs, and known boundary cases.

Paths. Assert the documented lexical root and separator rules on accepted paths. Use native filesystem tests for OS-level containment and creation behavior.

Parsers. Check that the parser consumes at most the supplied bytes, returns the expected rejection, and leaves outputs in the documented state. Compare standard-library equivalents only where contracts match.

Allocators. Use a small reference model for live handles, buffer sizes, and expected contents. Check successful operations and documented rejections after each step.

Put durable regressions in the existing FT_TEST suite where practical. Assert the required behavior and include a valid neighboring case to catch a fix that rejects everything. For SCMA, assert that the old handle is rejected and the live handle still works after reuse or compaction. For temporary paths, keep both the concurrent-name and aliasing checks. Use synthetic fixtures that encode the contract, and link each confirmed fix to its permanent CI test. Keep the seed corpus versioned and review which seeds add coverage.

## Workflow for each change
Scope the change. Record the commit, public entry points, callers, input origins, owners, supported platforms, and the guarantees at risk.

Trace the paths. Walk input → validation → arithmetic → access or system call → cleanup. Include partial success, failure, and concurrent calls. Use AI review to identify overlooked branches and suggest tests that assert documented contracts.

Run focused checks. Start with existing tests, boundary cases, and fault injection. Run the relevant sanitizer and native platform jobs, plus fuzz smoke tests for the changed targets.

Triage evidence. Record the tool output, observed behavior, security impact and conditions, and status. Treat tool alerts as potential risks until their relevant paths and effects are verified.

Fix and verify. Add a durable test for the expected behavior, confirm it catches the regression and passes with the fix, then rerun the affected CI jobs. Block merges on new sanitizer failures or confirmed reachable security regressions in the changed code. Record open risks with an owner and a next check.

Copy for each review. Commit/PR · APIs and platform · Contract and input origin · Risk or finding status · Evidence and impact · Fix/decision · Regression test · CI result · Owner and next check

## Project references

- Pasted markdown(2).md (source listed in the supplied notes)
- Recent ChatGPT conversation “Security Audit Libft” (source listed in the supplied notes)
- [Filesystem atomic writes and safe paths design](filesystem_atomic_writes_and_safe_paths_design.md)
