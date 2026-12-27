# Buffer lifecycle follow-up

[Verified Buffer results and case index](buffer_implementation_batch.md) cover the 219 planned cases and BUF-OP-22a/b. The review labels below record the original audit.

Native Windows source and test-body review, 2026-12-07. This follow-up compares the lifecycle and thread-safety checklist in [buffer.md](buffer.md) with the current `ft_byte_buffer` lifecycle bodies and both focused Buffer test files. It records only verified lifecycle findings; existing IDs remain owned by the earlier checklist or the [foundation baseline](foundation_baseline.md).

## Incremental inventory

Five independently runnable lifecycle cases enter the accepted total in this pass. The IDs for earlier accepted cases still refer to the original inventory.

| Existing ID | Verified lifecycle body / test evidence |
|---|---|
| BUF-LC-01 | Destructor calls `destroy()` for initialized instances. Some tests rely on scope exit and there is no isolated assertion that it releases both backing storage and owned mutexes. Use a controller across an inner scope and verify storage and mutex allocations return to baseline. C++ allocation for the mutex wrapper uses the global CMA overload. |
| BUF-LC-12 | `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes` first calls `initialize(8U, FT_TRUE)` on the fresh instance. Its later no-argument `initialize()` follows `destroy()`, so it does not cover the fresh default overload. |
| BUF-LC-02 / BUF-LC-03 | `initialize(capacity,fixed)` allocates directly and leaves state DESTROYED on allocation failure. `initialize_from_reader` delegates to that overload before calling the reader, so its allocation-failure case additionally checks that the callback did not run. Neither failure path is asserted by the focused Buffer tests. |
| BUF-LC-04 / BUF-LC-05 / BUF-LC-06 | Copy initialization has explicit uninitialized-source abort, source lock-error return, and allocation rollback paths. Existing `test_buffer_byte_buffer_copy_preserves_state` only covers a successful copy from an initialized source into a fresh destination. The lifecycle draft covers replacing an initialized destination, self-copy, and destroyed-source propagation, but not those failures. |
| BUF-LC-07 / FND-06l.1 / FND-06l.2 | `move` has source lock failure, uninitialized-source abort, and explicit self-move success paths. The lifecycle draft only transfers a distinct initialized source, propagates a destroyed source, and exercises the rvalue initialization wrapper. |
| BUF-TS-01 / BUF-TS-02 / BUF-TS-03 | The toggle test covers one successful enable/disable. `disable_thread_safety` has an untested null-mutex no-op. `enable_thread_safety` has a separately injectable nested native allocation failure and an untested already-enabled success branch. Mutex-destroy failure still needs an appropriate seam. |

## Newly accepted cases

| ID | Independent fixture and required outcome |
|---|---|
| BUF-LC-05 | Initialize a source with data, cursor and mutex. Keep the destination freshly constructed. Fail the source lock during `initialize(const&)`. Require the exact injected error, unchanged source, and DESTROYED destination with no owned storage or mutex. The source currently returns directly on lock failure and leaves the fresh destination UNINITIALISED. |
| BUF-LC-07 | Initialize a separate source with a mutex and keep the destination fresh. Fail the source lock during `move`. Require the exact injected error, retained source ownership and cursor, and DESTROYED destination without owned resources. The current early return leaves the fresh destination UNINITIALISED. |
| BUF-LC-08 | Call `destroy()` once on a freshly constructed buffer. Require success, unchanged UNINITIALISED state, and no new allocation or release. The source currently changes the state to DESTROYED. |
| BUF-LC-12 | Call default `initialize()` on a fresh buffer. Require INITIALISED state with null backing storage, zero capacity, size and cursor, and a growable flag. Other tests initialize fresh buffers before writing, without asserting this complete postcondition. |
| BUF-TS-P2 | On an initialized buffer, deny the first direct allocation in `enable_thread_safety()` and verify the failed request is `sizeof(pt_recursive_mutex)`. Require `FT_ERR_NO_MEMORY`, unchanged backing data and null mutex, followed by successful retry. The [global nothrow allocation overload](../../Modules/CMA/cma_global_overloads.cpp) routes through CMA, so the existing CMA failure controller can reach this branch without arming the native mutex hook. |

[Libft's lifecycle rules](../../AGENTS.md#lifecycle-contract-authoritative) explicitly require a no-op destroy on a fresh object and DESTROYED destination after copy/move failures. The new cases assert those required states and document the source changes needed to make them pass. Clear any failure hook before inspecting state or destroying the fixture.

## Existing-body failure requiring repair

The lifecycle test `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations` invokes `byte_buffer_initialize_twice` while the global target is a fresh `uninitialised_buffer`. That helper's first `initialize()` succeeds, and its second call aborts as expected. The abort capture is in-process on Windows, so the first call's mutation remains; the final `FT_ASSERT_EQ(FT_FALSE, uninitialised_buffer.is_initialised())` therefore contradicts the actual body and fails. Preinitialize a distinct target before entering the abort helper, or update the postcondition to reflect the first successful initialization and clean it up. This is the existing provisional FND-06b scenario; it is not an additional case.

The successful move lifecycle draft asserts that destination destruction disables its transferred mutex. BUF-LC-01 separately covers resource release through the destructor. This follow-up adds one existing-body correction for FND-06b.
