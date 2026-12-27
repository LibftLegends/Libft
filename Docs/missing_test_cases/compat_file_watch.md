# Compatebility native file-watch failures

[Native results and pending BSD verification](compat_file_watch_batch.md) are recorded separately from this audit.

This review adds **20 ordinary MISSING cases** and no historical MISSING retirements. The [native watch backend](../../Modules/Compatebility/Compatebility_file_watch.cpp) was matched to the [public owner](../../Modules/File/file_watch.cpp), the [owner audit](file_watch_owner.md), and the [existing file-watch bodies](../../Test/Test/test_file_watch.cpp). The public event test covers delivery, callback-driven stop, and restart using a live directory. It does not assert which native resource was acquired or released at a failed call.

Drive the internal adapters with narrow native-call shims around fixture-owned resources. Record resource identity and acquisition, release, cancellation, and wait order. For startup failures, assert that the designated call was reached and later startup calls were skipped. For wait failures, seed the event output and assert it remains untouched. Follow the header's ownership rule by ending the waiter before releasing native resources. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Windows directory and overlapped I/O

| ID | Test and assertion |
|---|---|
| CFW-01 | Acquire a directory handle, then fail creation of the stop event. Assert the native error is mapped and only the acquired directory is closed. |
| CFW-02 | Acquire the directory and stop event, then fail creation of the read event. Assert both owned handles close once and no read is attempted. |
| CFW-03 | Acquire all three handles, then fail the initial `ReadDirectoryChangesW` with a terminal error. Assert mapped failure, all handles released, and no cancellation of a read that never became pending. |
| CFW-04 | Return `ERROR_IO_PENDING` from the initial read and confirm startup succeeds. Use the same operation identity for the later completion. |
| CFW-05 | Leave a read pending, request stop, and return the stop event from the native wait. Assert no event is delivered and the pending operation is canceled and drained before its handles close. |
| CFW-06 | Return a native wait failure while a read is pending. Assert no event is delivered and the operation is canceled and drained once. |
| CFW-07 | Signal the read event but fail completion retrieval. Assert no event is delivered, then stop and verify the completed check did not leave a pending flag that triggers duplicate cancellation. |
| CFW-08 | Report successful completion with zero transferred bytes, then supply one complete ordinary event on the replacement read. Assert the empty completion produces no event and a fresh read is issued. |
| CFW-09 | Deliver one ordinary event, then fail issuing the replacement read after its buffer is consumed. Assert failure returns without a second event or a wait on an unarmed operation. |

## Linux inotify and stop descriptor

| ID | Test and assertion |
|---|---|
| CFW-10 | Acquire the inotify descriptor, then fail creating the stop descriptor. Assert the original error survives cleanup and the inotify descriptor closes once. |
| CFW-11 | Acquire both Linux descriptors, then fail watch registration. Assert the exact mapped error and one close for each acquired descriptor. |
| CFW-12 | Interrupt native poll before supplying a complete ordinary notification. Assert a retry and one event from the following poll/read. |
| CFW-13 | Report ready, then make the nonblocking read return `EAGAIN`. Follow with a usable notification. Assert the adapter returns to poll and delivers only the later notification. |
| CFW-14 | Report ready, then make the read fail with a terminal error. Assert no event is delivered and the owner can release both descriptors after the waiter exits. |
| CFW-15 | Make both poll interests ready. Assert stop wins without a notification read. |
| CFW-16 | Interrupt the first stop wake write. Assert the retry uses the same descriptor and wake value. |

## macOS and FreeBSD kqueue

| ID | Test and assertion |
|---|---|
| CFW-17 | Acquire the watched path descriptor, then fail kqueue creation. Assert mapped failure and close of only the acquired path descriptor. |
| CFW-18 | Acquire both descriptors and fail the event registration call. Assert the watched path descriptor and queue are released once. |
| CFW-19 | Interrupt the blocking kqueue wait before returning an ordinary vnode event. Assert the wait retries and delivers only the later event. |
| CFW-20 | Return the stop user event. Assert no file event is delivered and the waiting call can finish before descriptor release. |

These are platform-adapter cases. COMP-G02a points to the specific partial-startup acquisitions above. COMP-G02b, RES-06, and WATCH-OWN-P05 also refer to the public worker and registration lifetime after a native read failure. The public worker currently leaves native handles to the outer stop or restart path. The wait interface reports the same false result for a requested stop and a terminal read failure. Set the expected public cleanup and error-reporting contract before assigning those broader cases to a test.

Review defensive event-record bounds checks on the two buffered backends. Both rely on native record metadata when stepping through results. No malformed event buffer is needed to exercise the cleanup cases listed here.
