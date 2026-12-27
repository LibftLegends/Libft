# Libft missing-test inventory

*Editorial inventory drafted with GPT-6 Luna. This document records coverage gaps before the regression batches proposed here are written; other audit changes may already be present in the checkout.*

## Individual case counts

See the [individual test case count report](missing_test_case_count.md) for the original grouped 53-module rollup, scenario statuses, lexical registration denominator, and evidence appendices. These are historical grouped counts (239 overall MISSING, 140 lifecycle MISSING) before atomic expansion. The current atomized deltas and parent replacements are tracked in the [atomic census](missing_test_atomic_census.md), with declaration/body completion and module-level residuals in the [scope matrix](missing_test_scope_matrix.md). Batch test writing by module/class, but use one independently runnable `FT_TEST` per distinct behavior, lifecycle operation/state, or failure site; multiple assertions may share a body when they verify one behavior. Re-count grouped rows as they are split.

## Reading this inventory

Preserve each section’s assigned ID (for example `FND-01`, `RES-01`, `CPP-01`, `TPL-01`, `FS-01`, `RT-01`, `SVC-01`, and the other area prefixes); do not renumber or reuse IDs. **Verified gap** means the current matching test files were checked and no test for the stated behavior was found. **Candidate** means a plausible omission remains to be checked against the full test bodies or contract. **Uncertain/provisional** items need further branch, reachability, seam, or contract confirmation before implementation. These statuses describe coverage review only; they do not establish an implementation defect or vulnerability. Unless explicitly labeled **Verified gap**, entries are candidates; any entry whose evidence calls its status uncertain, unverified, or provisional remains provisional until checked. Each item should identify the implementation file/function and the precise failure branch or contract at issue, alongside existing test evidence. Where this pinpoint evidence is incomplete, treat the item as provisional. Proposed tests must assert the documented contract, include a valid neighboring case where relevant, and state expected error/output state.

## Execution order

Run focused test batches in lifecycle-first order: ownership, initialization/destruction, copy/move and rollback; then allocation and size boundaries; input parsing and protocol rejection; files and platform-sensitive behavior; codecs, math, services, game, and runtime integration. Keep batches small and report the IDs covered, command, platform, and result. Run platform-sensitive checks on native Windows locally; do not treat cross-compilation or emulation as a Windows runtime result. Follow the repository’s test naming, allocation-failure, and output rules in `Libft/AGENTS.md`, and the evidence/status distinctions in `Libft/Docs/security_audit_workflow.md`.
## Module index

