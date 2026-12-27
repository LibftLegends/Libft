# GetNextLine verified delta

[All 18 file wrapper cases](get_next_line_wrapper_batch.md) passed on Windows and Linux.

[Seven read failure cases](get_next_line_read_batch.md) passed on Windows and Linux.

[13 cache, read and join cases plus two support tests](get_next_line_cache_batch.md) passed on Windows and Linux. The support tests are separate from the production count.

[29 additional file and descriptor cases](get_next_line_file_batch.md) passed on Windows and Linux. The report includes the fix for GNL-FOWN-P01 and FND-09l5.

[29 stream cases](get_next_line_stream_batch.md) passed on Windows and Linux, including FND-10h1 and FND-10h2. Earlier findings below describe the audit baseline.

Count-only audit of `gnl_stream` and the adjacent GetNextLine read path. No source, test, or build files were changed, and no tests/builds were run. Review covered `gnl_stream.hpp`, `get_next_line_stream.cpp`, `Compatebility_file_io.cpp`, the GetNextLine README, and every repository test file matching `gnl_stream` / `get_next_line_stream` (including cross-prefix references in `test_get_next_line.cpp`).

## `gnl_stream` public lifecycle/state method census

| Method / overload | Current verified coverage | Lifecycle gaps or failure seams |
|---|---|---|
| `gnl_stream()` / `~gnl_stream()` | Uninitialized destructor is explicitly invoked in `test_get_next_line_stream_uninitialized_abort.cpp`; normal cleanup appears throughout stream tests. | No direct initialized-destructor test proving owned FILE close; explicit uninitialized destructor is present, but not a scope-exit case. |
| `initialize()` | Success, after-destroy retry, duplicate-initialize abort. | No invalid/unusual state possible through public API; fine. |
| `destroy()` | Uninitialized destroy success, initialized destroy, repeated destroy success, destroy lock-override fixture, init after destroy. | `test_gnl_stream_destroy_lock_failure` does not exercise a lock failure because `destroy()` disables and deletes the mutex before calling `reset()`; it asserts success and untracks mutex resources. Disable mutex destroy failure behavior has no seam. |
| `move(gnl_stream&)` | No `FT_TEST` body found anywhere for `gnl_stream::move`. | Entire move matrix missing: initialized source to uninitialized/initialized destination; source/destination file/callback/fd ownership; moved-from source remains initialized-but-empty and can be reconfigured; destroyed source propagation; self-move; uninitialized-source abort; source-lock failure and destination cleanup. This is a new strictly missing lifecycle family beyond FND-09's current move rows. |
| `enable_thread_safety()` | Successful setup and repeated use implied by test setup; locking behavior exercised. | Allocation failure (`new (nothrow)`) and mutex `initialize()` failure are not injected. FND-10h remains missing. |
| `disable_thread_safety()` | Reached through `destroy()`; no direct body found. | Direct disable/re-enable, repeated disable, and mutex destroy failure aren't asserted. `is_thread_safe()` after disable is not explicitly asserted. |
| `is_thread_safe()` | Used as implementation path / mutex setup inferred; no direct assertion found. | Missing public true/false queries before enable and after enable, plus a destroyed-state abort. False after disable is grouped with the direct disable case. |
| `init_from_fd(int32_t)` | Successful fd read indirectly exercised by GNL API tests; invalid negative argument with mutex enabled; lock failure. | Direct stream fd EOF, invalid closed descriptor, repeated active fd replacement, and owned-file same-descriptor rejection are partly present in owned-file test. No fd ownership (descriptor is non-owned) assertion. |
| `init_from_file(FILE*, ft_bool)` | Owned file replacement/close and same-owned-file protection; invalid null, lock failure. | Non-owned file replacement/preservation, reset of non-owned handle, destructor close ownership, and close failure are absent. The bool parameter creates owned and borrowed lifecycle branches. |
| `init_from_callback(callback,user_data)` | Callback success and callback returning `-1` raw read result; invalid null callback; lock failure; post-destroy reinitialization with callback. | Callback returning zero (EOF) is not tested as a call/result; the zero callback in uninitialized-abort tests is never invoked. User-data forwarding, over-reporting count, and callback replacement after an active source lack assertions. |
| `reset()` | Called on an active owned FILE; lock failure then retry; lock unlock asserted. | Destroyed reset cannot be called because it aborts; per-source reset behavior (fd/file borrowed/callback) and resulting no-source read are not all asserted. |
| `read(char*, ft_size_t)` | Callback success / `-1` failure, invalid args, no-source return `-1`, destroyed and uninitialized aborts, lock failure and unlock checks; fd read is exercised through C API. | EOF from callback and stream FILE/fd direct read errors/partial behavior are not explicit. Over-reporting return is rejected by implementation after callback returns, but callback controls writes and cannot be sandboxed by the caller. |

