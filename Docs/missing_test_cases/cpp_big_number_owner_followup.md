# Big-number ownership follow-up inventory

[CPP_class number owners and queries draft registrations](cpp_class_number_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: distinct lifecycle and ownership coverage gaps remaining after `cpp_big_number.md`. Formatting and arithmetic are excluded. Rows are one public method + receiver/source state + fault site each. Existing broad statuses are not treated as coverage when their test fixture exercises a different receiver state.

Reviewed `Libft/AGENTS.md` lifecycle, assignment, and thread-safety contracts; the existing big-number ledger; `cpp_class_big_number.cpp` lifecycle and move paths; and the relevant mutex tests. No source, tests, or builds were changed or run.

## New distinct cases

| ID | Method / state / fault | Exact fixture and assertions | Status |
|---|---|---|---|
| BN-OF01 | `move(source)` with an INITIALISED destination that owns digits and an enabled mutex; source owns an enabled mutex; source mutex lock fails after destination teardown. | Initialize both values with non-empty, distinguishable digits and enable both mutexes. Save the destination digit and mutex pointers and source value/mutex. Inject `FT_ERR_SYS_MUTEX_LOCK_FAILED` for the move lock. Assert returned error, destination is DESTROYED with null digit/mutex and zero size/capacity, source remains INITIALISED with its original digit pointer/value/mutex, and the old destination tracked allocations are released. Clear injection and retry; assert destination receives source storage/mutex and source becomes DESTROYED. | MISSING — current `test_big_number_failed_move_leaves_source_available_for_retry` uses a fresh initialized destination with no owned digits/mutex, so it does not check release of a replaced destination's resources on this fault path. |

## Counts and holds

- New distinct cases: **1** (1 MISSING, 0 COVERED, 0 STRENGTHEN).
- Held contract/source cases: **0**.
- `BN-L31` remains the general source-lock failure case; this row narrows it to the independent initialized-destination ownership transition and does not duplicate its fresh-destination assertions.
