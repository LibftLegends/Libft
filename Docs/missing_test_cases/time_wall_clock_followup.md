# Time wall-clock and legacy display follow-up

All [27 timer, FPS and wall clock cases](time_pacing_batch.md) passed on Windows and Linux.

This static review adds six ordinary cases for [wall seconds](../../Modules/Time/time_now.cpp), [local calendar conversion](../../Modules/Time/time_local.cpp), and [legacy formatting](../../Modules/Time/time_basic.cpp). The existing [wall millisecond tests](../../Test/Test/test_time_core.cpp) already exercise `time_now_ms` and `ft_time_ms` through the same clock hook. TIME-PRF-23/24 retain the two buffer-argument cases.

| ID | Independent fixture and required outcome |
|---|---|
| TWL-01 | Script the wall hook to return 123,456 milliseconds since epoch. Require `time_now()` to return 123 seconds, independently of the already covered millisecond result. |
| TWL-02 | Script an ordinary wall time and fixed calendar fields for 2024-02-29 at 12:34:56. Supply a caller buffer of exactly 20 bytes. Require the original pointer back, the exact 19-byte text and a final NUL. |
| TWL-03 | Use the same calendar fixture with a one-byte capacity. Require null, a NUL in that byte, and unchanged guard bytes beyond the declared capacity. The custom formatter has no capacity for any formatted characters. |
| TWL-04 | Script the seconds sentinel of minus one before local conversion. Require null, no localtime or formatting call, and unchanged caller buffer. |
| TWL-05 | Allow wall time acquisition but fail local calendar conversion. Require null and no formatted output publication. The current legacy formatter cannot tell that the void `time_local` call failed and may format its zero-filled calendar. |
| TWL-06 | Call `time_local` with a valid timestamp and an output containing distinct field sentinels. Fail the compatibility localtime call and require all nine fields and synchronization metadata unchanged. TIME-SYNC-01 owns the separate failure after the local conversion succeeds but the output lock fails. |

Use the existing test clock hook for wall time. Use a scoped compatibility localtime seam for the fixed calendar and explicit failure, and capture observations before restoring the fixture. The public legacy formatter can use an internal status-returning calendar conversion without changing the existing void API.
