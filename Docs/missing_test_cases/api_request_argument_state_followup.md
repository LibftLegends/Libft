# API streaming handler and retry policy argument states

[API request arguments draft registrations](api_arguments_drafts.md) are awaiting compilation and execution. The original audit follows.

[API receiver guards draft registrations](api_receiver_drafts.md) are awaiting compilation and execution. The original audit follows.

For each U or D case, pass exactly one live inactive lifecycle object into the named entry point. Initialize the receiver and every other lifecycle argument. U means default-constructed, D means initialized and explicitly destroyed. Use ordinary local request data and the native child abort fixture. An available transport hook must not run with an inactive handler or policy. A delegated guard counts only if it always runs on that public path before request setup, callback dispatch, metrics recording, allocation or I/O. Preserve documented null behavior for optional policy pointers and defined initialization of primitive outputs.

The public streaming handler operations prepare callbacks and invoke them. The public retry policy operations read, replace or reset configured fields. Neither class documents a U/D exemption for those operations. Current bodies can proceed with inactive owners. Safe thread-safety queries, cleanup and transfer-source cases remain in the existing lifecycle ledger. The two classes already cover their initialize/destroy/move and thread-safety deltas there.

| ID | Entry point | Inactive object | Required result |
|---|---|---|---|
| API-BOUND-01U | `api_streaming_handler::reset` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-01D | `api_streaming_handler::reset` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-02U | `api_streaming_handler::set_headers_callback` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-02D | `api_streaming_handler::set_headers_callback` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-03U | `api_streaming_handler::set_body_callback` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-03D | `api_streaming_handler::set_body_callback` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-04U | `api_streaming_handler::set_user_data` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-04D | `api_streaming_handler::set_user_data` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-05U | `api_streaming_handler::invoke_headers_callback` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-05D | `api_streaming_handler::invoke_headers_callback` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-06U | `api_streaming_handler::invoke_body_callback` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-06D | `api_streaming_handler::invoke_body_callback` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-07U | `api_retry_policy::reset` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-07D | `api_retry_policy::reset` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-08U | `api_retry_policy::set_max_attempts` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-08D | `api_retry_policy::set_max_attempts` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-09U | `api_retry_policy::set_initial_delay_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-09D | `api_retry_policy::set_initial_delay_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-10U | `api_retry_policy::set_max_delay_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-10D | `api_retry_policy::set_max_delay_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-11U | `api_retry_policy::set_backoff_multiplier` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-11D | `api_retry_policy::set_backoff_multiplier` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-12U | `api_retry_policy::set_circuit_breaker_threshold` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-12D | `api_retry_policy::set_circuit_breaker_threshold` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-13U | `api_retry_policy::set_circuit_breaker_cooldown_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-13D | `api_retry_policy::set_circuit_breaker_cooldown_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-14U | `api_retry_policy::set_circuit_breaker_half_open_successes` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-14D | `api_retry_policy::set_circuit_breaker_half_open_successes` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-15U | `api_retry_policy::get_max_attempts` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-15D | `api_retry_policy::get_max_attempts` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-16U | `api_retry_policy::get_initial_delay_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-16D | `api_retry_policy::get_initial_delay_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-17U | `api_retry_policy::get_max_delay_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-17D | `api_retry_policy::get_max_delay_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-18U | `api_retry_policy::get_backoff_multiplier` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-18D | `api_retry_policy::get_backoff_multiplier` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-19U | `api_retry_policy::get_circuit_breaker_threshold` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-19D | `api_retry_policy::get_circuit_breaker_threshold` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-20U | `api_retry_policy::get_circuit_breaker_cooldown_ms` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-20D | `api_retry_policy::get_circuit_breaker_cooldown_ms` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-21U | `api_retry_policy::get_circuit_breaker_half_open_successes` | receiver in U | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-21D | `api_retry_policy::get_circuit_breaker_half_open_successes` | receiver in D | Lifecycle abort. Check the guard before reading or mutating fields or invoking a callback. |
| API-BOUND-22U | `api_request` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-22D | `api_request` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-23U | `api_request` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-23D | `api_request` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-24U | `api_request_stream` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-24D | `api_request_stream` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-25U | `api_request_stream` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-25D | `api_request_stream` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-26U | `api_request_stream_http2` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-26D | `api_request_stream_http2` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-27U | `api_request_stream_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-27D | `api_request_stream_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-28U | `api_request_stream_host` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-28D | `api_request_stream_host` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-29U | `api_request_stream_host` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-29D | `api_request_stream_host` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-30U | `api_request_stream_tls` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-30D | `api_request_stream_tls` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-31U | `api_request_stream_tls` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-31D | `api_request_stream_tls` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-32U | `api_request_stream_tls_http2` | streaming handler in U | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-32D | `api_request_stream_tls_http2` | streaming handler in D | Lifecycle abort. Supply a valid request with callback counters. The callback and transport observers remain untouched. |
| API-BOUND-33U | `api_request_stream_tls_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-33D | `api_request_stream_tls_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-34U | `api_request_string` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-34D | `api_request_string` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-35U | `api_request_string_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-35D | `api_request_string_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-36U | `api_request_string_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-36D | `api_request_string_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-37U | `api_request_string_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-37D | `api_request_string_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-38U | `api_request_https` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-38D | `api_request_https` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-39U | `api_request_https_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-39D | `api_request_https_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-40U | `api_request_string_tls` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-40D | `api_request_string_tls` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-41U | `api_request_string_tls_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-41D | `api_request_string_tls_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-42U | `api_request_string_host` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-42D | `api_request_string_host` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-43U | `api_request_string_host_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-43D | `api_request_string_host_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-44U | `api_request_string_host_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-44D | `api_request_string_host_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-45U | `api_request_json` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-45D | `api_request_json` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-46U | `api_request_json_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-46D | `api_request_json_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-47U | `api_request_json_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-47D | `api_request_json_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-48U | `api_request_json_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-48D | `api_request_json_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-49U | `api_request_json_tls` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-49D | `api_request_json_tls` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-50U | `api_request_json_tls_http2` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-50D | `api_request_json_tls_http2` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-51U | `api_request_json_host` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-51D | `api_request_json_host` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-52U | `api_request_json_host_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-52D | `api_request_json_host_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-53U | `api_request_json_host_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-53D | `api_request_json_host_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-54U | `api_request_string_tls_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-54D | `api_request_string_tls_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-55U | `api_request_json_tls_bearer` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-55D | `api_request_json_tls_bearer` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-56U | `api_request_string_tls_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-56D | `api_request_string_tls_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-57U | `api_request_json_tls_basic` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-57D | `api_request_json_tls_basic` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-58U | `api_request_string_url` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-58D | `api_request_string_url` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-59U | `api_request_json_url` | retry policy in U | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-59D | `api_request_json_url` | retry policy in D | Lifecycle abort. Use one inactive non-null policy. The request transport observer remains untouched. |
| API-BOUND-60U | `api_retry_get_attempt_settings` | retry policy in U | Lifecycle abort. Assert the non-null owner guard before snapshotting fields. Existing tests exercise null as a default policy. |
| API-BOUND-60D | `api_retry_get_attempt_settings` | retry policy in D | Lifecycle abort. Assert the non-null owner guard before snapshotting fields. Existing tests exercise null as a default policy. |
| API-BOUND-61U | `api_http_stream_process_chunked_buffer` | buffer in U | Lifecycle abort. Set final-chunk-sent to true to check the early-return path. Validate the buffer before any parsing or return. |
| API-BOUND-61D | `api_http_stream_process_chunked_buffer` | buffer in D | Lifecycle abort. Set final-chunk-sent to true to check the early-return path. Validate the buffer before any parsing or return. |
| API-BOUND-62U | `api_http_stream_process_chunked_buffer` | streaming handler in U | Lifecycle abort. Set final-chunk-sent to true and use an initialized buffer, so guard coverage does not depend on entering the callback path. |
| API-BOUND-62D | `api_http_stream_process_chunked_buffer` | streaming handler in D | Lifecycle abort. Set final-chunk-sent to true and use an initialized buffer, so guard coverage does not depend on entering the callback path. |

**Count.** 124 independently specified lifecycle cases. One test per row. TLS-specific entry points use the enabled provider fixture for transport observation. Optional-provider result checks remain separate.
