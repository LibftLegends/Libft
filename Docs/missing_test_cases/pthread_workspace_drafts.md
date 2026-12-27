# PThread workspace lifetime tests awaiting verification

9 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

A distinct template instantiation per key isolates first use. Native TLS is exercised on fresh workers with scripted once, allocation, key and association errors.

| Checklist | Registration |
| --- | --- |
| [PTU-01](pthread_workspace_and_utilities.md) | [test_pthread_workspace_before_creation](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-02](pthread_workspace_and_utilities.md) | [test_pthread_workspace_first_query](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-03](pthread_workspace_and_utilities.md) | [test_pthread_workspace_reuse](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-04](pthread_workspace_and_utilities.md) | [test_pthread_workspace_isolation](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-05](pthread_workspace_and_utilities.md) | [test_pthread_workspace_exit_release](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-06](pthread_workspace_and_utilities.md) | [test_pthread_workspace_once_fault](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-07](pthread_workspace_and_utilities.md) | [test_pthread_workspace_key_fault](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-08](pthread_workspace_and_utilities.md) | [test_pthread_workspace_allocation_retry](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
| [PTU-09](pthread_workspace_and_utilities.md) | [test_pthread_workspace_association_retry](../../Test/Test/test_pthread_workspace_boundaries.cpp) |
