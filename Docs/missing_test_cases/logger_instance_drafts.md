# Logger instance locks tests awaiting verification

33 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

A private copy of the instance implementation uses real recursive locks. Test substitutes observe file, syslog, remote, queue and worker calls. Registration, close and teardown failures target the owner boundary.

| Checklist | Registration |
| --- | --- |
| [LOG-IL-01](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_level](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-02](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_file](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-03](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_rotation](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-04](logger_instance_lock_followup.md) | [test_logger_instance_lock_get_rotation](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-05](logger_instance_lock_followup.md) | [test_logger_instance_lock_add_sink](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-06](logger_instance_lock_followup.md) | [test_logger_instance_lock_remove_sink](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-07](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_color](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-08](logger_instance_lock_followup.md) | [test_logger_instance_lock_get_color](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-09](logger_instance_lock_followup.md) | [test_logger_instance_lock_close](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-10](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_syslog](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-11](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_remote_sink](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-12](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_async_queue_limit](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-13](logger_instance_lock_followup.md) | [test_logger_instance_lock_get_async_queue_limit](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-14](logger_instance_lock_followup.md) | [test_logger_instance_lock_get_async_metrics](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-15](logger_instance_lock_followup.md) | [test_logger_instance_lock_reset_async_metrics](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-16](logger_instance_lock_followup.md) | [test_logger_instance_lock_enable_remote_health](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-17](logger_instance_lock_followup.md) | [test_logger_instance_lock_set_remote_health_interval](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-18](logger_instance_lock_followup.md) | [test_logger_instance_lock_probe_remote_health](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-19](logger_instance_lock_followup.md) | [test_logger_instance_lock_get_remote_health](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-20](logger_instance_lock_followup.md) | [test_logger_instance_lock_push_context](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-21](logger_instance_lock_followup.md) | [test_logger_instance_lock_pop_context](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-22](logger_instance_lock_followup.md) | [test_logger_instance_lock_debug](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-23](logger_instance_lock_followup.md) | [test_logger_instance_lock_info](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-24](logger_instance_lock_followup.md) | [test_logger_instance_lock_warn](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-25](logger_instance_lock_followup.md) | [test_logger_instance_lock_error](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-26](logger_instance_lock_followup.md) | [test_logger_instance_lock_structured](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-27](logger_instance_lock_followup.md) | [test_logger_instance_lock_structured_debug](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-28](logger_instance_lock_followup.md) | [test_logger_instance_lock_structured_info](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-29](logger_instance_lock_followup.md) | [test_logger_instance_lock_structured_warn](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-IL-30](logger_instance_lock_followup.md) | [test_logger_instance_lock_structured_error](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-OR-01](logger_instance_lock_followup.md) | [test_logger_instance_reject_registration](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-OR-02](logger_instance_lock_followup.md) | [test_logger_instance_teardown_error](../../Test/Test/test_logger_instance_lock.cpp) |
| [LOG-OR-03](logger_instance_lock_followup.md) | [test_logger_instance_reject_close](../../Test/Test/test_logger_instance_lock.cpp) |
