# PThread rwlock and buffer method-test audit

[PThread rwlock and buffer outcomes draft registrations](pthread_buffers_drafts.md) are awaiting compilation and execution. The original audit follows.

## Scope and counting rules

Audited native `t_pt_rwlock` / `s_pt_rwlock` strategy calls, the separate `pt_rwlock_*` C wrappers over native `pthread_rwlock_t`, and `pt_buffer<T>` helpers. Compared declared public methods and concrete state/failure branches to registered `FT_TEST` bodies. The initial grouped ledger below is retained as historical audit context; the independent per-outcome appendix supersedes its grouped statuses and counts. PTM proposal IDs are counted once in the expanded scope because they were not accepted historical baseline items.

No source, test, or build files were changed; no tests/builds were run. Native-Windows test-target inclusion is established statically by `mk/global_test_graph.mk:5–9,18–20`, which includes PThread test sources via the test wildcard and lists specific TLS/crypto-only exclusions; no build/run claim is made.

## Current registered body evidence

The focused files contain **17 registered bodies**: 13 in `test_pthread_rwlock_writer_queue.cpp`, one each in `test_pthread_rwlock_reader_spill.cpp`, `test_pthread_rwlock_fast_admission.cpp`, and `test_pthread_rwlock.cpp`, plus one in `test_pthread_buffer.cpp`. Only registered `FT_TEST` bodies count as test evidence. `test_pt_rwlock_readers_writers()` in `test_pthread_rwlock.cpp` is an ordinary helper (not an `FT_TEST`) and is not counted.

| Registered body | Asserted surface / proof |
|---|---|
| `test_pt_rwlock_strategy_readers_enter_together` | Concurrent read admission, read unlock, destroy. |
| `test_pt_rwlock_strategy_uncontended_readers_use_fast_path` | Normal read lock, try-read success, generic owner unlock, destroy. |
| `test_pt_rwlock_strategy_writer_closes_reader_gate` | Writer admission/gate closes reader path; cleanup/destroy. |
| `test_pt_rwlock_strategy_writers_are_ticket_ordered` | Writer FIFO/ticket admission under contention. |
| `test_pt_rwlock_strategy_reader_priority_preserves_legacy_admission` | Reader-priority strategy policy. |
| `test_pt_rwlock_strategy_rejects_recursive_and_wrong_mode_locks` | Recursive read/write rejection, mismatched unlocks, valid read/write lock/unlock. |
| `test_pt_rwlock_strategy_destroy_busy_and_try_lock` | Try-read/try-write success/busy, destroy while active, destroyed operation guard. |
| `test_pt_rwlock_strategy_uninitialised_lifecycle` | Uninitialized read/write guards, destroy before initialization, valid init, repeated init rejection, repeated destroy. |
| `test_pt_rwlock_strategy_batches_readers_at_phase_cutoff` | Phase cutoff across queued writers/readers; order assertions and teardown. |
| `test_pt_rwlock_strategy_destroy_rejects_waiting_threads` | Destroy reports busy with queued writer; unlock/waiter completion/retry destroy. |
| `test_pt_rwlock_strategy_rejects_foreign_unlock_and_invalid_init` | Null `init` argument and foreign generic unlock rejection; successful release/destroy. |
| `test_pt_rwlock_strategy_normalizes_empty_ticket_counters` | Ticket counter wrap/normalization through writer lock/unlock. |
| `test_pt_rwlock_strategy_failure_paths_roll_back_and_wake` | Deterministic initialization-stage, reader-bookkeeping, condition-wait, and condition-wake error handling plus later usability. |
| `test_pt_rwlock_strategy_reader_ownership_spills_beyond_inline_cache` | Reader ownership spill beyond inline tracking and releases. |
| `test_pthread_rwlock_writer_excludes_fast_readers_in_both_strategies` | Writer exclusion across both strategies, including try-write path. |
| `test_pt_rwlock_unlock_handles_null` | Legacy C wrapper `pt_rwlock_unlock(nullptr)` rejection, valid native init/unlock/destroy. |
| `test_pthread_buffer_growth_copies_aliased_element_and_preserves_order` | Buffer push/growth, aliased-source push, in-range erase, copy contents, reserve overflow; init/destroy are setup/cleanup only. |

