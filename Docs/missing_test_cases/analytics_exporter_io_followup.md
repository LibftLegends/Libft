# Analytics exporter I/O and worker failure stages

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

The [native Analytics writer and exporter worker](../../Modules/Analytics/analytics.cpp) distinguish in-memory serialization, fwrite progress, explicit drain, thread creation and stream release. The [existing Analytics test bodies](../../Test/Test/test_analytics.cpp) cover successful worker drain/reuse, JSONL routing, periodic export and successful allocation-free trace output. The cases below specify the exact failure stages under the originally provisional AN-O2 proposals.

Use private native Windows regular files and narrow test-build seams at Analytics-owned stdio and worker-start boundaries. Record actual stream identity and requested byte counts. For short writes use real forward progress. To test close/flush status handling, perform real cleanup once and then report the synthetic error. Keep exported callbacks disabled for file-output cases and complete worker cleanup before resetting a fixture. Source and status evidence is checked before any cleanup hook could hide a leaked object.

| ID | Independent case | Exact outcome |
|---|---|---|
| AN-IO-01 | JSONL primary file write returns zero | Use a real primary JSONL file with automatic exporter start disabled. Publish one ordinary frame, then return zero from the first positive fwrite in explicit flush. Require FT_ERR_IO in flush and export status, and verify exact stream/size. |
| AN-IO-02 | CSV primary file short positive writes complete | Publish a valid frame to a private CSV file. Forward a bounded real prefix at each fwrite and verify remaining size and advancing offsets until the complete expected row bytes are produced. |
| AN-IO-03 | Primary frame file write fails after progress | Publish a valid frame; forward a short real prefix, then return zero for the next positive request. Require FT_ERR_IO, exact progress observation and no claim that buffered bytes were rolled back. |
| AN-IO-04 | World frame file write fails | Give the session both real output files. Publish a world frame and allow only the world stream's write to fail. Require FT_ERR_IO and no accidental primary-stream write for that frame. |
| AN-IO-05 | Primary trace record write fails | Publish one valid trace event with no trace callback. Deny only its file writer request. Require FT_ERR_IO and the recorded failure status after explicit drain. |
| AN-IO-06 | World trace record write fails | Use a valid world trace event and world output with no callback. Verify the world stream alone is reached and records the injected failure. |
| AN-IO-07 | Worker frame serialization allocation failure | Run the actual worker while its first serialization buffer growth for a valid frame is selected by a worker-local scoped allocator fault. Require consistent FT_ERR_NO_MEMORY in the exported error query. The worker currently replaces any failed flush status with FT_ERR_IO. |
| AN-IO-08 | Destroy primary flush failure | Complete normal drain, have the real primary stream flush followed by a reported synthetic failure, then close it once. Require FT_ERR_IO and complete session teardown. |
| AN-IO-09 | Destroy primary close failure | Permit the real primary flush and close, report a synthetic close failure, and require FT_ERR_IO and a destroyed reusable session. |
| AN-IO-10 | Destroy world flush failure | Use a world output and report failure only for its flush. Verify both logical outputs are closed and FT_ERR_IO returned. |
| AN-IO-11 | Destroy world close failure | Report failure only after successful real close of the world stream. Verify the primary stream and buffer are also released and exact status returned. |
| AN-IO-12 | Configured initialization exporter-start failure | Use both output streams and automatic start. Select a scoped synthetic std::thread construction failure after both streams open. Require FT_ERR_NO_MEMORY, D state, one close per stream and release of the buffer allocation. |
| AN-IO-13 | Explicit exporter start failure leaves reusable configuration | Initialize file-backed Analytics with automatic start disabled, then fail only explicit worker creation. Require FT_ERR_NO_MEMORY while the initialized session still owns valid streams and can retry and export. |
| AN-IO-14 | Exporter start with no configured file | Initialize an in-memory session. Require explicit start returns FT_ERR_INVALID_STATE and does not create a worker. |
| AN-IO-15 | Explicit exporter duplicate start | Initialize a real file-backed session without auto start, start once, then call again. Require FT_ERR_ALREADY_INITIALISED and a single worker available to drain normal records. |
| AN-IO-16 | Destroy preserves first failure while continuing cleanup | Disable automatic worker startup and queue a valid frame. During destroy's manual drain deny the selected serialization allocation, then also report an I/O failure after a real stream flush. Assert that both streams close and destroy returns the original FT_ERR_NO_MEMORY. |

The worker changes a failed drain status to FT_ERR_IO even if the underlying failure was an allocation error. On the non-worker path the public flush reports the original error. During destroy, native flush/close failures both map to FT_ERR_IO. For AN-IO-16 use an earlier non-I/O error such as a staged allocation denial, then assert real close still runs after the reported later failure. Count only the status and cleanup behavior that the chosen fixture can actually observe.

**Count.** 16 cases, including nine exporter startup, shutdown and stream ownership cases (AN-IO-08 through AN-IO-16) and seven ordinary serialization or I/O cases. Native execution and the narrow fault seams are pending.
