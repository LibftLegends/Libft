# Windows abort-fixture reliability and raw-storage usage index

Source review only. No tests/builds were run and no test/source code was changed. This is test-infrastructure and evidence-quality documentation; it proposes **zero Libft API MISSING registrations** and does not change any case totals.

## Windows `test_expect_sigabrt_signal` cleanup paths

`Test/test_internal.hpp` implements the Windows branch with process-global signal-handler changes, an in-process `setjmp`/`longjmp`, and redirected stderr. The helper is useful for simple, non-owning callbacks, but its early-return paths do not guarantee fixture cleanup:

| Stage | Source behavior | Residual state on failure |
|---|---|---|
| Install SIGABRT handler | Installs a handler and saves the prior action. | If the later SIGIOT install fails, it attempts to restore SIGABRT. If that restoration itself fails, the helper returns with the replacement handler still installed. |
| Install SIGIOT handler | When SIGIOT differs, installs and saves its prior action. | If this installation fails, the helper returns after attempting SIGABRT restore; no common cleanup path handles a failed restore. |
| Begin stderr capture | Creates a pipe, saves descriptor 2, and redirects descriptor 2 to the pipe writer. | Any begin failure returns directly from the caller without restoring already-installed signal handlers. Some close-error branches in the begin helper can also leave another pipe descriptor open. If `dup2` fails, it attempts to close saved stderr and both pipe ends, but any close failure returns before later closes. |
| Operation and abort catch | `sigsetjmp` encloses `operation()`. The SIGABRT/SIGIOT handler records the signal and `siglongjmp`s back. | C++ destructors for automatic objects created in the callback after the jump point are skipped. The helper's output capture does not assert diagnostic bytes; the buffer is only passed through and ignored here. |
| End stderr capture | Flushes stdout and stderr, restores descriptor 2, closes saved and pipe descriptors, drains the read end, and NUL-terminates output. | A flush, restore, close, or read failure returns early. Depending on the failure point, stderr may still be redirected, descriptors may remain open, buffered output may be uncollected, and the caller will skip signal-handler restoration. A failed read returns before closing the read descriptor. |
| Restore handlers | Restores SIGABRT, then SIGIOT if installed. | If restoring SIGABRT fails, SIGIOT is left installed. If restoring SIGIOT fails, SIGABRT is already restored but SIGIOT remains changed. Both cases return failure without recovery. |

The non-Windows process helper forks and waits, avoiding in-process longjmp, but it does not share the Windows cleanup behavior: it discards stderr to `/dev/null`; its raw-storage variant still passes an object that was never constructed. Neither helper establishes production lifecycle diagnostics under `LIBFT_TEST_BUILD`, which suppresses them.

### Defensive runner cleanup requirements

Treat handler and descriptor mutation as a fixture transaction. A robust runner should use one cleanup path after any successful installation step and make each acquired resource's ownership explicit. It should always attempt to restore stderr and close every acquired descriptor even after an earlier cleanup error, restore both prior signal actions independently, and report the primary operation/capture error separately from cleanup errors. Only return success after all cleanup succeeds. A subprocess with captured stderr is preferred whenever the callback owns objects, captures them, or must verify production diagnostics; it also avoids signal/longjmp destructor skipping. Keep callback operations limited to trivial, non-owning state when the in-process helper remains in use.

For object-state behavior, construct the object normally in a parent/fixture scope before invoking the operation. For a state that can only be reached through lifecycle calls, establish that state through those calls. Keep the constructed object outside the signal jump scope, or use a child process with a fixture whose parent owns all cleanup. Do not treat zero-filled bytes as a default-constructed class.

## Raw-storage helper usage index

`test_expect_sigabrt_process_uninitialised<TypeName>` and the Windows branch of `test_expect_sigabrt_signal_uninitialised<TypeName>` allocate `alignas(TypeName) unsigned char storage[sizeof(TypeName)]`, zero it, reinterpret it as `TypeName`, and invoke the callback without starting the object's lifetime with a constructor. The Windows branch performs this inside the `sigsetjmp` region, so a caught abort also skips cleanup for callback-local owners. The same missing-construction issue exists in the POSIX fork helper even though its abort terminates only the child.

Direct search found **16 `Test/Test/*.cpp` files** invoking the generic helper directly or through a thin local wrapper. This is a source-file index only; it is not a test-case count, and not every test in a listed file necessarily uses the helper. Review every FT_TEST body that calls one of the local wrappers or direct helper calls in these files; replay each required behavior using a normally constructed object and an isolated operation:

| Source file | Types / grouping to replay |
|---|---|
| `Test/Test/test_big_number_errno.cpp` | `ft_big_number` uninitialized method abort cases (four direct calls). |
| `Test/Test/test_buffer_byte_buffer_lifecycle.cpp` | `ft_byte_buffer` lifecycle cases. |
| `Test/Test/test_cpp_class_string_lifecycle_abort.cpp` | `ft_string`, including local wrappers for expected abort and expected no-abort outcomes. |
| `Test/Test/test_cpp_class_uninitialized_abort_methods.cpp` | `ft_data_buffer`, `ft_stringbuf`, `ft_ofstream`, and `ft_fd_istream` method groups. |
| `Test/Test/test_game_achievement_lifecycle_abort_additional.cpp` | Achievement lifecycle wrapper cases. |
| `Test/Test/test_game_achievement_lifecycle_abort_components.cpp` | Achievement component lifecycle wrapper cases. |
| `Test/Test/test_game_behavior_profile_lifecycle_abort_additional.cpp` | Behavior profile method/state cases. |
| `Test/Test/test_game_behavior_table_lifecycle_abort_additional.cpp` | Behavior table method/state cases. |
| `Test/Test/test_game_buff_lifecycle_abort_additional.cpp` | Buff method/state cases. |
| `Test/Test/test_game_data_catalog_lifecycle_abort_additional.cpp` | Data-catalog lifecycle method/state cases. |
| `Test/Test/test_game_dialogue_experience_lifecycle_abort_additional.cpp` | Dialogue line method/state cases. |
| `Test/Test/test_game_economy_table.cpp` | `game_economy_table` uninitialized-state case. |
| `Test/Test/test_get_next_line_stream_uninitialized_abort.cpp` | GNL stream type method/state cases. |
| `Test/Test/test_gpgr_shader.cpp` | `ft_gpu_shader` cases (two direct calls). |
| `Test/Test/test_template_queue_lifecycle_abort.cpp` | Queue cases, including no-abort behavior routed through local wrapper. |
| `Test/Test/test_template_unordered_map_uninitialized_abort.cpp` | `unordered_map_int_int` destructor, destroy, and method cases through local wrapper. |

This index scopes a future fixture/evidence audit. It does not assert that every current expected outcome is wrong: source inspection must determine each type's default state, contracts, and whether a normally constructed object can represent the intended state. Keep valid API behavior cases as-is while replacing only the invalid fixture basis.

## Count boundary

- New API test registrations: **0**.
- Infrastructure work: Windows signal-handler/descriptor cleanup and a subprocess runner with captured stderr.
- Evidence replay work: the 16-file raw-storage usage index above; individual affected FT_TEST bodies require inventory before any affected-case count is stated.
- No changes to Errno, Foundation, or overall MISSING totals.
