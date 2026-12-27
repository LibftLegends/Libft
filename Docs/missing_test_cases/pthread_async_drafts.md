# PThread async submission tests awaiting verification

3 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The captured launch runs the real trampoline synchronously or returns a create error. The destroyed promise probe cannot pass from a later worker abort.

| Checklist | Registration |
| --- | --- |
| [PTH-ARG-09D](pthread_argument_lifecycle_followup.md) | [test_pthread_async_destroyed_promise](../../Test/Test/test_pthread_async_submission.cpp) |
| [PTU-23](pthread_workspace_and_utilities.md) | [test_pthread_async_create_error](../../Test/Test/test_pthread_async_submission.cpp) |
| [PTU-24](pthread_workspace_and_utilities.md) | [test_pthread_async_release_after_publish](../../Test/Test/test_pthread_async_submission.cpp) |
