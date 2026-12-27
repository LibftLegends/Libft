# API streaming and metrics tests awaiting verification

31 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

RS-C01 now enables recording before guard destruction. RS34 observes the start of request measurement in test builds.

| Checklist | Registration |
| --- | --- |
| [API-RS05](api_retry_streaming_followup.md) | [test_api_streaming_handler_headers_without_callback_is_successful_noop](../../Test/Test/test_api_stream_delivery.cpp) |
| [API-RS06](api_retry_streaming_followup.md) | [test_api_streaming_handler_body_without_callback_continues](../../Test/Test/test_api_stream_delivery.cpp) |
| [API-RS07](api_retry_streaming_followup.md) | [test_api_http_stream_callback_stop_stops_chunk_delivery](../../Test/Test/test_api_stream_delivery.cpp) |
| [API-RS08](api_retry_streaming_followup.md) | [test_api_streaming_handler_body_lock_failure_sets_outputs](../../Test/Test/test_api_stream_delivery.cpp) |
| [API-RS09](api_retry_streaming_followup.md) | [test_api_streaming_handler_headers_lock_failure_skips_callback](../../Test/Test/test_api_stream_delivery.cpp) |
| [API-RS10](api_retry_streaming_followup.md) | [test_api_request_metrics_inactive_preserves_destroyed_state](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS11](api_retry_streaming_followup.md) | [test_api_request_metrics_null_host_uses_documented_fallback](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS12](api_retry_streaming_followup.md) | [test_api_request_metrics_zero_port_omits_port_suffix](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS13](api_retry_streaming_followup.md) | [test_api_request_metrics_null_method_uses_unknown_label](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS14](api_retry_streaming_followup.md) | [test_api_request_metrics_null_resource_uses_root_label](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS15](api_retry_streaming_followup.md) | [test_api_request_metrics_null_result_body_records_zero_bytes](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS16](api_retry_streaming_followup.md) | [test_api_request_metrics_null_status_records_minus_one](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS17](api_retry_streaming_followup.md) | [test_api_request_metrics_null_error_records_success](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS18](api_retry_streaming_followup.md) | [test_api_request_metrics_endpoint_allocation_failure_cleans_and_retries](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS19](api_retry_streaming_followup.md) | [test_api_request_metrics_port_append_failure_cleans_endpoint](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS20](api_retry_streaming_followup.md) | [test_api_request_metrics_copy_from_uninitialized_source_aborts](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS21](api_retry_streaming_followup.md) | [test_api_request_metrics_copy_from_destroyed_source_propagates_destroyed](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS22](api_retry_streaming_followup.md) | [test_api_request_metrics_copy_replaces_initialized_destination](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS23](api_retry_streaming_followup.md) | [test_api_request_metrics_move_from_uninitialized_source_aborts](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS24](api_retry_streaming_followup.md) | [test_api_request_metrics_move_from_destroyed_source_propagates_destroyed](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS25](api_retry_streaming_followup.md) | [test_api_request_metrics_move_replaces_initialized_destination](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS26](api_retry_streaming_followup.md) | [test_api_request_metrics_copy_self_is_noop](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS27](api_retry_streaming_followup.md) | [test_api_request_metrics_move_self_is_noop](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS28](api_retry_streaming_followup.md) | [test_api_request_metrics_destroy_uninitialized_is_successful_noop](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS29](api_retry_streaming_followup.md) | [test_api_request_metrics_destroy_destroyed_is_successful_noop](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS30](api_retry_streaming_followup.md) | [test_api_request_metrics_destroy_initialized_clears_endpoint_and_disables_guard](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS31](api_retry_streaming_followup.md) | [test_api_request_metrics_initialize_after_destroy_starts_fresh_sample](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS32](api_retry_streaming_followup.md) | [test_api_request_metrics_records_non_success_error_sample](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS33](api_retry_streaming_followup.md) | [test_api_metrics_duplicate_direct](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS34](api_retry_streaming_followup.md) | [test_api_metrics_duplicate_before_measurement](../../Test/Test/test_api_request_metrics.cpp) |
| [API-RS35](api_retry_streaming_followup.md) | [test_api_metrics_copy_failure_preserves_source](../../Test/Test/test_api_request_metrics.cpp) |
