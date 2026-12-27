# File-watch follow-up audit

[Verified watcher and copy cases](file_watch_copy_batch.md) are recorded separately from this audit.

## Findings

Reviewed `file_watch_owner.md`, `compat_file_watch.md`, `test_file_watch.cpp`, `file_watch.hpp`, `file_watch.cpp`, the compatibility API header, and the CMA/PThread/thread allocation paths. No tests, builds, production code, or WSL commands were run.

The owner audit's residual count is internally consistent: 57 rows total (48 MISSING, 3 STRENGTHEN, 6 PROVISIONAL), with WATCH-OWN-P05 aliasing the compatibility/native-watch family. That yields 56 distinct owner rows (48 MISSING, 3 STRENGTHEN, 5 distinct PROVISIONAL). Keep COMP-C02a–e and the Config factory path out of that total; the legacy null-path case M30 is already covered by the existing both-null legacy call, and M30 should not be resurrected. `compat_file_watch.md` has 20 distinct adapter cases CFW-01–20; keep them separate from public-owner rows, while WATCH-OWN-P05 / COMP-G02a,b / RES-06 remain one unresolved cross-ledger family.

## Verified fixture notes

| Existing row(s) | Verification / required fixture constraint |
|---|---|
| WATCH-OWN-M11, M35, M37 | `cma_set_alloc_limit` is a process-wide maximum allocation-size threshold, not a fail-next counter. Limit 1 deterministically rejects these CMA allocation sizes, but the limit can affect unrelated threads. Keep each operation's vulnerable interval short, reset to 0 before assertions/retry/cleanup, and only run the case while the test runner is serialized. M35 must prewarm `_path` with the exact valid path before setting the limit; backend startup occurs before `ft_thread` construction, and the first `start_payload` nothrow allocation is the intended failure. M37 should use an initialized watcher with thread safety disabled and a valid, sufficiently long temp path, then verify the assignment error and cleanup before retry. |
| WATCH-OWN-M12 | Verified exact thread-local seam: set `pt_recursive_mutex_fail_native_allocation_for_test` immediately before `enable_thread_safety()`. It is consumed/reset by recursive-mutex initialization. Assert return error, null owner mutex, then retry after the hook has reset. This avoids the process-wide CMA limit for this inner-allocation case. |
| WATCH-OWN-M38, M40, M41 | The recursive lock override is atomic/global (`pt_recursive_mutex_lock_override_error_code`), so arrange no concurrent use of the affected mutex and restore `FT_ERR_SUCCESS` immediately after the single call. M38 needs an initialized, enabled watcher and can assert no callback/path/backend mutation because the first lock precedes preflight. M40/M41 should seed a nonzero debounce value before injecting failure. |
| WATCH-OWN-S21 | Body-order correction is confirmed: the callback-state object is declared after `watch`, so on abnormal stack unwind it is destroyed first and the watcher's destructor could attempt to join a worker holding its address. Reorder state before watcher or guarantee stop/join on every exit. The ordinary success path stops before cleanup, so this is a fixture-lifetime strengthening rather than a new production behavior case. |
| WATCH-OWN-S01 | Existing allocation-failure body resets the global limit before assertions and proves error plus retry, but does not inspect state/context/path rollback. Add those state assertions in the same fixture; do not count as a second allocation failure scenario. |

## Held items

- WATCH-OWN-P01–P04 remain held: active copy/move semantics, destination destroy error propagation, moved-from lifecycle state, and later thread-start failure sites lack a settled safe contract/seam. Do not infer these from the currently supported inactive-state paths.
- WATCH-OWN-P05 remains one cross-prefix alias, not additional owner coverage. Native backend resource-order tests CFW-01–20 require narrow deterministic native-call seams; the current compatibility header exposes no such fixture seam. Keep these as test-design inventory only and do not simulate malformed event records or native failures against real resources.
- WATCH-OWN-P06 remains held: the early stop-lock error has no reliable discriminating public postcondition in the inactive case, and the global lock override could disturb an active worker.
- Use a Windows-compatible abort fixture and keep any object whose state must be inspected outside the capture scope. The current Windows signal helper recovers in process. Follow the isolated child approach when the test requires independent output and termination evidence.

No additional atomic test case was found beyond the owner and compatibility inventories. Counts above exclude accepted behavior, existing-test aliases, and cross-prefix aliases rather than adding them again.
