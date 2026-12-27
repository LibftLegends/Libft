# Threading waiter handoff and barrier tests awaiting verification

34 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Isolated waiters acknowledge the wait under the owner mutex. Replacement tests pause after waking and release the mutex until reinitialization finishes. A child watchdog bounds deadlocks. CL-S01 and TQ-S01 retain the original registered tests with an acknowledged wait instead of a fixed delay.

| Checklist | Registration |
| --- | --- |
| [CL-L14](threading_once_latch_queue.md) | [test_threading_cl_l14](../../Test/Test/test_threading_handoff.cpp) |
| [CL-L15](threading_once_latch_queue.md) | [test_threading_cl_l15](../../Test/Test/test_threading_handoff.cpp) |
| [CL-L16](threading_once_latch_queue.md) | [test_threading_cl_l16](../../Test/Test/test_threading_handoff.cpp) |
| [CL-L17](threading_once_latch_queue.md) | [test_threading_cl_l17](../../Test/Test/test_threading_handoff.cpp) |
| [CL-O06](threading_once_latch_queue.md) | [test_threading_cl_o06](../../Test/Test/test_threading_handoff.cpp) |
| [CL-O07](threading_once_latch_queue.md) | [test_threading_cl_o07](../../Test/Test/test_threading_handoff.cpp) |
| [ON-O07](threading_once_latch_queue.md) | [test_threading_on_o07](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-01](thread_owner_barrier_cancel.md) | [test_threading_tcb_01](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-02](thread_owner_barrier_cancel.md) | [test_threading_tcb_02](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-03](thread_owner_barrier_cancel.md) | [test_threading_tcb_03](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-04](thread_owner_barrier_cancel.md) | [test_threading_tcb_04](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-05](thread_owner_barrier_cancel.md) | [test_threading_tcb_05](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-06](thread_owner_barrier_cancel.md) | [test_threading_tcb_06](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-07](thread_owner_barrier_cancel.md) | [test_threading_tcb_07](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-08](thread_owner_barrier_cancel.md) | [test_threading_tcb_08](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-09](thread_owner_barrier_cancel.md) | [test_threading_tcb_09](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-10](thread_owner_barrier_cancel.md) | [test_threading_tcb_10](../../Test/Test/test_threading_handoff.cpp) |
| [TCB-11](thread_owner_barrier_cancel.md) | [test_threading_tcb_11](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-03](threading_concurrency_contract_followup.md) | [test_threading_concurrency_03](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-04](threading_concurrency_contract_followup.md) | [test_threading_concurrency_04](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-05](threading_concurrency_contract_followup.md) | [test_threading_concurrency_05](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-06](threading_concurrency_contract_followup.md) | [test_threading_concurrency_06](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-07](threading_concurrency_contract_followup.md) | [test_threading_concurrency_07](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-08](threading_concurrency_contract_followup.md) | [test_threading_concurrency_08](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-09](threading_concurrency_contract_followup.md) | [test_threading_concurrency_09](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-10](threading_concurrency_contract_followup.md) | [test_threading_concurrency_10](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-18](threading_concurrency_contract_followup.md) | [test_threading_concurrency_18](../../Test/Test/test_threading_handoff.cpp) |
| [TH-CU-19](threading_concurrency_contract_followup.md) | [test_threading_concurrency_19](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-L18](threading_once_latch_queue.md) | [test_threading_tq_l18](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-L19](threading_once_latch_queue.md) | [test_threading_tq_l19](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-L20](threading_once_latch_queue.md) | [test_threading_tq_l20](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-O07](threading_once_latch_queue.md) | [test_threading_tq_o07](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-O08](threading_once_latch_queue.md) | [test_threading_tq_o08](../../Test/Test/test_threading_handoff.cpp) |
| [TQ-O09](threading_once_latch_queue.md) | [test_threading_tq_o09](../../Test/Test/test_threading_handoff.cpp) |
