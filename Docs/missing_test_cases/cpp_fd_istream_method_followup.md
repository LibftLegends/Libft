# `ft_fd_istream` method follow-up: thread-safety idempotence

[CPP_class stream mutexes draft registrations](cpp_class_stream_mutexes_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class descriptor input streams draft registrations](cpp_class_fd_input_drafts.md) are awaiting compilation and execution. The original audit follows.

Scope: method branch audit of `Libft/Modules/CPP_class/cpp_class_fd_istream.cpp` and `class_fd_istream.hpp`, checked against direct `FT_TEST` assertions in `Libft/Test/Test/test_cpp_class_fd_istream_lifecycle.cpp`. The existing [fd istream lifecycle ledger](cpp_fd_istream_lifecycle.md) is authoritative for lifecycle, descriptor, move, and read cases; this addendum records only additional uncovered method outcomes. No source, tests, or builds were changed or run.

## Countable cases

| Subset | COVERED | MISSING | HELD | Total |
|---|---:|---:|---:|---:|
| Descriptor mutex ownership | 0 | 5 | 0 | 5 |

| ID | Method outcome | Status and exact fixture |
|---|---|---|
| FDI-MTH01 | Calling `enable_thread_safety()` twice succeeds and retains the original mutex pointer (does not replace/leak it). | **MISSING** — existing `test_cpp_class_fd_istream_thread_safety_toggle_is_explicit` calls enable only once. Initialize one stream; call enable, capture `_mutex`; call enable again; assert both success, pointer identity, and `is_thread_safe() == FT_TRUE`; destroy. No failure injection is needed. |
| FDI-MTH02 | Calling `disable_thread_safety()` twice succeeds and leaves the mutex null. | **MISSING** — existing toggle test disables once, then `destroy()` internally calls disable again, but does not directly assert the public second call's return. Initialize, enable, disable, then directly call disable again; assert both success and null mutex / false `is_thread_safe()`; destroy. |

| FDI-MTH03 | Enable and fail the outer descriptor mutex allocation. Require one ordinary wrapper attempt, no publication and unchanged caller descriptor. Verify exact returned error and inherited diagnostic after repair. |
| FDI-MTH04 | Allow outer descriptor-mutex allocation and fail native backing setup using the recursive-mutex native-allocation flag. Require flag consumed, wrapper released before controller cleanup, unchanged descriptor and successful retry. |
| FDI-MTH05 | Disable the descriptor mutex through a scoped seam that releases it then reports an error. Return and record exact error, clear only the descriptor mutex and preserve the borrowed descriptor and base stream's state. |

## Duplicates and holds

- Descriptor setter/getter lock failure outcomes already appear as FDI-D05 and FDI-D06 in `cpp_fd_istream_lifecycle.md`; they are not duplicated here.
- Uninitialized/destroyed lifecycle guards, initialize/destroy transitions, explicit move branches, and read errors are accounted in the existing lifecycle ledger. Tests with “copy constructor” or “move constructor” in their names call explicit `move`; the constructors are deleted.
The fd mutex methods currently bypass `ft_istream::set_error`, so the diagnostic assertions for the injection cases require that contract correction. FDI-M10 still needs a later recursive acquisition seam and is outside this count.

**Five lifecycle cases.**