### Lifecycle interpretation

The stream class is not a copy-initializable class: copy/move constructors and assignment are deleted. Its only explicit transfer is `move(gnl_stream&)`, which accepts any initialized destination by destroying it first; an uninitialized source aborts, a destroyed source propagates destroyed state, and self-move is success. None of these `move` contracts currently has an `FT_TEST` body.

## FND-09 / FND-10 verified reconciliation

| Ledger row | Verified status / delta |
|---|---|
| FND-09a..j | Retain COVERED on the enumerated lifecycle success/abort cases. FND-09c wording: tests establish `destroy()` idempotence in destroyed state and success in uninitialized state, not “uninitialized destroy returns invalid state” (it returns success). |
| FND-09k / 09l | MISSING confirmed as nine independently runnable children FND-09k1–k5 and FND-09l1–l4. The source remains initialized-but-empty after transfer; source reinitialization is not required. |
| FND-09m | Owned FILE replacement and close is COVERED by `test_gnl_stream_reconfiguring_an_owned_file_releases_it`. Descriptor and callback replacement, borrowed FILE preservation, and replacement edge cases remain PROVISIONAL/MISSING subcases; do not retain one broad provisional row without splitting. |
| FND-09n | Uninitialized reset abort is covered; initialized FD/callback/borrowed FILE reset and destroyed reset guard are missing as FND-09n1–n3. |
| FND-10a | MISSING confirmed. Zero-return helper is only used as an uninitialized abort callback; no EOF callback invocation/result assertion. |
| FND-10b | Narrow the status: callback `-1` raw read failure is COVERED in `test_gnl_stream_read_unlocks_mutex_callback_failure` (asserts `read == -1` and lock released). Partial-data-then-error/line assembly is outside `gnl_stream::read` and remains MISSING/UNDECIDABLE for the broader wrapper contract. |
| FND-10c | EINTR retry is not implemented by current `cmp_read`: it makes one POSIX `read()` call and maps its error; Windows `_read` likewise makes one call. Therefore “retry EINTR” is not an implementation-backed expected behavior. Keep the requested behavior/status UNDECIDABLE until contract is established; do not count as a test gap against this implementation. A deterministic syscall seam would be required. |
| FND-10d | MISSING confirmed in adjacent line reader: closed fd is tested before a valid read, but not a read error after partial accumulation. Raw `gnl_stream::read` has no internal partial-line buffer, so clarify whether this row belongs to C API `get_next_line` rather than stream class. |
| FND-10e | MISSING confirmed: no test explicitly interleaves reads from two descriptors and checks independent leftovers. This concerns C API per-descriptor cache, not `gnl_stream` state. |
| FND-10f | Implementation rejects a callback return larger than `max_size` with `-1`, but cannot prevent callback itself writing past the provided buffer. Test the returned-count validation only; memory-overrun protection is UNDECIDABLE/impossible from this caller-side implementation. |
| FND-10g | COVERED for the listed allocation sweeps in `test_get_next_line.cpp`; distinct from stream mutex allocation. |
| FND-10h | Both thread-safety allocation sites are MISSING: outer nothrow wrapper allocation (FND-10h1) and inner native recursive-mutex storage allocation (FND-10h2). The native site has a one-shot test hook; no GNL body combines it with wrapper cleanup/retry assertions. |

## Newly confirmed test gaps and seams

