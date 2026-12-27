# Sink regression results

All **13 planned cases** have independent tests. SNK-S01 covers zero length. SNK-BR-03 replaces the historical SNK-O3, so the embedded-NUL case counts once.

The scoped fixture tracks actual record allocations and index reallocations separately. Failed growth preserves the four earlier messages and releases only the candidate. A bounded two-thread test pauses clear after unlocking, appends a record and checks that only this new record remains once the worker finishes. The test never reads borrowed storage after clear.

## Verification

The native Windows run passed **19/19** including the six earlier Sink tests (sink_cases.log). The related PThread run passed **52/52** (sink_pthread.log). Sink passed a production syntax check without test hooks. Logs are in build/regression_20261219.

## Case index

| Case | Registration |
| --- | --- |
| SNK-BR-01 | [`test_sink_counted_null_before_allocation`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-02 | [`test_sink_positive_index_preserves_output`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-03 | [`test_sink_counted_embedded_null`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-04 | [`test_sink_record_allocation_failure`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-05 | [`test_sink_initial_index_denial_frees_record`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-06 | [`test_sink_index_growth_denial_preserves_records`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-07 | [`test_sink_append_lock_failure_releases_candidate`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-08 | [`test_sink_count_lock_failure_preserves_output`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-09 | [`test_sink_get_lock_failure_preserves_output`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-10 | [`test_sink_clear_lock_failure_preserves_storage`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-11 | [`test_sink_clear_releases_each_block_once`](../../Test/Test/test_sink_storage.cpp) |
| SNK-BR-12 | [`test_sink_append_during_detached_clear`](../../Test/Test/test_sink_storage.cpp) |
| SNK-S01 | [`test_sink_counted_empty_span`](../../Test/Test/test_sink_storage.cpp) |
