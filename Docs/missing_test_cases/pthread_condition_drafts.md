# PThread condition variable boundaries tests awaiting verification

24 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

A separate build of the condition implementation uses deterministic wait and notification returns, native mutex lock/unlock, and a counted optional state mutex. Wait probes inspect caller ownership before simulated wake and after return.

| Checklist | Registration |
| --- | --- |
| [PCV-01](pthread_condition_followup.md) | [test_pthread_condition_unused](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-02](pthread_condition_followup.md) | [test_pthread_condition_quiescent](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-03](pthread_condition_followup.md) | [test_pthread_condition_outer_allocation](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-04](pthread_condition_followup.md) | [test_pthread_condition_repeat_enable](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-05](pthread_condition_followup.md) | [test_pthread_condition_repeat_disable](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-06](pthread_condition_followup.md) | [test_pthread_condition_native_init](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-07](pthread_condition_followup.md) | [test_pthread_condition_negative_seconds](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-08](pthread_condition_followup.md) | [test_pthread_condition_negative_nanoseconds](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-09](pthread_condition_followup.md) | [test_pthread_condition_clock_error](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-10](pthread_condition_followup.md) | [test_pthread_condition_carry](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-11](pthread_condition_followup.md) | [test_pthread_condition_carry_overflow](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-12](pthread_condition_followup.md) | [test_pthread_condition_wait_lock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-13](pthread_condition_followup.md) | [test_pthread_condition_timed_lock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-14](pthread_condition_followup.md) | [test_pthread_condition_wait_error](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-15](pthread_condition_followup.md) | [test_pthread_condition_timed_error](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-16](pthread_condition_followup.md) | [test_pthread_condition_relock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-17](pthread_condition_followup.md) | [test_pthread_condition_timeout_relock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-18](pthread_condition_followup.md) | [test_pthread_condition_wait_unlock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-19](pthread_condition_followup.md) | [test_pthread_condition_timed_unlock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-20](pthread_condition_followup.md) | [test_pthread_condition_signal_lock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-21](pthread_condition_followup.md) | [test_pthread_condition_broadcast_lock](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-22](pthread_condition_followup.md) | [test_pthread_condition_signal_failure](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-23](pthread_condition_followup.md) | [test_pthread_condition_broadcast_failure](../../Test/Test/test_pthread_condition_script.cpp) |
| [PCV-24](pthread_condition_followup.md) | [test_pthread_condition_broadcast_unlock](../../Test/Test/test_pthread_condition_script.cpp) |