1. `gnl_stream::move` has no tests at all; add complete lifecycle and ownership matrix; split the uncovered behaviors into independently runnable children below.
2. Direct thread-safety state transition assertions are absent (`is_thread_safe` false/true/false), including re-enable after disable.
3. `disable_thread_safety` is only indirectly invoked by destroy; explicit failure behavior has no deterministic mutex-destroy seam.
4. `test_gnl_stream_destroy_lock_failure` is not a verified lock-failure path: `destroy()` disables and deletes the mutex before calling `reset()`, so the injected lock override does not exercise a reset lock. The test also untracks the mutex allocations. Direct destroy/disable teardown failure behavior remains outside the confirmed count; see unestimated seams below.
5. Callback zero/EOF invocation and callback over-report rejection lack focused assertions; callback `-1` itself is covered.
6. FILE borrowed ownership, and destructor/reset closure behavior, need explicit coverage if ownership contract is retained.
7. fd EINTR retry lacks a seam and is not supported by the current one-shot compatibility read implementation; intended behavior is undecidable.

## Count treatment

The detailed independently runnable split ledger below supersedes this earlier family-level framing. Do not add a separate case for callback `-1`, which is already asserted. Keep callback overrun safety and EINTR expectations undecidable until the API contract or a suitable injection seam is established.

## Independently runnable FT_TEST split ledger (delta-only)

Split rule received from the shared foundation ledger: count one case for each independently set-up behavior whose method, receiver/source state, failure site, or platform behavior differs; group assertions only when they check the same outcome. The rows below are *new missing cases only*. FND-09/10 are retained as lineage roots, not counted again as wide grouped cases. Existing tests that already exercise a case are identified as covered and contribute zero to the addition count.

### FND-09 lifecycle/state splits

| New child ID | One independently runnable case | Expected assertions | Status / count |
|---|---|---|---|
| FND-09k1 | Move initialized FD source into uninitialized destination | Destination reads the descriptor; source remains initialized but empty and can accept a new source; descriptor remains caller-owned | MISSING, +1 |
| FND-09k2 | Move initialized owned-FILE source into uninitialized destination | Destination reads; source remains initialized but empty and can accept a new source; destination destroy closes transferred FILE exactly once | MISSING, +1 |
| FND-09k3 | Move initialized borrowed-FILE source into uninitialized destination | Destination reads; source remains initialized but empty; destroy/reset leave caller FILE open | MISSING, +1 |
| FND-09k4 | Move initialized callback source and user data into uninitialized destination | Callback and identical user-data pointer transfer; source remains initialized but empty and reusable | MISSING, +1 |
| FND-09k5 | Move initialized source into initialized destination holding an owned FILE | Old destination FILE is closed; source resource replaces it; source remains initialized but empty | MISSING, +1 |
| FND-09l1 | Self-move initialized stream with each resource unchanged | Success; source remains readable and ownership is not closed/doubled | MISSING, +1 |
| FND-09l2 | Move from destroyed source into a fresh destination | Success and destination ends destroyed; no resource resurrected | MISSING, +1 |
| FND-09l3 | Move from uninitialized source | Lifecycle abort; destination/resource remains safe (use `test_expect_sigabrt_signal`, which uses subprocess on POSIX and captured signal recovery on Windows) | MISSING, +1 |
| FND-09l4 | Source mutex lock failure during move | Error returned; source resource preserved; destination destroyed/empty per implementation | MISSING, +1 |
| FND-09l5 | Destination cleanup fails before moving initialized source | Preserve source and leave destination destroyed | MISSING in the [module review](get_next_line_module_review.md), outside this original slice |
| FND-09m1 | Active owned FILE replaced by FD | Existing `test_gnl_stream_reconfiguring_an_owned_file_releases_it` asserts old FILE closes; destination FD reads; **already covered, +0** | COVERED |
| FND-09m2a | Replace borrowed FILE with FD | Borrowed FILE stays open and usable; new FD reads correctly | MISSING, +1 |
| FND-09m2b | Reset borrowed FILE | Borrowed FILE stays open and usable after reset | MISSING, +1 |
| FND-09m3a | Replace callback with FD | Callback is no longer invoked; FD read works | MISSING, +1 |
| FND-09m3b | Replace callback with FILE | Callback is no longer invoked; FILE read works | MISSING, +1 |
| FND-09n1 | Reset initialized FD source; subsequent read reports no source | FD remains caller-owned and is still usable | MISSING, +1 |
| FND-09n2 | Reset initialized callback; subsequent read reports no source | Callback no longer called | MISSING, +1 |
| FND-09n3 | Reset destroyed stream | `errno_abort_if_uninitialised_or_destroyed` aborts; Lifecycle contract requires guards for initialized-only methods | MISSING, +1 |
| FND-09p1 | `is_thread_safe` on initialized stream before enable | False | MISSING, +1 |
| FND-09p2 | `is_thread_safe` after enable | True | MISSING, +1 |
| FND-09p3 | `is_thread_safe` after destroy | Guard aborts; it must not report false because lifecycle queries are invalid after destroy | MISSING, +1 |
| FND-09q1 | Direct disable after enable | Success and false state; no need to rely on destroy | MISSING, +1 |
| FND-09q2 | Repeated disable while already disabled | Success and false state; implementation explicitly returns success when `_mutex` is null, so the no-op state is directly testable | MISSING, +1 |
| FND-09q3 | Disable then enable same initialized stream | Success; true restored and stream remains usable | MISSING, +1 |
| FND-09r1 | Initialized destructor closes owned FILE | FILE descriptor becomes invalid after scope exit | MISSING, +1 |
| FND-09r2 | Initialized destructor preserves borrowed FILE | FILE remains usable after scope exit | MISSING, +1 |
| FND-09s1 | `enable_thread_safety` after destroy | Lifecycle guard aborts | MISSING, +1 |
| FND-09s2 | `disable_thread_safety` after destroy | Lifecycle guard aborts | MISSING, +1 |
| FND-09s3 | `init_from_fd` after destroy | Lifecycle guard aborts | MISSING, +1 |
| FND-09s4 | `init_from_file` after destroy | Lifecycle guard aborts | MISSING, +1 |
| FND-09s5 | `init_from_callback` after destroy | Lifecycle guard aborts | MISSING, +1 |


