# Atomic replacement and secure temp follow-up

[Verified File cases and current results](file_implementation_batch.md) are recorded separately from this audit.

## Scope and evidence

This inventory cross-checks `file_security.cpp`, `file_read_write.cpp`, `test_file_write_all_atomic.cpp`, and `test_file_secure_temp_file.cpp` against [`file_atomic_replace.md`](file_atomic_replace.md) and [`file_public_api_remaining.md`](file_public_api_remaining.md). `Libft/AGENTS.md` is the applicable repository instruction file. No production or test source was changed, and no build, test, or native attack reproduction was run.

The atomic transaction is `file_replace_stream`: it validates path/callback, creates an exclusive sibling, invokes the callback, optionally syncs, closes, atomically replaces, and removes the sibling after pre-commit errors. `file_write_all_atomic_stream` adds its own null preflight and observability events. The production secure-temp helper uses `rng_secure_bytes` for candidate suffixes; under `LIBFT_TEST_BUILD`, `file_temp_entropy_for_test` replaces that source.

## Existing evidence that retires or corrects prior rows

| Existing case / row | Audit result |
|---|---|
| `test_file_secure_temp_file_retries_after_exclusive_create_collision` | Existing direct evidence that the thread-local entropy hook can force a candidate collision and a subsequent successful retry. It sets deterministic bytes `11 22 33`, sees the existing candidate remain unchanged, observes a second entropy request, and verifies the returned second path and descriptor contents. |
| FAR-12 | Stale seam claim. `file_security_append_random_hex` uses `file_temp_entropy_for_test` for both secure-temp and atomic sibling paths. With a deterministic callback plus a pre-created candidate name, retry success is independently runnable. Returning the same bytes every time and pre-creating that one candidate deterministically drives 64 collisions and exhaustion. Split the old combined row into two cases; no production seam change is required. |
| FAR-13 / FAR-14 | Still independently runnable as written. A stream callback can write staged bytes and return a chosen error (FAR-13), or throw a non-`bad_alloc` exception that the caller catches (FAR-14). Both should verify the prior target remains and the directory contains no sibling afterward. Existing test only covers successful staged write followed by `std::bad_alloc` conversion to `FT_ERR_NO_MEMORY`. |
| FAR-15 / FAR-16 / FAR-20 / FAR-21 / FAR-19 / FAR-24..26 / FAR-28 | Remain provisional per the prior ledger: the entropy hook does not simulate write, close, sync, replace-native error, retry sequences, or delete failures. Keep native attack or vulnerability reproduction out of scope. |
| FAPI-S03 / FAPI-P02 | Distinct from the retry hook: current missing-directory secure-temp test should assert its output sentinels (strengthen FAPI-S03); the exact portable mapped native failure is still unresolved (FAPI-P02). |

## Independently runnable new or promoted cases

| Suggested ID | Status | One case / assertion target | Exact seam and independence |
|---|---|---|---|
| FAR-12a | MISSING (promoted from provisional) | Atomic sibling collision retries to a fresh deterministic name and preserves the colliding file. | Reuse the two-seed pattern in the secure-temp test. Create `atomic112233` beside a target whose basename starts with a different letter, then supply `11 22 33` on the first attempt and `44 55 66` on the second. Require two requests, successful replacement, unchanged collider bytes and no remaining `atomic445566`. |
| FAR-12b | MISSING (promoted from provisional) | Atomic sibling retry exhaustion returns `FT_ERR_ALREADY_EXISTS`, preserves target, and leaves no new sibling. | Use the same first candidate as FAR-12a but supply `11 22 33` on every attempt. Require 64 entropy requests, the exact error, and unchanged target and collider bytes. |
| FAS-01 | MISSING | `file_write_all_atomic_stream(nullptr, size, callback, context)` returns `FT_ERR_INVALID_POINTER`. | Public-internal stream wrapper preflight in `file_read_write.cpp`, before transaction or callback. Assert callback was not invoked. No corresponding direct body found. |
| FAS-02 | MISSING | `file_write_all_atomic_stream(valid_path, size, nullptr, context)` returns `FT_ERR_INVALID_POINTER`. | Separate callback-null argument at the same wrapper preflight. Assert no target mutation. Do not infer this from null path or `file_replace_safe` tests. |
| FAS-03 | MISSING | `file_write_all_atomic_stream("", size, callback, context)` returns `FT_ERR_INVALID_PATH`. | Non-null arguments pass the wrapper guard, then `file_replace_stream` rejects empty path. Assert callback was not invoked. This directly covers the helper path; the public `file_write_all_atomic` empty-path behavior is already a separate FAR-06 concern. |

The stream null checks are behaviorally distinct argument conditions despite sharing one guard. Empty path reaches the shared transaction’s next preflight and should remain distinct. All three are deterministic and require no filesystem setup beyond a callback invocation flag where applicable.

## Count reconciliation

The prior atomic ledger states 30 rows: 12 MISSING, 7 STRENGTHEN, 10 PROVISIONAL, and 1 COVERED. FAR-12 is not correctly provisional because the test-only entropy seam already controls sibling candidate bytes. Replacing FAR-12 with FAR-12a and FAR-12b yields 31 atomic rows: **14 MISSING**, **7 STRENGTHEN**, **9 PROVISIONAL**, and **1 COVERED**. The increase of two MISSING is a net +2: one old provisional row becomes two cases.

This follow-up adds **3 independently runnable MISSING stream preflight cases (FAS-01..03)** outside that replacement-table count because the prior atomic ledger did not inventory `file_write_all_atomic_stream` wrapper validation. FAR-13/14 remain two existing MISSING callback cases and should be counted once in the parent atomic total, not duplicated here. FAR-10/11, FAR-17/18/18a/22/27 remain strengthen/new items as previously specified. No native syscall failure is inferred from the entropy seam.
