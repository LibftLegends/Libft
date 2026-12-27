# Logger remote sink setup and dispatch cases

[Logger remote sinks draft registrations](logger_remote_drafts.md) are awaiting compilation and execution. The original audit follows.

The [remote sink source](../../Modules/Logger/logger_network.cpp) distinguishes wrapper allocation, host storage, mutex setup, native adapter calls and callback registration. The [registered network tests](../../Test/Test/test_logger_network.cpp) already cover successful UDP, partial writes and several send results. The [worker cases](logger_workers_followup.md) own health timing and queue transitions.

Use narrow test-build stand-ins at the Logger adapter boundary and ordinary local fixture objects. Tests need no remote host or live connect attempt. Observe acquisition and close with the same fixture socket handle. For allocator denial, count the exact request and release before cleanup. For native-mutex initialization, arm the plain mutex native allocation override only after other required fixture setup.

| ID | Independent case | Exact outcome |
|---|---|---|
| LOG-REM-01 | Null host at the object API | Use an initialized logger and a null hostname. Require FT_ERR_INVALID_ARGUMENT and no socket acquisition. |
| LOG-REM-02 | Remote sink object allocation failure | Use an ordinary fixture loopback address and deny the exact network sink wrapper allocation before any socket adapter call. |
| LOG-REM-03 | Remote host capture allocation failure | Permit the wrapper and deny the host string growth. Require FT_ERR_NO_MEMORY and release without socket acquisition. |
| LOG-REM-04 | Remote sink outer mutex allocation failure | Permit wrapper and copied address, then deny only the plain mutex wrapper. Require complete staged release and no socket call. |
| LOG-REM-05 | Remote sink native mutex allocation failure | Permit the plain mutex wrapper and force its native allocation failure. Require the exact error and complete staged cleanup. |
| LOG-REM-06 | Remote socket create failure | Use a test-build socket stand-in that returns failure on the one configured call, after host and mutex setup. Require FT_ERR_SOCKET_CREATION_FAILED, no connect or close of an invalid descriptor, and complete staged release. |
| LOG-REM-07 | Remote connect failure | Have the local adapter fixture supply a valid test-owned socket and refuse the connect operation. Require FT_ERR_SOCKET_CONNECT_FAILED, exactly one close and no registry publication. |
| LOG-REM-08 | Remote registry allocation failure | Have a scoped adapter fixture complete inert setup, then deny only the registration object allocation. Require rollback of socket, host, mutex and sink ownership. |
| LOG-REM-09 | Remote writer null message | Provide a live local fixture sink and null text. Require FT_ERR_INVALID_ARGUMENT before locking or sending. |
| LOG-REM-10 | Remote writer null sink data | Pass normal text and null sink data. Require FT_ERR_INVALID_ARGUMENT and no send. |
| LOG-REM-11 | Remote writer lock failure | Inject only its enabled plain mutex lock error. Require FT_ERR_INTERNAL, no send, and retained socket state. |
| LOG-REM-12 | Remote writer empty text | Use a fixture with a callable local send observer and an empty log string. Require success and zero send attempts. |

**Count.** 12 cases, including seven staged ownership failures and five ordinary callback or argument outcomes. Runtime verification is pending.