## Initial grouped coverage matrix (superseded by per-outcome appendix)

### Strategy API (`pt_rwlock_strategy_*`)

Source: `Modules/PThread/pthread.hpp`, `pthread_rwlock.cpp`.

| Public method / state family | Existing body evidence | Status / missing behavior |
|---|---|---|
| `pt_rwlock_strategy_init(rwlock, strategy)` | Lifecycle body covers valid initialization, already-initialized rejection, null rwlock; failure body traverses mutex/reader-condition/writer-condition rollback stages and later normal use. | **MISSING PRW-M01:** invalid enum value rejection/state/error preservation has no direct assertion. |
| `rdlock`, `try_rdlock` | Reader grouping, fast path, writer gate/phase tests, try-read success, spill tracking, and uninitialized read guard. | **COVERED** normal readers, ordering, fast admission and state guard. **MISSING PRW-M08:** assert contended `try_rdlock` while a writer owns the lock returns busy without altering reader/writer state. |
| `rdunlock` | Multiple-reader, phase, wrong-mode, spill, and concurrency tests assert successful release; foreign generic unlock is covered separately. | **COVERED** normal owner release and wrong-mode failure. |
| `wrlock`, `try_wrlock` | Ticket ordering, close-reader-gate, reader-priority, busy/try paths, fast-reader exclusion. | **COVERED** normal, contention, ordering, and try success/busy. |
| `wrunlock` | Writer ticket/admission, wrong-mode and normal release tests. | **COVERED** normal release and wrong-mode rejection. |
| `unlock` (owner autodetect) | Uncontended reader fast-path test covers owner read-unlock; foreign unlock test asserts `FT_ERR_MUTEX_NOT_OWNER`. | **COVERED** reader-owned release and foreign non-owner path. A separate generic unlock of an active writer is not separately asserted, but writer-specific release is covered. |
| All stateful strategy methods with `rwlock == nullptr` | Only `init(nullptr, ...)` is asserted. Other methods share input validation in their internal implementations; no body calls them with null. | **MISSING PRW-M02:** exercise null guards for the seven lock/unlock calls and `destroy` as one parameterized null-pointer family. Getter null cases remain PTM-G01b and are not counted again. |
| `destroy()` | Uninitialized/destroyed idempotence; busy with active readers/writer and waiting writer; successful cleanup after release. | **COVERED** these states. **PRW-P02 (provisional):** real native `pthread_cond_destroy`/`pthread_mutex_destroy` error return and continued best-effort cleanup have no seam or direct test. Busy destruction returns before native destroy and is not evidence for native destroy failure. |
| `get_error()` / `get_error_str()` | No focused `FT_TEST` calls either getter. Operation failures are asserted through returned statuses. | **MISSING PTM-G01a:** assert stored error equals a failing result and resets/updates on a later success. **MISSING PTM-G01b:** assert string maps stored code and null input behavior. These same stable IDs already exist in `missing-tests-atomic-resources.md` and are counted once. |
| Failure rollback in `init()` | `test_pt_rwlock_strategy_failure_paths_roll_back_and_wake` uses `pt_rwlock_test_failure_stage` for each of the 3 init stages, checks destroyed state and safe destroy, then normal initialization/operation on later scenarios. | **COVERED at the application-call boundary.** Each hook substitutes `EAGAIN` before calling `pthread_mutex_init` / `pthread_cond_init`; the exact OS init call is not reached for the forced failure. It proves rollback logic, not an actual native init failure. Do not duplicate-count a second OS-level failure test for the same branch absent a separate native contract. |
| Lock bookkeeping / wait / wake failure branches | Same failure body asserts reader counts recover; waiter exit clears waiting count; a subsequent writer succeeds; wake failure is retried and operation completes. | **COVERED at the injected boundary.** Reader bookkeeping is test-hooked; wait hook substitutes before `pthread_cond_wait`; broadcast hook injects first `EAGAIN`, then retries the real broadcast. The first wait/broadcast native failure itself is not from the OS. |

### Legacy C wrappers (`pt_rwlock_*`)

These are separate wrappers over native `pthread_rwlock_t`; coverage from the strategy API does not cover them.

