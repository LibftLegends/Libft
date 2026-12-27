# PThread atomic and current thread utilities tests awaiting verification

13 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Atomic wrappers and the current ID use live calls. Sleep and yield use the implementation compiled with scripted native calls and a fixed monotonic time.

| Checklist | Registration |
| --- | --- |
| [PTU-10](pthread_workspace_and_utilities.md) | [test_pthread_atomic_load](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-11](pthread_workspace_and_utilities.md) | [test_pthread_atomic_store](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-12](pthread_workspace_and_utilities.md) | [test_pthread_atomic_fetch_add](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-13](pthread_workspace_and_utilities.md) | [test_pthread_atomic_exchange_match](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-14](pthread_workspace_and_utilities.md) | [test_pthread_atomic_exchange_miss](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-15](pthread_workspace_and_utilities.md) | [test_pthread_current_thread_id](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-16](pthread_workspace_and_utilities.md) | [test_pthread_sleep_negative](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-17](pthread_workspace_and_utilities.md) | [test_pthread_sleep_zero](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-18](pthread_workspace_and_utilities.md) | [test_pthread_sleep_positive](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-19](pthread_workspace_and_utilities.md) | [test_pthread_sleep_split](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-20](pthread_workspace_and_utilities.md) | [test_pthread_sleep_now](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-21](pthread_workspace_and_utilities.md) | [test_pthread_sleep_future](../../Test/Test/test_pthread_utility_boundaries.cpp) |
| [PTU-22](pthread_workspace_and_utilities.md) | [test_pthread_yield_once](../../Test/Test/test_pthread_utility_boundaries.cpp) |
