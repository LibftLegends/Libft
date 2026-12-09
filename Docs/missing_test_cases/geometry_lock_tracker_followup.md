# Geometry lock tracker and pair-lock follow-up

Static audit of the compiled `geometry_lock_tracker_lock_pair` and the live inline `geometry_lock_pair` helper on native Windows. The tracker is included in `mk/modules/Geometry.mk`, has no production caller, and has no direct FT_TEST body. Geometry primitive move/collision paths use `geometry_pair_lock.hpp` instead. No source or test files were changed and no tests were run. The ordinary cases below are independently runnable direct helper tests with initialized `pt_recursive_mutex` objects; they do not depend on contention, timing, or deadlock reproduction.

## Tracker cases

| ID | Independently runnable case | Expected assertion grounded in implementation | Disposition |
|---|---|---|---|
| GPL-07 | Call `geometry_lock_tracker_lock_pair` with `first_object == second_object` and the same initialized recursive mutex reference. | Returns `FT_ERR_SUCCESS`; one `unlock()` restores the mutex to unlocked state. The same-object branch acquires the first mutex once and never touches the second. | Confirmed from existing proposal. Keep same-reference constraint explicit. |
| GPL-08 | Call with two initialized, unlocked recursive mutexes and distinct object addresses, once in each object-address ordering. | Each call returns success; after the caller unlocks both, each mutex can be acquired and released again. This covers pointer ordering and the successful `register_wait` / `clear_wait` path. | Confirmed from existing proposal. |

## Active `geometry_lock_pair` direct cases

| ID | Independently runnable case | Expected assertion grounded in implementation | Disposition |
|---|---|---|---|
| GPL-11 | Pass two null mutex pointers. | Returns success and `geometry_unlock_pair` is a no-op. | Missing direct helper branch coverage. |
| GPL-12 | Pass exactly one initialized mutex pointer and one null pointer, testing each input position. | Returns success, mutates the local pointer pair so the initialized mutex is held once, then `geometry_unlock_pair` releases it. Verify the mutex can be acquired after unlock. | Missing direct helper coverage; covers null ordering and pointer normalization. |
| GPL-13 | Pass the same initialized mutex pointer in both positions. | Returns success, normalizes `upper` to null, and unlock releases the recursive mutex exactly once. Verify it can be acquired after unlock. | Missing direct helper coverage; this is separate from tracker GPL-07 because the helper implementations differ. |
| GPL-14 | Pass two distinct initialized mutex pointers in each input order. | Returns success with both mutexes acquired; after paired unlock both can be acquired and released. | Missing direct helper coverage. This is a no-contention ordered acquisition case, not a deadlock or retry test. |

## Failure-path holds

- **Tracker global mutex initialization (resolves GPL-09):** `pt_mutex_fail_native_allocation_for_test` is present under `LIBFT_TEST_BUILD` and is consumed by `pt_mutex::initialize()`. Arming it before the tracker's first call can force `FT_ERR_NO_MEMORY`; the tracker returns that error and releases its already-acquired first recursive mutex. However, the tracker uses `std::call_once` and retains the initialization error permanently, so the injected case poisons tracker state for the rest of that process. Keep this case held from the ordinary in-suite list unless it can run as a separate test process; do not describe the seam as absent. A safe assertion would check the exact error, hook consumption, and subsequent usability of the first recursive mutex, without making another tracker call.
- **Wait-record vector allocation (GPL-10):** Still held. The native `pt_mutex` allocation hook does not target `std::vector::push_back`, and no deterministic standard-library allocation seam was verified. Do not substitute CMA limits or a global allocation cutoff without proving the exact allocation target.
- **Cycle detection, retries, contention, and retry exhaustion:** Held. The computed `cycle_detected` value is discarded, the routine can wait/retry up to 8192 times with randomized sleep, and the tracker has no live primitive caller. Avoid tests whose success criterion is a hang, timeout, or deadlock-resolution claim.
- **Active pair-lock contention/error injection:** Held. Direct helper tests can cover deterministic uncontended branches above. Contention behavior spins/yields until progress and does not provide a bounded nonblocking contract; do not add a hang-prone test merely to exercise retries.

There are **6 missing, independently runnable ordinary direct-helper cases** in this follow-up: GPL-07, GPL-08, and GPL-11 through GPL-14. GPL-09 is a verified but process-isolated failure case, GPL-10 remains without a verified seam, and the unsafe/unbounded paths remain held.