### FND-10 data/error splits

| New child ID | One independently runnable case | Expected assertions | Status / count |
|---|---|---|---|
| FND-10a1 | Callback returns 0 (EOF) | `read` returns zero; repeated read remains EOF and buffer isn't treated as data | MISSING, +1 |
| FND-10b1 | Callback returns -1 | `read` returns -1 and mutex is released; existing `test_gnl_stream_read_unlocks_mutex_callback_failure` covers both assertions | COVERED, +0 |
| FND-10b2 | Callback returns positive bytes, then -1 on next call | First data/result remains valid; second failure returns -1; no stale lock | MISSING, +1 |
| FND-10c1 | FD read interrupted with EINTR | Whether it retries is not specified in the reviewed GNL contract and implementation uses one `read` call; no reliable expectation yet | UNDECIDABLE, +0 |
| FND-10d1 | C API descriptor read fails after partial line bytes already accumulated | No partial line leak; documented error/EOF result; cache state consistent | MISSING, +1 |
| FND-10e1 | Interleave two descriptors with distinct leftover fragments | Each descriptor returns only its own ordered lines/leftover | MISSING, +1 |
| FND-10f1 | Callback returns `max_size + 1` without writing beyond the buffer | `gnl_stream::read` rejects returned count with -1 | MISSING, +1 |
| FND-10f2 | Callback itself writes beyond `max_size` | Caller-side function cannot prevent callback memory overwrite; not a valid testable guarantee | UNDECIDABLE, +0 |
| FND-10g1 | Allocation-failure sweep for C API initial/leftover/map/late-growth sites | Existing `test_get_next_line.cpp` bodies include these distinct injection points and cleanup/retry assertions | COVERED, +0 |
| FND-10h1 | Not-hothrow stream mutex allocation failure in `enable_thread_safety` | `NO_MEMORY`; state remains usable; retry enable/disable succeeds | MISSING, +1 |
| FND-10h2 | Nested recursive mutex native-storage allocation failure after wrapper allocation | One-shot `pt_recursive_mutex_fail_native_allocation_for_test` forces `std::malloc(sizeof(std::mutex))` to fail; GNL deletes wrapper, returns `FT_ERR_NO_MEMORY`, remains initialized/disabled, restores CMA live slots to baseline, and retries successfully | Standalone recursive-mutex failure body proves hook/retry but no `gnl_stream::enable_thread_safety` body asserts wrapper cleanup/stream retry | MISSING, +1 |

