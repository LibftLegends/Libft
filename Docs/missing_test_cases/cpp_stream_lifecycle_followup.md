# String buffer and base input stream lifecycle cases

[CPP_class base input streams draft registrations](cpp_class_input_streams_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class string buffers draft registrations](cpp_class_string_buffers_drafts.md) are awaiting compilation and execution. The original audit follows.

**Implementation update (2026-12-10):** New individual istringstream lifecycle/diagnostic registrations are in [`test_cpp_class_istringstream_lifecycle.cpp`](../../Test/Test/test_cpp_class_istringstream_lifecycle.cpp) and passed the native Windows full suite (**7,918/7,918**). Remaining stream cases listed below are still open; see the [implementation batch log](lifecycle_implementation_batch_2026-12.md).

This audit reconciles CPP-L13 and CPP-L14. Use U for default constructed, I for initialized, and D for successfully destroyed. Construct receivers and arguments before the abort callback so Windows signal recovery does not skip destructors. Each row specifies one registration. Record the operation status before reading fields or invoking queries that can reset a class diagnostic.

## `ft_stringbuf`

[The direct move test](../../Test/Test/test_cpp_class_stringbuf_copy_move.cpp) calls explicit `move` into an initialized destination, then asserts the transferred cursor, mutex and remaining data. The [istringstream suite](../../Test/Test/test_cpp_class_istringstream_lifecycle.cpp) additionally establishes default and destroyed destination transfers, reinitialization after destroy, failure while initially allocating string storage from a U receiver, and failure at the outer buffer mutex from a U receiver. Those exact paths are already exercised through the wrapper. The matrix below targets distinct entry states or stages in [the string buffer implementation](../../Modules/CPP_class/cpp_class_stringbuf.cpp).

| ID | Independent fixture and expected outcome |
|---|---|
| CSB-01 | Call `destroy()` on D. Expect success, state D, zero position and no mutex. |
| CSB-02 | Call `initialize(source)` on I with an initialized source string. Expect the duplicate-init abort before storage initialization. |
| CSB-03 | Move I into itself after reading a prefix. Expect success and unchanged state, position, storage and mutex. |
| CSB-04 | Move D into itself. Expect success and unchanged reset state. |
| CSB-05 | Move a distinct D source into U. Both end D, destination position zero, no acquired resources. |
| CSB-06 | Move D into I. Give the initialized destination its own content and mutex first. Expect both D and destination's old string storage and mutex released. |
| CSB-07 | Move D into a distinct D receiver. Expect both remain D and empty. |
| CSB-08 | Move a distinct U source into U. Expect the source-state abort. |
| CSB-09 | Move U into I. Use valid distinct objects, expect the source-state abort, and verify in the same-process Windows fixture that destination content and position remain unchanged. The source guard precedes receiver teardown. |
| CSB-10 | Move U into D. Expect the source-state abort from this destination state. |
| CSB-11 | Use I source and U destination, with thread safety enabled only on the source's nested `ft_string` storage. Inject a recursive lock error. The source buffer mutex is null and its lock helper returns success. The error reaches the string move's lock, so the buffer returns that exact error, preserves source content and cursor, leaves destination D with its partial storage destroyed, and permits retry after restoring the override. |
| CSB-12 | Use I source with the outer buffer mutex enabled and I destination with different content. Inject the outer source lock error. Expect exact error after destination teardown, preserved source, and D destination with its old resources released. Retry after removing the override. |
| CSB-13 | Invoke `initialize(source_string)` on D and reject the first CMA backend allocation. The destination storage starts empty and the nonempty copied input grows it through `cma_realloc(nullptr, size)`, which calls the controller's allocate callback. Assert the exact `FT_ERR_NO_MEMORY`, state D, unchanged source, one ordinary allocation attempt, and no new live slots before controller cleanup. Retry normally. |

Track CSB-11 and CSB-12 as two failure sites. A failure from the outer lock cannot demonstrate cleanup after the nested lock failure. Use the existing recursive lock override and reset it before checks or cleanup. For resource release assertions, compare controlled live slots while the controller is still active.

The existing uninitialized self-move registration and the existing paired diagnostic query registration both construct nontrivial local receivers inside their abort callbacks. Move the receivers outside the callback or use an isolated child. Count two existing-registration repairs. The grouped inactive-method test is already tracked as SB-IO12 and adds no further repair count here.

## `ft_istream`

Use the [existing probe type](../../Test/Test/test_cpp_class_istream_copy_move.cpp) and call the base public methods explicitly through `ft_istream&`. The probe's own `move` bypasses base self-move. The [descriptor stream wrapper](../../Modules/CPP_class/cpp_class_fd_istream.cpp) sets its base destination D before calling base move, and the [descriptor tests](../../Test/Test/test_cpp_class_fd_istream_lifecycle.cpp) assert the resulting base state or mutex for those cases. The matrix therefore leaves transfers from D into D and I into D to that existing evidence. I into U is already asserted by `test_cpp_class_istream_move_constructor_preserves_read_state` through the probe's delegation. For direct base cases, assert base counters, validity, state and mutex; moving the probe's own payload is outside the base operation.

| ID | Independent fixture and expected outcome |
|---|---|
| CIS-01 | Call base `destroy()` on U. Expect success, U preserved, and no resources. |
| CIS-02 | Call base `destroy()` again on D. Expect success and the same reset state. |
| CIS-03 | Initialize a D probe through the base API after finishing a prior read and destroy. Expect I, zero base `gcount()` before any new read, default validity and no mutex. |
| CIS-04 | Call base `initialize()` twice. Verify first initialization succeeds, then the second call aborts before changing stream state. |
| CIS-05 | Call base `move(self)` on I after reading a prefix and attaching a mutex. Expect the original state, count and mutex. |
| CIS-06 | Call base `move(self)` on D. Expect success, D, and unchanged reset fields. |
| CIS-07 | Move a distinct D source into base U. Both end D with reset count and empty mutex. The fd wrapper's base destination starts D, so its body does not reach this state pair. |
| CIS-08 | Move D into base I with an existing mutex and a nonzero read count. Expect D, reset count and release of its original mutex. |
| CIS-09 | Move base I into base I with distinct mutexes and read counts. Expect source D with no mutex and destination I with transferred source count, validity and mutex. |
| CIS-10 | Move a distinct U source into base U. Expect abort before ownership work. |
| CIS-11 | Move U into base I. Expect the source guard to abort before replacing the prepared initialized receiver. |
| CIS-12 | Move U into base D. Expect the source guard to abort on this separate state pair. |
| CIS-13 | Call base `move(self)` on U. Expect the source guard to abort before the self check. |
| CIS-14 | Inject a recursive lock failure with I source holding a mutex and I destination with a separate nonzero count. [Base move](../../Modules/CPP_class/cpp_class_istream.cpp) destroys the receiver before acquiring the source mutex. Assert the exact lock error, destination D and emptied, source still initialized with its original count and mutex, and successful retry with the override removed. |

The result is **27 lifecycle test specifications** replacing **two grouped entries**, for **+25 net**. The two existing abort fixture repairs are separate. No runtime tests or builds were performed.
