# Logger workers tests awaiting verification

9 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Two queue allocation tests use fresh child processes. Scheduled health tests use only an in-process send callback.

| Checklist | Registration |
| --- | --- |
| [LOG-W01](logger_workers_followup.md) | [test_logger_queue_trim_pending](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W02](logger_workers_followup.md) | [test_logger_queue_reset_pending](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W03](logger_workers_followup.md) | [test_logger_health_external_stop_drains](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W04](logger_workers_followup.md) | [test_logger_health_callback_stop_restart](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W05](logger_workers_followup.md) | [test_logger_queue_wrapper_failure](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W06](logger_workers_followup.md) | [test_logger_queue_first_node_failure](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W07](logger_workers_followup.md) | [test_logger_queue_create_retry](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W08](logger_workers_followup.md) | [test_logger_queue_metrics_read_lock_failure](../../Test/Test/test_logger_worker_cases.cpp) |
| [LOG-W09](logger_workers_followup.md) | [test_logger_queue_error_stops_one_message](../../Test/Test/test_logger_worker_cases.cpp) |
