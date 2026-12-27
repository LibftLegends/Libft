# Storage worker transitions tests awaiting verification

14 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

W22 now waits on the test-only latch observation. Test-build hooks inject create, control-block allocation, wake and join failures. No worker test has been executed.

| Checklist | Registration |
| --- | --- |
| [STO-W08](storage_worker_followup.md) | [test_storage_worker_interval_zero](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W09](storage_worker_followup.md) | [test_storage_worker_interval_negative](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W10](storage_worker_followup.md) | [test_storage_worker_clamp](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W11](storage_worker_followup.md) | [test_storage_worker_interval_update](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W12](storage_worker_followup.md) | [test_storage_worker_start_lock](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W13](storage_worker_followup.md) | [test_storage_worker_wake_failure](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W14](storage_worker_followup.md) | [test_storage_worker_create_failure](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W15](storage_worker_followup.md) | [test_storage_worker_control_failure](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W16](storage_worker_followup.md) | [test_storage_worker_stop_retry](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W17](storage_worker_followup.md) | [test_storage_worker_disable_join](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W18](storage_worker_followup.md) | [test_storage_worker_destroy_join_failure](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W19](storage_worker_followup.md) | [test_storage_worker_destroy_waiting](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W20](storage_worker_followup.md) | [test_storage_worker_move_waiting](../../Test/Test/test_storage_worker_transitions.cpp) |
| [STO-W21](storage_worker_followup.md) | [test_storage_worker_move_retry](../../Test/Test/test_storage_worker_transitions.cpp) |