### Original split accounting

The [module review](get_next_line_module_review.md) supersedes held-site classifications it explicitly resolves. The [allocation evidence review](get_next_line_existing_allocation_evidence.md) records limits of the cap-based FND-10g1 bodies and the exact fixtures needed to repair them.

- **Confirmed newly missing runnable cases: 36.** Lifecycle/state subtotal **29**: 9 move scenarios (FND-09k1–k5 and 09l1–l4), 4 separate replacement/reset ownership cases (09m2a–m3b), 3 reset-state cases (09n1–n3), 6 thread-safety observations/transitions (09p1–p3 and 09q1–q3), 5 destroyed-state guard cases (09s1–s5), and 2 destructor ownership cases (09r1–r2). Data/error subtotal **7**: 10a1, 10b2, 10d1, 10e1, 10f1, 10h1, 10h2. Total **36**.
- **Covered, not added: 2 split children** (FND-09m1, FND-10b1) and 1 allocation family FND-10g1 (the existing body contains several distinct sweeps already accounted by the baseline row; do not inflate without the primary count methodology explicitly counting sub-sites).
- **Unresolved, not added: 3** (FND-09l5 destination cleanup failure seam/contract; FND-10c1 EINTR expectation/seam; FND-10f2 callback writing outside its own buffer). FND-09n3 and FND-09q2 are now MISSING because the source guard and no-mutex behavior are explicit.

The `36` total is a method/state-site split of GNL gaps only; it replaces grouped additions for the covered FND-09k/l/m/n and FND-10a/b/d/e/f/h roots. Do not add the parent rows on top of these children.


## Durable audit scope and verification evidence

This count is the reconciled expansion of the FND-09 lifecycle/state and FND-10 data/error roots in `Docs/missing_test_case_count.md`. It counts **36 confirmed missing independently runnable cases**: 29 lifecycle/state and 7 data/error cases. It does not add the unresolved rows or count already-covered outcomes a second time. Count rule: each independently established behavior with a distinct method, source/receiver lifecycle state, ownership mode, or injected failure site gets one case; same setup and same outcome assertions stay together.

### `gnl_stream` public method inventory

