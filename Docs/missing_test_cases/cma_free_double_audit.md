# CMA `cma_free_double` audit

**Implementation update, 2026-12-18** — Implemented CMA-32a/b/c. Both allocated-array cases check the live slot count before controller teardown. [Case mapping and verification](../review_checkpoint.md#cma-test-progress). The original audit follows.

Scope: production `cma_free_double` and its direct size-query/deallocation dependencies. This supplements the accepted CMA-32a/b rows in `allocators.md`; it does not edit or renumber the global ledger. Native Windows source/body review only. No tests/builds run and no source/test code changed.

## Direct-body search and implementation map

Whole-tree search for `cma_free_double` found no registered FT_TEST call in `Libft/Test`. The implementation is `Modules/CMA/cma_free_double.cpp:4-22`:

1. Null `content` returns immediately.
2. Otherwise it queries `cma_alloc_size(content)` and, if nonzero, derives a pointer-slot capacity by dividing by `sizeof(char *)`.
3. It frees sequential elements with `cma_free` until a null entry, or until the known capacity has been reached.
4. It then frees the outer array with `cma_free`.

The documented contract in `Modules/CMA/README.md` is a null-terminated CMA-owned array. Do not construct unterminated or invalid-pointer fixtures: when the size query returns zero, the source has no capacity bound and relies on the documented terminator. That source edge is a static safety limitation, not a proposed reproduction or test case.

## Exact existing CMA cases and remaining evidence

| ID / behavior | Status | Body and source evidence / test boundary |
|---|---|---|
| CMA-32a: null input is a no-op. | MISSING (accepted global row) | Explicit null return at `cma_free_double.cpp:6-7`; whole-tree FT_TEST search found no call. This can be tested independently without a backend controller. |
| CMA-32b: free each string in a valid null-terminated CMA-owned array and then free the outer array. | MISSING (accepted global row) | Loop and outer free at `cma_free_double.cpp:8-21`; no direct test body. Use the tracked backend fixture below to prove all known allocations were released before controller cleanup. |
| CMA-32c: valid one-slot CMA-owned array whose first slot is the terminator; release only its outer array. | MISSING; accepted in the global tracker | This independently reaches the first-iteration terminator path and is distinct from CMA-32a null input and iteration-bearing CMA-32b. Build a CMA-owned one-slot `char **` array, write null, call `cma_free_double`, and assert the live controller slot count returns to baseline before cleanup. |
| Capacity exhaustion with no terminator / invalid member pointer. | HOLD / excluded | Not supported by the README contract; no test proposal. Do not use a raw or unterminated fixture to trigger it. |

## Safe deterministic ownership fixture for CMA-32b

Use the existing test-only backend controller from `Test/Test/test_cma_failure_injection.hpp/.cpp`; it records live allocations in `controller.allocations[]`, and its deallocation callback releases the backend pointer and removes its slot (`test_cma_failure_injection.cpp:214-234`, slot removal at `:48-64`). `test_cma_failure_controller_end` drains any remaining live slots (`:300-316`), so the assertion must happen **before** calling it.

Fixture outline for a non-empty list:

1. Initialize and begin the controller, then record `slots_before`.
2. Allocate two string payloads and an exact-size pointer array with `cma_malloc` while the controller backend is active. Initialize each string and write a null terminator inside the array capacity. Check the returned pointers and their presence in the controller allocation table before calling the public method.
3. Confirm `cma_alloc_size(array) == allocated_array_bytes`. In backend mode, `cma_checked_block_size` routes owned pointers through `cma_backend_checked_block_size`, which validates `owns_allocation` and obtains exact bytes through `get_allocation_size` (`cma_alloc_size.cpp:23-64`, `cma_backend.cpp:225-234`). Thus the capacity branch is reached from a known controller allocation rather than an unrelated or invalid pointer.
4. Call `cma_free_double(array)`. Before `test_cma_failure_controller_end`, assert controller live slots returned to `slots_before` (and, if beginning from zero, are zero). This confirms every member and the outer array were actually released; merely relying on controller-end cleanup would mask leaks.
5. End/destroy the controller only after capturing the live-slot result; then assert setup, release, and cleanup statuses.

Do not install an allocation-failure cap: this is a successful release test, and setup failure would obscure whether `cma_free_double` released all members. Do not assert absolute CMA arena allocation/free totals; the controller slot table is the exact ownership oracle for allocations created under its backend. The existing backend-release FT_TEST body `test_cma_checked_free_backend.cpp:test_cma_checked_free_releases_backend_allocation` demonstrates the required order: snapshot live slots, invoke the public free, snapshot again, call controller end, then assert.

## Neighboring wrapper deduplication

No additional IDs are proposed for the neighboring APIs already reconciled in `allocators.md`: `cma_checked_free` valid ordinary/backend, invalid/interior, and null outcomes map to CMA-26–29; `cma_alloc_size` valid/invalid/null maps to CMA-39/40; `cma_bzero_and_free` payload wiping is covered by `test_cma_bzero_and_free.cpp:test_cma_bzero_and_free_wipes_only_the_large_allocation_payload` and the secure-wipe body. These bodies do not call `cma_free_double` and do not cover CMA-32a/b.
