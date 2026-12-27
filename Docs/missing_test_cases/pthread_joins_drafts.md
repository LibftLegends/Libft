# PThread join and detach tests awaiting verification

13 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Three cases are Linux-only and six Windows-only. Held workers use native join after restoring the wrapper boundary. Scripted joins never operate on the running test thread.

| Checklist | Registration |
| --- | --- |
| [PTP-06](pthread_thread_primitives.md) | [test_pthread_join_zero_id](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-07](pthread_thread_primitives.md) | [test_pthread_join_negative](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-08](pthread_thread_primitives.md) | [test_pthread_join_native_error](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-09](pthread_thread_primitives.md) | [test_pthread_join_clock_error](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-10](pthread_thread_primitives.md) | [test_pthread_join_clock_overflow](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-11](pthread_thread_primitives.md) | [test_pthread_join_carry](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-12](pthread_thread_primitives.md) | [test_pthread_join_immediate](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-13](pthread_thread_primitives.md) | [test_pthread_join_terminal](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-14](pthread_thread_primitives.md) | [test_pthread_join_poll](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-15](pthread_thread_primitives.md) | [test_pthread_join_missing_handle](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-16](pthread_thread_primitives.md) | [test_pthread_join_wait_error](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-17](pthread_thread_primitives.md) | [test_pthread_join_retry_error](../../Test/Test/test_pthread_join_scripts.cpp) |
| [PTP-18](pthread_thread_primitives.md) | [test_pthread_join_detach_error](../../Test/Test/test_pthread_join_scripts.cpp) |