| Public wrapper | Existing `FT_TEST` body evidence | Status / missing behavior |
|---|---|---|
| `pt_rwlock_init` | `test_pt_rwlock_unlock_handles_null` calls normal init as setup; unregistered helper also calls it but is excluded. No direct result/null assertion in the registered body. | **MISSING PRW-M03:** direct wrapper return check for normal initialization plus null input. |
| `pt_rwlock_rdlock` | Only the unregistered helper calls it. | **MISSING PRW-M04:** direct native wrapper success and null input. |
| `pt_rwlock_wrlock` | Only the unregistered helper calls it. | **MISSING PRW-M05:** direct native wrapper success and null input. |
| `pt_rwlock_unlock` | `test_pt_rwlock_unlock_handles_null` asserts null rejection and normal unlock. | **COVERED.** |
| `pt_rwlock_destroy` | Registered null-unlock body calls it for cleanup but does not assert its return. Unregistered helper ignores it. | **MISSING PRW-M06:** direct wrapper success and null input. |

### `pt_buffer<T>` helpers

Source: `Modules/PThread/pt_buffer.hpp`. The direct buffer file has one registered test; lock-tracking tests call helpers as setup/cleanup but do not assert helper state transitions.

| Public helper / state | Existing body evidence | Status / missing behavior |
|---|---|---|
| `pt_buffer_init` | Direct test initializes two buffers as setup; no state assertion. | **MISSING PTM-G02a:** assert `data == nullptr`, `size == 0`, `capacity == 0` after init. Existing shared ledger item; count once. |
| `pt_buffer_destroy` | Direct test destroys buffers as cleanup; no state assertion or repeated call. | **MISSING PTM-G02c:** assert populated storage is freed/reset, repeat destroy is safe, then init/reuse. Existing shared ledger item; count once. |
| `pt_buffer_reserve` | Direct test asserts oversized request returns `FT_ERR_OUT_OF_RANGE`; push exercises growth indirectly. | **COVERED** overflow and successful growth indirectly. Direct no-op-within-capacity assertion is optional, not part of confirmed M total. |
| `pt_buffer_push` | Direct test asserts growth, aliased element push and resulting order. | **COVERED** normal growth/alias behavior. Allocation rollback belongs to shared provisional PTM-P01. |
| `pt_buffer_clear` | No direct body calls it. | **MISSING PTM-G02b:** assert size resets while data/capacity stay allocated. Existing shared ledger item; count once. |
| `pt_buffer_copy` | Direct test asserts successful copy/order. | **COVERED** nonempty successful copy. Allocation rollback belongs to shared provisional PTM-P01. |
| `pt_buffer_erase` | Direct test erases a valid index and checks resulting order. | **MISSING PRW-M07:** assert out-of-range index is a no-op preserving data, size and contents. |
| reserve/push/copy `realloc` failure | No deterministic `realloc` seam or actual failure assertion. `std::realloc` is outside CMA controls; huge allocation is not a reliable trigger. | **PROVISIONAL PTM-P01:** inject the shared realloc failure and assert reserve preserves old storage; push leaves size/content unchanged; copy leaves destination storage/size/content unchanged. Existing candidate ID; count once as P, not three separate allocations. |

## Exact fault-site reachability

- The rwlock init fault-stage hook supplies `EAGAIN` immediately before each of the three native init calls. Rollback and lifecycle state are exercised, but the actual `pthread_mutex_init`/`pthread_cond_init` error path is simulated at the call boundary. There is no separate duplicate M finding for a real OS failure at the same application stage.
- The condition-wait hook supplies an error before `pthread_cond_wait`; it does not demonstrate a real OS wait failure. The condition-wake hook injects an initial error and the implementation retries with an actual broadcast. Reader-bookkeeping failure uses its own hook and does not stand in for allocator failure in `pt_buffer`.
- `pt_rwlock_strategy_destroy` can report errors from the internal unlock, both condition destroys, and mutex destroy, but the focused test injects none of those native failures. It does exercise the busy guard, which exits before these calls. Native destruction errors remain provisional PRW-P02.
- `pt_buffer_reserve` calls `std::realloc`, and its error return is propagated by `push`/`copy`. No `CMA`/SCMA failure hook reaches this allocator. PTM-P01 remains provisional until a deterministic realloc seam exists.
- Do not infer direct test coverage from `pt_rwlock_readers_writers`: it is not registered. Do not count setup/cleanup calls to buffer helpers as tests of their postconditions.