[Basic](#basic) · [Errno](#errno) · [Advanced](#advanced) · [Buffer](#buffer) · [GetNextLine](#getnextline) · [File](#file) · [Filesystem](#filesystem) · [ReadLine](#readline) · [URI](#uri) · [Time](#time) · [Config](#config) · [CMA](#cma) · [SCMA](#scma) · [Compatebility](#compatebility) · [System_utils](#system_utils) · [PThread](#pthread) · [Threading](#threading) · [CPP_class](#cpp_class) · [Template](#template) · [JSon](#json) · [XML](#xml) · [YAML](#yaml) · [CSV](#csv) · [Parser](#parser) · [Regex](#regex) · [Networking](#networking) · [API](#api) · [CrossProcess](#crossprocess) · [Command](#command) · [Crypto](#crypto) · [Encryption](#encryption) · [Compression](#compression) · [Encoding](#encoding) · [BMP](#bmp) · [Printf](#printf) · [Math](#math) · [Geometry](#geometry) · [RNG](#rng) · [HTML](#html) · [CLI](#cli) · [Game](#game) · [CardGame](#cardgame) · [Application](#application) · [Analytics](#analytics) · [Logger](#logger) · [Observability](#observability) · [Sink](#sink) · [Storage](#storage) · [Voxel](#voxel) · [Scripting](#scripting) · [DUMB](#dumb) · [GPGR](#gpgr) · [Debug](#debug)

## Inventory

### Basic

- **FND-01 — Secure bounded string family has uneven focused coverage.** `Modules/Basic/basic.hpp` exposes `ft_memmove_s`, `ft_strcat_s`, `ft_strncat_s`; matching focused filenames were not found in `Test/Test` (while `test_basic_memcpy_s.cpp` and `test_basic_strcpy_s.cpp` exist). Candidate cases: null destination/source, destination not NUL terminated within bound, truncation/zero capacity, and verify destination clearing/preservation behavior against each implementation contract. Evidence: `Modules/Basic/basic_memmove_s.cpp`, `basic_strcat_s.cpp`, `basic_strncat_s.cpp`; existing tests `Test/Test/test_basic_memcpy_s.cpp`, `test_basic_strcpy_s.cpp`. **verify** exact expected mutation semantics.
- **FND-02 — UTF-8 conversion allocation boundaries.** `ft_utf8_to_utf16`/`ft_utf8_to_utf32` return allocated buffers and output lengths; current `test_basic_utf8.cpp`/`test_basic_utf8_validate.cpp` cover UTF-8 functionality, but no dedicated allocation-failure/retry test identified. Inject `cma_set_alloc_limit(1)` immediately before each conversion call (single allocation checkpoint expected from the allocating conversion path); assert null and output-length contract, reset once to `0`, then successful retry. **verify** allocator use/checkpoint count in source before asserting exact failure.
- **Already covered evidence:** `test_basic_size_add_checked.cpp`, `test_basic_size_multiply_checked.cpp`, `test_basic_align_up_checked.cpp`, `test_basic_parse_{int64,uint32,uint64}.cpp`, `test_basic_utf8*.cpp`, and the broad `test_basic_additional_coverage.cpp` / `test_basic_extra_libft.cpp` cover substantial API groups. Avoid duplicating without checking their bodies.

### Errno

- **FND-03 — errno formatting has limited write-failure boundary evidence.** `test_errno.cpp` includes long-prefix/newline and stderr write failure (`test_errno_perror_reports_write_failure_on_read_only_stderr`); registry tests include documented codes, dense edges/gaps/sparse codes. Candidate: `ft_strerror` unknown extreme negative/positive values and `ft_perror` empty string or embedded newline prefix, only if not in existing bodies. Evidence: `Modules/Errno/errno_strerror.cpp`, `errno_perror.cpp`, `Test/Test/test_errno.cpp`, `test_errno_registry.cpp`. **verify** current body assertions before adding.
- **Allocation/syscall failures:** no allocator-owned resources in the exposed Errno API. The existing stderr write-failure test is the known syscall failure coverage; exact injection is the read-only/closed stderr descriptor setup in that test, then call `ft_perror` and assert `FT_ERR_IO`/errno mapping. No generic allocation injection candidate identified.
- **Lifecycle:** no lifecycle class in `errno.hpp`; no class lifecycle checklist applies.

### Advanced

- **FND-04 — UTF-8 transform and grapheme helpers need pointer/size boundary matrix.** API includes `ft_utf8_transform`, `_alloc`, `ft_utf8_next_grapheme`, and `ft_utf8_duplicate_grapheme`; existing `test_advanced_text_transform.cpp` and `test_advanced_strings.cpp` may cover normal/error cases but dedicated boundary evidence is unclear. Candidate cases: exact-fit vs one-byte-short output, null hook/output pointer, malformed/truncated UTF-8, grapheme index at end and beyond end, and duplicate allocation failure/retry. Evidence: `Modules/Advanced/advanced.hpp`, implementation `advanced_utf8.cpp`; existing tests above. **verify** candidates against test bodies/source.
- **FND-05 — allocation failure depth for compositional helpers.** Public allocating APIs (`adv_strjoin_multiple`, `adv_split`, `adv_format_string`, `adv_strtrim`, `adv_locale_casefold`, conversion-to-string helpers) have failure/partial-cleanup potential. Matching tests are grouped (`test_advanced_join_format.cpp`, `test_advanced_strings.cpp`, `test_advanced_text_transform.cpp`, `test_advanced_memory.cpp`); no per-checkpoint failure matrix identified by filenames. For each helper, set a non-zero CMA limit at the allocation just before its initial result allocation, assert null/partial-array cleanup contract, reset once, and retry successfully; for `adv_split`, step allocation limit through pointer-table then token allocation checkpoints to catch partial-token leaks. **verify** checkpoint counts and whether libc allocations bypass CMA before specifying limits.
- **Already covered evidence:** `test_advanced_numeric.cpp`, `test_advanced_memory.cpp`, `test_advanced_join_format.cpp`, `test_advanced_strings.cpp`, `test_advanced_text_transform.cpp` map to major API families; inspect bodies before treating any candidate as wholly absent.

### Buffer

- **Lifecycle checklist:** `ft_byte_buffer::initialize()`/`initialize(capacity,fixed)` → uninitialized state becomes initialized, repeated initialize result; `destroy()` twice and operations after destroy (expected error/state behavior); `initialize` after destroy; `move(other)` for initialized/uninitialized/destroyed source and initialized destination, expected source reset and destination ownership/state; copy-init from each source state. Evidence `Test/Test/test_buffer_byte_buffer.cpp` has copy-preserves-state and several operations, but no lifecycle-focused test filename. Candidate **FND-06**: a `test_buffer_byte_buffer_lifecycle` matrix. **verify** operation-on-uninitialized/destroyed expected return codes from implementation/AGENTS lifecycle contract.
- **FND-07 — allocation rollback/retry outside reader initialization.** Existing `test_buffer_initialize_from_reader_rolls_back_and_retries` proves reader rollback; `test_buffer_byte_buffer_fixed_capacity_rejects_growth` proves fixed-capacity behavior. Missing focused candidates: `reserve` growth allocation fail must retain old bytes/capacity; `append`/`append_buffer` growth fail must not commit partial bytes; `shrink_to_fit` allocation failure should preserve usable prior storage. Inject `cma_set_alloc_limit(1)` immediately before each operation that forces reallocation (seed buffer first, reset allocator limit, then failure call); assert state snapshot unchanged, reset once, retry. **verify** `reserve_internal` actual allocation count.
- **FND-08 — serialized integer boundaries/invalid encodings.** Existing endian/varint roundtrip covers representative success, view bounds and search/peek/slice helpers have coverage. Candidate: truncated fixed-width reads and truncated/overlong/overflowing varuint64 must report error without advancing read cursor or changing output; test `append_varint64`/`read_varint64` at INT64_MIN/MAX. Evidence `test_buffer_byte_buffer.cpp`, source `buffer_byte_buffer.cpp`. **verify** exact contract for cursor/output on failure.
- **Already covered:** sized append transaction, reader rollback/retry, consume, fixed capacity, overwrite cursor, endian, view bounds, copy init, thread toggle, varint roundtrip, search/peek/skip/slice, append/prepend including self cases, shrink success, and slice ownership (`test_buffer_byte_buffer.cpp`).

### GetNextLine

- **Lifecycle checklist:** `gnl_stream::initialize()` twice (existing abort test), `destroy()` twice (existing success test), `read()` on destroyed (existing abort test), reinitialize after destroy (existing callback test); remaining candidates are `move` from initialized/uninitialized/destroyed source into initialized/uninitialized destination and subsequent read/reset/destroy ownership checks; `init_from_fd/file/callback` before initialize, after destroy, or reconfigure already active source; reset before initialize/after destroy. Expected invalid-state behavior appears abort-style for some methods (`abort_lifecycle_error`), while `reset`/`destroy` are idempotent in current tests. Evidence `Test/Test/test_get_next_line_stream_lifecycle.cpp`; **FND-09**, verify exact abort vs return behavior per method in `get_next_line_stream.cpp`.
- **FND-10 — stream I/O edge cases.** `test_get_next_line.cpp` covers long/unterminated lines, zero buffer, closed fd, ownership replacement and numerous allocator failures. Candidate gaps: callback return 0 vs negative, callback returning more than requested, short read followed by EOF, EINTR retry, fd/file read error after partial line, and two interleaved descriptors’ independent leftovers. Source `Modules/GetNextLine/get_next_line.cpp`, `get_next_line_stream.cpp`; tests `test_get_next_line.cpp`, `test_get_next_line_stream_lock_failure.cpp`. **verify** whether callback contract permits oversized return and whether EINTR handling is intended.
- **Allocation checkpoints and evidence:** existing failure tests explicitly cover initial `get_next_line` allocation (`test_get_next_line_allocator_failure_sets_errno`, limit 4), leftover allocation, hash-map allocation, late failure (limit 16), very-late growth (limit 40), second-call late failure (limit 24), and multi-success cleanup. Those cases reset CMA limit in the existing tests. Additional candidate: failure at initial `gnl_stream::enable_thread_safety` mutex allocation, then retry enable/disable (if mutex allocation routes through CMA). **verify** source checkpoint; existing lock failure tests use injected mutex lock failure, not allocation failure.

### File

**FS-01 — filesystem operation failures are not consistently forced at the failing syscall.** `test_file_io.cpp` does cover close/read-stream failure by closing the underlying descriptor (`test_file_fclose_failure_sets_errno`, `test_file_fgets_stream_error_sets_errno`) and verifies basic EOF/null/negative-size behavior. The broader wrappers in `Modules/File/file_copy.cpp`, `file_move.cpp`, `file_delete.cpp`, `file_mkdir.cpp`, `file_recursive.cpp`, `file_list_directory.cpp`, `file_metadata.cpp`, `file_hash.cpp`, and `file_watch.cpp` need deterministic failure cases for their actual failing calls (open/read/write/rename/unlink/stat/opendir/readdir/closedir/watch backend), checking returned errno/error and cleanup. The focused file tests show normal paths and selected invalid inputs; no syscall injection/failure matrix appears in the named tests. **Verified gap:** there are no `FT_TEST` cases in `test_file_io.cpp` that force partial write/read or mid-copy failure and assert destination cleanup/partial-file contract. Whether other files cover each wrapper failure path is **uncertain** without a full test-body audit.

**FS-02 — allocator failures in heap-returning file helpers.** `file_read_all.cpp` (implementation included through `file_read_write.cpp`/related module sources) and `file_hash.cpp` allocate buffers/results; matching existing tests include `test_file_read_all.cpp` and `test_file_hash_metadata.cpp`. No `cma_set_alloc_limit` hit was found in those focused test files by source search. Add allocation failure at each allocation depth, assert exact `FT_ERR_NO_MEMORY`/errno contract and no leaked open handle or partial output. This is a **verified candidate gap** from matching tests; allocator behavior should be checked against the exact helper implementation before setting expected error channel.

**Existing coverage:** `test_file_io.cpp` covers fopen valid/invalid/null, fclose null and closed-descriptor failure, fgets lines/EOF/edge sizes/closed-descriptor failure, and directory enumeration basics. Other test files include `test_file_read_all.cpp`, `test_file_write_all.cpp`, `test_file_write_all_atomic.cpp`, `test_file_copy.cpp`, `test_file_replace_safe.cpp`, `test_file_delete_recursive.cpp`, `test_file_get_size.cpp`, `test_file_get_type.cpp`, `test_file_get_permissions.cpp`, and `test_file_watch.cpp`.

### Filesystem

**FS-03 — filesystem allocation failure contracts.** Heap-returning APIs in `filesystem.hpp` (`filesystem_normalize_path`, join/safe-join, canonical path, basename/dirname/extension/stem) return `ft_string *`; `filesystem_temp_path` writes to an existing string, and recursive walk can fail while traversing. Matching tests cover path helpers, canonicalization, safe joins, temp path and glob (`test_filesystem_path_helpers.cpp`, `test_filesystem_canonical_path.cpp`, `test_filesystem_safe_join_path.cpp`, `test_filesystem_temp.cpp`, `test_filesystem_glob.cpp`). Add allocator-limit cases at output initialization/growth and traversal setup. Assert null or exact status, preserve caller output where promised, and clean resources. `filesystem_temp_path` specifically has alias and concurrency tests, but no forced allocation failure observed in that test. **Verified gap** for temp allocation; broader path allocation coverage is **uncertain** because all test bodies were not exhaustively audited.

**FS-04 — real filesystem syscall failures and walk boundary behavior.** Existing path, safety, glob, and temp tests establish successful behavior. `filesystem_atomic_write` and `filesystem_walk_recursive` are exposed in `filesystem.hpp`; matching files include `test_filesystem.cpp`, `test_filesystem_validate_inside_root.cpp`, and `test_filesystem_temp.cpp`. Ensure missing/unreadable root, callback non-success, directory-entry/stat failure, and atomic temp-create/write/flush/rename failure exercise the exact syscall and verify cleanup/atomicity. In the inspected `test_filesystem_temp.cpp`, tests assert distinct parallel paths and prefix aliasing only; these injected OS failure cases are a **verified gap there**. Failure coverage elsewhere is **uncertain**.

### ReadLine

**FS-05 — terminal/syscall failure paths and input bounds.** `readline.hpp` exposes history storage/load/save, callbacks/candidates, state editing, and `rl_readline`; the module additionally implements terminal raw-mode and key handling. Existing files are broad (`test_readline.cpp`, `test_readline_raw_mode.cpp`, `test_readline_history*.cpp`, `test_readline_session*.cpp`, `test_readline_completion.cpp`, `test_readline_utf8.cpp`, `test_readline_keybindings.cpp`, etc.). Focused `test_readline.cpp` visibly includes CMA failure while growing printable input and checks prior buffer/cursor state. Missing deterministic terminal read/write/ioctl/tcsetattr failure checks and history file partial-write/read failures should target the failed syscall and verify terminal restoration/global state reset. **Uncertain gap:** test inventory alone cannot establish whether syscall hooks are present in the other focused files. Bounds cases worth verifying include extremely long input/prompt, cursor positions inside multibyte sequences, malformed UTF-8, and completion candidate accumulation at allocation failure; do not infer missing coverage solely from filenames.

### URI

**FS-06 — partial parse allocation unwind and exact allocator depth.** `uri.hpp` exposes parse, normalize, percent encode/decode, query accessors, component reset/destroy and error accessors. `test_uri_parse.cpp` covers absolute and relative references; matching test files separately cover normalize, query, and percent encode/decode. Add `cma_set_alloc_limit` sweeps over component allocation stages in `uri_parse` and output allocation in normalize/encode/decode/query-get; assert exact no-memory error reporting, zeroed/destroyable components, preserved output-size on failure, and no leaks. The existing parse sample explicitly destroys successful results, but the two viewed cases do not test partial failure cleanup. **Verified gap** in `test_uri_parse.cpp`; allocation coverage in the other URI tests is **uncertain**.

**FS-07 — parser bounds/invalid-input matrix.** The viewed parse tests establish standard absolute and relative inputs. Confirm tests for null input/output, zero/truncated explicit length, embedded NUL, malformed percent escapes, invalid authority/port, empty query/fragment, and size overflow, with exact error code and component state. These are boundary checks tied to `uri_parse`’s `(input,input_size,components)` contract; **uncertain gap** pending full case-by-case review of all URI files.

### Time

**FS-08 — time API failure/bounds and allocator contracts.** Existing coverage is extensive: `test_time_parse.cpp`, `test_time_parse_offsets.cpp`, `test_time_format_relative.cpp`, `test_time_timezone.cpp`, `test_time_async_sleep.cpp`, `test_time_monotonic_point.cpp`, `test_time_thread_safety.cpp`, `test_time_benchmark.cpp`, `test_time_trace.cpp`, and others. The viewed parse test verifies rejection of trailing/truncated timestamp fields while preserving output values, and uses a compatibility hook to force UTC conversion failure. Check, rather than presume absent, coverage for null output pointers, undersized format buffers and exact truncation result, extreme offsets/durations and arithmetic overflow, clock acquisition failure, trace file open/write failure, and CMA failure for allocated `ft_string *` formatting APIs. **Uncertain gap:** broad test inventory exists, so only these precise cases need auditing against test bodies; do not characterize Time as generally untested.

### Config

**FS-09 — parser/writer syscall and allocator failure matrix.** `test_config.cpp` covers null filename, successful parse/errno success, missing-value entries, long physical lines, empty file, INI/JSON round trips, rejected unrepresentable entry preserving existing file contents, thread-safety setup, merge semantics, and an optional-index allocation failure (`test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated`, with `cma_set_alloc_limit`). Add failures for config object/entry/string allocations during parse, input open/read errors, output open/write/flush/close/rename failures and watch creation backend errors. Verify exact errno/status, partial config cleanup, and destination preservation. **Verified gap:** there is one intentional merge allocation failure case, but no allocation-limit cases are visible in `test_config.cpp` for parser or writer paths; syscall failures beyond representability are also not visible in the reviewed cases. Other modules may exercise shared file behavior but do not prove Config cleanup contracts.

**FS-10 — config boundary/merge contracts.** Current coverage includes one long-line boundary test and duplicate/null-section indexed merge preservation. Audit empty keys/sections, CRLF and final line without newline, embedded NUL, duplicate precedence, null config pointers, self-merge/aliasing, and size overflow. Existing named tests establish selected boundaries but do not establish this full matrix. **Uncertain gap** until all 800+ lines of `test_config.cpp` are enumerated by assertion semantics.

### CMA

#### RES-01 — CMA backend replacement rollback and outstanding allocations
**Evidence:** `Libft/Modules/CMA/cma_backend.cpp` exposes backend selection/transition; tests cover backend operations (`Libft/Test/Test/test_cma_backend.cpp`), allocation control (`Libft/Test/Test/test_cma_failure_injection.cpp`), and timeout (`Libft/Test/Test/test_cma_transition_timeout.cpp`). No test name or visible current coverage specifically combines a failed backend transition with preservation of the active backend and outstanding allocation ownership. **Uncertainty:** confirm full test bodies before treating this as definitive; the indexed tests are broad.
**Add:** use `cma_set_backend(...)` (or actual transition API declared in `CMA.hpp`) with a test backend whose install/metadata callback fails after a successful allocation. Assert transition returns its documented error, the previous backend remains active, the pre-existing pointer is still recognized/freed by its owning backend, and a subsequent valid transition succeeds.

#### RES-02 — Exact aligned allocation and reallocation failure cleanup
**Evidence:** deterministic controller supports allocation, reallocation, and aligned-allocation failure by call number (`Libft/Test/Test/test_cma_failure_injection.hpp/.cpp`); CMA has `cma_aligned_alloc.cpp`, `cma_realloc.cpp`, and `cma_memdup`-adjacent coverage (`Libft/Test/Test/test_cma_memdup.cpp`). Existing controller tests validate hook targeting, but coverage should explicitly assert API-level invariants at failure boundaries. **Uncertainty:** there may already be isolated failure assertions in `test_cma_alloc.cpp` or `test_cma_limits.cpp`.
**Add:** target the aligned allocator's first backend call and the reallocator's first backend realloc call through `test_cma_failure_controller_fail_next`; assert null/error result, old realloc pointer remains readable/owned on failure, allocation count/size stats are unchanged, and controller cleanup reports no leaked test allocations. Also cover size 0 and alignment at/below/above accepted boundaries.

### SCMA

#### RES-03 — SCMA initialize/destroy/reinitialize lifecycle edges
**Evidence:** lifecycle, accessor lifecycle, and allocation failure are separated across `Libft/Test/Test/test_scma_lifecycle.cpp`, `test_scma_accessor_lifecycle.cpp`, `test_scma_allocation_failure.cpp`; production owns allocator state and a heap global mutex (`Libft/Modules/SCMA/scma_state.cpp`, `scma_mutex.cpp`, `SCMA.hpp`). The AGENTS contract requires failure to leave destroyed state, destroy idempotence, and cleanup completion. **Uncertainty:** lifecycle tests may cover some of these edges individually.
**Add:** on one `scma_allocator`, assert destroy-before-init and repeated destroy succeed; initialize → allocate → destroy → initialize again works; force initialization failure after partial state and assert state is `FT_CLASS_STATE_DESTROYED`, no handle remains live, and retry succeeds.

#### RES-04 — SCMA compaction failure at each allocation stage preserves handles
**Evidence:** `scma_allocator.cpp`/SCMA compaction uses allocation and is specifically covered by `Libft/Test/Test/test_scma_compaction_failure.cpp`; allocation-failure coverage is in `test_scma_allocation_failure.cpp`. The stated SCMA copy/move/resource contract requires commit-after-fallible-work and coherent allocator state. **Uncertainty:** current compaction test may already iterate selected points, but file-level listing does not establish all points.
**Add:** fail each distinct allocation during compaction (using test hooks/controller if available, otherwise add test-only fail-on-N hook) while allocations exist. Assert compaction reports failure, every preexisting handle resolves to identical bytes and size, allocator integrity check succeeds, retry compaction succeeds, then release all handles and assert zero live blocks.

### Compatebility

#### RES-05 — File descriptor cleanup on partial copy/write failure
**Evidence:** file operations use native open/read/write/close wrappers in `Libft/Modules/Compatebility/Compatebility_file_ops.cpp` and `Compatebility_file_io.cpp`; current `Libft/Test/Test/test_compatebility_file_ops.cpp` checks path/permission/missing-source errors and success, but those are mostly preflight/native errors rather than a failure after destination creation. **Uncertainty:** test hook availability for deterministic short write is unclear (`compatebility_system_test_hooks.hpp` is a system hook header).
**Add:** introduce/use a syscall seam to fail the Nth write or close after destination open. Assert `cmp_file_copy` returns failure, source remains unchanged, partially created destination is removed or documented as partial, both descriptors are closed (tracked by seam), and a subsequent copy succeeds.

#### RES-06 — Native watch setup/read failure cleanup
**Evidence:** watch backend lifecycle coverage exists in `Libft/Test/Test/test_file_watch.cpp`: allocation retry, stop while inactive, stop-from-callback, restart, and event delivery. Service coverage exists in `Libft/Test/Test/test_system_utils_service.cpp` for daemonize/pid-file behavior and signal install/reject/dispatch/restore. Implementations are `Libft/Modules/Compatebility/Compatebility_file_watch.cpp` and `Compatebility_service.cpp`. These existing tests cover the principal lifecycle paths.
**Add:** narrow additional tests to platform-native watch setup/read failures: inject or otherwise deterministically trigger Windows/POSIX native handle creation failure and event-read failure after setup. Assert the native handle/fd and callback/worker are cleaned up, stop/destroy remain safe, and retry/start succeeds. For service behavior, only add equivalent rollback assertions where a native Windows/POSIX setup step fails after an earlier pid-file/signal resource was acquired; assert prior resources are restored/released and existing documented status/errno mapping is preserved. **Uncertainty:** current test seam support for forcing native watch/read failures is unclear.
### System_utils

#### RES-07 — Resource tracer registration rollback on allocation failure
**Evidence:** mutable process-wide tracer registry is implemented in `Libft/Modules/System_utils/System_utils_resource_tracer.cpp`; current test `Libft/Test/Test/test_system_utils_resource_tracer.cpp` provides feature coverage, while AGENTS explicitly allows registry locking but lifecycle demands cleanup after partial setup. No dedicated failure test is listed. **Uncertainty:** allocator failure may not be injectable into stdlib container internals.
**Add:** provide a test seam at registry insertion/registration. Fail insertion after resource acquisition; assert registration returns failure, resource is not reported as tracked, registry count is unchanged, and unregister/cleanup remains safe. Include duplicate registration and unregister-missing boundaries.

#### RES-08 — File stream open/flush/close failure cleanup
**Evidence:** stream and I/O wrappers are split among `System_utils_file_stream.cpp`, `System_utils_file_open.cpp`, and `System_utils_file_io.cpp`; tests cover stream and I/O (`test_system_utils_file_stream.cpp`, `test_system_utils_file_io.cpp`) plus file-copy errors (`test_system_utils_file_copy_errors.cpp`). No explicitly named late close/flush failure test appears in current test list. **Uncertainty:** platform filesystem may make flush/close failure hard to trigger without a seam.
**Add:** use a backend/syscall seam to make open succeed and then fail write/flush/close. Assert first failure is returned, close is still attempted exactly once, stream state resets to closed, second open/read-write cycle succeeds, and no descriptor remains live.

#### RES-09 — Health/service registry initialization rollback and repeated teardown
**Evidence:** health and service APIs have tests in `Libft/Test/Test/test_system_utils_health.cpp` and `test_system_utils_service.cpp`; registry implementation is process-wide. Existing test names establish normal feature coverage, not deterministic registration/start failure or repeated teardown. **Uncertainty:** inspect individual cases if prioritizing; this is a failure-boundary gap based on current test inventory.
**Add:** inject the first registry/node allocation failure and each later native service setup failure. Assert no registry entry/worker/handle survives, error mapping is exact, stop/destroy is idempotent, and a fresh initialize/start succeeds.

### PThread

#### RES-10 — Thread creation failure cleanup and retry at exact native call
**Evidence:** `pt_thread_create` wraps native creation in `Libft/Modules/PThread/pthread_thread_create.cpp`; `Libft/Test/Test/test_pthread_thread.cpp` checks invalid arguments, join/detach errors, and timed join retry. Mutex allocation failure has a deterministic hook (`test_pthread_mutex_allocation_failure.cpp`), but no thread-create native failure test is listed. **Uncertainty:** OS resource exhaustion is not deterministic, so absence of a hook matters.
**Add:** add test-only native `pthread_create` seam that returns a chosen error. Assert output thread handle is reset/invalid, errno or status follows wrapper contract, start routine never ran, and a subsequent create/join succeeds.

#### RES-11 — Condition/barrier initialization partial failure cleanup
**Evidence:** PThread resource wrappers include `pthread_condition.cpp`, `pthread_condition_variable.cpp`, `pthread_rwlock.cpp`, and barrier implementation; test suite has condition, barrier, rwlock and mutex lifecycle files, but no condition/barrier allocation failure counterpart to `test_pthread_mutex_allocation_failure.cpp`. **Uncertainty:** native init failures may be uninjectable in current build.
**Add:** inject failure at each native init stage (including condition attribute setup if used). Assert lifecycle state is destroyed, destroy is safe/idempotent, no native object remains initialized, and initialize retry plus basic wait/signal or barrier cycle succeeds.

### Threading

#### RES-12 — Thread pool partial worker startup rollback after native thread creation failure
**Evidence:** direct Threading coverage exists in `Libft/Test/Test/test_thread_pool.cpp` and `test_template_thread_pool_thread_safety.cpp`. In particular, `test_threading_pool_can_retry_after_worker_storage_allocation_fails` proves retry after worker-vector allocation failure, and `test_thread_pool_move_constructor_preserves_execution` / `test_thread_pool_idle_wait_allows_workers_to_submit_more_work` cover move and worker-submitted work. Production startup in `Libft/Modules/Threading/threading_thread_pool.cpp` reserves worker storage, then creates workers in a loop and invokes `destroy()` on unjoinable worker or push failure. Current tests do not specifically inject failure on native worker creation after one or more successful creations. **Uncertainty:** `ft_thread` construction may have a test seam elsewhere; no such seam was evident in these test bodies.
**Add:** inject native thread creation failure on worker N>1. Assert `initialize()` returns the expected system error, every earlier worker is joined, no worker remains running, the pool state/resources permit retry (including `initialize(1U, 0U)`), then a submitted task executes once and destroy succeeds.

#### RES-13 — Scheduler cancellation and callable cleanup after accepted task
**Evidence:** `Libft/Test/Test/test_task_scheduler.cpp` directly covers submit/future completion, delayed and periodic scheduling, plus a CMA-induced queue failure that verifies a later task can proceed (`test_task_scheduler_queue_failure_releases_mutex`). `Libft/Test/Test/test_thread_pool.cpp` covers cancellation token skip/allow behavior, worker storage allocation failure/retry, and callable capture cleanup included in `wait()`. These are meaningful coverage; the residual gap is specifically scheduler lifecycle/cancellation cleanup for already accepted scheduled work and allocation failures at scheduler task/handle setup. **Uncertainty:** scheduled handle cancellation may be covered indirectly by destructor behavior, but the inspected body only cancels on timeout cleanup, not as the asserted successful path.
**Add:** with `ft_task_scheduler`, schedule a far-future task, cancel its returned `ft_scheduled_task_handle`, and assert the callable/captured resource is released exactly once, the future/handle reaches its documented terminal state, and destroy/reinitialize succeeds. Separately inject failure after queue allocation but during scheduled-task or handle/future setup; assert no orphan task/capture remains, scheduler mutex is usable for a successful submit, and task count/state returns to baseline.



### CPP_class

#### Lifecycle methods and states

- **CPP-01 — `ft_string`, `ft_stringbuf`:** lifecycle coverage exists in `test_cpp_class_string_assignment.cpp`, `test_cpp_class_string_lifecycle_abort.cpp`, `test_cpp_class_string_operation_errors.cpp`, and `test_cpp_class_stringbuf_copy_move.cpp`. Add explicit state-matrix checks for initialize from uninitialised/destroyed/initialised destinations, self-copy/self-move, destroyed source propagation, failed-init destination state, and reinitialize after destroy. [covered: `Test/Test/test_cpp_class_string_lifecycle_abort.cpp`, `test_cpp_class_stringbuf_copy_move.cpp`; unverified: `Modules/CPP_class/class_string.hpp:ft_string::initialize/move/destroy`, `class_stringbuf.hpp:ft_stringbuf::initialize/move/destroy`]
- **CPP-02 — streams (`ft_istream`, `ft_istringstream`, `ft_ofstream`, `ft_fd_istream`):** tests cover lifecycle and selected copy/move (`test_cpp_class_istringstream_lifecycle.cpp`, `test_cpp_class_istream_copy_move.cpp`, `test_cpp_class_ofstream_lifecycle.cpp`, `test_cpp_class_fd_istream_lifecycle.cpp`). Missing common state matrix, repeated destroy, destroyed-source copy/move, self operations, and failed subobject/resource setup rollback for each public initialize path. [covered: those four test files; unverified: `Modules/CPP_class/class_istream.hpp`, `class_istringstream.hpp`, `class_ofstream.hpp`, `class_fd_istream.hpp` lifecycle APIs]
- **CPP-03 — `ft_file`, `ft_file_stream`:** lifecycle/copy-move tests exist (`test_cpp_class_file_lifecycle.cpp`, `test_cpp_class_file_copy_move.cpp`). Add failed-open/copy setup state assertions, replacing an initialized destination, self operations, and destroy/close failure cleanup assertions. [covered: those two tests; unverified: `Modules/CPP_class/class_file.hpp`, `class_file_stream.hpp`]
- **CPP-04 — `DataBuffer`:** lifecycle and record-failure coverage exists (`test_cpp_class_data_buffer_lifecycle.cpp`, `test_cpp_class_data_buffer_record_failures.cpp`, `test_cpp_class_lifecycle_methods.cpp`). Add full copy/move state combinations plus all subobject-init rollback stages; assert every owned buffer/string is released and state becomes DESTROYED after any failure. [covered: `Test/Test/test_cpp_class_lifecycle_methods.cpp:test_data_buffer_move_destroyed_source_marks_destination_destroyed`; unverified: `Modules/CPP_class/class_data_buffer.hpp:DataBuffer::initialize/move/destroy`]
- **CPP-05 — `ft_big_number`:** initialized/destroyed access guards, copy-allocation failure cleanup and retry, arithmetic, hex conversion, and mutex/move/teardown paths have recent direct coverage. Residual candidate: explicit copy/move state matrix cases not evidenced by those tests (self-copy/self-move, destroyed source propagation, failed initialization into an already-initialized destination). Representation is decimal digit bytes, not limbs. [covered: `Test/Test/test_big_number_errno.cpp`, `test_big_number_arithmetic.cpp`, `test_big_number_hex.cpp`, `test_big_number_mutex.cpp`; candidate: `Modules/CPP_class/class_big_number.hpp:ft_big_number::initialize/move/destroy`; implementation: `Modules/CPP_class/cpp_class_big_number.cpp`]
- **CPP-06 — `ft_bitset`:** zero size, exact block boundary, maximum size, and lifecycle guards are directly tested; do not list those as gaps. Remaining candidate: allocation-failure cleanup/retry at backing-storage allocation and invalid index just beyond the maximum supported size, if those branches are reachable. [covered: `Test/Test/test_template_bitset.cpp`, `Test/Test/test_template_bitset_thread_safety_contract.cpp`; candidate: `Modules/CPP_class/bitset.hpp:ft_bitset::initialize/operator[]`]
- **CPP-07 — `ft_nullptr`:** exempt stand-in; verify only pointer conversions/assignment yield null if not already demonstrated. [unverified: `Modules/CPP_class/cpp_class_nullptr.cpp:ft_nullptr`]

#### Exact allocator/failure paths and bounds

- **CPP-08:** `ft_string` has heap-backed storage (no SSO). Existing focused allocation-failure coverage means avoid a generic growth-failure claim; candidate residuals are exact allocation-call sweeps for compound append/assignment paths, preservation of aliased source data during reallocation failure, and max-size addition/terminator overflow boundaries. [covered: `Test/Test/test_cpp_class_string_allocation_failure_paths.cpp`; candidate: `Modules/CPP_class/cpp_class_string_methods.cpp:reserve/append/assign`]
- **CPP-09:** stream/file resource setup failure at each allocation/open/dup/mutex stage; confirm fd remains closed or unchanged, destination DESTROYED, and cleanup attempts continue. Existing generic stream mutex tests do not establish all resource branches. [covered: `Test/Test/test_cpp_class_stream_mutex.cpp`; unverified: `Modules/CPP_class/cpp_class_file_stream.cpp`, `cpp_class_file.cpp`, `cpp_class_ofstream.cpp`, `cpp_class_istream.cpp`]
- **CPP-10:** `DataBuffer` payload growth and record/string subobject setup: inject failure at each allocation boundary, then verify read/write cursor, prior records, subobject lifecycle states, and post-failure reuse. Test exact zero/one/max record and just-over-capacity bounds. [covered: `Test/Test/test_cpp_class_data_buffer_record_failures.cpp`; unverified: `Modules/CPP_class/cpp_class_data_buffer.cpp:DataBuffer::write/read/initialize`]
- **CPP-11:** `ft_big_number` limb growth and serialization buffer allocation failures, plus limb-count multiplication overflow and zero/max limb boundaries. [unverified: `Modules/CPP_class/cpp_class_big_number.cpp`, `cpp_class_big_number_serialization.cpp`]
- **CPP-12:** `ft_bitset` bit-count-to-byte-size overflow, zero bits, exact byte boundary and bit indices `0`, `size-1`, `size`; inject backing allocation failure if dynamic. [unverified: `Modules/CPP_class/bitset.hpp:ft_bitset`]

### Template

#### Lifecycle methods and states

- **TPL-01 — owning containers (`ft_vector`, `ft_deque`, `ft_map`, `ft_unordered_map`, `ft_set`, `ft_stack`, `ft_queue`, `ft_priority_queue`, `ft_circular_buffer`):** dedicated tests cover basic operations, selected moves, and some concurrency; lifecycle state matrix is uneven. For each type, cover initialize/destroy/reinitialize, copy/move into uninitialised/destroyed/initialized destination, destroyed source, self-operation, and failed copy/move leaves destination destroyed and source unchanged. [covered: `Test/Test/test_template_vector.cpp`, `test_template_deque_move.cpp`, `test_template_map_lookup_growth.cpp`, `test_template_unordered_map_copy_move.cpp`, `test_template_set_move.cpp`, `test_template_stack_move.cpp`, `test_template_queue_move.cpp`, `test_template_priority_queue_move.cpp`, `test_template_circular_buffer_move.cpp`; unverified: lifecycle state matrix across `Modules/Template/{vector,deque,map,unordered_map,set,stack,queue,priority_queue,circular_buffer}.hpp`]
- **TPL-02 — smart pointers (`ft_sharedptr`, `ft_uniqueptr`):** copy/move tests exist. Add null/empty/destroyed state transitions, failed control-block/object setup, aliasing/self move, and reset/reuse semantics. [covered: `Test/Test/test_template_shared_ptr_copy_move.cpp`, `test_template_unique_ptr_move.cpp`; unverified: `Modules/Template/shared_ptr.hpp`, `unique_ptr.hpp`]
- **TPL-03 — `ft_optional`, `ft_variant`, `ft_tuple`, `Pair`:** value/move tests exist; add invalid/destroyed transitions, repeated initialize/destroy and failed contained-value construction/copy with rollback. Variant additionally needs every alternative index and invalid-index boundary. [covered: `Test/Test/test_template_optional.cpp`, `test_template_optional_variant.cpp`, `test_template_variant_move.cpp`, `test_template_tuple.cpp`, `test_template_pair_move.cpp`; unverified: `Modules/Template/{optional,variant,tuple,pair}.hpp`]
- **TPL-04 — `ft_pool<T>::Object` / pool:** move, resize, and threading tests exist. Add initialize/destroy/reuse state matrix, handle move assignment self/empty/stale cases, and destruction with outstanding handles. [covered: `Test/Test/test_template_pool_move.cpp`, `test_template_pool_resize.cpp`; unverified: `Modules/Template/pool.hpp:Pool::initialize/destroy/Object::move`]
- **TPL-05 — async/callback owners (`ft_future`, `ft_promise`, `ft_event_emitter`, `ft_graph`, `ft_matrix`, `ft_function`):** selected lifecycle, move, thread, callback and graph-error tests exist, but failure-state propagation/cleanup is not exhaustive. Cover initialize after destroyed, repeated completion/cancel, failed callback/node/value copy, self moves, and source preservation. `ft_function` is explicitly lightweight per AGENTS; focus callable copy/move errors, not lifecycle boilerplate. [covered: `Test/Test/test_template_future_lifecycle.cpp`, `test_template_future_copy_move.cpp`, `test_template_event_emitter.cpp`, `test_template_graph_move.cpp`, `test_template_graph_error_contract.cpp`, `test_template_matrix_move.cpp`, `test_template_function_copy_move.cpp`; unverified: `Modules/Template/{future,promise,event_emitter,graph,matrix,function}.hpp`]
- **TPL-06 — `ft_iterator`, `ft_string_view`, `ft_result`, `ft_bitset`, `ft_trie`, `ft_cancellation_token`:** mostly value/compile/basic tests; determine lifecycle ownership per class and test invalid/destroyed state if lifecycle. Trie copy/move deleted test exists. Add bounds and empty-state behavior for non-owning/value helpers. [covered: `Test/Test/test_template_iterator_copy_move.cpp`, `test_template_result.cpp`, `test_template_bitset.cpp`, `test_template_trie_copy_move_deleted.cpp`; unverified: `Modules/Template/{iterator,string_view,result,bitset,trie}.hpp`]

#### Exact allocator/failure paths and bounds

- **TPL-07 — allocator fault injection:** `test_template_allocator_failures.cpp` covers vector growth (8 inline slots then fail next push), vector copy/move under limit 16, map resize, unordered-map initial allocation; explicitly assert vector remains size 8, copy empty, source size 1, and unordered-map retry succeeds. Missing exact Nth-allocation sweep and leak/element-dtor accounting for every owning container and smart pointer. [covered: `Test/Test/test_template_allocator_failures.cpp`; unverified: `Modules/Template/{deque,set,stack,queue,priority_queue,circular_buffer,shared_ptr,unique_ptr,pool}.hpp` allocation branches]
- **TPL-08 — vector/deque/circular-buffer:** inject failure at initial storage, growth, copy element k, and shrink/resize setup; check capacity/size and element lifetime. Bounds: 0, inline capacity−1, inline capacity, +1; maximum-size addition/multiplication overflow; circular wrap at exactly capacity and one past. [covered: `Test/Test/test_template_vector_replace.cpp`, `test_template_circular_buffer.cpp`; unverified: `Modules/Template/{vector,deque,circular_buffer}.hpp`]
- **TPL-09 — associative containers:** map/unordered-map/set allocation at bucket/table creation, resize/rehash, node/key/value copy, erase/reinsert; failed insertion must preserve existing entries and size. Bounds: empty table, load threshold−1/at/+1, duplicate key, missing key, zero and maximal capacity/overflow. [covered: `Test/Test/test_template_map_lookup_growth.cpp`, `test_template_unordered_map_allocation_failure_paths.cpp`, `test_template_unordered_map_erase.cpp`, `test_template_set_insert_remove.cpp`; unverified: `Modules/Template/{map,unordered_map,set}.hpp`]
- **TPL-10 — pool and smart pointers:** fail object/control-block allocation, pool slab growth, resize allocation and element construction at each index; assert no leaked object, live count, free-list integrity, and outstanding-handle behavior. Bounds: pool size 0/1/capacity/capacity+1; empty/null pointer dereference, reset and aliasing boundaries. [covered: `Test/Test/test_template_pool_resize.cpp`, `test_template_shared_ptr_pair_operations.cpp`; unverified: `Modules/Template/{pool,shared_ptr,unique_ptr}.hpp`]
- **TPL-11 — string_view/iterator/algorithm:** verify empty range, begin==end, last valid and one-past-end access, reverse boundaries, subview offset+length overflow, and sort/search ranges of lengths 0/1/max. [covered: `Test/Test/test_template_algorithm.cpp`, `test_template_iterator_copy_move.cpp`; unverified: `Modules/Template/{string_view,iterator,algorithm}.hpp`]
- **TPL-12 — graph/trie/matrix/tuple/variant/optional:** inject allocation/value-copy failure for each growth or contained-value construction; assert rollback and bounds (empty graph/trie, missing vertex/key, matrix dimension multiplication overflow, matrix 0x0 and edge indices, tuple arity/type access, optional empty/value, variant each alternative and invalid index). [covered: `Test/Test/test_template_graph_error_contract.cpp`, `test_template_matrix_arithmetic.cpp`, `test_template_optional_variant.cpp`; unverified: `Modules/Template/{graph,trie,matrix,tuple,variant,optional}.hpp`]


### JSon

**Proposed lifecycle/state assertions first.** For `json_document` (`Modules/JSon/document.hpp`, implementations in `json_document.cpp`), add an uninitialised → initialized → destroyed → reinitialized sequence asserting state behavior indirectly through API guards, `destroy()` idempotence, destructor safety, and `get_error()`/`get_error_str()` validity after destroy. Exercise explicit `move`/copy initialization where exposed: source remains usable or reaches the documented moved-from state; destination on success contains equivalent tree and on failure is destroyed; retry succeeds. For `json_stream_reader` and `json_stream_writer` in `json_stream_reader.hpp` / `json_stream_writer.hpp`, repeat initialize/read-or-write/destroy/reinitialize and assert callback/allocator resources are no longer retained after destroy. Confirm thread-safety enable/disable and invalid-state calls against declared API.

**Failure injection and boundaries.** Sweep allocation failure at every allocation point in document parse, nested object/array growth, escaped key/value decoding, schema registry growth/migration planning, and streaming token buffering. After each failure assert destination/output unchanged or destroyed per contract, no leaks, stable source, and successful retry. Add malformed/truncated inputs at every token boundary (escape, unicode escape, fraction/exponent, nested close, one-byte stream chunks), embedded NUL/raw controls, maximum numeric magnitude and just-overflow, empty input, and callback over-report/partial-write boundaries.

**Existing coverage evidence.** `Test/Test/test_json_reader.cpp` covers common malformed tokens, raw controls, recovery after allocation failure, long spans, and file/string parity. `test_json_stream_reader.cpp` / `test_json_streaming.cpp` cover small/one-byte buffers, callback errors/over-report, allocator limits, retry/reset, and escaped strings. `test_json_document.cpp` covers pointer errors and transactional updates; `test_json_schema_evolution.cpp` covers migration order and registry allocation retry; `test_json_writer.cpp` and `test_json_serializer.cpp` cover initial/output allocation failures. Missing: direct lifecycle state/destroy/reinitialize/thread-safe contract matrix across JSON lifecycle types and exhaustive nth-allocation sweeps beyond selected failure sites. Exact gaps in state visibility are **unresolved** without full API contract review.

### XML

**Proposed lifecycle/state assertions first.** For `xml_document` (`Modules/XML/xml_document.hpp/.cpp`), assert default uninitialised guards, initialize, destroy twice, initialize-after-destroy, destructor from each state, thread-safe enable/disable and destroy while enabled. For explicit `move` and copy-initialize, assert ownership transfer/copy of attributes and namespace data, source post-move validity, initialized destination replacement, and destroyed destination plus retry on failure.

**Failure injection and boundaries.** Sweep node/attribute/namespace/serializer buffer allocations and document-load conversion allocations; verify no partial tree escapes and an existing destination/output stays unchanged where APIs promise transactional behavior. Parse empty/malformed documents with cut points across tags, quoted attributes, entities, namespace declarations, mixed content, and long counted spans; test depth/node-count boundaries, embedded NUL, and write callback short/zero/error progress. Verify locking failures leave the prior document intact.

**Existing coverage evidence.** `test_xml_document.cpp` covers initialize guard/reinitialize, empty write, allocation failures, invalid input, round-trip, long file spans, atomic writer failures, and root locking/null-node behavior. `test_xml_copy_move_deleted.cpp` covers deleted constructors, move into initialized destination, namespace copy, and copy-failure retry. `test_xml.cpp` includes child-allocation failure; `test_xml_serializer.cpp` covers callbacks. Missing: full destroy/idempotence/destructor/thread-safe lifecycle matrix, systematic allocation-site sweep, and detailed malformed-token truncation/depth boundaries. Whether `xml_node` is independently lifecycle-enforced is **unresolved** pending header/API inspection.

### YAML

**Proposed lifecycle/state assertions first.** For `yaml_value` (`Modules/YAML/yaml.hpp`) and DOM node/report/schema classes (`Modules/Parser/dom.hpp`), test default state guards, initialize/destroy/reinitialize, no-op repeated destroy, destructor cleanup, and move/copy initialization preserving nested ownership and key order. For any thread-safety-enabled value, assert enable/disable and destroy-while-enabled semantics, including error access after destruction.

**Failure injection and boundaries.** Sweep allocations for scalar assignment, nested map/list growth, parser spans, DOM conversion, diagnostics, and serializer output. On every injected failure assert prior scalar/tree/report/output preserved as promised, no stale ordering/index data, destroyed state where initialization fails, and retry success. Boundaries: EOF at each indentation/token edge, tabs/spaces, empty document and empty scalar/list/map, duplicate keys, embedded NUL, deeply nested collections, long chunk-spanning scalars, quoted escapes, and writer short/failed writes.

**Existing coverage evidence.** `test_yaml_reader.cpp` covers malformed structure, premature EOF, allocation/setter failure, file read errors, nested/duplicate ordering, chunked files, and rollback on map growth. `test_yaml.cpp` covers counted NUL slices, allocation-free trim, scalar setter rollback, copy/move ownership and failure cleanup, DOM conversion/retention, round-trip, write failures, thread guard, and output preservation. `test_yaml_serializer.cpp` covers round-trip and null callbacks. Missing: a concentrated lifecycle state/destroy/reinitialize matrix and systematic failure sweep over parser/serializer/conversion allocation sites. Maximum nesting and exhaustive truncation boundary cases are **unresolved** from current FT_TEST names.

### CSV

**Proposed lifecycle/state assertions first.** For `ft_csv_document` (`Modules/CSV/csv.hpp`), add default-state guard, initialize/destroy/double-destroy/reinitialize, destructor cleanup, move semantics (if exposed), and thread-safety toggles/state checks. For read/write backend flows, assert document/source/destination state and preservation after failed initialization or failed commit.

**Failure injection and boundaries.** Inject failure at row, field, header-index, and escaped-field allocation; assert no half-appended row or misaligned header map, old output remains intact, and retry works. Exercise quoted delimiter/quote/newline at first/last positions, CRLF split between chunks, unclosed quote at EOF, doubled quote at chunk boundary, trailing delimiter/empty last record, empty file vs blank line, custom delimiter validation, uint64 zero/max/max+1 and negative input, and backend short/zero/error writes.

**Existing coverage evidence.** `test_csv.cpp` has broad grammar and behavior coverage: quote/empty handling, round-trip, file/backend paths, missing/malformed/unclosed quotes, embedded newline, CRLF, custom/tab delimiters, trailing/consecutive empties, structural delimiter rejection, uint64 negative/overflow, header lookup/typed access/iteration, shared scanner boundaries, and empty-document headers. Missing: lifecycle/state/thread-safety/move tests and allocation failure/transactional rollback coverage. Chunk-boundary splits inside quoted fields and numeric maximum are **unresolved** (test names do not establish them).

### Parser

**Proposed lifecycle/state assertions first.** For `ft_dom_node`, `ft_dom_document`, `ft_dom_validation_report`, `ft_dom_schema` in `Modules/Parser/dom.hpp`, assert lifecycle state guards, initialize/destroy/reinitialize, idempotent destroy, destructor behavior, move/copy initialization if declared, and thread-safety transitions for mutex-owning types. For backend base/derived classes (`document_backend.hpp`), use base references to assert derived initialize/destroy/move preserves dynamic dispatch, owned bytes/endpoints, and source/destination state; test initialized-destination replacement and post-failure retry.

**Failure injection and boundaries.** Inject failures in DOM child/attribute/index growth, schema rule/report diagnostics, file/memory backend storage, HTTP endpoint copy/transport setup. Assert transactional output preservation, key/value alignment, no partial reports, binary payload exactness, and source retention. Boundary cases: zero-length and embedded-NUL buffers, maximum span/count, malformed path escape/empty segment, absent intermediate node, duplicate schema rules, backend read/write partial progress, HTTP response truncation and transport errors. Ensure all mutex setup/lock failures leave valid recoverable state.

**Existing coverage evidence.** `test_parser_dom.cpp` exercises attribute growth rollback, node destroy/reinit, find path, schema/report failure and validation, JSON/XML/YAML bridge conversion failures and destination preservation. `test_parser_document_backend.cpp` covers memory/file backend lifecycle and locking through base references, binary storage rollback, HTTP endpoint configuration rollback and binary transport. `test_observability_parser_counters.cpp` concerns counters, not parser lifecycle. Missing: explicit lifecycle/move state matrix for each DOM/backend class, systematic allocation failure sweep, and short/partial backend I/O/error contracts. Maximum size/depth limits are **unresolved** from current tests.

### Regex

**Proposed lifecycle/state assertions first.** `regex_count_matches` and `regex_pattern_cache` (`Modules/Regex/regex.cpp`, public declarations in `regex.hpp`) appear function/cache based rather than lifecycle classes; verify no lifecycle state expectations apply. Add tests that repeated calls with same and different pattern content reuse safely, cache clear/eviction/rebuild semantics (if public), and concurrent calls do not share mutable match state or leak thread-local diagnostics. If cache owns resources, document/exercise cleanup and failure recovery.

**Failure injection and boundaries.** Test invalid/null pattern/text permutations, compile failure followed by valid retry, allocation failure during compile/cache insertion, and cache collision/eviction at capacity. Boundaries: empty pattern and empty text, zero-length matches, anchors/lookarounds if supported, multibyte bytes, very long input/pattern, overlapping matches (non-overlap contract), and repeat counts near counter limits. Assert exact count and unchanged error on success/reset behavior.

**Existing coverage evidence.** `test_regex_count_matches.cpp` tests non-overlapping count, invalid arguments/patterns, empty text/zero-length matches, and same-content pattern reuse with capture semantics. There are no lifecycle tests (likely appropriate if API remains stateless), allocation-failure/cache-capacity/concurrency tests, or long-input/count-overflow boundaries. Cache ownership/concurrency contract is **unresolved** from the limited source evidence.

### Networking

Lifecycle checklist (verified gaps / partial coverage)

| Method | Invalid state | Assertion |
|---|---|---|
| `ft_socket::initialize` / `destroy` / `move` (`Modules/Networking/socket_class.hpp`) | initialize after destroy; duplicate destroy; move from uninitialized or into live destination | return code, descriptor ownership, both objects' usable/destroyed states |
| `event_loop_initialize` / `event_loop_run` / `event_loop_destroy` (`networking.hpp`) | null/uninitialized loop; invalid timeout; run after destroy | exact error, no descriptor registration leak, repeat destroy safety |
| `networking_message_transport::initialize` / `destroy` / `move` (`message_transport.hpp`) | duplicate init/destroy; invalid config; move from failed/uninitialized source | status, peer/connection counts, stale handle rejection, retryable state |
| `networking_message_connection::close` (`message_transport.hpp`) | close twice; close invalid handle; close while reliable data is queued | close result and reason, queue drain/retention, peer notification exactly once |

Existing coverage is substantial: `test_networking_socket_handle_lifecycle.cpp`, `test_networking_message_transport.cpp`, `test_networking_secure_channel_rotation.cpp`, and replication tests cover descriptor ownership, transport churn/reinit/move, reliable close, and transactional key-rotation errors. Do not duplicate those cases. The above lifecycle combinations are candidate gaps where those exact transitions are not evident from the named tests; verify bodies before adding cases.

Precise native failure injection and boundaries

- `networking_test_hooks.hpp` exposes deterministic test-only injection for connection/frame/packet/reassembly/message allocations; event enqueue, datagram send, mutex allocation, command enqueue; handshake, worker create/wakeup; and secure-channel derive/init/swap steps. Use `networking_test_failure_begin`, fail one named point at the operation boundary, then assert status and state invariants; always reset/end the schedule. Existing `test_networking_failure_injection.cpp` and named failure tests in `test_networking_message_transport.cpp` already exercise several points.
- Gap: native OS failures at `nw_socket`/`nw_connect`/`nw_send`/`nw_recv`, selector/epoll/kqueue registration and wait, and native thread creation are not represented by these hooks. Add only where a public path can deterministically assert cleanup; prefer loopback sockets/pipe readiness and invalid descriptors for OS-owned failures. Keep platform-specific assertions gated (epoll/kqueue/select), and assert the translated error plus descriptor/registration cleanup, not errno text alone.
- Uncertain: test names show readiness cases for epoll and kqueue and mixed descriptors, but do not establish Windows `select` parity or all registration-failure cleanup. Inspect platform-specific bodies/CI matrix before classifying these as missing.

### API

Lifecycle checklist (verified gaps / partial coverage)

| Method | Invalid state | Assertion |
|---|---|---|
| `api_tls_client::initialize(host, port, timeout)` / `destroy` / `move` (`Modules/API/tls_client.hpp`) | invalid host/port/timeout; request before init; destroy twice; move with live connection | error diagnostics, socket/TLS cleanup, source and destination state |
| `api_streaming_handler::initialize` / `destroy` / `move` (`api.hpp`) | missing callback; callback-copy failure; use after destroy | exact status, callback ownership and mutex transfer, no callback before full validation |
| `api_retry_policy::initialize` / `destroy` / `move` (`api.hpp`) | out-of-range retry/circuit values; use before init | validation status and defaults/state unchanged |
| `api_promise::request` and sibling promise methods (`promise.hpp`) | duplicate request; null callback/host; request then destruction before completion | one completion, no use-after-destroy, callback/result ownership |

Existing API coverage includes request formatting, response framing, retry/circuit logic, pool, promises, async submit, TLS diagnostics, and transport hooks (see `test_api_*.cpp`). The lifecycle matrix above is a gap candidate, not a claim that every method lacks any adjacent behavior test.

Precise native failure injection and boundaries

- `api_transport_hooks` (`api_transport_hooks.cpp`, declared from `api.hpp`) replaces transport behavior with deterministic test callbacks. It is suitable for HTTP status, retry sequencing, async completion, and callback ordering, but it does not inject native DNS/socket/TLS-library failures.
- `test_api_connection_pool.cpp` has allocation-failure coverage for key construction and copy/move handles; `test_api_http_request_header.cpp` covers allocation failure preserving output. Gaps to assess: actual native connect/handshake/read/write failures at `api_request.cpp`, `api_request_tls.cpp`, and `api_tls_client.cpp` boundaries, with assertions for socket closure, pool eviction, retry count, and diagnostics. Use loopback peers that close/reset/stall at controlled protocol phases; do not rely on public internet or timing-only sleeps.
- Uncertain: `Test/Efficiency/Standalone/check_api_https_memory_transport.cpp` and `Test/tools/verify_api_tls_client.py` may cover transport and TLS lifecycle behavior outside FT_TEST. They are not FT_TEST bodies, so their assertions and reproducibility must be checked before declaring a full gap.

### CrossProcess

Lifecycle checklist (verified gaps / partial coverage)

| Method | Invalid state | Assertion |
|---|---|---|
| `cp_send_descriptor` / `cp_receive_descriptor` (`cross_process.hpp`) | invalid socket; truncated descriptor; malformed fixed-size name | exact status and unchanged output message on failed receive |
| `cp_write_memory` (`CrossProcess_write_memory.cpp`) | invalid layout/address; null payload with nonzero length; payload larger than writable region; stale mapping | status and shared bytes/error slot unchanged on failure |
| `cp_receive_memory` (`CrossProcess_receive_memory.cpp`) | absent mapping; invalid layout; owner-recovered mutex; output objects already populated | consumed flag, publication/clearing semantics, output state and mapping cleanup |

Existing files are `test_cross_process_write.cpp`, `test_cross_process_validation.cpp`, `test_cross_process_receive.cpp`, `test_cross_process_mutex_wait.cpp`, and `test_cross_process_memory_windows.cpp`. This module has explicit specialized coverage; exact holes in malformed/truncated descriptor behavior are uncertain until those bodies are compared to `Compatebility/compatebility_cross_process.hpp`.

Precise native failure injection and boundaries

- There is no CrossProcess-specific deterministic native failure-hook header/source in `Modules/CrossProcess`; `cp_send_descriptor` and `cp_receive_descriptor` delegate to compatibility OS calls. Avoid fake status injection that bypasses mapping/mutex cleanup.
- Native boundary candidates: use a local socket pair for partial/truncated descriptor transfer; create/remove a real shared-memory mapping to test open failure; use a real shared mutex owner-death/recovery setup where the platform supports it. Assert resource cleanup and whether `cross_process_read_result.consumed` accurately reflects bytes cleared even if unlock/close fails. Existing test files indicate mutex recovery and Windows memory paths exist, so those are not verified gaps without body review.
- A deterministic injected failure specifically between bytes being cleared and result publication, or at unlock/close, is not evident from module hooks (verified absence of module-local hook declarations); whether compatibility tests already provide a seam is uncertain.

### Command

Lifecycle checklist (verified gaps / partial coverage)

| Method | Invalid state | Assertion |
|---|---|---|
| `command_stack_initialize` (`command.hpp`) | null stack; nonzero capacity with null storage; reinitialize an active stack | error and no partial metadata/storage mutation |
| `command_stack_execute` | null action/name/callback; execute callback failure; zero undo capacity | failure not recorded and redo history remains coherent |
| `command_stack_undo` / `command_stack_redo` | empty stack; callback failure; null callback in retained action | entry restored to original side, counts/order unchanged |
| `command_stack_clear` / query methods | null or uninitialized stack | documented no-op/error-safe behavior without invalid memory access |

`test_command.cpp` already covers empty undo/redo, failed execute/undo/redo rollback, null storage, missing callbacks, capacity, and overflow order. Most lifecycle and failure paths are present; remaining null-stack query/clear semantics are uncertain because test names alone do not expose bodies/contracts.

Precise native failure injection and boundaries

- Command stack has no native OS boundary and no module-local failure hook. Use callback fixtures that deterministically return a selected error to force execute/undo/redo rollback. Assert the exact error and unchanged stack counts/order; avoid allocation failure injection because stack storage is caller-owned and operations should not allocate.
- Verified from `command.hpp`: caller owns both arrays and provides capacities, so native allocation/cleanup injection is out of scope. A null-stack API contract is not explicit in the header; treat tests for that behavior as uncertain pending implementation review rather than assume the desired return code.

### Crypto

- **CODEC-01 — `crypto_sha256` lifecycle state transition matrix** (candidate). `Libft/Modules/Crypto/crypto_primitives.hpp`, `crypto_sha256::{initialize,destroy,move,update,finalize}`; `Libft/Test/Test/test_crypto_sha256.cpp::test_crypto_sha256_lifecycle_and_invalid_calls` and `test_crypto_boundaries.cpp::test_crypto_sha256_length_boundaries_and_lifecycle` already exercise lifecycle and misuse. Check for explicit assertions covering all three shared lifecycle states, repeated destroy, use after destroy, and move-source destruction/reinitialization; avoid duplicating cases already asserted in those bodies.
- **CODEC-02 — session derivation output atomicity for invalid role / every output overlap** (uncertain candidate). `crypto_derive_session_keys` in `Libft/Modules/Crypto/crypto_session.hpp`; existing `test_crypto_session_binds_length_delimited_fields_peer_and_role`, `test_crypto_session_rejects_overlapping_buffers`, and `test_crypto_session_rejects_overlapping_buffers_without_mutation` cover canonical transcript, role, overlap, and mutation. Only add a missing overlap permutation if those cases do not already cover each output pairing and input alias.

### Encryption

- **CODEC-03 — AEAD context lifecycle and move state assertions** (candidate). `Libft/Modules/Encryption/encryption_aead_context.hpp`; `Libft/Test/Test/test_encryption_aead_copy_move.cpp` covers thread-safety, IV vector, bad-tag cleanup, invalid arguments; `test_encryption_aead.cpp` covers one-shot behavior. Assert exact source/destination initialized state and post-move usability/destruction across initialized and empty contexts, only where not already covered.
- **CODEC-04 — provider/native failure cleanup and retry matrix** (candidate). `Encryption_aead_context::{initialize_encrypt,initialize_decrypt,update_aad,update,finalize,set_tag}`. Existing hooks in `test_encryption_block_hooks.cpp` and provider tests cover some provider setup failures. Candidate missing case is an injected failure after partial update that verifies output length/buffer clearing, subsequent reset/reinitialize success, and no stale error. Confirm hook reachability before proposing a test.
- **CODEC-05 — RSA native/allocation failures at generation boundary** (uncertain candidate). `Libft/Modules/Encryption/Encryption_rsa.cpp`, `test_encryption_rsa.cpp` covers null output, modular inverse failure, success errno, size limits and large round trip. Inspect native key-generation/provider setup seams for a deterministic failure; avoid nondeterministic OS-crypto failure tests.

### Compression

- **CODEC-06 — stream option object lifecycle state transitions** (candidate). `Libft/Modules/Compression/compression.hpp::t_compress_stream_options`; `Libft/Test/Test/test_compression_stream.cpp::test_compress_stream_options_thread_safety_transitions_are_safe` and `...disable_thread_safety_releases_mutex` cover safety toggles. Add exact initial/destroyed/reinitialized state and repeated-destroy assertions if those methods expose observable state.
- **CODEC-07 — stream native zlib failure cleanup/retry** (candidate). `Libft/Modules/Compression/Compression_stream.cpp`; `test_compression_stream.cpp` already covers deflate/inflate init, read, write, processing, exhaustion, truncation, trailing bytes, and errno. Verify each failure path releases initialized zlib state and that a valid call succeeds afterward; prioritize any uncovered init-failure/retry transition.
- **CODEC-08 — memory codec exact overflow and allocator rollback** (uncertain candidate). `Libft/Modules/Compression/Compression_zlib.cpp`; `test_compression_memory.cpp` has round trips and one allocator failure (`test_ft_decompress_vector_to_string_reports_allocator_failure`), while `test_compression.cpp` checks oversize. Candidate: allocation-failure sweep with unchanged destination and successful retry, but only if current APIs promise transactional output.

### Encoding

- **CODEC-09 — Base32/hex/percent allocation failure and output-size reset** (candidate). APIs in `Libft/Modules/Encoding/encoding.hpp`; `test_encoding_base32.cpp` and `test_encoding.cpp` cover normal formats and invalid inputs. Verify allocation failure leaves `output_size` deterministic and error state specific; tests should use the existing allocator cap/hooks, with success-after-reset. Confirm exact documented errno contract first.
- **CODEC-10 — UTF-8 cursor/codepoint non-advancement on malformed or truncated sequence** (candidate). `encoding_utf8_next_codepoint` in `encoding.hpp`; `test_encoding.cpp::test_encoding_utf8_validate_keeps_span_and_error_contract` and UTF-8 validity cases cover validation. Assert index and output codepoint remain unchanged on invalid lead, truncated continuation, and out-of-range index if this is the API contract.
- **CODEC-11 — base64url destination capacity and arithmetic boundary matrix** (candidate). `test_encoding.cpp::test_encoding_base64url_caller_buffer_checks_capacity` already covers caller capacity; pair exact fit, one-byte-short, empty input, and size overflow while checking no partial write, if its buffer API exposes size calculation.

### BMP

- **CODEC-12 — lifecycle state and failed reinitialize preservation** (candidate). `bmp_image` in `Libft/Modules/BMP/bmp.hpp`; `Libft/Test/Test/test_bmp.cpp` has move, thread-safety, malformed/truncated/oversized inputs, coordinate bounds, encode bounds and transforms. The obvious gap is explicit default/destroy/reinitialize state assertions and whether a failed second `initialize` preserves or clears prior pixels per contract. Determine intended transactional semantics before asserting contents.
- **CODEC-13 — allocation failure during load, resize, crop and save** (candidate). `bmp_image::{initialize,resize_nearest,crop,save}`; relevant existing tests are `test_bmp_rejects_dimension_overflow`, `test_bmp_crops_and_resizes_pixels`, and `test_bmp_saves_rgb_values_and_round_trips`. Use allocation limiting to verify original image remains valid after failed replacement allocation; include save open/write failure only if an injectable file seam exists.
- **CODEC-14 — adversarial DIB/pixel offset and row-stride arithmetic** (uncertain candidate). `test_bmp_rejects_truncated_and_oversized_inputs`, `test_bmp_rejects_unsupported_format_fields`, `test_bmp_rejects_dimension_overflow` already provide malformed and overflow coverage. Audit their fixtures against offset-plus-payload overflow, huge signed dimensions, and row padding boundaries; add only genuinely absent boundary permutations.

### Printf

- **CODEC-15 — `ft_printf` lifecycle state assertions** (candidate). `Libft/Modules/Printf/printf.hpp`; `test_printf_additional_coverage.cpp` tests safety toggle idempotence and registry replacement, while stress tests format with safety enabled. Add default/enable/disable/re-enable state and failed mutex allocation/retry assertions if failure injection exists.
- **CODEC-16 — native descriptor failure and partial-write/count semantics** (mostly covered; residual candidate). `printf_printf.cpp`, `printf_print_args.cpp`; `test_printf_fprintf.cpp::test_pf_printf_fd_combines_spans_and_retries_short_writes`, `...failure_before_percent_n_leaves_count_untouched`, `test_printf_print_args.cpp::test_ft_putnbr_fd_marks_error_on_failed_write`, and `test_printf_additional_coverage.cpp` cover invalid descriptors and failures. Check for failure after a partial span with `%n` and errno/output-count exactness before adding any test.
- **CODEC-17 — allocation failure output preservation across custom specifier and positional paths** (uncertain candidate). `printf_snprintf.cpp`, `printf_engine.cpp`; `test_printf_stress_allocation.cpp` includes limits 1–6, leak/retry, and `test_printf_snprintf.cpp` covers positional arguments and invalid formats before output. Consider one allocation-failure case after a custom handler has emitted data, checking buffer termination and `%n` behavior, only if not duplicated by existing stress cases.
- **CODEC-18 — width/precision integer edge matrix** (candidate). `test_printf_snprintf.cpp::test_pf_vsnprintf_rejects_missing_positions_and_unrepresentable_width` and `...rejects_invalid_native_specifiers_before_output` cover validation. Add precision/width saturation and negative dynamic `*` cases if parser/API behavior is not already asserted; ensure expected behavior comes from the module contract rather than libc assumptions.

#### Evidence paths

- Guidance: `Libft/AGENTS.md` (authoritative Lifecycle and Error handling sections).
- Headers: `Libft/Modules/Crypto/crypto_primitives.hpp`, `crypto_session.hpp`; `Libft/Modules/Encryption/encryption_aead_context.hpp`, `encryption.hpp`; `Libft/Modules/Compression/compression.hpp`; `Libft/Modules/Encoding/encoding.hpp`; `Libft/Modules/BMP/bmp.hpp`; `Libft/Modules/Printf/printf.hpp`.
- Tests: `Libft/Test/Test/test_crypto_sha256.cpp`, `test_crypto_boundaries.cpp`, `test_crypto_session.cpp`, `test_encryption_aead_copy_move.cpp`, `test_encryption_block_hooks.cpp`, `test_compression_stream.cpp`, `test_compression_memory.cpp`, `test_encoding.cpp`, `test_encoding_base32.cpp`, `test_bmp.cpp`, `test_printf_additional_coverage.cpp`, `test_printf_fprintf.cpp`, `test_printf_print_args.cpp`, `test_printf_snprintf.cpp`, `test_printf_stress_allocation.cpp`.

### Math

- **MATH-01 — Lifecycle state matrix is narrow.** `vector2`, `vector3`, `vector4`, `matrix2/3/4`, and `quaternion` have extensive lifecycle coverage (`test_math_linear_algebra_lifecycle_state_matrix.cpp`, `...lifecycle_per_class.cpp`, `...lifecycle_methods_complete.cpp`), but check whether every class gets every uninitialized/initialized/destroyed state across `initialize(copy)`, `initialize(move)`, `move`, and `destroy`, including destroyed destination and self move. Current names suggest the state matrix intentionally covers representative classes/operations; candidate until per-class assertions are verified. APIs: `Modules/Math/linear_algebra.hpp`.
- **MATH-02 — Native mutex failures vs allocation failures.** The linear-algebra suite has allocation-failure coverage (`test_math_linear_algebra_allocation_failure*.cpp`) and synchronization parity/stress tests, but candidate gap: exact native mutex-init/lock/unlock failure outcomes and state preservation across each toggle/lifecycle entry point. Confirm hookable native failure paths before adding; do not duplicate CMA allocation cases.
- **MATH-03 — Analytic/math boundaries.** Scalar, polynomial, FFT, statistics and roll APIs have broad named tests. Candidate boundary gaps to audit: NaN/infinity and signed-zero propagation in spline/dual-number and polynomial root/interpolation paths, plus degenerate/empty input behavior. Supporting APIs: `Modules/Math/ft_dual_number.hpp`, `ft_cubic_spline.hpp`, `math_fft.hpp`, `math_interval.hpp`; tests `test_math_dual_number_lifecycle.cpp`, `test_math_cubic_spline_lifecycle.cpp`, `test_math_polynomial.cpp`, `test_math_fft.cpp`.

### Geometry

- **GEOM-01 — Lifecycle state combinations.** `aabb`, `circle`, and `sphere` tests already assert initialize/destroy/reinitialize, setter/getter behavior, and many allocation-limit/thread-safety recovery cases; do not re-add these. Candidate gap: per-class assertions for idempotent destroy, self-move, moved-from reinitialize/use, and initialized/destroyed source/destination combinations for all three classes. APIs: `Modules/Geometry/{aabb,circle,sphere}.hpp`; tests `test_geometry_aabb.cpp`, `test_geometry_circle.cpp`, `test_geometry_sphere.cpp`.
- **GEOM-02 — 3D geometry native and numeric boundaries.** `test_geometry_3d.cpp` covers core ray/plane/triangle/AABB/frustum/sweep behavior. Candidate cases to verify: parallel/coplanar rays, zero direction, degenerate triangles, zero/negative sphere radius, and boundary tangency/very large finite coordinates for every 3D predicate. Exact native mutex failure applies to mutable `sphere`; verify hooks before adding. APIs in `geometry_3d.hpp`.

### RNG

- **RNG-01 — Stream lifecycle assertions.** `test_rng_stream.cpp` covers source-dependent copy/move, independent seeds, reseeding, mutex lock failures, and deterministic samples. Candidate gap: explicit state assertions for repeated destroy, self move, destroyed destination, and initialize after destroy. API `rng_stream` in `Modules/RNG/rng_stream.hpp`.
- **RNG-02 — Distribution endpoints and invalid values.** Dedicated suites cover distributions, secure wrappers, vectors, UUID, and statistical properties. Candidate gaps to check against existing cases: exact endpoint behavior for probabilities 0/1, count zero, lambda/rate zero, very large parameters, NaN/infinity, and output-buffer null/zero-length combinations. APIs in `Modules/RNG/rng.hpp`; tests `test_rng_distribution_coverage.cpp`, `test_rng_secure_bytes.cpp`, `test_rng_vectorized_sampling.cpp`.

### HTML

- **HTML-01 — Document lifecycle/error-state matrix.** `test_html_document_thread_safety.cpp` covers manual safety toggles, allocation failure, deep copy and move; candidate gap is explicit uninitialized/destroyed method abort behavior, idempotent destroy, copy/move from destroyed state, and `get_error()`/`get_error_str()` availability after destroy as required by `Libft/AGENTS.md` lifecycle and `_last_error` contracts. API `html_document` in `Modules/HTML/html_document.hpp`.
- **HTML-02 — Exact failed allocation and writer failures.** `test_html.cpp` already tests serializer allocation failure, successful serialization, short writes/retry and stalled writes. Candidate gap: failure at each allocation depth for node/attribute creation, string writer growth, and deep clone; malformed/null input behavior for selector/search APIs. Verify existing test names/assertions before adding. APIs `html_create_node`, `html_create_attr`, `html_write_to_string`, `html_find_by_selector` in `html_parser.hpp`.

### CLI

- **CLI-01 — Parser mutation on failure.** CLI tests cover typed parsing, exact option matches, integer limits, env/defaults, subcommands, help/completion/config and validation. Candidate gap: assert the entire command/option/positional state remains coherent after parse/merge failure (bad token midway, missing value, repeated option, bad config after valid entries), and whether parse should roll back or preserve earlier values per contract. APIs in `Modules/CLI/cli.hpp`; tests `test_cli*.cpp`.
- **CLI-02 — Numeric/string boundary behavior.** Existing signed/unsigned integer tests exercise min/max and overflow. Candidate gap: exact double underflow/overflow/NaN/infinity, empty and whitespace-only values, `--` termination, positional capacity boundaries, and help/completion buffer sizes 0/1/exact fit. Check `test_cli_get_double.cpp`, `test_cli_completion.cpp`, and `test_cli_help.cpp` before adding.

### Game

#### Lifecycle coverage already present

The shared lifecycle suite is broad. `Libft/Test/Test/test_game_uninitialized_destroy_behavior.cpp` asserts uninitialized `destroy()` behavior for inventory, map, achievement, hooks, and multiple record/container types. `test_game_lifecycle_state_transitions_additional.cpp` covers initialize → destroy → reinitialize and uninitialized thread-safety disable for price, rarity, vendor, currency, and economy table. Dedicated per-class suites add lifecycle/state-transition coverage for many other classes. Avoid proposing blanket repetitions of these cases.

#### GAME-01 — inventory lifecycle methods and error-state completeness (candidate)

`game_inventory` has dedicated suites: `Libft/Test/Test/test_game_inventory_lifecycle.cpp`, `test_game_inventory_lifecycle_additional.cpp`, `test_game_inventory_lifecycle_uninitialised.cpp`, and `test_game_inventory_lifecycle_uninitialised_remaining.cpp`, alongside `test_game_inventory_transaction.cpp`. That is substantial lifecycle coverage. A remaining audit candidate is whether every public operation attempted after destroy asserts both its exact error and `get_error()` state, and whether reinitialize-after-destroy is tested. This was not verified as absent; check the listed lifecycle suites before elevating. API symbols are declared in `Libft/Modules/Game/game_inventory.hpp`.

#### GAME-02 — `game_server` lifecycle state coverage (candidate)

`game_server` has standalone `initialize`/`destroy` and numerous request/update methods (`Libft/Modules/Game/game_server.hpp`). Existing `Libft/Test/Test/test_game_server_lifecycle_uninitialised.cpp`, `test_game_server_lifecycle_initialize_twice.cpp`, `test_game_server_destroyed_state_residual.cpp`, `test_game_server_destroyed_state_additional.cpp`, and `test_game_server_boundary_additional.cpp` indicate substantial coverage. The remaining plausible gap is a method-by-method post-destroy assertion for less common queue/request APIs and `get_error()` after each failure; no specific missing method has been verified, so retain as an uncertain candidate rather than a definite omission.

#### GAME-03 — `game_world` lifecycle/error-state check for less common public methods (candidate)

`Libft/Modules/Game/game_world.hpp` is a broad lifecycle class. Existing tests include `test_game_world_lifecycle.cpp`, `test_game_world_lifecycle_additional_batch.cpp`, and dedicated region/registry/replay lifecycle suites, so basic lifecycle transitions are already represented. Possible omissions are exact `get_error()` assertions on const query methods and calls through remaining public mutators after destroy. No method-level gap was proven during this inventory; candidate only, and compare the public declarations against the world lifecycle tests before turning into work.

### CardGame

#### Lifecycle/API shape

CardGame is chiefly a single stateful `card_game_engine` with composition helpers (`card_game_ordered_zone`, resources, choices, zone store, usage limits) in `Libft/Modules/CardGame/card_game.hpp` and adjacent headers. Its tests are functional `FT_TEST` suites, not a lifecycle-suite matrix like Game. Core lifecycle and allocation recovery are explicitly exercised in `Libft/Test/Test/test_card_game_engine.cpp`: `test_card_game_engine_retries_after_each_initialization_allocation_failure`, `test_card_game_engine_move_preserves_live_state_and_zone_growth`, and `test_card_game_engine_reinitialized_match_allows_new_configuration`. These cases make general initialization/move/reinitialize proposals low priority.

#### CARDGAME-01 — standalone helper lifecycle/post-destroy coverage (candidate)

`card_game_ordered_zone`, `card_game_resources`, `card_game_choices`, `card_game_zone_store`, and `card_game_usage_limits` are public helper classes with initialize/destroy/move APIs (see `card_game_ordered_zone.hpp`, `card_game_resources.hpp`, `card_game_choices.hpp`, `card_game_zone_store.hpp`, `card_game_usage_limits.hpp`). Focused tests (`test_card_game_ordered_zone.cpp`, `test_card_game_resources.cpp`, `test_card_game_choices.cpp`, `test_card_game_zone_store.cpp`, `test_card_game_usage_limits.cpp`) strongly cover their normal behavior, errors, snapshots and transactional guarantees. Verify whether each helper has explicit initialize-twice, destroy-uninitialized, destroy-twice, reinitialize-after-destroy and post-destroy public-method/get_error assertions; current test names suggest functional coverage but do not establish that complete lifecycle matrix. This is a candidate for a declaration-to-test audit, not a confirmed missing assertion.

#### CARDGAME-02 — exact upper-bound acceptance/rejection for configured caps (candidate)

The public constants define caps including `FT_CARD_GAME_MAX_EFFECTS`, `FT_CARD_GAME_MAX_PHASES`, `FT_CARD_GAME_MAX_CARD_TYPES`, `FT_CARD_GAME_MAX_START_OVERRIDES`, and event/operation/intent/command record maxima in `card_game.hpp`. The engine suite covers growth past original capacity, configured board limits, full set-sized definition pools, and allocation-failure rollback (`test_card_game_engine.cpp`, including `test_card_game_operation_buffer_grows_past_original_capacity`, `test_card_game_engine_enforces_configured_board_limit`, and `test_card_game_engine_registers_full_set_sized_definition_pool`). Audit each capped registration/append API for both exact-cap acceptance and cap+1 rejection with the documented errno. Existing representative tests reduce priority; only report individual caps that lack the pair after checking their declarations and tests.

#### CARDGAME-03 — native failure injection outside initialization/snapshot (candidate)

The engine test suite has unusually strong injected allocation failure coverage for initialization and snapshot growth (`test_card_game_engine_retries_after_each_initialization_allocation_failure`, `test_card_game_engine_snapshot_growth_failure_preserves_state`), while `test_card_game_snapshot_transaction.cpp` covers snapshot failures preserving destinations. Consider whether native allocations are deterministically injected for command-record serialization/deserialization, replay import, and deck-code output; these APIs allocate/grow vectors and have transactional output/state guarantees (`card_game.hpp`, command record APIs around declarations 929–938; `card_game_deck_code.hpp`). No missing failure point was confirmed from this pass, so keep this as a candidate pending checking the allocation hooks used by those tests.

#### CARDGAME-04 — snapshot/restore malformed-length and trailing-data boundaries (candidate)

`test_card_game_snapshot_transaction.cpp` covers corruption and truncated counts before allocation, and `test_card_game_deck_code.cpp` covers checksum/truncation plus a 500-card case. Remaining boundary candidates are exact maximum serialized size, one byte over configured maximum, empty input, and valid payload with trailing bytes for each decoder/restore entry point (`restore_snapshot`, `deserialize_command_records`, deck-code decode). Since current tests already cover corruption/truncation, enumerate only entry points and boundary values absent from their specific test files.

### Application

- **SVC-01 — Settings lifecycle states.** `test_application_settings_lifecycle.cpp` covers successful move, self-move, and allocation rollback, but no visible fresh/repeated `destroy()` or destroy-then-reinitialize matrix. Assert storage/settings are clean and usable after each transition. API: `application_settings::{initialize,destroy,move}` in `Modules/Application/application_settings.hpp`.
- **SVC-02 — Auth service lifecycle cleanup.** Auth tests cover register/authenticate, session/audit and ownership/move, but no dedicated lifecycle suite. **Uncertain:** establish whether repeat init/destroy and post-destroy use are supported. Candidate: failed init leaves documented empty state; reinit authenticates only against new config. API: `application_auth_service::{initialize,destroy,move}`; tests `test_application_auth_service*.cpp`.
- **SVC-03 — Settings path boundaries.** Existing failure case preserves both paths on allocation failure. Add empty and capacity-adjacent path lengths with exact resulting paths if implementation has a bound. API `application_settings::initialize`/location setters; test `test_application_settings_lifecycle.cpp` (**boundary candidate**).

### Analytics

- **SVC-04 — Session destroy/reinitialize.** Tests cover init allocation failure leaving destroyed state, but no clear lifecycle matrix for fresh/repeated destroy, destroy after exporter start, and reinit. Assert worker/queue cleanup and second-session publish/flush. API `analytics_session::{initialize,start_exporter,destroy,flush_exports}`; `test_analytics.cpp`.
- **SVC-05 — Runtime shutdown idempotence.** Existing tests cover duplicate region registration and shutdown waiting on active scopes. Add repeated shutdown and shutdown-then-register/re-register state checks; verify tokens inactive and fresh session gets events. API `analytics_runtime_register_regions/shutdown/scope_begin/end`; `test_analytics.cpp`.
- **SVC-06 — Config capacity edges.** Capacity and overflow policies have dedicated tests. **Uncertain:** check exact minimum/maximum buffer counts, zero/max reserved frame/trace capacities, region registration at `FT_ANALYTICS_MAX_REGIONS` then one over. API/constants in `analytics.hpp`; tests `test_analytics_configuration_capacity_and_world_transitions` and overflow-policy case.
- **SVC-07 — Native exporter failure/recovery.** Init allocation failure is covered; deterministic file open/write/flush error followed by `get_export_error`, flush, destroy and reinit is not evident. **Uncertain:** first identify deterministic failure injection. API `analytics_session::{initialize,start_exporter,flush_exports,get_export_error,destroy}`; `test_analytics.cpp`.

### Logger

- **SVC-08 — Logger lifecycle contract.** Control tests cover copy/move and runtime preservation; async tests cover shutdown/restart. A focused default/repeated-destroy/reinitialize matrix is not evident. Assert global registration and sink ownership through `ft_logger::{initialize,destroy,move}`. Tests `test_logger_control.cpp`, `test_logger_async_logging.cpp`; API `logger.hpp`.
- **SVC-09 — Context guard idempotence/rollback.** Existing tests cover group copies, release, move/reinitialize, and cross-thread retirement. Add explicit repeated `destroy()`/`release()` and failed `initialize(fields,count)` rollback, checking `is_active()` and caller context depth. API `ft_log_context_guard`; test `test_logger_context_push_field.cpp` (**verify direct destroy reachability**).
- **SVC-10 — Native file write failure.** Existing file tests cover missing directory, fstat/rename failures and recovery; syslog tests cover unsupported platform and reconfiguration. Candidate: write/flush failure after setup preserves unrelated sinks and recovers. **Uncertain:** identify deterministic native failure seam. APIs `ft_logger::set_file/close`; tests `test_logger_file.cpp`, `test_logger_control.cpp`.
- **SVC-11 — Sink registry capacity.** Tests cover order, callback failure continuation, self-removal and concurrency. No maximum registry boundary is evident. **Uncertain:** inspect for a fixed cap; if present test exact capacity and one over. API `ft_log_add_sink/remove_sink`; tests `test_logger_sink.cpp`, `test_logger_async_logging.cpp`.

### Observability

- **SVC-12 — Counter reset isolation.** Per-module tests validate recording and trace hooks, but module-independent reset behavior is not visible. Reset unused and populated modules; assert all fields zero only for selected module. API `observability_get_counters/reset_counters`; tests file/network/parser counter tests.
- **SVC-13 — Hook replacement/clear transitions.** Header states replacement does not wait for in-flight calls. Existing coverage emits hooks; no focused replacement/clear sequence is apparent. Assert new hook receives later events, clear suppresses them, invalid event status. API `observability_set_trace_hook/clear_trace_hook/trace_emit`; tests `test_observability_file_counters.cpp`, `test_observability_error_context.cpp` (**concurrency uncertain; keep deterministic without a seam**).
- **SVC-14 — Error-context field edges.** Set/clear and invalid arguments are covered. Test empty optional strings and long valid values or exact truncation/rejection boundary only after checking ownership/capacity semantics. API `observability_error_context_set/clear`; test `test_observability_error_context.cpp` (**uncertain**).

### Sink

- **SVC-15 — Clear/reuse state.** Tests cover clear idempotence/reuse, pointer stability, copies, invalid inputs, concurrent writers. Inspect whether empty-clear and post-clear count/index reset are already asserted; add only if missing. API `sink_clear/get_record_count/get_record`; `test_sink.cpp` (**uncertain, likely partially covered**).
- **SVC-16 — Allocation failure rollback.** No explicit failed-growth case is apparent. Inject failure during `sink_record_message` growth; existing count/messages and borrowed pointers should remain valid if guaranteed. API `sink_record_message`; `test_sink.cpp` (**seam/guarantee uncertain**).
- **SVC-17 — Counted-message boundaries.** Counted-copy coverage exists. Add length zero, embedded NUL, and oversized length rejection/overflow if contract defines these. API `sink_record_message(level,message,length)`; `test_sink.cpp` (**boundary candidate**).

### Storage

- **SVC-18 — `kv_store` lifecycle repeatability.** Tests cover successful copy/move and failed move preserving source. Confirm fresh/repeated destroy, reinit after destroy, thread-safety reset/transfer across move. API `kv_store::{initialize,destroy,move,enable_thread_safety,disable_thread_safety}`; `test_storage_kv_store_lifecycle.cpp` (**possibly partially covered elsewhere**).
- **SVC-19 — Backend failure recovery.** Existing tests cover flush/rename/sync, snapshot import, SQLite insert and failed move. Add backend open/load native failure then valid reinit; assert no stale location/backend/entries. API `kv_store::initialize/set_backend/destroy`; tests formats/sqlite/lifecycle (**uncertain; inspect constructor tests**).
- **SVC-20 — Backend/path/TTL bounds.** Existing tests cover wide TTL, expiration, JSON-lines block boundary and snapshot edges. Candidates: TTL zero vs negative sentinel vs smallest positive; path/key/value lengths at any real cap; malformed record at parser block edge. API `kv_store::{kv_set,prune_expired,set_backend}`; tests base/formats/expiration (**only where a concrete bound exists**).
- **SVC-21 — Replication callback failure/reentrancy.** Tests cover listener order/selection and notifications only after commit. Consider failing or reentrant callback during multi-op batch; assert store commit and later delivery remain consistent. API `register_replication_sink/kv_apply/unregister_replication_sink`; replication and conditional-delete tests (**callback error contract uncertain**).

### Voxel

[All 710 accepted cases and eight corrections implemented](missing_test_cases/voxel_implementation_batch.md). The following entries are the original inventory.

- **RT-01 [candidate] Config/context full lifecycle matrix:** destroyed -> initialize, self move, move into initialized destination, and failure ending destroyed for each lifecycle-bearing config/nested type. Existing `test_voxel_generation_config_lifecycle_and_mutator_methods` and `test_voxel_nested_config_classes_have_lifecycle_contracts` provide partial coverage. Sources: `Libft/Modules/Voxel/voxel_generation.hpp`; `Libft/Test/Test/test_voxel_generator.cpp`.
- **RT-02 [candidate] Registry unregister/reuse:** verify unregister then register behavior, invalid/reserved IDs, and no ID/name/asset mutation on failure. Current `test_voxel_block_registry.cpp` covers uniqueness, publication and persistence. Sources: `voxel_api.hpp` (`voxel_register_block`, `voxel_unregister_block`); `test_voxel_block_registry.cpp`.
- **RT-03 [uncertain] `voxel_register_block_from_root` failures:** missing root/assets, read and allocation failures should leave registry unpublished and ID unconsumed. No matching named test identified. Sources: `voxel_api.hpp`, `voxel_block_registry.cpp`, `test_voxel_block_registry.cpp`.
- **RT-04 [candidate] Tree placement late write/boundary:** API documents that failed write may leave earlier writes; test exact chunk edge and late failure state. Sources: `voxel_api.hpp` (`voxel_can_place_tree_template`, `voxel_place_tree_template`); `test_voxel_generator.cpp`.
- **RT-05 [uncertain] Borrowed runtime metadata during unregister:** API says borrowed names/assets require synchronization. Add concurrency test only if synchronization is promised. Sources: `voxel_api.hpp`; `test_voxel_block_registry.cpp`.

### Scripting

- **RT-06 [candidate] Lifecycle and native-count boundary:** add destroyed-state compile/execute/register, destroy/reinitialize, exactly `FT_SCRIPTING_MAX_NATIVES` and one over with unchanged ID/count. Manifest tests cover invalid lifecycle/hash and move lookup. Sources: `scripting.hpp`; `test_scripting_engine.cpp`; `test_scripting_native_manifest.cpp`.
- **RT-07 [candidate] Exact declared limits:** pair-at-limit/one-over for source 65536, token/instruction 4096, args/locals 32, string bytes 16384; assert diagnostics and unchanged outputs. Sources: `scripting.hpp`; `test_scripting_engine.cpp`.
- **RT-08 [candidate] Native callback error/malformed result:** callback error, invalid ID, arg mismatch, null callback/output, invalid returned string; ensure no stale result. Sources: `scripting.hpp` (`register_native`, `invoke_native_id`); `test_scripting_engine.cpp`.
- **RT-09 [uncertain] Literal result retention allocation failure:** inject retention/growth failure; verify error, retry, and borrowed string contract. Existing ownership tests cover success. Sources: `scripting.cpp`, `scripting.hpp`; `test_scripting_engine.cpp`.
- **RT-10 [candidate] Bytecode boundaries:** exact output capacity/one short; truncated header, bad magic/version/opcode, trailing bytes, maximum program. Existing tests cover roundtrip, full-width fields and transactional behavior. Sources: `scripting.hpp`; `test_scripting_engine.cpp`.

### DUMB

- **RT-11 [candidate] WAV parse boundaries:** truncated RIFF/fmt/data, inconsistent RIFF size, odd padding, unsupported format, overflow and max valid input; all failures preserve previous clip. Existing WAV/allocation tests cover success and some failure. Sources: `DUMB/dumb_sound_clip.cpp`, `DUMB/README.md`; `test_dumb_sound_clip_load_wav.cpp`, `test_dumb_sound_clip_allocation_failure.cpp`.
- **RT-12 [candidate] File write/native failure:** write roundtrip and open/write/close failures; check output initialization and errno. Read tests currently cover binary/empty. Sources: `DUMB/dumb_io.hpp`; `test_dumb_io_file.cpp`.
- **RT-13 [uncertain] Render descriptor/native create failure:** invalid dimensions/flags and partial native creation cleanup followed by retry. Sources: `DUMB/render_window.hpp`, `dumb_render.cpp`; `test_dumb_lifecycle.cpp`.
- **RT-14 [candidate] Sound device open/play errors:** invalid spec/backend failure, controls before open, repeated close; assert state and first error. Existing lifecycle tests cover transitions. Sources: `DUMB/sound_device.hpp`, `dumb_sound.cpp`; `test_dumb_lifecycle.cpp`.

### GPGR

- **RT-15 [candidate] Shader lifecycle status:** add initialize-after-destroy, repeated destroy status, moved-from reinitialize/destroy, asserting state. Strong compile/link cleanup and move coverage exists. Sources: `GPGR/ft_gpu_shader.hpp`; `test_gpgr_shader.cpp`.
- **RT-16 [candidate] Window destroy/retry/replacement:** initialized destroy then reinitialize, repeated destroy, move over initialized destination; assert source/destination/native cleanup. Sources: `GPGR/ft_gpu_window.hpp`, `gpgr_window.cpp`; `test_gpgr_window.cpp`, `test_gpgr_platform.cpp`.
- **RT-17 [uncertain] Native context creation failure:** test context/window creation cleanup and retry where CI supports deterministic seam. Loader partial-load/retry already covered. Sources: `gpgr_window_windows.cpp`, `gpgr_window_linux.cpp`; `test_gpgr_loader.cpp`, `test_gpgr_window.cpp`.
- **RT-18 [candidate] GL edge cleanup:** absent uniform (-1), empty source, compile log failure and delete-after-create-failure; ensure no stale ready/program state. Sources: `gpgr_shader.cpp`; `test_gpgr_shader.cpp`.

### Debug

- **RT-19 [candidate] Crash trace state transitions:** enable/disable/repeated calls/getter and exact state. Existing tests cover symbolization but no named enable/disable cases. Sources: `Debug/debug.hpp`, `debug.cpp`; `test_debug_symbolization.cpp`.
- **RT-20 [candidate] Symbolizer buffer boundaries:** null/unknown address, null/zero/one-byte buffers, independent truncation and NUL termination. Existing tests cover smaller reusable buffers and concurrency. Sources: `Debug/debug.hpp` (`dbg_symbolize_address`); `test_debug_symbolization.cpp`.
- **RT-21 [uncertain] Native symbolizer fallback failure:** verify unknown module behavior only with stable seam; avoid platform-specific text assertions. Sources: `Debug/debug.cpp`; `test_debug_symbolization.cpp`.

Lifecycle guidance: state 0 uninitialized, 1 destroyed, 2 initialized; init failures end destroyed; destroy in uninitialized/destroyed succeeds; move/copy validates source and allows destination replacement; destructors clean silently. Then test native/allocation failure and exact-at-limit/one-over.

## Optional lifecycle census

<details>
<summary>Show heuristic class census and test cross-check</summary>

# Optional appendix: heuristic lifecycle census (388 candidates)

Read-only source inventory appendix for `missing-tests-*`. Generated by a temporary heuristic scan; this is a triage aid, not a proof of lifecycle classification or test completeness.

## Contract used for comparison

Per `Libft/AGENTS.md` Lifecycle scope, a lifecycle class owns heap/external resources or a mutex, has fallible initialization or resource-releasing destruction, exposes `initialize(...)` / `destroy()`, or has a meaningful failed state. The contract requires explicit default construction/destruction, deleted copy/move construction and assignment (subject to documented exceptions), explicit `move(...)`, lifecycle transitions, rollback to destroyed state after failure, safe destroy/destructor behavior, and cleanup of mutex/thread-safety state. Copy/move initialization flows and their failure propagation are also required where supported.

## Heuristic limits

- Census scans public `.hpp` declarations under `Libft/Modules`; lifecycle indicators are `initialize`, `destroy`, destructor declaration, pointer fields, or recognizable resource types. Macro-generated classes, definitions split across files, indirect ownership, and resources hidden in aliases can be missed; structs and non-lifecycle utility classes may be false positives.
- Tests are matched by `FT_TEST` symbol names and normalized class-name substrings, then grouped by module-ish filename prefix. This is a heuristic association only. Aliases, typedefs, wrappers, overloads, and tests using generic names/helpers can make coverage appear absent or present incorrectly.
- A matching test symbol does not prove that the body asserts the lifecycle contract. Presence is marked “candidate match”; absence means “no obvious symbol match,” not a verified gap. The inventory is not a substitute for reading test bodies or tracing every overload.

## Class census by module

### API (16 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `api_async_request` | `Modules/API/api_request_async_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_connection_pool_handle` | `Modules/API/api_internal.hpp` | `test_api_connection_pool_handle_key_assignment_keeps_instance_error_clean` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_hmac_signature_input` | `Modules/API/api_request_signing.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_oauth1_parameter` | `Modules/API/api_request_signing.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_oauth1_parameters` | `Modules/API/api_request_signing.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_promise` | `Modules/API/promise.hpp` | `test_api_promise_publishes_text_and_json`, `test_api_promise_releases_unpublished_response`, `test_api_promise_tls_provider_behavior` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_request_metrics_guard` | `Modules/API/api_request_metrics.hpp` | `test_api_request_metrics_guard_destructor_records_sample`, `test_api_request_metrics_guard_initialize_builds_endpoint` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_retry_policy` | `Modules/API/api.hpp` | `test_api_retry_policy_copy_and_move_release_owned_mutexes` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_streaming_handler` | `Modules/API/api.hpp` | `test_api_streaming_handler_move_transfers_callback_and_mutex` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_string_promise` | `Modules/API/promise.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_tls_certificate_diagnostics` | `Modules/API/tls_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_tls_client` | `Modules/API/tls_client.hpp` | `test_api_tls_client_populates_handshake_diagnostics`, `test_api_tls_client_reads_counted_responses_over_tls`, `test_api_tls_client_verifies_dns_and_ip_with_trusted_peer` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `api_tls_promise` | `Modules/API/promise.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_tls_string_promise` | `Modules/API/promise.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `api_transport_hooks` | `Modules/API/api.hpp` | `test_api_transport_hook_snapshot_survives_other_thread_replacement` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `async_worker` | `Modules/API/tls_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Analytics (4 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `analytics_flow_token` | `Modules/Analytics/analytics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `analytics_runtime_scope_token` | `Modules/Analytics/analytics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `analytics_session` | `Modules/Analytics/analytics.hpp` | `test_analytics_session_can_be_disabled_without_recording`, `test_analytics_session_records_nested_scope_statistics`, `test_analytics_session_retains_latest_frame_and_rolling_statistics` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `analytics_session_config` | `Modules/Analytics/analytics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Application (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `application_auth_service` | `Modules/Application/application_auth_service.hpp` | `test_application_auth_service_approval_flags_reset_on_remove`, `test_application_auth_service_builds_keys_with_one_exact_allocation`, `test_application_auth_service_creates_session_and_audit_in_one_transaction`, `test_application_auth_service_credential_record_uses_one_exact_allocation`, `test_application_auth_service_failed_login_audit_and_session_lifecycle` (+20) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `application_settings` | `Modules/Application/application_settings.hpp` | `test_application_settings_configuration_and_service_integration`, `test_application_settings_location_preserves_both_paths_when_allocation_fails`, `test_application_settings_move_transfers_storage_without_allocating` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### BMP (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `bmp_image` | `Modules/BMP/bmp.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Basic (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_nullptr_t` | `Modules/Basic/class_nullptr.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Buffer (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_byte_buffer` | `Modules/Buffer/byte_buffer.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### CLI (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `cli_command` | `Modules/CLI/cli.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `cli_option` | `Modules/CLI/cli.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### CMA (6 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `Block` | `Modules/CMA/cma_internal.hpp` | `test_cma_alloc_size_reports_block_size`, `test_cma_block_size_null_pointer_sets_einval`, `test_cma_block_size_reports_allocation`, `test_cma_checked_block_size_mutex_lock_failure`, `test_cma_checked_block_size_null_output_pointer` (+8) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `Page` | `Modules/CMA/cma_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `cma_arena` | `Modules/CMA/cma_internal.hpp` | `test_cma_arena_double_free_does_not_duplicate_free_list_entry`, `test_cma_arena_metadata_guard_is_acquired_only_on_demand`, `test_cma_arena_resize_reuses_size_class_and_preserves_bytes`, `test_cma_arena_reuses_every_small_size_class_lifo`, `test_cma_arena_reuses_freed_size_class_while_live` (+5) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `cma_backend_hooks` | `Modules/CMA/CMA.hpp` | `test_cma_backend_hooks` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `cma_leak_entry` | `Modules/CMA/CMA.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `cma_malloc_failure` | `Modules/CMA/cma_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### CPP_class (11 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `DataBuffer` | `Modules/CPP_class/class_data_buffer.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `error_restorer` | `Modules/CPP_class/class_string.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_big_number` | `Modules/CPP_class/class_big_number.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_bitset` | `Modules/CPP_class/bitset.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_fd_istream` | `Modules/CPP_class/class_fd_istream.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_file` | `Modules/CPP_class/class_file.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_istream` | `Modules/CPP_class/class_istream.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_istringstream` | `Modules/CPP_class/class_istringstream.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_ofstream` | `Modules/CPP_class/class_ofstream.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_string` | `Modules/CPP_class/class_string.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_stringbuf` | `Modules/CPP_class/class_stringbuf.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### CSV (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_csv_document` | `Modules/CSV/csv.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### CardGame (23 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `card_game_allowance_ledger` | `Modules/CardGame/card_game_resources.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_allowance_predicate_record` | `Modules/CardGame/card_game_resources.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_allowance_snapshot` | `Modules/CardGame/card_game_resources.hpp` | `test_card_game_allowance_snapshot_failures_preserve_destination` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_choice_ledger` | `Modules/CardGame/card_game_choices.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_choice_snapshot` | `Modules/CardGame/card_game_choices.hpp` | `test_card_game_choice_snapshot_failures_preserve_destination` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_collection_engine` | `Modules/CardGame/card_game_collection.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_delta` | `Modules/CardGame/card_game.hpp` | `test_card_game_delta_compares_only_live_player_slots`, `test_card_game_delta_reuses_owned_snapshot_buffers` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_engine` | `Modules/CardGame/card_game.hpp` | `test_card_game_engine_accepts_cards_without_effects`, `test_card_game_engine_applies_instance_operations_transactionally`, `test_card_game_engine_applies_scoped_start_override_precedence`, `test_card_game_engine_byte_snapshot_round_trip_and_rejects_corruption`, `test_card_game_engine_catalog_growth_preserves_registrations` (+51) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_format` | `Modules/CardGame/card_game_format.hpp` | `test_card_game_format_detects_nonlocal_duplicates_without_allocation`, `test_card_game_format_enforces_copy_limit_across_deck_zones`, `test_card_game_format_preserves_same_card_ban_order_when_sorting`, `test_card_game_format_rejects_conflicting_config_rules`, `test_card_game_format_rejects_malformed_deck_entries` (+3) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_host_intent_snapshot` | `Modules/CardGame/card_game.hpp` | `test_card_game_host_intent_snapshot_restores_legacy_wire_records` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_operation_buffer` | `Modules/CardGame/card_game.hpp` | `test_card_game_operation_buffer_grows_past_original_capacity`, `test_card_game_operation_buffer_rejects_invalid_intent_before_growth` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_ordered_zone` | `Modules/CardGame/card_game_ordered_zone.hpp` | `test_card_game_ordered_zone_enforces_capacity_and_empty_behavior`, `test_card_game_ordered_zone_preserves_top_bottom_and_index_order`, `test_card_game_ordered_zone_shuffle_is_deterministic_and_seeded`, `test_card_game_ordered_zone_wraps_without_changing_entry_order` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_replay` | `Modules/CardGame/card_game_replay.hpp` | `test_card_game_replay_accepts_authoritative_command_records`, `test_card_game_replay_file_round_trip_is_transactional`, `test_card_game_replay_full_round_trip_and_player_projection`, `test_card_game_replay_grows_past_original_capacity`, `test_card_game_replay_presizes_restore_and_retains_session_validation` (+4) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_resolution_stack` | `Modules/CardGame/card_game_resolution_stack.hpp` | `test_card_game_resolution_stack_applies_lifo_and_fifo_order`, `test_card_game_resolution_stack_enforces_admission_and_capacity`, `test_card_game_resolution_stack_merges_deferred_priority_and_ties`, `test_card_game_resolution_stack_skips_unused_deferred_allocation`, `test_card_game_resolution_stack_supports_large_configured_capacity` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_resource_ledger` | `Modules/CardGame/card_game_resources.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_resource_snapshot` | `Modules/CardGame/card_game_resources.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_script_bridge` | `Modules/CardGame/card_game_script_bridge.hpp` | `test_card_game_script_bridge_checks_engine_lifecycle`, `test_card_game_script_bridge_draws_through_event_operation`, `test_card_game_script_bridge_emits_typed_host_intent`, `test_card_game_script_bridge_exposes_invocation_context`, `test_card_game_script_bridge_loads_trusted_script_catalog` (+11) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_snapshot` | `Modules/CardGame/card_game.hpp` | `test_card_game_snapshot_restore_checks_deck_ids_in_submission_order` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_usage_limit_ledger` | `Modules/CardGame/card_game_usage_limits.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `card_game_usage_limit_snapshot` | `Modules/CardGame/card_game_usage_limits.hpp` | `test_card_game_usage_limit_snapshot_failures_preserve_destination` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_zone_store` | `Modules/CardGame/card_game_zone_store.hpp` | `test_card_game_zone_store_enforces_type_capacity_and_duplicates`, `test_card_game_zone_store_moves_instances_atomically`, `test_card_game_zone_store_restores_unsorted_snapshots_transactionally`, `test_card_game_zone_store_supports_configured_owner_zones` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `card_game_zone_store_snapshot` | `Modules/CardGame/card_game_zone_store.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `script_effect_binding` | `Modules/CardGame/card_game_script_bridge.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Command (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `command_action` | `Modules/Command/command.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `command_stack` | `Modules/Command/command.hpp` | `test_command_stack_capacity_drops_oldest_undo_entry`, `test_command_stack_execute_clears_redo_history`, `test_command_stack_execute_failure_is_not_recorded`, `test_command_stack_execute_pushes_undo_entry`, `test_command_stack_execute_rejects_missing_callbacks` (+10) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### Compatebility (6 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `cmp_cross_process_mapping` | `Modules/Compatebility/compatebility_cross_process.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `cmp_cross_process_mutex_state` | `Modules/Compatebility/compatebility_cross_process.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `file_dir` | `Modules/Compatebility/compatebility_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_device_alsa` | `Modules/Compatebility/compatebility_sound_device_alsa.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_device_coreaudio` | `Modules/Compatebility/compatebility_sound_device_coreaudio.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_device_win32` | `Modules/Compatebility/compatebility_sound_device_win32.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Compression (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `t_compress_stream_options` | `Modules/Compression/compression.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Config (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `config_data` | `Modules/Config/config.hpp` | `test_config_data_create_initializes_thread_safety`, `test_config_data_prepare_thread_safety_reinitializes_mutex` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `config_entry` | `Modules/Config/config.hpp` | `test_config_entry_lock_handles_disabled_thread_safety`, `test_config_entry_prepare_thread_safety_initializes_mutex` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### Crypto (3 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `crypto_hkdf_sha256_label` | `Modules/Crypto/crypto_primitives_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `crypto_network_backend` | `Modules/Crypto/crypto_network_backend.hpp` | `test_crypto_network_backend_wipe_clears_buffer`, `test_crypto_network_backend_wipe_rejects_null` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `crypto_sha256` | `Modules/Crypto/crypto_primitives.hpp` | `test_crypto_sha256_differential_matrix_matches_libsodium`, `test_crypto_sha256_differential_matrix_matches_openssl`, `test_crypto_sha256_empty_and_abc_known_answers`, `test_crypto_sha256_empty_and_incremental_vectors`, `test_crypto_sha256_incremental_splits_match_one_shot` (+5) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### DUMB (8 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_render_depth_buffer` | `Modules/DUMB/render_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_render_framebuffer` | `Modules/DUMB/render_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_render_shader_input` | `Modules/DUMB/render_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_render_window` | `Modules/DUMB/render_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_render_window_desc` | `Modules/DUMB/render_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_clip` | `Modules/DUMB/sound_clip.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_device` | `Modules/DUMB/sound_device.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sound_spec` | `Modules/DUMB/sound_device.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Encryption (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `encryption_aead_context` | `Modules/Encryption/encryption_aead_context.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### File (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_file_watch` | `Modules/File/file_watch.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### GPGR (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_gpu_shader` | `Modules/GPGR/ft_gpu_shader.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_gpu_window` | `Modules/GPGR/ft_gpu_window.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Game (71 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `TransferCacheEntry` | `Modules/Game/game_inventory.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_game_hook_context` | `Modules/Game/game_hooks.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_game_hook_listener_entry` | `Modules/Game/game_hooks.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_game_hook_metadata` | `Modules/Game/game_hooks.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_achievement` | `Modules/Game/game_achievement.hpp` | `test_game_achievement_add_progress_aborts`, `test_game_achievement_add_progress_negative_id_reports_error`, `test_game_achievement_add_progress_uninitialised_aborts`, `test_game_achievement_all_goals_complete`, `test_game_achievement_completion_checks_locked_goal_values` (+58) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_action` | `Modules/Game/game_behavior_action.hpp` | `test_game_behavior_action_callback_getter`, `test_game_behavior_action_copy_from_destroyed_source_propagates_state`, `test_game_behavior_action_copy_from_uninitialised_source_aborts`, `test_game_behavior_action_copy_honors_destination_lock`, `test_game_behavior_action_copy_initializes_destination_values` (+57) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_composite` | `Modules/Game/game_behavior_tree.hpp` | `test_game_behavior_composite_add_and_clear`, `test_game_behavior_composite_add_child_uninitialised_is_safe`, `test_game_behavior_composite_clear_children_uninitialised_is_safe`, `test_game_behavior_composite_destroy_twice_is_safe`, `test_game_behavior_composite_empty_children_are_clearable` (+10) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_context` | `Modules/Game/game_behavior_tree.hpp` | `test_game_behavior_context_copy`, `test_game_behavior_context_defaults`, `test_game_behavior_context_move_clears_source`, `test_game_behavior_context_user_data` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_node` | `Modules/Game/game_behavior_tree.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_behavior_profile` | `Modules/Game/game_behavior_profile.hpp` | `test_game_behavior_profile_copy_initialize_uninitialised_aborts`, `test_game_behavior_profile_destroy_twice_is_safe`, `test_game_behavior_profile_destroy_uninitialised_returns_invalid_state`, `test_game_behavior_profile_disable_thread_safety_uninitialised_is_noop`, `test_game_behavior_profile_enable_thread_safety_uninitialised_aborts` (+31) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_selector` | `Modules/Game/game_behavior_tree.hpp` | `test_game_behavior_selector_all_failure`, `test_game_behavior_selector_destroy_twice_is_safe`, `test_game_behavior_selector_empty`, `test_game_behavior_selector_empty_tick_reports_failure`, `test_game_behavior_selector_failure_then_success` (+7) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_sequence` | `Modules/Game/game_behavior_tree.hpp` | `test_game_behavior_sequence_all_success`, `test_game_behavior_sequence_destroy_twice_is_safe`, `test_game_behavior_sequence_empty`, `test_game_behavior_sequence_empty_tick_reports_success`, `test_game_behavior_sequence_failure_stops` (+9) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_table` | `Modules/Game/game_behavior_table.hpp` | `test_game_behavior_table_copy_initialize_uninitialised_aborts`, `test_game_behavior_table_destroy_twice_is_safe`, `test_game_behavior_table_destroy_uninitialised_returns_invalid_state`, `test_game_behavior_table_disable_thread_safety_uninitialised_is_noop`, `test_game_behavior_table_enable_thread_safety_uninitialised_aborts` (+29) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_tree` | `Modules/Game/game_behavior_tree.hpp` | `test_game_behavior_tree_destroyed_destroy_is_idempotent`, `test_game_behavior_tree_destroyed_destructor_is_non_aborting`, `test_game_behavior_tree_destroyed_get_error_is_valid`, `test_game_behavior_tree_destroyed_get_error_str_is_valid`, `test_game_behavior_tree_destroyed_get_root_aborts` (+19) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_behavior_tree_action` | `Modules/Game/game_behavior_tree.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_buff` | `Modules/Game/game_buff.hpp` | `test_game_buff_add_duration_aborts`, `test_game_buff_add_duration_uninitialised_aborts`, `test_game_buff_add_modifier1_uninitialised_aborts`, `test_game_buff_add_modifier2_uninitialised_aborts`, `test_game_buff_add_modifier3_aborts` (+69) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_character` | `Modules/Game/game_character.hpp` | `test_game_character_add_coins_uninitialised_is_safe`, `test_game_character_add_experience_uninitialised_is_safe`, `test_game_character_add_skill_uninitialised_is_safe`, `test_game_character_add_valor_uninitialised_is_safe`, `test_game_character_armor_can_be_zero` (+140) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_crafting` | `Modules/Game/game_crafting.hpp` | `test_game_crafting_commit_craft_assigns_host_instance_id`, `test_game_crafting_craft_item_uninitialised_aborts`, `test_game_crafting_destroy_resets_state`, `test_game_crafting_destroyed_cleanup_can_repeat`, `test_game_crafting_destroyed_cleanup_preserves_success` (+54) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_crafting_ingredient` | `Modules/Game/game_crafting.hpp` | `test_game_crafting_ingredient_copy`, `test_game_crafting_ingredient_default_rarity`, `test_game_crafting_ingredient_destroy_reset`, `test_game_crafting_ingredient_move`, `test_game_crafting_ingredient_set_count` (+4) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_crafting_prepared` | `Modules/Game/game_crafting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_currency_rate` | `Modules/Game/game_currency_rate.hpp` | `test_game_currency_rate_catalog_preserves_records_on_lock_failure`, `test_game_currency_rate_copy_initialize_uninitialised_aborts`, `test_game_currency_rate_copy_matches_source`, `test_game_currency_rate_destroy_twice_is_safe`, `test_game_currency_rate_destroy_uninitialised_is_safe` (+19) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_data_catalog` | `Modules/Game/game_data_catalog.hpp` | `test_game_data_catalog_const_item_definitions_are_empty`, `test_game_data_catalog_const_loadouts_are_empty`, `test_game_data_catalog_const_recipes_are_empty`, `test_game_data_catalog_copy_destroyed_source_propagates`, `test_game_data_catalog_copy_initialize_uninitialised_aborts` (+46) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_debuff` | `Modules/Game/game_debuff.hpp` | `test_game_debuff_add_modifier1_uninitialised_aborts`, `test_game_debuff_add_modifier2_uninitialised_aborts`, `test_game_debuff_add_modifier3_uninitialised_aborts`, `test_game_debuff_add_modifier4_uninitialised_aborts`, `test_game_debuff_destroy_uninitialised_is_safe` (+20) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_dialogue_line` | `Modules/Game/game_dialogue_line.hpp` | `test_game_dialogue_line_destroyed_destroy_is_idempotent`, `test_game_dialogue_line_destroyed_destructor_after_cleanup_is_safe`, `test_game_dialogue_line_destroyed_destructor_is_non_aborting`, `test_game_dialogue_line_destroyed_disable_thread_safety_is_safe`, `test_game_dialogue_line_destroyed_enable_thread_safety_aborts` (+27) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_dialogue_script` | `Modules/Game/game_dialogue_script.hpp` | `test_game_dialogue_script_destroy_uninitialised_returns_invalid_state`, `test_game_dialogue_script_line_management`, `test_game_dialogue_script_thread_safe_lifecycle` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_dialogue_table` | `Modules/Game/game_dialogue_table.hpp` | `test_game_dialogue_table_destroy_uninitialised_is_non_aborting`, `test_game_dialogue_table_thread_safe_lifecycle` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_economy_table` | `Modules/Game/game_economy_table.hpp` | `test_game_economy_table_const_currency_rates_are_empty`, `test_game_economy_table_const_price_definitions_are_empty`, `test_game_economy_table_const_rarity_bands_are_empty`, `test_game_economy_table_const_vendor_profiles_are_empty`, `test_game_economy_table_copy_initialize_uninitialised_aborts` (+19) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_equipment` | `Modules/Game/game_equipment.hpp` | `test_game_equipment_all_slots_are_retrievable`, `test_game_equipment_destroyed_cleanup_can_repeat`, `test_game_equipment_destroyed_cleanup_is_idempotent_again`, `test_game_equipment_destroyed_cleanup_then_thread_safety_disable_is_safe`, `test_game_equipment_destroyed_destination_can_be_reinitialized` (+83) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_event` | `Modules/Game/game_event.hpp` | `test_game_event_add_duration_detects_overflow`, `test_game_event_add_duration_rejects_negative`, `test_game_event_add_duration_thread_safe`, `test_game_event_add_duration_uninitialised_aborts`, `test_game_event_destroy_uninitialised_is_safe` (+61) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_event_scheduler` | `Modules/Game/game_event_scheduler.hpp` | `test_game_event_scheduler_cancel_existing_event_clears_queue`, `test_game_event_scheduler_comparison_keeps_live_durations_and_status`, `test_game_event_scheduler_concurrent_reschedule`, `test_game_event_scheduler_concurrent_schedule`, `test_game_event_scheduler_destroy_allows_reinitialize` (+26) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_event_scheduler_telemetry_state` | `Modules/Game/game_event_scheduler_telemetry.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_experience_table` | `Modules/Game/game_experience_table.hpp` | `test_game_experience_table_busy_move_and_destroy_are_retryable`, `test_game_experience_table_destroyed_check_for_error_aborts`, `test_game_experience_table_destroyed_cleanup_can_repeat`, `test_game_experience_table_destroyed_destroy_is_idempotent`, `test_game_experience_table_destroyed_destructor_after_cleanup_is_safe` (+33) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_goal` | `Modules/Game/game_achievement.hpp` | `test_game_goal_add_progress_aborts`, `test_game_goal_destroy_is_non_aborting`, `test_game_goal_destroy_uninitialised_returns_invalid_state`, `test_game_goal_disable_thread_safety_is_safe`, `test_game_goal_disable_thread_safety_uninitialised_is_noop` (+27) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_hooks` | `Modules/Game/game_hooks.hpp` | `test_game_hooks_builtin_dispatch_does_not_allocate_lookup_keys`, `test_game_hooks_bulk_copy_preserves_independent_registries`, `test_game_hooks_destroy_uninitialised_is_safe`, `test_game_hooks_destroy_uninitialised_returns_invalid_state`, `test_game_hooks_disable_thread_safety_uninitialised_aborts` (+36) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_inventory` | `Modules/Game/game_inventory.hpp` | `test_game_inventory_add_item_respects_weight_limit`, `test_game_inventory_add_item_uninitialised_aborts`, `test_game_inventory_add_null_item_reports_error`, `test_game_inventory_clear_items_advances_revision`, `test_game_inventory_copy_initialize_uninitialised_aborts` (+87) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_item` | `Modules/Game/game_item.hpp` | `test_game_item_add_to_stack_uninitialised_aborts`, `test_game_item_all_modifier_slots_start_empty`, `test_game_item_copy_initialize_uninitialised_aborts`, `test_game_item_definition_destroy_is_safe`, `test_game_item_definition_destroy_uninitialised_is_non_aborting` (+163) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_item_definition` | `Modules/Game/game_data_catalog.hpp` | `test_game_item_definition_destroy_is_safe`, `test_game_item_definition_destroy_uninitialised_is_non_aborting`, `test_game_item_definition_disable_thread_safety_uninitialised_aborts`, `test_game_item_definition_enable_aborts`, `test_game_item_definition_enable_thread_safety_uninitialised_aborts` (+35) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_item_modifier` | `Modules/Game/game_item.hpp` | `test_game_item_modifier1_values`, `test_game_item_modifier2_values`, `test_game_item_modifier3_values`, `test_game_item_modifier4_values`, `test_game_item_modifier_copy_after_mutation` (+50) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_loadout_blueprint` | `Modules/Game/game_data_catalog.hpp` | `test_game_loadout_blueprint_copy_initialize_from_uninitialised_aborts`, `test_game_loadout_blueprint_destroy_uninitialised_is_non_aborting`, `test_game_loadout_blueprint_destroy_uninitialised_is_safe`, `test_game_loadout_blueprint_disable_thread_safety_uninitialised_aborts`, `test_game_loadout_blueprint_enable_thread_safety_uninitialised_aborts` (+10) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_loadout_entry` | `Modules/Game/game_data_catalog.hpp` | `test_game_loadout_entry_copy_initialize_from_uninitialised_aborts`, `test_game_loadout_entry_destroy_uninitialised_is_non_aborting`, `test_game_loadout_entry_destroy_uninitialised_is_safe`, `test_game_loadout_entry_disable_thread_safety_uninitialised_aborts`, `test_game_loadout_entry_enable_thread_safety_uninitialised_aborts` (+11) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_map3d` | `Modules/Game/game_map3d.hpp` | `test_game_map3d_concurrent_set_operations`, `test_game_map3d_default_state`, `test_game_map3d_destroy_is_idempotent`, `test_game_map3d_destroy_state`, `test_game_map3d_destroy_uninitialised_returns_invalid_state` (+48) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_path_step` | `Modules/Game/game_pathfinding.hpp` | `test_game_path_step_coordinates`, `test_game_path_step_copy_initialization`, `test_game_path_step_defaults`, `test_game_path_step_destroy_idempotent`, `test_game_path_step_destroy_uninitialised_is_non_aborting` (+13) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_pathfinding` | `Modules/Game/game_pathfinding.hpp` | `test_game_pathfinding_astar_grid_preserves_tie_order`, `test_game_pathfinding_astar_grid_reports_allocation_failure_and_retries`, `test_game_pathfinding_astar_grid_uses_improved_frontier_priority`, `test_game_pathfinding_astar_uninitialised_aborts`, `test_game_pathfinding_blocked_start` (+34) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_price_definition` | `Modules/Game/game_price_definition.hpp` | `test_game_price_definition_copy_and_busy_lifecycle`, `test_game_price_definition_copy_initialize_uninitialised_aborts`, `test_game_price_definition_destroy_twice_is_safe`, `test_game_price_definition_destroy_uninitialised_is_safe`, `test_game_price_definition_destroy_uninitialised_returns_invalid_state` (+27) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_progress_tracker` | `Modules/Game/game_progress_tracker.hpp` | `test_game_progress_tracker_add_goal_progress_uninitialised_aborts`, `test_game_progress_tracker_advance_quest_phase_uninitialised_aborts`, `test_game_progress_tracker_busy_move_and_destroy_preserve_entries`, `test_game_progress_tracker_copy_initialize_uninitialised_aborts`, `test_game_progress_tracker_copy_replaces_an_initialized_tracker` (+25) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_quest` | `Modules/Game/game_quest.hpp` | `test_game_quest_advance_does_not_overflow_phases`, `test_game_quest_advance_phase_uninitialised_aborts`, `test_game_quest_advance_without_phases_sets_error`, `test_game_quest_basic_fields_reflect_updates`, `test_game_quest_complete_after_all_phases` (+52) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_rarity_band` | `Modules/Game/game_rarity_band.hpp` | `test_game_rarity_band_destroy_uninitialised_returns_invalid_state`, `test_game_rarity_band_disable_thread_safety_uninitialised_aborts`, `test_game_rarity_band_enable_thread_safety_uninitialised_aborts`, `test_game_rarity_band_get_error_str_uninitialised_aborts`, `test_game_rarity_band_get_error_uninitialised_aborts` (+6) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_recipe_blueprint` | `Modules/Game/game_data_catalog.hpp` | `test_game_recipe_blueprint_copy_initialize_from_uninitialised_aborts`, `test_game_recipe_blueprint_destroy_uninitialised_is_non_aborting`, `test_game_recipe_blueprint_destroy_uninitialised_is_safe`, `test_game_recipe_blueprint_disable_thread_safety_uninitialised_is_safe`, `test_game_recipe_blueprint_enable_thread_safety_uninitialised_is_safe` (+12) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_recipe_book` | `Modules/Game/game_recipe_book.hpp` | `test_game_recipe_book_cached_revision_matches_serialized_event_order`, `test_game_recipe_book_distinct_sources_do_not_duplicate_unlock`, `test_game_recipe_book_duplicate_event_is_idempotent`, `test_game_recipe_book_duplicate_import_preserves_cached_state`, `test_game_recipe_book_export_failure_preserves_existing_output` (+8) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_region_definition` | `Modules/Game/game_region_definition.hpp` | `test_game_region_definition_basic_accessors`, `test_game_region_definition_copy_initialize_uninitialised_aborts`, `test_game_region_definition_copy_keeps_metadata`, `test_game_region_definition_defaults`, `test_game_region_definition_destroy_twice_is_safe` (+24) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_reputation` | `Modules/Game/game_reputation.hpp` | `test_game_reputation_accessors_return_values`, `test_game_reputation_copy_reports_partial_allocation_failure`, `test_game_reputation_counter_lock_failure_preserves_value`, `test_game_reputation_counters_preserve_values_on_overflow`, `test_game_reputation_destroy_uninitialised_returns_invalid_state` (+12) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_resistance` | `Modules/Game/game_resistance.hpp` | `test_game_resistance_accepts_large_flat_value`, `test_game_resistance_accepts_negative_flat_value`, `test_game_resistance_accepts_negative_percent`, `test_game_resistance_accepts_percent_above_one_hundred`, `test_game_resistance_accepts_zero_percent` (+42) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_script_bridge` | `Modules/Game/game_scripting_bridge.hpp` | `test_game_script_bridge_bytecode_budget_helper`, `test_game_script_bridge_callback_count_tracks_overwrite`, `test_game_script_bridge_check_sandbox_capabilities_uninitialised_is_safe`, `test_game_script_bridge_comments_and_blank_lines_do_not_consume_budget`, `test_game_script_bridge_defaults_to_custom_language` (+85) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_script_context` | `Modules/Game/game_scripting_bridge.hpp` | `test_game_script_context_clear_variables_is_idempotent`, `test_game_script_context_clear_variables_removes_all`, `test_game_script_context_copy_destroyed_source_propagates`, `test_game_script_context_copy_into_initialized_destination_commits`, `test_game_script_context_copy_uninitialised_aborts_again` (+28) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_server` | `Modules/Game/game_server.hpp` | `test_game_server_auth_allocation_failure_allows_retry`, `test_game_server_broadcast_skips_serialization_without_clients`, `test_game_server_callbacks_can_be_replaced`, `test_game_server_destroy_twice_is_safe`, `test_game_server_destroyed_cleanup_is_idempotent_again` (+49) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_skill` | `Modules/Game/game_skill.hpp` | `test_game_skill_all_modifiers_can_be_updated`, `test_game_skill_cooldown_add_and_subtract`, `test_game_skill_cooldown_and_remaining_modifiers_preserve_values_on_overflow`, `test_game_skill_copy_and_move_honor_source_mutex`, `test_game_skill_copy_initialize_uninitialised_aborts` (+22) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_state` | `Modules/Game/game_state.hpp` | `test_game_state_add_character_allocation_failure_reports_error`, `test_game_state_add_character_uninitialised_aborts`, `test_game_state_add_null_character_reports_error`, `test_game_state_adds_valid_character`, `test_game_state_character_removal_reports_collection_lock_failure` (+64) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_upgrade` | `Modules/Game/game_upgrade.hpp` | `test_game_upgrade_add_and_sub_levels`, `test_game_upgrade_add_level_caps_at_max`, `test_game_upgrade_all_modifiers_can_be_updated`, `test_game_upgrade_copy_initialize_uninitialised_aborts`, `test_game_upgrade_copy_keeps_values` (+40) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_vendor_profile` | `Modules/Game/game_vendor_profile.hpp` | `test_game_vendor_profile_copy_initialize_uninitialised_aborts`, `test_game_vendor_profile_destroy_twice_is_safe`, `test_game_vendor_profile_destroy_uninitialised_is_safe`, `test_game_vendor_profile_destroy_uninitialised_returns_invalid_state`, `test_game_vendor_profile_disable_thread_safety_uninitialised_aborts` (+20) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_voxel_chunk` | `Modules/Game/game_voxel_chunk.hpp` | `test_game_voxel_chunk_applies_authoritative_delta_once`, `test_game_voxel_chunk_authoritative_change_checks_revision`, `test_game_voxel_chunk_biome_id_defaults_to_zero_and_is_settable`, `test_game_voxel_chunk_bounded_header_validates_before_allocation`, `test_game_voxel_chunk_bulk_copy_uses_one_read_snapshot` (+76) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_voxel_chunk_section` | `Modules/Game/game_voxel_chunk.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_voxel_generated_column_check` | `Modules/Game/game_voxel_chunk.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_voxel_region` | `Modules/Game/game_voxel_region.hpp` | `test_game_voxel_region_air_write_does_not_allocate_missing_chunk`, `test_game_voxel_region_chunk_after_region_end_is_out_of_range`, `test_game_voxel_region_chunk_after_z_boundary_is_out_of_range`, `test_game_voxel_region_chunk_before_region_start_is_out_of_range`, `test_game_voxel_region_chunk_visibility_keeps_edge_chunk_visible` (+97) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world` | `Modules/Game/game_world.hpp` | `test_game_world_all_component_accessors_are_available`, `test_game_world_const_component_access_is_available`, `test_game_world_copy_assignment_preserves_new_resources`, `test_game_world_copy_assignment_shares_scheduler_state`, `test_game_world_copy_keeps_scheduled_events` (+144) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world_delta_channel` | `Modules/Game/game_world_delta.hpp` | `test_game_world_delta_channel_authority_and_recovery` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world_delta_history` | `Modules/Game/game_world_delta.hpp` | `test_game_world_delta_history_keeps_recovered_output_on_allocation_failure`, `test_game_world_delta_history_recovers_or_requests_snapshot`, `test_game_world_delta_history_wraps_and_recovers_suffix` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world_delta_interest_set` | `Modules/Game/game_world_delta.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `game_world_region` | `Modules/Game/game_world_region.hpp` | `test_game_world_region_bulk_copy_and_move_preserve_region_ids`, `test_game_world_region_copy_destroyed_source_propagates`, `test_game_world_region_copy_into_initialized_destination_commits`, `test_game_world_region_copy_uninitialised_aborts_again`, `test_game_world_region_default_initialize_has_empty_regions` (+17) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world_registry` | `Modules/Game/game_world_registry.hpp` | `test_game_world_registry_bulk_copy_and_set_preserve_live_entries`, `test_game_world_registry_const_maps_are_empty`, `test_game_world_registry_copy_destroyed_source_propagates`, `test_game_world_registry_copy_into_initialized_destination_commits`, `test_game_world_registry_copy_uninitialised_aborts_again` (+20) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `game_world_replay_session` | `Modules/Game/game_world_replay.hpp` | `test_game_world_replay_session_capture_snapshot_uninitialised_aborts`, `test_game_world_replay_session_clear_snapshot_is_idempotent`, `test_game_world_replay_session_clear_snapshot_uninitialised_aborts`, `test_game_world_replay_session_destroy_twice_is_safe`, `test_game_world_replay_session_export_snapshot_uninitialised_aborts` (+9) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `listener_record` | `Modules/Game/game_hooks.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Geometry (3 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `aabb` | `Modules/Geometry/aabb.hpp` | `test_geometry_ray_intersect_aabb3`, `test_geometry_sphere_intersect_aabb3`, `test_geometry_swept_sphere_intersect_aabb3`, `test_geometry_swept_sphere_intersect_aabb3_initial_overlap` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `circle` | `Modules/Geometry/circle.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `sphere` | `Modules/Geometry/sphere.hpp` | `test_geometry_sphere_box_overlap_handles_extreme_radii`, `test_geometry_sphere_intersect_aabb3`, `test_geometry_sphere_queries_detect_snapshot_failure`, `test_geometry_swept_sphere_intersect_aabb3`, `test_geometry_swept_sphere_intersect_aabb3_initial_overlap` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### GetNextLine (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `gnl_stream` | `Modules/GetNextLine/gnl_stream.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### HTML (3 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `html_attr` | `Modules/HTML/html_parser.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `html_document` | `Modules/HTML/html_document.hpp` | `test_html_document_copies_deep_tree_and_resumes_siblings`, `test_html_document_create_node_without_thread_safety`, `test_html_document_enable_thread_safety_allocation_failure`, `test_html_document_manual_thread_safety_lifecycle`, `test_html_document_move_releases_previous_tree` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `html_node` | `Modules/HTML/html_parser.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### JSon (8 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `json_document` | `Modules/JSon/document.hpp` | `test_json_document_copies_text_directly_and_preserves_destination_on_failure`, `test_json_document_find_item_by_pointer_missing_path_sets_error`, `test_json_document_find_item_by_pointer_success`, `test_json_document_pointer_invalid_escape_sets_error`, `test_json_document_pointer_rejects_empty_segment` (+4) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `json_group` | `Modules/JSon/json.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `json_item` | `Modules/JSon/json.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `json_schema` | `Modules/JSon/json_schema.hpp` | `test_json_schema_migrations_index_versions_and_validate_the_route`, `test_json_schema_migrations_keep_order_after_registry_growth`, `test_json_schema_registry_retries_after_allocation_failure` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `json_schema_field` | `Modules/JSon/json_schema.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `json_stream_reader` | `Modules/JSon/json_stream_reader.hpp` | `test_json_stream_reader_callback_error_propagation`, `test_json_stream_reader_decodes_escaped_strings`, `test_json_stream_reader_emits_events`, `test_json_stream_reader_file_small_buffer`, `test_json_stream_reader_keeps_decoded_nul_and_numeric_spans_in_events` (+3) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `json_stream_scalar` | `Modules/JSon/json_stream_events.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `json_stream_writer` | `Modules/JSon/json_stream_writer.hpp` | `test_json_stream_writer_batches_plain_spans_and_retries_partial_writes`, `test_json_stream_writer_rejects_a_callback_that_overreports`, `test_json_stream_writer_reset_reuses_storage_after_failed_document`, `test_json_stream_writer_round_trip` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### Logger (11 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_log_context_guard` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_logger` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_file_sink` | `Modules/Logger/logger_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_async_metrics` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_context_entry` | `Modules/Logger/logger_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_field` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_lock_contention_sample` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_remote_health` | `Modules/Logger/logger.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_log_sink` | `Modules/Logger/logger_internal.hpp` | `test_logger_retired_syslog_sink_cannot_close_replacement` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `s_network_sink` | `Modules/Logger/logger_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_redaction_rule` | `Modules/Logger/logger_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Math (9 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_cubic_spline` | `Modules/Math/ft_cubic_spline.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dual_number` | `Modules/Math/ft_dual_number.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `matrix2` | `Modules/Math/matrix2.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `matrix3` | `Modules/Math/matrix3.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `matrix4` | `Modules/Math/matrix4.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `quaternion` | `Modules/Math/quaternion.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `vector2` | `Modules/Math/vector2.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `vector3` | `Modules/Math/vector3.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `vector4` | `Modules/Math/vector4.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Networking (49 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `SocketConfig` | `Modules/Networking/networking.hpp` | `test_networking_socket_config_copy_preserves_bounded_padding`, `test_networking_socket_config_destroy_resets_fields`, `test_networking_socket_config_initialize_sets_defaults`, `test_networking_socket_config_lock_rejects_null`, `test_networking_socket_config_lock_sets_lock_acquired` (+4) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `event_loop` | `Modules/Networking/networking.hpp` | `test_networking_event_loop_add_socket_reports_allocation_failure`, `test_networking_event_loop_add_while_waiting_wakes_and_reports`, `test_networking_event_loop_destroy_wakes_waiter`, `test_networking_event_loop_finite_timeout_is_honoured`, `test_networking_event_loop_init_sets_up_thread_safety` (+17) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `ft_http_server` | `Modules/Networking/http_server.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_socket` | `Modules/Networking/socket_class.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_socket_handle` | `Modules/Networking/socket_handle.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_websocket_client` | `Modules/Networking/websocket_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_websocket_server` | `Modules/Networking/websocket_server.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `http2_frame` | `Modules/Networking/http2_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `http2_header_field` | `Modules/Networking/http2_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `http2_settings_state` | `Modules/Networking/http2_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `http2_stream_manager` | `Modules/Networking/http2_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `http2_stream_state` | `Modules/Networking/http2_client.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_datagram_io` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_handshake` | `Modules/Networking/networking_handshake.hpp` | `test_networking_handshake_failure_state_is_terminal`, `test_networking_handshake_move_transfers_live_buffers_without_allocating`, `test_networking_handshake_retry_preserves_hello_and_transcript_bytes`, `test_networking_handshake_retry_send_failure_emits_terminal_event`, `test_networking_handshake_state_failure_is_transactional` (+4) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_message_connection` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_event` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_peer_connect_ticket` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_peer_identity` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_peer_ticket_verifier` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_send_options` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_message_statistics` | `Modules/Networking/message_transport.hpp` | `test_networking_message_statistics_counters_saturate`, `test_networking_message_statistics_match_generated_lane_trace` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_message_transport` | `Modules/Networking/message_transport.hpp` | `test_networking_message_transport_advertises_receive_flow_credit`, `test_networking_message_transport_allocation_failure_is_transactional`, `test_networking_message_transport_authenticated_handshake_blocks_early_data`, `test_networking_message_transport_authenticated_key_update_request`, `test_networking_message_transport_close_frame_and_peer_events` (+38) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_message_transport_config` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_candidate` | `Modules/Networking/networking_nat_traversal.hpp` | `test_networking_nat_candidate_selection_and_relay_fallback` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_nat_candidate_provider` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_peer_ticket` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_probe_io` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_relay_datagram_io` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_relay_io` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_nat_ticket_verifier` | `Modules/Networking/networking_nat_traversal.hpp` | `test_networking_nat_ticket_verifier_and_expiry_are_transactional` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_nat_traversal` | `Modules/Networking/networking_nat_traversal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_received_message` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_replication_apply_budget` | `Modules/Networking/networking_replication_apply_budget.hpp` | `test_networking_replication_apply_budget_consumes_within_limits`, `test_networking_replication_apply_budget_rejects_invalid_limits`, `test_networking_replication_apply_budget_rejects_without_partial_commit`, `test_networking_replication_apply_budget_reset_starts_next_pump` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_client` | `Modules/Networking/networking_replication_client.hpp` | `test_networking_replication_client_stages_and_budgets_updates` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_envelope` | `Modules/Networking/networking_replication_protocol.hpp` | `test_networking_replication_envelope_deserialize_is_transactional`, `test_networking_replication_envelope_invalid_length_preserves_cursor`, `test_networking_replication_envelope_preserves_wire_bytes_and_appends_atomically`, `test_networking_replication_envelope_rejects_missing_identity`, `test_networking_replication_envelope_rejects_payload_overflow` (+1) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_peer_cursor` | `Modules/Networking/networking_replication_protocol.hpp` | `test_networking_replication_peer_cursor_round_trip_is_transactional` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_retention_window` | `Modules/Networking/networking_replication_retention_window.hpp` | `test_networking_replication_retention_window_acknowledges_idempotently`, `test_networking_replication_retention_window_evicts_oldest_revision`, `test_networking_replication_retention_window_rejects_revision_gaps`, `test_networking_replication_retention_window_tracks_contiguous_revisions` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_revision_tracker` | `Modules/Networking/networking_replication_revision_tracker.hpp` | `test_networking_replication_revision_tracker_accepts_contiguous_updates`, `test_networking_replication_revision_tracker_move_transfers_state`, `test_networking_replication_revision_tracker_rejects_gaps_and_stale_light`, `test_networking_replication_revision_tracker_requires_snapshot` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_replication_sender` | `Modules/Networking/networking_replication_protocol.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_secure_channel` | `Modules/Networking/networking_secure_channel.hpp` | `test_networking_secure_channel_authentication_and_replay`, `test_networking_secure_channel_combined_rotation_is_transactional`, `test_networking_secure_channel_combined_rotation_promotes_previous_receive_key`, `test_networking_secure_channel_destroy_wipes_secret_state`, `test_networking_secure_channel_directional_keys_and_nonce_reuse` (+10) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `networking_simulated_datagram_io` | `Modules/Networking/networking_simulator.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_simulator_config` | `Modules/Networking/networking_simulator.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_simulator_script_entry` | `Modules/Networking/networking_simulator.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `networking_udp_datagram_io` | `Modules/Networking/message_transport.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pending_datagram` | `Modules/Networking/networking_simulator.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `quic_datagram_plaintext` | `Modules/Networking/networking_quic_experimental.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `quic_experimental_session` | `Modules/Networking/networking_quic_experimental.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `quic_feature_configuration` | `Modules/Networking/networking_quic_experimental.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `udp_socket` | `Modules/Networking/udp_socket.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Observability (8 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_error_context` | `Modules/Observability/observability.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_game_observability_labels` | `Modules/Observability/observability_game_metrics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_game_observability_sample` | `Modules/Observability/observability_game_metrics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_networking_observability_labels` | `Modules/Observability/observability_networking_metrics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_networking_observability_sample` | `Modules/Observability/observability_networking_metrics.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_observability_histogram` | `Modules/Observability/observability_histogram.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_observability_trace_event` | `Modules/Observability/observability.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_otel_span_metrics` | `Modules/Observability/observability_task_scheduler_bridge.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### PThread (10 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `AsyncData` | `Modules/PThread/pthread.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_buffer` | `Modules/PThread/pt_buffer.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_condition_variable` | `Modules/PThread/condition.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_lock_tracking` | `Modules/PThread/pthread_lock_tracking.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_mutex` | `Modules/PThread/mutex.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_recursive_mutex` | `Modules/PThread/recursive_mutex.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_pt_lock_tracking_thread_state` | `Modules/PThread/pthread_lock_tracking.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_pt_lock_wait_snapshot` | `Modules/PThread/pthread_lock_tracking.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_pt_rwlock` | `Modules/PThread/pthread.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_pt_thread_lock_info` | `Modules/PThread/pthread_lock_tracking.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Parser (14 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_document_sink` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_document_source` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_document` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_node` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_schema` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_schema_rule` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_validation_error` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_dom_validation_report` | `Modules/Parser/dom.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_file_document_sink` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_file_document_source` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_http_document_sink` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_http_document_source` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_memory_document_sink` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_memory_document_source` | `Modules/Parser/document_backend.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### RNG (5 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `entry` | `Modules/RNG/loot_table.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_deck` | `Modules/RNG/deck.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_loot_entry` | `Modules/RNG/loot_table.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_loot_table` | `Modules/RNG/loot_table.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `rng_stream` | `Modules/RNG/rng_stream.hpp` | `test_rng_stream_copy_and_move_depend_only_on_the_source`, `test_rng_stream_copy_preserves_state`, `test_rng_stream_failed_samples_keep_the_callers_mutex_acquisition`, `test_rng_stream_independent_seeds`, `test_rng_stream_poisson_validates_rate_without_consuming_engine` (+9) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### ReadLine (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `s_readline_state` | `Modules/ReadLine/readline_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### SCMA (5 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `scma_block` | `Modules/SCMA/scma_internal.hpp` | `test_scma_block_table_growth_checks_both_failed_attempts` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `scma_block_span` | `Modules/SCMA/scma_internal.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scma_handle_accessor` | `Modules/SCMA/SCMA.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scma_read_request` | `Modules/SCMA/SCMA.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scma_write_request` | `Modules/SCMA/SCMA.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Scripting (4 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `scripting_call_context` | `Modules/Scripting/scripting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scripting_engine` | `Modules/Scripting/scripting.hpp` | `test_scripting_engine_comparisons_match_direct_and_bytecode_execution`, `test_scripting_engine_compiles_verifies_and_executes_bytecode`, `test_scripting_engine_evaluates_deterministic_expression`, `test_scripting_engine_executes_bounded_while_expression`, `test_scripting_engine_executes_only_after_source_compiles_successfully` (+8) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `scripting_native_entry` | `Modules/Scripting/scripting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scripting_value` | `Modules/Scripting/scripting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Sink (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `sink_record` | `Modules/Sink/sink.hpp` | `test_sink_record_message_and_retrieve` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### Storage (5 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `kv_store` | `Modules/Storage/kv_store.hpp` | `test_storage_kv_store_backend_switch_preserves_location_on_parse_error`, `test_storage_kv_store_background_prunes_after_restart`, `test_storage_kv_store_background_stop_wakes_waiting_worker`, `test_storage_kv_store_batch_reinsert_starts_at_tail_without_old_expiration`, `test_storage_kv_store_compare_swap_reads_borrowed_inputs_before_pruning` (+45) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `kv_store_entry` | `Modules/Storage/kv_store.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_kv_store_operation` | `Modules/Storage/kv_store.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_kv_store_replication_sink` | `Modules/Storage/kv_store.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_kv_store_snapshot_entry` | `Modules/Storage/kv_store.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### System_utils (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `su_file` | `Modules/System_utils/system_utils.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Template (38 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `Iterator` | `Modules/Template/iterator.hpp` | `test_template_iterator_thread_safety_enable_disable` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `Object` | `Modules/Template/pool.hpp` | `test_template_pool_thread_safety_object_lock_unlock` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `Pair` | `Modules/Template/pair.hpp` | `test_template_pair_accessors_constructors_preserve_values`, `test_template_pair_accessors_mutate_values`, `test_template_pair_constructs_from_lvalue`, `test_template_pair_constructs_from_rvalue`, `test_template_pair_copy_constructor_clones_values` (+8) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `Pool` | `Modules/Template/pool.hpp` | `test_template_pool_thread_safety_controls`, `test_template_pool_thread_safety_object_lock_unlock` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `QueueNode` | `Modules/Template/queue.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `StackNode` | `Modules/Template/stack.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `child_edge` | `Modules/Template/trie.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `const_iterator` | `Modules/Template/unordered_map.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `deque_node` | `Modules/Template/deque.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_add_pointer` | `Modules/Template/pair.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_circular_buffer` | `Modules/Template/circular_buffer.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_decay_selector` | `Modules/Template/pair.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_deque` | `Modules/Template/deque.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_event_emitter` | `Modules/Template/event_emitter.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_function` | `Modules/Template/function.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_future` | `Modules/Template/future.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_graph` | `Modules/Template/graph.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_map` | `Modules/Template/map.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_matrix` | `Modules/Template/matrix.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_optional` | `Modules/Template/optional.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_priority_queue` | `Modules/Template/priority_queue.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_promise` | `Modules/Template/promise.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_queue` | `Modules/Template/queue.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_result` | `Modules/Template/result.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_set` | `Modules/Template/set.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_sharedptr` | `Modules/Template/shared_ptr.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_stack` | `Modules/Template/stack.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_string_view` | `Modules/Template/string_view.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_trie` | `Modules/Template/trie.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_tuple` | `Modules/Template/tuple.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_uniqueptr` | `Modules/Template/unique_ptr.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_unordered_map` | `Modules/Template/unordered_map.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_variant` | `Modules/Template/variant.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_vector` | `Modules/Template/vector.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `graph_node` | `Modules/Template/graph.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `iterator` | `Modules/Template/unordered_map.hpp` | `test_template_iterator_thread_safety_enable_disable` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `node_value` | `Modules/Template/trie.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `variant_destroyer` | `Modules/Template/variant.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Threading (22 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `ft_barrier` | `Modules/Threading/concurrency.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_blocking_queue` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_cancellation_source` | `Modules/Threading/cancellation.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_cancellation_state` | `Modules/Threading/cancellation.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_cancellation_token` | `Modules/Threading/cancellation.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_countdown_latch` | `Modules/Threading/concurrency.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_lock_guard` | `Modules/Threading/lock_guard.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_once` | `Modules/Threading/concurrency.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_recursive_lock_guard` | `Modules/Threading/lock_guard.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_recursive_mutex_pair_guard` | `Modules/Threading/lock_guard.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_scheduled_task_handle` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_scheduled_task_state` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_task_scheduler` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_task_trace_event` | `Modules/Threading/task_scheduler_tracing.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_thread` | `Modules/Threading/thread.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_thread_pool` | `Modules/Threading/thread_pool.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_thread_safe_queue` | `Modules/Threading/concurrency.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `ft_unique_lock` | `Modules/Threading/unique_lock.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `pt_errno_guard` | `Modules/Threading/errno_guard.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `scheduled_task` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `start_payload` | `Modules/Threading/thread.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `task_queue_entry` | `Modules/Threading/task_scheduler.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Time (5 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `s_duration_milliseconds` | `Modules/Time/time.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_monotonic_time_point` | `Modules/Time/time.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `s_time_info` | `Modules/Time/time.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `time_fps` | `Modules/Time/time_fps.hpp` | `test_time_fps_copy_initialise_uninitialised_self_aborts`, `test_time_fps_copy_move_failure_preserves_source_mutex`, `test_time_fps_destroy_is_idempotent_and_allows_reinitialization`, `test_time_fps_get_frames_sets_errno_success`, `test_time_fps_get_frames_uninitialised_aborts` (+14) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `time_timer` | `Modules/Time/time_timer.hpp` | `test_time_timer_add_time_detects_overflow`, `test_time_timer_add_time_extends_active_timer`, `test_time_timer_add_time_preserves_full_width_duration`, `test_time_timer_add_time_requires_running_timer`, `test_time_timer_copy_and_move_from_destroyed_source_are_legal` (+18) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### URI (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `uri_components` | `Modules/URI/uri.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### Voxel (16 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `voxel_biome_definition` | `Modules/Voxel/voxel_config.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_block_registration` | `Modules/Voxel/voxel_types.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_feature_rule` | `Modules/Voxel/voxel_config.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_fluid_config` | `Modules/Voxel/voxel_config.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_generation_config` | `Modules/Voxel/voxel_config.hpp` | `test_voxel_generation_config_accepts_custom_feature_rule`, `test_voxel_generation_config_biome_limit_fields_on_short_buffers`, `test_voxel_generation_config_can_make_plains_uneven`, `test_voxel_generation_config_can_select_custom_biome_slot`, `test_voxel_generation_config_clearing_shared_templates_detaches_only` (+17) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_generation_context` | `Modules/Voxel/voxel_generation.hpp` | `test_voxel_generation_context_freezes_world_policy` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_layer_config` | `Modules/Voxel/voxel_config.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_light_build_operation` | `Modules/Voxel/voxel_lighting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_light_chunk` | `Modules/Voxel/voxel_lighting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_light_section` | `Modules/Voxel/voxel_lighting.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_ore_rule` | `Modules/Voxel/voxel_config.hpp` | `test_voxel_ore_rules_are_enabled_by_default_and_configurable` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_runtime_block` | `Modules/Voxel/voxel_block_registry.hpp` | `test_voxel_runtime_block_handle_survives_unregister`, `test_voxel_runtime_block_registration_loads_assets`, `test_voxel_runtime_block_registration_publishes_only_complete_unique_blocks`, `test_voxel_runtime_block_registration_rejects_missing_asset` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_runtime_block_handle` | `Modules/Voxel/voxel_block_registry.hpp` | `test_voxel_runtime_block_handle_survives_unregister` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_tree_template` | `Modules/Voxel/voxel_types.hpp` | `test_voxel_tree_template_for_biome_uses_seed_selected_large_variants`, `test_voxel_tree_templates_expose_expected_blocks` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `voxel_underground_structure_config` | `Modules/Voxel/voxel_config.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |
| `voxel_world_chunk_coordinate` | `Modules/Voxel/voxel_generation.hpp` | None found | No obvious class-name test symbol; check aliases/wrappers and generic test suites before calling this a gap. |

### XML (2 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `xml_document` | `Modules/XML/xml_document.hpp` | `test_xml_document_copy_failure_destroys_destination_and_allows_retry`, `test_xml_document_copy_move_deleted`, `test_xml_document_copy_preserves_attributes_and_namespace_ownership`, `test_xml_document_initialize_after_destroy_succeeds`, `test_xml_document_initialize_and_thread_guard` (+9) | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |
| `xml_node` | `Modules/XML/xml_document.hpp` | `test_xml_node_copy_move_deleted`, `test_xml_node_thread_safety_rejects_null_nodes`, `test_xml_node_thread_safety_root_locking` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

### YAML (1 candidates)

| Candidate class | Header evidence | Obvious test-symbol match | Coverage unknowns |
|---|---|---|---|
| `yaml_value` | `Modules/YAML/yaml.hpp` | `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order`, `test_yaml_value_copy_failure_cleans_destination_and_keeps_source`, `test_yaml_value_thread_safety_guard` | Inspect initialize overloads, destroy/reinitialize, destructor cleanup, explicit move, and failure rollback; symbol match alone is inconclusive. |

## Reading the matrix

Treat each row as a review queue. For every candidate, inspect implementations and tests for: uninitialized/destroyed/initialized transitions; repeated initialize/destroy; destructor cleanup; disabled and enabled thread-safety teardown; explicit `move(...)`; `initialize(const T&)` / `initialize(T&&)` overloads when present; allocation/setup failures at each partial-acquisition stage; source/destination state after failure; and error-channel behavior. Do not mark an overload covered just because a sibling overload or alias has a matching test.

</details>
