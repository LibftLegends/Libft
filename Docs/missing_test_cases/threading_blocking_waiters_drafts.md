# Threading blocking queue parked consumers tests awaiting verification

5 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

A consumer must publish its waiting count and release the mandatory mutex before the trigger. Reacquisition faults target only the waiter after a real condition wake with available data.

| Checklist | Registration |
| --- | --- |
| [BQ-06](blocking_queue.md) | [test_threading_bq_06](../../Test/Test/test_threading_blocking_waiters.cpp) |
| [BQ-23](blocking_queue.md) | [test_threading_bq_23](../../Test/Test/test_threading_blocking_waiters.cpp) |
| [TH-BQ-17](threading_blocking_queue_followup.md) | [test_threading_th_bq_17](../../Test/Test/test_threading_blocking_waiters.cpp) |
| [TH-BQ-18](threading_blocking_queue_followup.md) | [test_threading_th_bq_18](../../Test/Test/test_threading_blocking_waiters.cpp) |
| [TH-BQ-19](threading_blocking_queue_followup.md) | [test_threading_th_bq_19](../../Test/Test/test_threading_blocking_waiters.cpp) |