## Initial grouped totals (superseded)

The following totals describe the preliminary grouped candidate ledger only. The per-outcome totals at the end of this document are authoritative.

- Focused registered bodies reviewed: **17** (13 strategy, 1 reader-spill, 1 fast-admission, 1 legacy wrapper, 1 buffer).
- Preliminary grouped tally: **M = 13**. It treated proposal-only PTM IDs as historical reuse and combined multiple outcomes; use the per-outcome total below.
- **C = 14 covered method families**: strategy init, rdlock, try-rdlock, rdunlock, wrlock, try-wrlock, wrunlock, generic unlock, and destroy (9); legacy wrapper unlock (1); buffer reserve, push, copy, and valid erase (4). Init/wait/wake fault branches are covered at their injected application boundary, with exact OS reachability noted above.
- **P = 2 provisional families**: PTM-P01 shared realloc-failure propagation (already in temp candidate; count once) and PRW-P02 native rwlock destroy failure observability.
- Native init fault sites: **3 staged sites covered by deterministic boundary substitution; 0 actual native init failures reached**.
- Native destroy fault sites: **0 exact native destroy failures reached**; one provisional rwlock cleanup family PRW-P02. `pt_rwlock_unlock`/`destroy` C wrappers do not have injected failures.
- These preliminary M/C/P totals are superseded by the per-outcome appendix, which separately reconciles the full PThread synchronization scope.

## Independent native-Windows static QA: per-outcome split

This outcome-level appendix supersedes the earlier candidate totals below. It checks every relevant registered `FT_TEST` body across prefixes; unregistered helpers are not evidence. No sources, tests, or builds were changed or run. Native-Windows test-target inclusion is established statically by `mk/global_test_graph.mk:5–9,18–20`, which includes PThread test sources via the test wildcard and lists specific TLS/crypto-only exclusions; no build/run claim is made.

### PTM diagnostics and buffer helper cases

The five PTM IDs previously described as “reused” only existed in the proposal appendix of `missing_test_atomic_census.md`; no historical row or the currently accepted 12-case PThread synchronization set counted them. Count these cases once now. Their test outcomes split as follows:

