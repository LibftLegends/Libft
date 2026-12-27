# API retry loopback tests awaiting verification

4 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

An ephemeral local listener counts complete requests and closes selected connections before headers.

| Checklist | Registration |
| --- | --- |
| [API-RS01](api_retry_streaming_followup.md) | [test_api_request_retry_succeeds_after_one_recoverable_failure](../../Test/Test/test_api_retry_loopback.cpp) |
| [API-RS02](api_retry_streaming_followup.md) | [test_api_request_nonretryable_response_is_not_retried](../../Test/Test/test_api_retry_loopback.cpp) |
| [API-RS03](api_retry_streaming_followup.md) | [test_api_request_retry_attempt_limit_is_exact](../../Test/Test/test_api_retry_loopback.cpp) |
| [API-RS04](api_retry_streaming_followup.md) | [test_api_stream_retry_delivers_response_callbacks_once](../../Test/Test/test_api_retry_loopback.cpp) |
