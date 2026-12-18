# CMA backend state and allocation-failure audit

**Implementation update, 2026-12-18** — Implemented CMA-48a–e, CMA-63a–c, CMA-64 and CMA-65a–c. CMT-O01 and O02 cover the optional alignment hook and size lookup for an arena pointer. The policy for backend-owned pointers in `cma_block_size` remains unchanged. [Case mapping and verification](../review_checkpoint.md#cma-test-progress). The original audit follows.

The [transition and dispatch review](cma_transition_and_dispatch.md) verifies the native recursive-mutex storage failure seam and specifies additional public routing cases. The counts below describe the earlier audit.

Scope: production backend registration, ownership/query routing, failure evidence, and related historical aliases. This is an evidence supplement; it does not edit the allocator ledger or global totals. Native Windows source/body inspection only. No tests/builds run and no source/test code changed.

## Count and historical lineage

`allocators.md` currently lists 32 accepted new production registrations. The separately assigned CMA-32c empty-list registration in `cma_free_double_audit.md` brings the reconciled production target to **33 accepted cases**, pending parent integration into the primary sheet. The test-build leak-helper supplement is separate: **18 missing**, 2 provisional, 1 held; those 18 are not production CMA registrations.

Retire the historical grouped resource IDs as count aliases, not as open test registrations:

| Historical alias | Current disposition |
|---|---|
| CMA-G01 (`missing_test_case_count.md`, `missing-tests-count-resources.md`, `provisional_resource_audit.md`) | Retire as a broad alias. Live old-backend allocation replacement has no documented policy; retain existing CMA-50 as HOLD. Invalid hook validation is a separate supported guard and is already represented by CMA-48a–e. |
| CMA-G02 (combined aligned/realloc failure and size-boundary row) | Retire as a combined alias. Direct aligned callback failure is COVERED by CMA-19; realloc failure is split between existing null-result evidence and CMA-16 STRENGTHEN EXISTING for actual payload preservation; the aligned input/overflow sites are separately represented by CMA-18a/b and CMA-20a/b. No extra registration derives from the historical rollup. |
| CMA-C01/C02 atomic resource aliases | Retire as delta-only aliases. Backend install/allocation/free and ordinary realloc failure are existing evidence, not additions beyond current CMA IDs. |

The older atomic baseline marked CMA-G02b pointer/content preservation COVERED based on `test_cma_alloc.cpp:test_cma_realloc_failure_preserves_original_buffer`. That body is an ordinary allocation-limit failure, not the injected backend callback failure in `test_cma_failure_controller_targets_predictable_events`; retain the existing CMA-16 strengthening for injected failure with payload bytes. Do not count the broad historical assertion as backend-route body evidence.

## Backend registration and ownership cases

| Current ID / behavior | Status | Exact body/source review |
|---|---|---|
| CMA-47: valid backend install, allocate, reallocate, free, enabled-state route | STRENGTHEN EXISTING | `test_cma_backend.cpp:test_cma_backend_hooks` installs the mandatory callbacks, asserts enabled state, backend slot ownership, `cma_alloc_size` results, and zero remaining live slots after free. It writes 32 bytes before real backend reallocation but does not check the bytes afterward. Add byte retention to this existing body only. |
| CMA-48a: null hook table | MISSING (accepted) | `cma_backend.cpp:41-44` rejects null. Whole FT_TEST search found no `cma_set_backend(nullptr)` call. |
| CMA-48b: missing allocate callback | MISSING (accepted) | Same validation block; no direct test body. |
| CMA-48c: missing deallocate callback | MISSING (accepted) | Same validation block; no direct test body. |
| CMA-48d: missing get-size callback | MISSING (accepted) | Same validation block; no direct test body. |
| CMA-48e: missing ownership callback | MISSING (accepted) | Same validation block; no direct test body. |
| CMA-50: replace a backend while its old allocation remains live | HOLD | `cma_set_backend` assigns a new hook table at `cma_backend.cpp:51-53` without checking outstanding old-backend ownership. No documented replacement contract exists. Do not assert rollback or old-owner deallocation under the replacement table until the ownership policy is specified. |
| CMA-51/52: clear backend and enabled-state query | COVERED | `test_cma_backend.cpp:test_cma_backend_hooks` frees the live allocation, clears hooks, asserts disabled state, then allocates through the default path. Other direct valid set/clear calls exist in `test_game_hooks_callbacks.cpp` and `test_cma_scma_secure_wipe.cpp`; they do not prove invalid-hook behavior. |
| Backend-enabled `cma_alloc_size` route | COVERED | The CMA backend body queries both initial and reallocated backend pointers and asserts exact sizes; `cma_alloc_size.cpp:66-73` delegates through checked block size, and `cma_checked_block_size` routes owned backend allocations to `cma_backend_checked_block_size` at lines 23-32. Do not add a duplicate test solely to repeat the positive size result through the lower-level wrapper. |
| `cma_block_size` while backend is enabled | HOLD / contract question | `cma_alloc_size.cpp:10-20` returns zero immediately when backend mode is enabled, despite the backend having size callbacks. No authoritative API contract or direct body establishes whether this is intentional. |

For each CMA-48a–e registration, test with a known valid backend already installed and one live pointer owned by it. Pass exactly one invalid hook input, assert `FT_ERR_INVALID_ARGUMENT`, confirm enabled state remains true and the old backend still recognizes the pointer, then release it through its original owner and clear the backend. The hook validation occurs before state mutation (`cma_backend.cpp:43-44`), so ownership retention is a postcondition of the same rejection outcome. Each invalid input remains its own FT_TEST ID. Restore state and free every fixture on all paths.

The current `test_cma_backend_hooks_impl` is a compact legacy body that returns early on checks before reaching `cma_clear_backend`; a failing pre-clear assertion can leave global backend state installed for later tests. This is a test cleanup robustness concern, not additional production coverage or a counted case. New cases should use cleanup paths that restore the backend before FT_ASSERT evaluation/early return.

## Exact allocation failure evidence

| Public route / outcome | Status | Existing body reached and assertions actually made |
|---|---|---|
| `cma_malloc` backend allocate callback returns null | COVERED, CMA-09/F-CMA-03 | `test_cma_failure_injection.cpp:test_cma_failure_controller_targets_predictable_events` lines 408-433 installs the controller, fails next allocation, directly calls `cma_malloc(64)`, asserts null and one allocation attempt; later fail-after asserts success then a null result at the targeted third attempt. It does not assert production stats unchanged. |
| `cma_realloc` backend reallocate callback returns null | COVERED null outcome; CMA-16 remains STRENGTHEN EXISTING | Same body lines 433-441 allocates original under controller, fails next reallocate, directly calls `cma_realloc(memory_pointer,128)`, asserts null, then frees original. It does not seed/check bytes or allocation accounting. Do not infer preserved bytes from freeing the original. |
| `cma_aligned_alloc(16,64)` backend aligned callback returns null | COVERED, CMA-19 | Same body lines 442-448 sets fail-next for `TEST_CMA_FAILURE_ALIGNED_ALLOCATE` and asserts null for valid power-of-two alignment 16 (at least pointer alignment) and size 64. This passes argument/range/limit guards and routes into the controller's aligned callback. It does not query stats or expose an errno contract; no extra failure registration is justified. |
| `cma_realloc` with optional backend `reallocate == nullptr` fallback | MISSING, CMA-63a–c | No current body configures the hook to null. The callback failure above reaches a non-null reallocate callback and is not evidence for allocate/copy/deallocate fallback behavior. Keep growth, shrink, and fallback-allocation failure as the three existing atomized proposals. |
| successful custom aligned callback | MISSING, CMA-64 | No FT_TEST body calls `cma_aligned_alloc` successfully with non-null backend `aligned_allocate`. Failure at CMA-19 is not success/alignment evidence. |
| backend allocation/realloc/free accounting | MISSING, CMA-65a–c | `test_cma_backend.cpp` tracks callback-owned slots and sizes but never queries CMA allocation/free/current/peak counters on these backend actions. Keep single-threaded; source updates ordinary `g_cma_*` fields outside the arena lock. |

The failure controller is a valid deterministic backend site only after its `begin` installs the hooks. A test must show the expected callback attempt count or live-slot transition before treating null as evidence for the intended callback; an invalid aligned request or allocation-limit rejection would fail before the callback. Existing aligned-failure input `(16,64)` is valid and fail-next is configured immediately before it. Do not use huge requests to simulate native page or metadata failures.

## Provisional failure seams and static contract boundaries

| Seam / behavior | Status | Source evidence and limit |
|---|---|---|
| Failure enabling thread safety during `cma_set_backend` | PROVISIONAL | Source returns `FT_ERR_INITIALIZATION_FAILED` at `cma_backend.cpp:46-47`; no portable deterministic native mutex-creation failure seam found. |
| Metadata writable failure during backend install | PROVISIONAL | Source returns `FT_ERR_INVALID_STATE` at `cma_backend.cpp:48-49`; no portable Windows memory-protection failure injector found. Since thread safety is enabled before this step, a future failure test would need to assert the intended safety-mode rollback/retention contract, which is not established. |
| Missing optional `aligned_allocate` callback | HOLD / contract question | `cma_backend.cpp:136-151` falls back to ordinary backend allocation; no proof that this preserves requested alignment for all custom allocators. Existing fixtures with null aligned callback do not call successful aligned allocation. |
| Backend hook/table concurrency and stats synchronization | HOLD / contract question | Allocation routes dispatch hooks before arena locking; stats are ordinary non-atomic counters; no caller-side synchronization contract was found. Keep CMA-65 assertions single-threaded. |

## Local reconciliation count

This supplement finds **zero additional already-approved registrations** beyond the 33 production target (32 currently in the primary sheet plus CMA-32c separately assigned). It confirms the five accepted CMA-48 invalid-hook cases remain missing; they are already inside that target. The test-support denominator remains separate at **18 missing** and is not expanded here. Backend replacement, optional aligned fallback, backend concurrency/statistics synchronization, and native setup failure paths remain HOLD/PROVISIONAL rather than test-count proposals.
