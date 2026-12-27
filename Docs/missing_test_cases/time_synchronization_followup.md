# Time synchronization follow-up

All [66 owner, synchronization, sleep and benchmark cases](time_owner_batch.md) passed on Windows and Linux.

This inventory-first follow-up checks the three public time state owners and `time_local` against [`time_owners.md`](time_owners.md), [`compat_time_and_service.md`](compat_time_and_service.md), and the assertion-bearing `FT_TEST` bodies in `test_time_thread_safety.cpp`, `test_time_timezone.cpp`, and `test_compatebility_mutex_failure.cpp`. No source or test was changed or run. The existing owner-sheet IDs TIME-OWN-01–44 and compatibility IDs CTM-01–26 are not recounted here.

## Verified additional case

| ID | API and setup | Expected assertion | Why it remains distinct |
|---|---|---|---|
| TIME-SYNC-01 | Initialize a `t_time_info` fixture with thread safety enabled; seed every calendar field with distinct sentinel values; set `pt_mutex_lock_override_error_code` to a known error, call `time_local` with a valid representable timestamp, and reset the hook immediately after the call and before assertions. | Every calendar field remains at its sentinel. Also verify the mutex is still enabled and can be locked successfully after clearing the hook, then release it. | TIME-OWN-12 covers the direct `time_info_lock` error and its acquired-flag postcondition. This checks the caller integration: `time_local` must return before writing any of the nine fields when its lock fails. CTM-05 concerns compatibility conversion errors and does not exercise the owner mutex or `time_local` output preservation. Deterministic through the existing PThread lock override; do not use the source-gated shared-state `localtime` fixture as a substitute. |

**New deterministic registrations: 1.**

## Existing-body correction and assertion notes

- `test_time_info_lock_cycle_resets_errno` currently asserts successful enable and lock return codes but never asserts `lock_acquired == FT_TRUE` before passing the flag to unlock. Add that assertion to make its successful acquisition claim explicit. Its name says “resets errno,” but the body neither sets nor observes an errno value; either add a real supported errno assertion or rename the test to describe the lock cycle. This is a correction to an existing body, not another registration.
- The point and duration lock-cycle bodies do assert `lock_acquired == FT_TRUE`. All three enable bodies assert false before enable and true after enable, then false after disable. They do not assert repeated-enable pointer identity, null guards, disabled lock behavior, injected errors, or no-mutex disable; those omissions are already itemized by TIME-OWN-01–21 and TIME-OWN-37–39. Do not duplicate those rows.
- The owner lock-failure proposals TIME-OWN-10–12 need to assert the acquired flag is reset to `FT_FALSE` after starting it as `FT_TRUE`, not merely assert the returned error. Each hook must be reset before any assertion that could exit the test and before cleanup.
- `test_time_timezone_local_offset_matches_the_local_calendar` does call `time_local`, but its checks go through DST and a formatted date/time comparison. It is not a direct assertion of each `t_time_info` field. A full-field fixture can strengthen that existing test if desired, without adding a separate missing-case count. The compatibility sheet’s CTM-01/02 are `cmp_localtime` cases; they do not cover this higher-level API.

## Source and owner-state boundaries

`time_local` converts into a temporary `std::tm` before attempting the `t_time_info` lock, and writes the output fields only after successful locking. The deterministic caller-level lock failure above therefore has a stable, meaningful output-preservation assertion. Its null-output guard and out-of-range timestamp guard are void returns with no useful status; null-only crash checks are excluded. On this Windows workspace, `t_time` and `std::time_t` are both 64-bit, so the signed-range rejection branch has no distinct representable `t_time` fixture. The conversion-failure branch has no localtime-specific injection hook in the inspected source. Avoid proposing either as a deterministic test without adding a seam.

The three owners are public structs and their helpers read/write `mutex` and `thread_safe_enabled` without synchronizing setup or teardown. Their mutex protects client state only when callers bracket field access with the corresponding lock/unlock pair. Concurrent `enable_thread_safety`/`disable_thread_safety` with access or another lifecycle call is not established as supported by these helpers and should not be claimed by the current lock-cycle tests. A concurrent setup/teardown stress test would require a stated external synchronization contract first; it is not an exact deterministic case for this sheet.