| Public method | Existing body-level evidence | Additional rows / findings |
|---|---|---|
| `gnl_stream()` | Used in each stream test as default construction. The uninitialized destructor is explicitly called under `test_gnl_stream_uninitialised_destructor_allows_deletion`. | Constructor is non-fallible. No explicit state accessor; default `is_thread_safe()` cannot be queried until initialized. |
| `~gnl_stream()` | Uninitialized explicit destructor covered as above; ordinary destructor runs at scope exit after tests call `destroy()`. | Initialized owned and borrowed FILE destructor ownership cases are FND-09r1/r2. |
| `initialize()` | `test_gnl_stream_initialize_destroy_reinitialize_success`; duplicate-initialize abort in `test_gnl_stream_initialize_twice_aborts`. | Duplicate guard and successful retry after destroy covered. |
| `destroy()` | `test_gnl_stream_destroy_twice_succeeds` checks initialized destroy followed by repeated destroy; `test_gnl_stream_uninitialised_destroy_returns_invalid_state` name is misleading, body asserts `FT_ERR_SUCCESS`. Destroyed/uninitialized no-op behavior is therefore covered. `test_gnl_stream_destroy_lock_failure` sets the lock override and asserts success, then untracks mutex allocations. Since `destroy()` disables the mutex before calling `reset()`, this body does not demonstrate a lock failure. | Owned-resource destructor/release and direct teardown failure semantics remain separate or unestimated. |
| `move(gnl_stream&)` | Whole-repository search for `gnl_stream` in tests found no test body invoking `move`. | FND-09k1–k5 and 09l1–l4 are the nine confirmed splits. 09l5 remains undecidable due cleanup-failure seam/contract. Source remains **initialized but empty** after successful move; its state is not reset to uninitialized. |
| `enable_thread_safety()` | Successful setup occurs in `test_gnl_stream_*` mutex and lock-failure fixtures. There is no `is_thread_safe()` query in any GNL test body. | Allocation failure FND-10h1; destroyed-state guard FND-09s1. Repeated enable is currently used in no test assertion. |
| `disable_thread_safety()` | Called through `destroy()` in most tests; no direct ordinary disable assertion exists. | Direct disable, repeated disable, disable→enable are FND-09q1–q3; destroyed guard is FND-09s2. Mutex teardown failure remains unseamed/unestimated (listed below). |
| `is_thread_safe()` | **No GNL test body calls this method.** In particular, `test_gnl_stream_initialize_unlocks_mutex` only checks the internal mutex is unlocked after init/enable; it does not query the public default value or true/false transitions. | FND-09p1–p3: initial false, true after enable, abort after destroy. False after disable is asserted in FND-09q1, avoiding duplicate count. |
| `init_from_fd(int32_t)` | Negative argument/lock-failure tests exist; successful FD use is demonstrated indirectly by `test_get_next_line_reads_long_and_unterminated_lines` and owned FILE→FD replacement case. | FND-09s3 destroyed-state guard. FND-09k1/k5 cover move with caller-owned FD and replacing destination. |
| `init_from_file(FILE*, ft_bool)` | Null argument/lock-failure bodies exist. `test_gnl_stream_reconfiguring_an_owned_file_releases_it` tests owned same-file reconfiguration, rejects same owned descriptor, then replaces with FD and observes owned FILE close. | Borrowed replacement/reset FND-09m2a/b; callback→FILE FND-09m3b; destructor ownership FND-09r1/r2; move ownership FND-09k2/k3/k5. |
| `init_from_callback(callback,user_data)` | Null callback/lock failure; callback success/reuse; raw `-1` callback return and unlock are covered. | Callback zero/EOF FND-10a1; positive then error FND-10b2; reported size > max FND-10f1; callback replacement FND-09m3a/b; move user-data FND-09k4. |
| `reset()` | Active owned FILE reset is tested in `test_gnl_stream_reset_unlocks_mutex`; lock-failure-then-retry is covered in `test_gnl_stream_reset_lock_failure`; uninitialized abort is covered. | FD/callback/borrowed FILE reset behavior FND-09n1/n2/m2b; destroyed guard FND-09n3. |
| `read(char*, ft_size_t)` | Callback success, callback -1, no-source return -1, zero max, destroyed/uninitialized abort, lock failure, and mutex-release assertions exist. C API tests also cover long lines, final unterminated line, EOF, invalid zero buffer and closed FD. | EOF callback invocation FND-10a1; callback error after successful bytes FND-10b2; partial-line read error FND-10d1; two-FD cache interleave FND-10e1; return count above max FND-10f1; direct fd EINTR expectation unresolved FND-10c1. |

### Specific test-body checks for default query, cleanup, retry, and destroy

- **Default `is_thread_safe()` query:** searched all `Libft/Test/Test/*.cpp` for `gnl_stream` and `is_thread_safe()`. No body queries it. `test_gnl_stream_initialize_unlocks_mutex` proves the lock is not held, not that the public method returns false before enable. FND-09p1 remains a distinct missing case.
- **Enable/re-enable:** tests call `enable_thread_safety()` in setup but never assert idempotent second enable or use the public boolean query. The requested direct lifecycle transitions are p1/p2/q1/q2/q3; p3 is destroyed-state abort.
- **Reinitialize after destroy:** `test_gnl_stream_initialize_destroy_reinitialize_success` proves initialize/destroy/initialize/destroy returns success. `test_gnl_stream_reinitialize_after_destroy_with_callback` additionally reconfigures a callback and reads `z`. This covers generic reinitialize and callback reuse; it does not test fd or FILE reinitialization separately, which are not separate lifecycle rows absent a differing state contract.
- **Destroy behavior:** `test_gnl_stream_destroy_twice_succeeds` performs two destroys on an initialized object; `test_gnl_stream_uninitialised_destroy_returns_invalid_state` actually asserts success on fresh state. `test_gnl_stream_destroy_lock_failure` sets the recursive-mutex lock override and asserts success, then untracks mutex allocations. Since `destroy()` calls `disable_thread_safety()` before `reset()`, the mutex is removed before the reset lock helper runs; this body does not prove a lock failure occurred.
- **C API cleanup/retry:** allocation-failure bodies in `test_get_next_line.cpp` clear per-descriptor state and assert allocation cleanup (for example `test_get_next_line_late_allocation_failure_releases_memory_after_cleanup`, `test_get_next_line_late_leftover_hook_failure_releases_memory_after_cleanup`, and second-call/very-late failure bodies). Those prove cleanup of failed C API attempts, not retrying the same `gnl_stream` lifecycle object after a mutex allocation or mutex-init failure. Allocation sweep family FND-10g1 remains covered; FND-10h1 is still missing.
- **Reset retry after lock failure:** `test_gnl_stream_reset_lock_failure` injects one lock failure, restores the hook, then calls reset again. It does not assert source preservation or ownership after the first failed reset, so that failure-state assertion is not considered fully covered.

