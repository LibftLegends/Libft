# `ft_ofstream` direct-body reconciliation

[CPP_class file output streams draft registrations](cpp_class_output_streams_drafts.md) are awaiting compilation and execution. The original audit follows.

**Implementation update (2026-12-10):** Destroyed-state `open`, `write`, `close`, and thread-safety operations are individually registered in [`test_cpp_class_ofstream_lifecycle.cpp`](../../Test/Test/test_cpp_class_ofstream_lifecycle.cpp) and passed the native Windows full suite (**7,918/7,918**). All other open cases below remain outstanding; see the [implementation batch log](lifecycle_implementation_batch_2026-12.md).

Scope: `ft_ofstream` only. Production reviewed: [`class_ofstream.hpp`](../../Modules/CPP_class/class_ofstream.hpp) and [`cpp_class_ofstream.cpp`](../../Modules/CPP_class/cpp_class_ofstream.cpp). Direct `FT_TEST` bodies reviewed in `test_cpp_class_ofstream_lifecycle.cpp`, `test_cpp_class_file_lifecycle.cpp`, and `test_cpp_class_lifecycle_methods.cpp`. Inherited stream tests and generic mutex/file tests are not counted as ofstream-owner evidence. No source or test files were changed; no builds or tests were run.

The [prior stream checklist](cpp_file_streams.md) contains scoped proposals that were not yet counted centrally. The existing `test_ft_ofstream_move_constructor_preserves_open_file` calls explicit move into an initialized-empty receiver, injects a source mutex failure, and retries with the now-destroyed destination. It owns OF-L21 and supplies D-receiver success evidence. It does not prove a successful move into a default U receiver or replacement of an owned file.

`test_ft_ofstream_failed_reopen_reports_native_error_and_keeps_current_file` proves that open creates a new file, a failed reopen preserves it, a subsequent write succeeds and the close persists those bytes. It owns OF-G10/G16. Starting with existing bytes is necessary to check truncation. `test_ft_ofstream_close_reports_native_descriptor_failure` owns OF-G17. `test_ft_ofstream_error_queries_follow_lifecycle_contract` owns OF-G35/G36's U receiver guards. The existing destroy/reinitialize test observes false from the safety query on a live receiver, covering OF-G32/G34.

## Lifecycle and resource cases

| ID | Single fixture | Required observation |
|---|---|---|
| OF-L10 | Report failure after releasing the outer stream mutex during destroy. | Return and store the outer error, still close the owned file, clear ownership and set both outer and nested owner to D. |
| OF-L11 | Let outer teardown succeed and report an error at the nested descriptor release boundary. | Return and store the nested close status with outer and nested owners destroyed. |
| OF-L14 | Let a live open stream with enabled mutex leave its C++ scope. | Close the saved descriptor and release the mutex wrapper with no retained ownership. Check native closure before creating new descriptors. |
| OF-L19 | Move a live open source into a distinct default-constructed destination. | Transfer exact descriptor/mutex ownership and preserve write position. Source becomes D. |
| OF-L20 | Move a live open source into a live destination owning a different open file and mutex. | Prior resources are released, source descriptor/mutex are transferred, and destination continues writing to the source file. OF-FU-01 is an alias. |
| OF-L22 | Enable only the source nested file mutex, leaving the ofstream outer mutex null. Inject the recursive lock error while moving into a U receiver. | The outer check skips the null mutex and the nested file move reaches the real mutex. Return exact error, receiver D, source intact, and retry successfully after clearing the hook. |
| OF-FU-L01 | Move a distinct destroyed source into a destroyed receiver. | Preserve D for both owners, with no transfer or allocation and the prescribed diagnostic propagation. |
| OF-FU-L02 | Move a distinct U source into a live open receiver. | Abort before destination cleanup. Capture the source-specific abort diagnostic and use a close observer in the child to confirm the prepared destination never entered cleanup. |
| OF-G22 | Enable safety again on an initialized stream with a mutex. | Success with the original pointer and zero new allocations. |
| OF-G23 | Fail the outer recursive mutex allocation during enable. | One wrapper attempt, null published mutex, exact returned/stored error and file remains usable. |
| OF-G24 | Allow wrapper allocation, fail native backing allocation. | The one-shot PThread native-allocation flag is consumed. The owner wrapper is released before controller cleanup and retry succeeds. |
| OF-G27 | Disable safety on an initialized owner with no mutex. | Success without a release and with initialized state and file retained. |
| OF-G29 | Disable the mutex through a scoped teardown seam that releases it then reports failure. | Exact returned and stored teardown error, cleared mutex and unchanged initialized file. |

## Direct write, open and close cases

| ID | Single call or condition | Required observation |
|---|---|---|
| OF-G04 | Open a fixture file with preexisting bytes. | Successful open truncates prior bytes; verify a short subsequent write leaves no stale tail. |
| OF-G05 | Attempt native open at a missing-parent path while initialized and unopened. | Report the native mapped error, remain initialized and unopened, and permit a normal later open. Existing failed-reopen test starts with an open owner. |
| OF-G06 | Fail the enabled stream's first lock during open with a valid path. | Exact injected status, no native open, existing file state preserved. |
| OF-G09 | Write a null string to an initialized open stream. | Minus one and invalid argument with no bytes sent. |
| OF-G11 | Apply `su_set_write_syscall_hook` to an open writable stream, then return minus one with `EIO` on the targeted write. | Exact destination descriptor and byte span observed, minus one and stored I/O error, with a successful retry after restoring the hook. OF-FU-02 aliases this case. |
| OF-G12 | Inject an outer stream lock error during a nonempty write. | Minus one, exact error and no delegation to the writer. |
| OF-G15 | Call close on a live stream which has no file open. | Success with no native close and the stream remains initialized. |
| OF-G18 | Inject an outer mutex lock error during close. | Exact error and nested descriptor remains usable. |
| OF-G33 | Query safety on a live owner after enabling it. | Return true and publish success. The existing enable body only verifies the installed pointer. |
| OF-FU-03 | Successfully reopen onto a different new file. | Old descriptor is released, new descriptor installed, and subsequent bytes go only to the new owner. |
| OF-FU-04 | Write an empty C string to a live open stream. | Zero and success, no native write, and no content change. |

Use the same scoped release-then-report seam as the file owner cases. A naturally failing nested `ft_file::initialize()` on a valid fresh nested owner has no ordinary failure path. Keep OF-L05 held until an actual separately meaningful unwind path or a seam is justified.

Strengthen the existing live destroy test by asserting nested `_file` state at destroy, before its reinitialize call changes it (OF-L09). Retain separate native closure evidence through OF-L14.

**24 independent cases, 13 lifecycle and 11 ordinary, plus one existing-body correction.**
