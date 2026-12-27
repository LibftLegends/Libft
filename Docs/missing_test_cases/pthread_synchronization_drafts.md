# PThread synchronization outcomes tests awaiting verification

12 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The notifier acquires the shared caller mutex after each waiter has entered its wait path. All waits are bounded. The busy disable case leaves retention policy open.

| Checklist | Registration |
| --- | --- |
| [PS-C02](pthread_synchronization.md) | [test_pthread_wake_relative](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-C04](pthread_synchronization.md) | [test_pthread_wake_broadcast](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-C08](pthread_synchronization.md) | [test_pthread_wake_absolute](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-C10](pthread_synchronization.md) | [test_pthread_nested_mutex_failure](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-C11](pthread_synchronization.md) | [test_pthread_busy_disable](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-M01](pthread_synchronization.md) | [test_pthread_plain_acquired](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-M02c](pthread_synchronization.md) | [test_pthread_plain_after_release](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-M05a](pthread_synchronization.md) | [test_pthread_plain_release_state](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-M05b](pthread_synchronization.md) | [test_pthread_plain_skip_release](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-R01](pthread_synchronization.md) | [test_pthread_foreign_unlock](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-R04b](pthread_synchronization.md) | [test_pthread_foreign_owner](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
| [PS-R07b](pthread_synchronization.md) | [test_pthread_recursive_skip_release](../../Test/Test/test_pthread_synchronization_outcomes.cpp) |
