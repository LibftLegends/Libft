# Networking HTTP/2 facade and stream follow-up

[Networking HTTP/2 facade and streams draft registrations](networking_h2_facade_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-only inventory of public HTTP/2 free-function facade behavior and initialized `http2_stream_manager` operations outside the existing `networking_http2.md` lifecycle/guard rows. Reconciled registered bodies in `test_api_request.cpp`, `test_api_http2_streaming.cpp`, and standalone `test_http2_{frame_codec,header_codec,settings,stream_append}.cpp`. No code/tests/build/rollup edits or runs. This uses the native Windows source contracts and ordinary valid local fixtures; no malformed protocol or exploit reproduction is proposed.

Cross-prefix coverage credited: API-prefixed tests already verify frame and header round trips (`test_http2_frame_roundtrip`, `test_http2_header_compression_roundtrip`), normal stream append/read/close, flow control, priority reassignment, and settings application. Standalone tests add exact wire bytes, truncated decode state preservation, header allocation failure/retry, stream append allocation rollback/retry, stream close/removal behavior, and ALPN configuration. The API streaming integration has a successful local server fixture in `test_api_http_plain_http2_streaming_success`; `test_api_request_http2_plain_fallback` covers the HTTP/1 fallback path. These do not assert the additional rows below.

## Free-function facade lifecycle guards

All lifecycle rows use valid wire/output data so validation does not bypass the owner access. Each exact test uses the existing `api_request_expect_sigabrt` / `test_expect_sigabrt_signal` process helper. Compression rows cover the input vector's lifecycle guard; the separate header-field lifecycle methods are already represented in `networking_http2.md`.

| ID | Status | Method/state | Exact FT_TEST specification |
|---|---|---|---|
| H2F-L01 | MISSING | `http2_encode_frame` with uninitialized frame | Add `FT_TEST(test_http2_encode_frame_uninitialized_frame_aborts)`: call `http2_encode_frame(frame, initialized_output, error_code)` in the abort helper with an uninitialized frame and assert the child aborts. |
| H2F-L02 | MISSING | `http2_encode_frame` with destroyed frame | Add `FT_TEST(test_http2_encode_frame_destroyed_frame_aborts)`: initialize then destroy the frame, encode into an initialized output string, and assert the child aborts. |
| H2F-L03 | MISSING | `http2_decode_frame` with uninitialized output frame | Add `FT_TEST(test_http2_decode_frame_uninitialized_output_aborts)`: decode a complete fixed valid 9-byte zero-payload frame into an uninitialized output frame and assert the child aborts. |
| H2F-L04 | MISSING | `http2_decode_frame` with destroyed output frame | Add `FT_TEST(test_http2_decode_frame_destroyed_output_aborts)`: initialize then destroy the output frame, decode the same valid fixed frame, and assert the child aborts. |
| H2F-L05 | MISSING | `http2_compress_headers` with uninitialized input vector | Add `FT_TEST(test_http2_compress_headers_uninitialized_vector_aborts)`: call with an uninitialized vector and initialized output string, assert the child aborts. |
| H2F-L06 | MISSING | `http2_compress_headers` with destroyed input vector | Add `FT_TEST(test_http2_compress_headers_destroyed_vector_aborts)`: initialize then destroy the input vector, call with initialized output string, and assert the child aborts. |
| H2F-L07 | MISSING | `http2_encode_frame` output string in state U | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L08 | MISSING | `http2_encode_frame` output string in state D | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L09 | MISSING | `http2_compress_headers` output string in state U | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L10 | MISSING | `http2_compress_headers` output string in state D | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L11 | MISSING | `http2_decompress_headers` input block in state U | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L12 | MISSING | `http2_decompress_headers` input block in state D | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L13 | MISSING | `http2_decompress_headers` output vector in state U | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L14 | MISSING | `http2_decompress_headers` output vector in state D | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L15 | MISSING | `http2_compress_headers` one header-field element in state U | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |
| H2F-L16 | MISSING | `http2_compress_headers` one header-field element in state D | Assert the selected argument's lifecycle abort before writing an output. Use an ordinary valid fixture with every other owner initialized. |

`http2_decompress_headers` has no owner-field lock path: it clears the initialized output vector and parses into it. `http2_select_alpn_protocol` is separately checked below as an OpenSSL adapter, not an instance lifecycle guard.

## Free-function behavior and cleanup

| ID | Status | Method/site | Exact FT_TEST specification |
|---|---|---|---|
| H2F-07 | MISSING | Encode frame output allocation failure | Observe header staging, fail output allocation while appending the payload of a valid frame, and assert false, no-memory and unchanged caller output. Retry and check the encoded output succeeds. |
| H2F-08 | MISSING | `http2_decode_frame` payload allocation failure | Add `FT_TEST(test_http2_decode_frame_allocation_failure_preserves_state_and_retries)`: initialize an output frame with known type/flags/stream ID/payload, provide a complete fixed frame whose payload exceeds the output payload capacity, inject allocation failure around decode, and assert false, `FT_ERR_NO_MEMORY`, unchanged offset and all old frame fields/payload; retry and assert the frame and offset match the wire frame. |
| H2F-09 | MISSING | Compress headers output allocation failure | Observe successful header metadata staging, fail allocation during value staging, then assert false, no-memory and unchanged caller output. Retry with the valid header list. |
| H2F-10 | MISSING | Decode frame null input | Supply a null buffer with positive size and an initialized fixture output frame. Assert invalid argument and unchanged offset and output. |
| H2F-11 | MISSING | `http2_select_alpn_protocol` null SSL input | Add `FT_TEST(test_http2_alpn_rejects_null_session_and_resets_selection)`: pass null SSL, initialize `selected_http2` to `FT_TRUE`, assert false, `FT_ERR_INVALID_ARGUMENT`, and `selected_http2 == FT_FALSE`. The registered ALPN body covers a non-null unnegotiated session only. |

## Initialized stream operations

The current operational bodies cover positive append/read/close, allocation rollback/retry for append/open, duplicate/missing close behavior, priority reassignment, initial-window deltas on active streams, and stream-window flow-control rejection. The following are distinct remaining correctness/transaction assertions.

| ID | Status | Method/site | Exact FT_TEST specification |
|---|---|---|---|
| H2F-S01 | MISSING | `append_data(nullptr, 0)` no-op | Add `FT_TEST(test_http2_stream_append_empty_input_is_noop)`: initialize manager, open a stream, snapshot stream/connection local windows, call `append_data(id, ft_nullptr, 0U)`, assert true and `FT_ERR_SUCCESS`, then assert empty buffer and both windows unchanged. |
| H2F-S02 | MISSING | `append_data(nullptr, positive)` validation rollback | Add `FT_TEST(test_http2_stream_append_null_positive_length_preserves_state)`: open a stream and append a short sentinel payload; snapshot both local windows, call with null and length 1, assert false and `FT_ERR_INVALID_ARGUMENT`, then assert the payload and both windows are unchanged. |
| H2F-S03 | MISSING | Increase stream local window | Increase an open stream's local window by a small amount and assert the exact new stream value and unchanged connection window. |
| H2F-S04 | MISSING | Increase stream remote window | Increase an open stream's remote window by a small amount and assert the exact new stream value and unchanged connection window. |
| H2F-S05 | MISSING | Update connection local window | Increase the initialized connection's local window to its accepted maximum and verify that value. |
| H2F-S06 | MISSING | Update connection remote window | Increase the initialized connection's remote window to its accepted maximum and verify that value. |
| H2F-S07 | MISSING | `reserve_send_window` connection-window exhaustion | Add `FT_TEST(test_http2_reserve_send_window_connection_exhaustion_is_atomic)`: open two streams, reserve the full initial remote connection window from the first, then reserve one byte on the second; assert false/`FT_ERR_INVALID_OPERATION`, and assert both the second stream's remote window and exhausted connection window remain unchanged. |
| H2F-S08 | STRENGTHEN | `reserve_send_window` stream-window rejection | Extend the existing `test_http2_stream_manager_flow_control`: after the rejected reservation that exceeds the stream window while connection credit remains, assert both remote stream and connection windows retain their pre-call values; keep the later successful reservation assertions. The current body checks only the error before proceeding. |
| H2F-12 | MISSING | Decode frame offset exceeds the supplied span | Supply an ordinary valid frame buffer and an out-of-range offset. Assert invalid argument and unchanged output and offset. |
| H2F-S09 | MISSING | Stream local window overflow | Request a local stream increment beyond the remaining allowed credit. Assert out-of-range and unchanged stream and connection values. |
| H2F-S10 | MISSING | Stream remote window overflow | Request a remote stream increment beyond the remaining allowed credit. Assert out-of-range and unchanged stream and connection values. |
| H2F-S11 | MISSING | Connection local window overflow | Bring the local connection window to its accepted maximum and request one extra unit. Assert out-of-range and unchanged value. |
| H2F-S12 | MISSING | Connection remote window overflow | Bring the remote connection window to its accepted maximum and request one extra unit. Assert out-of-range and unchanged value. |

## Counts

**Count.** 33 additional cases, including 16 lifecycle cases and 17 ordinary cases, plus one existing-body correction. Use [the native child fixture](errno_diagnostic_cases.md) to verify abort and diagnostic behavior.
