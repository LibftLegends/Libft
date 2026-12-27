# Logger contention and syslog wrapper follow-up

[Logger contention draft registrations](logger_contention_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows-workspace reconciliation of `logger_lock_contention.cpp` and `logger_syslog.cpp` against the public declarations in `logger.hpp`, the actual bodies in `test_logger_lock_contention.cpp` / `test_logger_syslog.cpp`, and [logger.md](logger.md), [observability.md](observability.md), and [compat_diagnostics.md](compat_diagnostics.md). `mk/global_test_graph.mk` includes `Test/Test/*.cpp`; on Windows the syslog file compiles only its unsupported-platform body. No source, tests, builds, or rollups were changed or run. Do not count the native POSIX syslog cases here: `CDI-25–33` already own compatibility backend/native-call coverage, and `OBS-L6` owns shared observability reset/isolation.

## Incremental lock-contention cases

Each row is one new `FT_TEST` using only the in-process lock tracker and ordinary mutex/thread fixtures.

| ID | Exact fixture and public call | Expected result |
| --- | --- | --- |
| LOGC-I01 | Seed `entry_count=9` and call `ft_log_sample_lock_contention(nullptr, 1U, &entry_count)`. | Require `FT_ERR_INTERNAL` and cleared count. |
| LOGC-I02 | Call `ft_log_lock_contention_get_statistics(nullptr)`. | Returns `FT_ERR_INTERNAL`; no output is written. |
| LOGC-I03 | Call `ft_log_enable_lock_contention_sampling(FT_FALSE)`, seed `entry_count=9`, then call `ft_log_sample_lock_contention(&sample, 1U, &entry_count)`; restore sampling to `FT_TRUE` in cleanup. | Returns `FT_ERR_SUCCESS` and sets count to zero. This exercises the disabled branch; the existing idle-registry body disables and immediately re-enables before sampling, so it does not cover this result. |
| LOGC-I04 | Reset statistics, hold one initialized `pt_mutex` on the registered current test thread, start one worker blocked on that mutex, wait until the lock tracker reports it, set threshold to 0 and interval to 0, sample into a one-element array, then unlock/join/notify exit. Read stats, reset, and read again. Restore sampling interval 250 ms, threshold 500 ms, and reset counters in cleanup. | Sampling returns `FT_ERR_SUCCESS`, count is 1, stats show one observed waiter, and after reset all five fields (`total_samples`, `priority_inversions`, `skipped_samples`, `longest_wait_ms`, `average_wait_ms`) are zero. Existing contention coverage resets while polling but never asserts reset-after-nonzero state. |
| LOGC-I05 | Use the same one-owner/one-waiter mutex fixture, set priority threshold to `-1`, sampling interval to `0`, sample once while the waiter is blocked, then release and join. Restore threshold to 500 ms and interval to 250 ms. | Setter clamps the negative threshold to zero; with visible nonzero owner/waiter IDs, sample succeeds with one entry and `priority_inversion == FT_TRUE`. The existing test sets threshold directly to zero and does not cover the negative-input normalization. |
| LOGC-I06 | Seed `entry_count=9` and pass a real one-element sample array with capacity zero. | Require `FT_ERR_INTERNAL`, cleared count and unchanged sample. |

## Existing syslog wrapper body to strengthen

| ID | Existing body | Incremental assertion | Count treatment |
| --- | --- | --- | --- |
| LOGS-S01 | Windows `test_logger_syslog_unsupported_platform_preserves_registry` | After the existing unsupported call returns `FT_ERR_INTERNAL` and registry count is unchanged, call `ft_log_set_syslog("libft")` once more; assert it again returns `FT_ERR_INTERNAL` and the registry still equals the initial count. This directly checks that the add-sink / failed-open cleanup leaves `g_syslog_identity` unset and does not accumulate a stale syslog registration. This is a wrapper-level failure mapping/cleanup check; CDI-25 owns the compatibility backend's `FT_ERR_UNSUPPORTED_TYPE` result. | Strengthen existing body; 0 new cases. |

## Counts and reconciliation

This note adds **six ordinary Logger contention cases** and one existing Windows syslog body correction. The current contention file covers idle sampling and waiter-over-capacity/statistics/throttling. The POSIX ownership, reconfigure and retired-sink bodies retain their existing Logger and compatibility-ledger scope.