| ID | One test outcome | Evidence / cleanup | Count |
|---|---|---|---|
| PTM-G01a | `pt_rwlock_strategy_get_error` returns the exact stored failure after an operation error. | No registered body calls the getter; failure return assertions do not prove stored diagnostics. Initialize, trigger an owner error, inspect, destroy. | M / Other |
| PTM-G01b | `pt_rwlock_strategy_get_error_str` maps a stored non-success error. | No registered body calls the getter. Trigger the same deterministic owner error in an independent fixture; destroy. | M / Other |
| PTM-G01c | A subsequent successful operation updates `get_error()` to success. | No registered getter assertion after recovery; use one error and then a successful operation in a separate fixture. | M / Other |
| PTM-G01d | `pt_rwlock_strategy_get_error(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | No registered null getter call. | M / Other |
| PTM-G01e | `pt_rwlock_strategy_get_error_str(nullptr)` maps `FT_ERR_INVALID_ARGUMENT`. | No registered null getter call; distinct API result from G01d. | M / Other |
| PTM-G02a | `pt_buffer_init` sets data null and size/capacity to zero. | `test_pthread_buffer_growth_copies_aliased_element_and_preserves_order` invokes init as setup only; no postcondition assertion. | M / Lifecycle |
| PTM-G02b | `pt_buffer_clear` resets size but preserves allocated pointer/capacity. | No registered body calls clear. | M / Other |
| PTM-G02c | Destroy a populated buffer and assert data null and size/capacity zero. | Direct test only calls destroy as cleanup. | M / Lifecycle |
| PTM-G02d | Initialize/reuse a buffer after destroy and assert a fresh push succeeds. | Existing candidate ID already describes this state; it is independently testable from destroy's field-reset outcome. | M / Lifecycle |
| PTM-G02e | Repeat destroy after destroying a populated buffer and assert it remains safe/reset. | Split from the old combined destroy/repeat/reuse proposal; no direct body asserts repeat destroy. | M / Lifecycle |
| PTM-P01a | Reserve reallocation failure preserves prior pointer, capacity, size, and bytes. | No deterministic `std::realloc` hook; `PT_RWLOCK_TEST_FAIL_READER_BOOKKEEPING` returns before buffer allocation. | P / Other |
| PTM-P01b | Push reallocation failure preserves prior buffer state. | Same absent allocator failure seam; not a separate failure injection site. | P / Other |
| PTM-P01c | Copy reallocation failure leaves destination storage/size/content valid. | Same absent allocator failure seam; not a separate failure injection site. | P / Other |

### Strategy, legacy wrapper, buffer, and lifecycle guard cases

| ID | One test outcome | Existing-body evidence / exact expected result and cleanup | Count |
|---|---|---|---|
| PRW-M01 | Invalid enum strategy passed to `pt_rwlock_strategy_init`. | **HELD, not M:** `e_pt_rwlock_strategy` has no fixed underlying type and only two enumerators. No defined, supported out-of-range value is available for a portable API test. | Held |
| PRW-M02a | `pt_rwlock_strategy_rdlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02b | `pt_rwlock_strategy_try_rdlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02c | `pt_rwlock_strategy_rdunlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02d | `pt_rwlock_strategy_wrlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02e | `pt_rwlock_strategy_try_wrlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02f | `pt_rwlock_strategy_wrunlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02g | `pt_rwlock_strategy_unlock(nullptr)` returns invalid argument. | No registered null call. | M / Other |
| PRW-M02h | `pt_rwlock_strategy_destroy(nullptr)` returns invalid argument. | Existing lifecycle tests cover destroy in U/D/I, not null. | M / Other |
| PRW-M03 | `pt_rwlock_init(nullptr, nullptr)` returns `-1`. | The registered `test_pt_rwlock_unlock_handles_null` already asserts successful non-null init; only the distinct null outcome is missing. | M / Other |
| PRW-M04a | `pt_rwlock_rdlock(&lock)` succeeds after wrapper init. | The only registered wrapper body does not call this wrapper; the reader/writer helper is not an `FT_TEST`. On success, always unlock/destroy. | M / Other |
| PRW-M04b | `pt_rwlock_rdlock(nullptr)` returns `-1`. | No registered null call. | M / Other |
| PRW-M05a | `pt_rwlock_wrlock(&lock)` succeeds after wrapper init. | The only registered wrapper body calls raw `pthread_rwlock_wrlock`, not this wrapper. On success, always unlock/destroy. | M / Other |
| PRW-M05b | `pt_rwlock_wrlock(nullptr)` returns `-1`. | No registered null call. | M / Other |
| PRW-M06 | `pt_rwlock_destroy(nullptr)` returns `-1`. | The registered wrapper body already asserts successful non-null destroy; only the distinct null outcome is missing. | M / Other |
| PRW-M07a | `pt_buffer_erase(buffer, buffer.size)` preserves pointer, capacity, size, and content. | The direct buffer test erases only a valid index. Destroy after assertion. | M / Other |
| PRW-M07b | `pt_buffer_erase(buffer, buffer.size + 1)` preserves pointer, capacity, size, and content. | Separate out-of-range index from the equal-to-size boundary; destroy after assertion. | M / Other |
| PRW-M08 | A different thread's `try_rdlock` while a writer is active returns `FT_ERR_THREAD_BUSY`, with reader/writer counts unchanged. | Same-thread attempt would hit `FT_ERR_MUTEX_ALREADY_LOCKED`; use a distinct contender thread while the test thread owns the write lock. Join contender, writer-unlock, destroy. | M / Other |
| PRW-M09 | `pt_buffer_reserve(buffer, buffer.capacity)` is a no-op preserving pointer, capacity, size, and contents. | Existing direct body covers growth/overflow, not the exact-capacity branch. | M / Other |
| PRW-M10 | Copy an empty source into a populated destination; destination size becomes zero while its allocated storage/capacity remain. | Existing direct body copies a nonempty source only; destroy both buffers. | M / Other |
| PRW-M11 | Self-copy of a populated buffer preserves pointer, capacity, size, and bytes. | Existing direct body pushes an aliased element but does not self-copy; destroy once. | M / Other |
| PRW-M12a | `try_rdlock` on a default uninitialized strategy object returns `FT_ERR_INVALID_STATE`. | Existing `test_pt_rwlock_strategy_uninitialised_lifecycle` only asserts `rdlock` and `wrlock` in U. Finish with safe destroy. | M / Lifecycle |
| PRW-M12b | `rdunlock` on a default uninitialized strategy object returns `FT_ERR_INVALID_STATE`. | No U guard assertion; finish with safe destroy. | M / Lifecycle |
| PRW-M12c | `try_wrlock` on a default uninitialized strategy object returns `FT_ERR_INVALID_STATE`. | No U guard assertion; finish with safe destroy. | M / Lifecycle |
| PRW-M12d | `wrunlock` on a default uninitialized strategy object returns `FT_ERR_INVALID_STATE`. | No U guard assertion; finish with safe destroy. | M / Lifecycle |
| PRW-M12e | Generic `unlock` on a default uninitialized strategy object returns `FT_ERR_INVALID_STATE`. | No U guard assertion; finish with safe destroy. | M / Lifecycle |
| PRW-M13a | `rdlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | Existing destroyed-state test asserts only `try_rdlock`. Destroy again safely afterward. | M / Lifecycle |
| PRW-M13b | `rdunlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | No D guard assertion. Destroy again safely afterward. | M / Lifecycle |
| PRW-M13c | `wrlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | No D guard assertion. Destroy again safely afterward. | M / Lifecycle |
| PRW-M13d | `try_wrlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | No D guard assertion. Destroy again safely afterward. | M / Lifecycle |
| PRW-M13e | `wrunlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | No D guard assertion. Destroy again safely afterward. | M / Lifecycle |
| PRW-M13f | Generic `unlock` on a destroyed strategy object returns `FT_ERR_INVALID_STATE`. | No D guard assertion. Destroy again safely afterward. | M / Lifecycle |
| PRW-P02 | Inject/observe native rwlock destruction failure and assert best-effort cleanup/error result. | Existing busy destroy exits before native destroy; no test hook reaches condition/mutex destroy return failures. | P / Lifecycle |