### Other public GetNextLine C API inventory (not additional to the 36)

These functions share implementation/data paths with FND-10 and existing tests. The following inventory is provided to bound the report; no separate aggregate count is asserted for them because their full argument/error/transaction contracts were not independently audited against all platform implementations.

| Public function | Verified test-body evidence | Remaining unaudited behaviors (no count estimate) |
|---|---|---|
| `ft_strjoin_gnl` | `test_get_next_line_strjoin.cpp` has bodies for concatenation, null first input, both null, and null second input. | Allocation failure, size overflow, alias/ownership combinations beyond those named bodies. |
| `get_next_line` | `test_get_next_line.cpp` covers long/newline and unterminated lines, zero buffer, closed FD, allocation failure, map growth/leftover failure, late/second-call cleanup. | Platform-specific `read` interruption, invalid descriptor error mapping, binary NUL behavior, exact partial-line recovery and retry contract. These overlap FND-10c/d/f; do not add them outside the rows without contract/seam evidence. |
| `gnl_clear_stream` | Called during cleanup in multiple tests; some assert success, including `ft_read_file_lines` success and allocation cleanup bodies. `close_temp_fd` calls it but discards status. | Direct empty/repeated clear, invalid descriptor, leftover+stream simultaneous removal, map failures and post-clear descriptor reuse. |
| `gnl_reset_all_streams` | Called in allocation test setup/cleanup. | No direct body asserts that multiple descriptors' leftovers and stream objects were removed, or that a later read reopens cleanly. |
| `ft_read_file_lines` | `test_read_file_lines_keeps_moved_strings_in_order` asserts three ordered lines and successful status. | Invalid inputs, vector append failure and partial vector state/cleanup contract. |
| `ft_open_and_read_file` | No matching FT_TEST body found. | Open failure, invalid args, close failure after read success/failure, existing vector preservation/partial append contract. |
| Test-build hook `gnl_set_leftover_alloc_hook` / `gnl_reset_leftover_alloc_hook` | Set/reset around multiple injected failure bodies; assertions cover failures and cleanup. | Hook replacement/reset idempotence as an independently specified API is not directly asserted. |
| Test-only `gnl_destroy_streams_for_tests` | No direct FT_TEST body found in the matching files. | Test runner teardown ordering and outstanding resources; excluded from public production API count. |

### Explicitly unestimated public method/state/failure sites

No additional number is assigned for the C API items above. The implementation and matching test files were inventoried, but the error and rollback contracts are not specified enough in the module README to decide whether each behavior requires its own test case or which outcomes are normative. In particular, `ft_open_and_read_file` close-error policy, `ft_read_file_lines` partial-vector behavior on allocation failure, `gnl_reset_all_streams` postconditions, `gnl_clear_stream` map-error cleanup, `ft_strjoin_gnl` ownership on allocation failure, `gnl_stream::disable_thread_safety` native mutex teardown failure, `gnl_stream::destroy` cleanup failure, test-only teardown, and native OS error mapping need contract review or a deterministic seam before counting. The 36-case figure is therefore an exact count for the FND-09/10 rooted, method/state-site GNL audit, with these broader public C API questions explicitly outside its denominator.

No source, test, or build files were edited or run for this audit.



