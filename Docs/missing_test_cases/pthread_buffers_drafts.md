# PThread rwlock and buffer outcomes tests awaiting verification

44 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

The 41 baseline cases exclude held PRW-M01. Three realloc failures use the existing typed resize hook and are attributed to PRN-18 through PRN-20.

| Checklist | Registration |
| --- | --- |
| [PRN-18](pthread_rwlock_native_followup.md) | [test_pthread_checked_buffer_reserve_failure](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRN-19](pthread_rwlock_native_followup.md) | [test_pthread_checked_buffer_push_failure](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRN-20](pthread_rwlock_native_followup.md) | [test_pthread_checked_buffer_copy_failure](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02a](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02b](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_try_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02c](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_rdunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02d](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02e](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_try_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02f](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_wrunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02g](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_unlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M02h](pthread_rwlock_buffer.md) | [test_pthread_null_strategy_destroy](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M03](pthread_rwlock_buffer.md) | [test_pthread_null_legacy_init](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M04a](pthread_rwlock_buffer.md) | [test_pthread_legacy_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M04b](pthread_rwlock_buffer.md) | [test_pthread_null_legacy_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M05a](pthread_rwlock_buffer.md) | [test_pthread_legacy_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M05b](pthread_rwlock_buffer.md) | [test_pthread_null_legacy_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M06](pthread_rwlock_buffer.md) | [test_pthread_null_legacy_destroy](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M07a](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_at_end](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M07b](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_past_end](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M08](pthread_rwlock_buffer.md) | [test_pthread_foreign_reader_busy](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M09](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_reserve_equal](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M10](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_copy_empty](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M11](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_copy_self](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M12a](pthread_rwlock_buffer.md) | [test_pthread_fresh_strategy_try_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M12b](pthread_rwlock_buffer.md) | [test_pthread_fresh_strategy_rdunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M12c](pthread_rwlock_buffer.md) | [test_pthread_fresh_strategy_try_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M12d](pthread_rwlock_buffer.md) | [test_pthread_fresh_strategy_wrunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M12e](pthread_rwlock_buffer.md) | [test_pthread_fresh_strategy_unlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13a](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_rdlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13b](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_rdunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13c](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13d](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_try_wrlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13e](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_wrunlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PRW-M13f](pthread_rwlock_buffer.md) | [test_pthread_destroyed_strategy_unlock](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G01a](pthread_rwlock_buffer.md) | [test_pthread_strategy_error_stored](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G01b](pthread_rwlock_buffer.md) | [test_pthread_strategy_error_text](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G01c](pthread_rwlock_buffer.md) | [test_pthread_strategy_error_clear](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G01d](pthread_rwlock_buffer.md) | [test_pthread_strategy_error_null](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G01e](pthread_rwlock_buffer.md) | [test_pthread_strategy_error_null_text](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G02a](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_init](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G02b](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_clear](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G02c](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_destroy](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G02d](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_reuse](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
| [PTM-G02e](pthread_rwlock_buffer.md) | [test_pthread_checked_buffer_repeat_destroy](../../Test/Test/test_pthread_rwlock_buffer_outcomes.cpp) |
