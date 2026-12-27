# PThread thread start tests awaiting verification

5 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The test-build observer records payload identity at allocation and destruction. The native call intercept forwards successful launches to pthread_create.

| Checklist | Registration |
| --- | --- |
| [PTP-01](pthread_thread_primitives.md) | [test_pthread_start_null_output](../../Test/Test/test_pthread_start_probe.cpp) |
| [PTP-02](pthread_thread_primitives.md) | [test_pthread_start_allocation](../../Test/Test/test_pthread_start_probe.cpp) |
| [PTP-03](pthread_thread_primitives.md) | [test_pthread_start_refused](../../Test/Test/test_pthread_start_probe.cpp) |
| [PTP-04](pthread_thread_primitives.md) | [test_pthread_start_attributes](../../Test/Test/test_pthread_start_probe.cpp) |
| [PTP-05](pthread_thread_primitives.md) | [test_pthread_start_release](../../Test/Test/test_pthread_start_probe.cpp) |
