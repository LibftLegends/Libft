# `ft_istream` method coverage follow-up

[CPP_class stream mutexes draft registrations](cpp_class_stream_mutexes_drafts.md) are awaiting compilation and execution. The original audit follows.

[CPP_class base input streams draft registrations](cpp_class_input_streams_drafts.md) are awaiting compilation and execution. The original audit follows.

Focused audit of [`ft_istream`](../../Modules/CPP_class/class_istream.hpp) and [`cpp_class_istream.cpp`](../../Modules/CPP_class/cpp_class_istream.cpp), comparing public-method behavior with direct `FT_TEST` assertions. Derived-class assertions count when they invoke inherited methods. Static review only; no source/tests/builds were changed or run.

The existing [base probe tests](../../Test/Test/test_cpp_class_istream_copy_move.cpp) directly cover successful initialized reads, read-lock failure preserving the prior count/validity, invalid null-buffer rejection, and successful recovery. The [fd stream tests](../../Test/Test/test_cpp_class_fd_istream_lifecycle.cpp) and [string stream tests](../../Test/Test/test_cpp_class_istringstream_lifecycle.cpp) also invoke inherited `read`, `gcount`, `is_valid`, error queries, lifecycle methods, and thread-safety methods with assertions. Existing base lifecycle state-pair and move cases are inventoried in [`cpp_stream_lifecycle_followup.md`](cpp_stream_lifecycle_followup.md) (CIS-01..14); do not recount those rows here.

| ID | Method branch not established by existing assertions | Exact direct fixture and assertions | Disposition |
|---|---|---|---|
| CIM-01 | `read()` rejects a count larger than `ssize_t::max()` before calling `do_read`. No current assertion exercises the out-of-range guard. | Extend/use the probe with a `do_read` call counter. Initialize it, pass a valid one-byte buffer and `static_cast<ft_size_t>(std::numeric_limits<ssize_t>::max()) + 1U`, then assert `read == -1`, `get_error() == FT_ERR_OUT_OF_RANGE`, `gcount() == 0`, `is_valid() == FT_FALSE`, and the counter is unchanged. | **MISSING; 1 case.** The count is rejected before the fixture can access the buffer. |
| CIM-02 | `read(nullptr, 0)` is accepted and reaches the zero-length success path. Existing coverage only checks `read(nullptr, 1)` rejection. | Initialize the probe and call `read(ft_nullptr, 0)`. Assert result `0`, `get_error() == FT_ERR_SUCCESS`, `gcount() == 0`, and `is_valid() == FT_TRUE`; optionally assert the probe observed one `do_read` call. | **MISSING; 1 case.** This is the distinct zero-count null-buffer branch. |
| CIM-03 | A short positive read at end of input leaves the stream valid and reports the actual byte count. Existing probe reads only prefixes that are fully available; no current test asserts a short positive read. | Initialize the probe with `"ab"`, call `read(buffer, 3)`, assert result `2`, bytes `a,b`, `gcount() == 2`, and `is_valid() == FT_TRUE`. | **MISSING; 1 case.** |
| CIM-04 | A `do_read` failure that leaves `_last_error` as success is converted by `read()` to `FT_ERR_IO`. Current derived failure assertions report explicit errors such as `FT_ERR_INVALID_HANDLE`, and the base probe never fails. | Add a probe mode whose `do_read` returns `-1` without setting an error. After initialization, call `read(&byte, 1)` and assert `-1`, `get_error() == FT_ERR_IO`, `gcount() == 0`, and `is_valid() == FT_FALSE`. | **MISSING; 1 case.** Keep separate from a derived implementation that sets a specific error, since that exercises error preservation rather than the fallback branch. |
| CIM-05 | `gcount()` lock-failure return/error behavior. Existing read-lock failure coverage restores the lock override before querying `gcount()`, so it does not exercise this branch. | Initialize the base probe with a mutex and perform a successful one-byte read. Set `pt_recursive_mutex_lock_override_error_code` to `FT_ERR_SYS_MUTEX_LOCK_FAILED`, call `gcount()`, restore the override immediately, then assert result `0` and `get_error() == FT_ERR_INVALID_STATE`. Assert `is_valid() == FT_TRUE` after restoring the override to show the failed query did not mutate stream validity. | **MISSING; 1 case.** |
| CIM-06 | `is_valid()` lock-failure return/error behavior. No current assertion invokes this accessor while its mutex lock fails. | Initialize the probe with a mutex, set the recursive lock override to `FT_ERR_SYS_MUTEX_LOCK_FAILED`, call `is_valid()`, restore the override immediately, then assert result `FT_FALSE` and `get_error() == FT_ERR_INVALID_STATE`. After restoring the override assert `gcount() == 0` (or establish a nonzero count first and assert it remains unchanged). | **MISSING; 1 case.** |

## Base mutex lifecycle

Call these methods explicitly through an `ft_istream&` probe. The fd stream has a separate shadow mutex and methods, so its counts do not duplicate this slice.

| ID | Single operation | Required observation |
|---|---|---|
| CIM-L01 | Reject the outer recursive mutex allocation during enable. | No memory and same stored code, one wrapper allocation attempt, null published mutex and intact read count/state. |
| CIM-L02 | Allow wrapper allocation, then fail native backing allocation with `pt_recursive_mutex_fail_native_allocation_for_test`. | Hook consumed, wrapper released before controller teardown, initialized stream usable and retryable. |
| CIM-L03 | Enable a second time on the same live probe. | Success with same mutex and no new allocation. |
| CIM-L04 | Disable with initialized probe and no mutex. | Success and no release, with stream state and payload retained. |
| CIM-L05 | Disable a live probe's enabled mutex through a scoped teardown seam that releases it then reports an error. | Preserve base read count and validity, clear the mutex, and return and store exact error. |

## Holds and duplicate coverage

- The direct read lock failure is already covered by `test_cpp_class_istream_read_preserves_state_when_lock_fails`; it is not counted again.
- The `read(nullptr, positive_count)` invalid-argument path is already asserted in that same test; it is not counted again.
- Normal inherited accessors and read paths are exercised through `ft_fd_istream` and `ft_istringstream`; those assertions do not cover the six distinct branches above.
- Base lifecycle/move state-pair rows and two existing abort-fixture repairs are held in `cpp_stream_lifecycle_followup.md`; the six ordinary rows add zero duplicate registrations or fixture repairs.
**11 new cases** (six ordinary, five lifecycle). Source and exact fixture review only.