The [native rwlock and buffer follow-up](pthread_rwlock_native_followup.md) specifies PRW-P02 as PRN-01 through PRN-03 and PTM-P01a/b/c as PRN-18 through PRN-20. Those cases are counted once in that follow-up. The totals below describe the original scope.

### Per-outcome totals and lineage

- Low-level confirmed M: **41** = **15 Lifecycle / 26 Other** (10 PTM and 31 PRW). `PRW-M01` is held and excluded.
- Low-level P: **4 IDs** = **3 Other** buffer realloc paths (PTM-P01a/b/c) and **1 Lifecycle** rwlock destroy path (PRW-P02); they remain provisional for absent native failure seams.
- The PTM IDs (PTM-G01a-e, PTM-G02a-e) existed only as proposals in the atomic appendix, not in the accepted historical PThread baseline. They are counted once here after splitting; there are no historical retirements.
- Exact old row mapping: prior PRW-M02 expands to eight distinct null-guard outcomes; prior PRW-M03/M06 keep only their null-input outcomes because success is asserted already; prior PRW-M04/M05 split successful wrapper behavior from null rejection; prior PRW-M07 splits the equal-size and greater-than-size index guards; the grouped buffer destroy/reuse proposal is split into populated destroy, post-destroy reuse, and repeated destroy outcomes.
- Strategy lifecycle guard coverage is not method-complete: existing tests assert U `rdlock`/`wrlock`, D `try_rdlock`, and idempotent `destroy`; the 11 M rows above are exactly the remaining public lock/unlock U/D receiver/method pairs. Null cases are tracked separately and do not subsume U/D cases.
- Reconciliation against `pthread_synchronization.md`: 12 main PS M remain after PS-C01's cross-prefix queue coverage; add these 41 low-level cases once for **53 total PThread synchronization M (17 Lifecycle / 36 Other)**. Existing PS provisional IDs (5) remain; low-level P adds 4 provisional IDs, for 9 provisional IDs in the combined sheet.

