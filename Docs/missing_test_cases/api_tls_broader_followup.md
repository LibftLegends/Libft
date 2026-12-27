# API TLS client and request-wrapper follow-up

[API TLS copy draft registrations](api_copy_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS wrappers draft registrations](api_tls_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS owner boundaries draft registrations](api_tls_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

Source/body inventory for the OpenSSL-enabled `api_tls_client` and TLS-prefixed request wrappers. Reviewed `tls_client.hpp`, `api_tls_client.cpp`, `api_request_tls.cpp`, `api_request_async.cpp`, `api.hpp`, the existing TLS lifecycle/owner-failure ledgers, and registered TLS/API test bodies. This supplements `api_tls_lifecycle_followup.md` and `api_tls_owner_failures.md`; it does not duplicate API-01a/b input checks, API-03a/b destroy cases, API-04a/F01–F05 move cases, or their documented repair note. No source/tests/build/rollup edits or runs. Tests below can use API transport hooks or the existing local in-memory TLS fixture; none needs external networking.

## `api_tls_client` lifecycle entry guards

For U (uninitialized) cases use a default client. For D (destroyed) cases use an initialized local TLS owner and call `destroy()`. Use the existing local TLS server fixture for real public initialization and the documented resource-complete owner fixture for ownership-only tests. Each abort test is a separate `FT_TEST` invoked through the native child abort fixture. Use valid arguments for guarded request operations so the owner guard is the first failing action.

| ID | Status | Method/state | Exact FT_TEST specification |
|---|---|---|---|
| API-TLS-L01 | MISSING | `initialize()` with state I | `FT_TEST(test_api_tls_client_duplicate_initialize_aborts)`: seed a valid empty initialized owner fixture, call `initialize()` again in the abort helper, assert abort. |
| API-TLS-L02 | MISSING | `enable_thread_safety()` U | `FT_TEST(test_api_tls_client_enable_thread_safety_uninitialized_aborts)`: call on a default client in the abort helper, assert abort. |
| API-TLS-L03 | MISSING | `enable_thread_safety()` D | `FT_TEST(test_api_tls_client_enable_thread_safety_destroyed_aborts)`: call on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L04 | MISSING | `disable_thread_safety()` U | `FT_TEST(test_api_tls_client_disable_thread_safety_uninitialized_aborts)`: call on a default client in the abort helper, assert abort. |
| API-TLS-L05 | MISSING | `disable_thread_safety()` D | `FT_TEST(test_api_tls_client_disable_thread_safety_destroyed_aborts)`: call on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L06 | MISSING | `is_valid()` U | `FT_TEST(test_api_tls_client_is_valid_uninitialized_aborts)`: call on a default client in the abort helper, assert abort. |
| API-TLS-L07 | MISSING | `is_valid()` D | `FT_TEST(test_api_tls_client_is_valid_destroyed_aborts)`: call on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L08 | MISSING | `request()` U | `FT_TEST(test_api_tls_client_request_uninitialized_aborts)`: call with non-null method/path on a default client in the abort helper, assert abort. |
| API-TLS-L09 | MISSING | `request()` D | `FT_TEST(test_api_tls_client_request_destroyed_aborts)`: call with non-null method/path on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L10 | MISSING | `request_json()` U | `FT_TEST(test_api_tls_client_request_json_uninitialized_aborts)`: call with non-null method/path on a default client in the abort helper, assert abort through delegated `request()`. |
| API-TLS-L11 | MISSING | `request_json()` D | `FT_TEST(test_api_tls_client_request_json_destroyed_aborts)`: call with non-null method/path on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L12 | MISSING | `request_async()` U | `FT_TEST(test_api_tls_client_request_async_uninitialized_aborts)`: supply a non-null no-op callback and valid method/path on a default client, assert abort before worker creation. |
| API-TLS-L13 | MISSING | `request_async()` D | `FT_TEST(test_api_tls_client_request_async_destroyed_aborts)`: use the same call on a destroyed empty owner and assert abort before worker creation. |
| API-TLS-L14 | MISSING | `refresh_handshake_diagnostics()` U | `FT_TEST(test_api_tls_client_refresh_diagnostics_uninitialized_aborts)`: call on a default client in the abort helper, assert abort. |
| API-TLS-L15 | MISSING | `refresh_handshake_diagnostics()` D | `FT_TEST(test_api_tls_client_refresh_diagnostics_destroyed_aborts)`: call on a destroyed empty owner in the abort helper, assert abort. |
| API-TLS-L16 | MISSING | `get_handshake_diagnostics()` U | `FT_TEST(test_api_tls_client_get_diagnostics_uninitialized_aborts)`: call on a default client in the abort helper, assert abort. |
| API-TLS-L17 | MISSING | `get_handshake_diagnostics()` D | `FT_TEST(test_api_tls_client_get_diagnostics_destroyed_aborts)`: call on a destroyed empty owner in the abort helper, assert abort. |

`destroy()` in U/D is already covered by API-03a/b. `is_thread_safe()` intentionally does not lifecycle-abort and is a scalar mutex-presence query; do not generate U/D abort rows for it. `get_mutex_for_validation()` is test-only and excluded from the public surface.

## TLS client state and argument cases

| ID | Status | Method/site | Exact FT_TEST specification |
|---|---|---|---|
| API-TLS-A01 | MISSING | configured `initialize()` null host | `FT_TEST(test_api_tls_client_configured_initialize_rejects_null_host)`: call `initialize(ft_nullptr, 443U, 1000)` on a fresh client; assert `FT_ERR_INVALID_ARGUMENT`, state remains U, host uninitialized, and SSL/context/socket absent. |
| API-TLS-A02 | MISSING | configured `initialize()` empty host | `FT_TEST(test_api_tls_client_configured_initialize_rejects_empty_host)`: pass `""`, nonzero port, and nonnegative timeout; assert the same argument error and no transport setup. Port zero and negative timeout are already API-01a/b. |
| API-TLS-A03 | MISSING | parameterless `initialize()` with no endpoint configured | `FT_TEST(test_api_tls_client_initialize_requires_configured_endpoint)`: call on a default client; assert `FT_ERR_INVALID_ARGUMENT`, no DNS/socket/TLS handles, and state remains U. |
| API-TLS-A04 | MISSING | configured `initialize()` host-string allocation failure | `FT_TEST(test_api_tls_client_configured_initialize_host_allocation_failure)`: inject failure at `_host.initialize(host)` using the existing CMA failure controller, restore the controller before assertions, assert the exact `FT_ERR_NO_MEMORY` result and no SSL/context/socket ownership; verify a later ordinary argument-only failure does not expose a partial host. Do not assert the class becomes DESTROYED: the source returns before the parameterless initializer/cleanup begins. |
| API-TLS-A05 | MISSING | `request()` null method | `FT_TEST(test_api_tls_client_request_null_method_preserves_status)`: use a valid initialized empty TLS-owner fixture with `_ssl == nullptr`, set status to a sentinel, call with null method and non-null path, assert null body and unchanged status. |
| API-TLS-A06 | MISSING | `request()` null path | `FT_TEST(test_api_tls_client_request_null_path_preserves_status)`: same fixture, non-null method and null path; assert null body and unchanged status. |
| API-TLS-A07 | MISSING | `request_async()` null callback | `FT_TEST(test_api_tls_client_request_async_null_callback_creates_no_worker)`: use an initialized empty owner, call with valid method/path and null callback, assert false and `_async_workers == nullptr`. |
| API-TLS-A08 | MISSING | `is_valid()` without an SSL session | `FT_TEST(test_api_tls_client_is_valid_without_session_is_false)`: use an initialized empty owner with `_ssl == nullptr`, assert false and no socket/TLS setup. |
| API-TLS-A09 | MISSING | `refresh_handshake_diagnostics()` without an SSL session | `FT_TEST(test_api_tls_client_refresh_diagnostics_without_session_is_false)`: use the same fixture, assert false and that existing protocol/cipher/certificate diagnostics remain unchanged. |

The initialized-empty fixture is a test-only API owner fixture, not a public successful initialize path. Public `initialize(host,...)` enters DNS/socket/TLS setup; successful public initialization and peer verification already require a controlled local TLS server. The existing diagnostics test at `test_api_tls_diagnostics.cpp::test_api_tls_client_populates_handshake_diagnostics` also contains the already-recorded constructor call that does not match the current header; keep that compile-repair note in `api_tls_owner_failures.md` rather than counting it here.

Copy/move note: `initialize(const api_tls_client&)` on an initialized source reconnects using the source host/port/timeout instead of copying an established TLS session. A clean successful copy assertion therefore needs a local TLS server, and requires two cooperative accepted transport sessions. The additional TLS owner table below records this reconnect operation and the missing self/source-state cases.

## TLS request-wrapper argument and output behavior

Use a registered transport hook that records call count and arguments; this keeps the cases local and proves that early validation runs before any hook or socket setup. “Status retained” below means seed the caller's `int32_t *status` with a sentinel and assert the wrapper leaves it unchanged on validation return. `used_http2` is intentionally initialized to `FT_FALSE` before TLS HTTP/2 wrappers validate arguments; status is not initialized by those wrappers.

| ID | Status | Wrapper/site | Exact FT_TEST specification |
|---|---|---|---|
| API-TLS-W01 | STRENGTHEN | `api_request_string_tls` null host | Extend `test_api_request_tls_missing_host_sets_errno`: assert the existing null result, seed and pass status to verify it remains unchanged, and install a hook to assert it was not called. This existing body currently covers only the null result. |
| API-TLS-W02 | MISSING | `api_request_string_tls` null method | `FT_TEST(test_api_request_string_tls_null_method_rejects_before_hook)`: valid host/path, null method, sentinel status; assert null result, unchanged status, and zero hook calls. |
| API-TLS-W03 | MISSING | `api_request_string_tls` null path | `FT_TEST(test_api_request_string_tls_null_path_rejects_before_hook)`: valid host/method, null path; assert null result, unchanged status, and zero hook calls. |
| API-TLS-W04a | MISSING | `api_request_string_tls_http2` | Pass a null host and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W04b | MISSING | `api_request_string_tls_http2` | Pass a null method and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W04c | MISSING | `api_request_string_tls_http2` | Pass a null path and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W05a | MISSING | `api_request_json_tls` | Pass a null host and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. |
| API-TLS-W05b | MISSING | `api_request_json_tls` | Pass a null method and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. |
| API-TLS-W05c | MISSING | `api_request_json_tls` | Pass a null path and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. |
| API-TLS-W06a | MISSING | `api_request_json_tls_http2` | Pass a null host and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W06b | MISSING | `api_request_json_tls_http2` | Pass a null method and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W06c | MISSING | `api_request_json_tls_http2` | Pass a null path and keep remaining arguments valid. Require rejection before transport. Preserve the status sentinel. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W07a | MISSING | `api_request_stream_tls` | Pass a null handler and keep remaining arguments valid. Require rejection before transport. |
| API-TLS-W07b | MISSING | `api_request_stream_tls` | Pass a null host and keep remaining arguments valid. Require rejection before transport. |
| API-TLS-W07c | MISSING | `api_request_stream_tls` | Pass a null method and keep remaining arguments valid. Require rejection before transport. |
| API-TLS-W07d | MISSING | `api_request_stream_tls` | Pass a null path and keep remaining arguments valid. Require rejection before transport. |
| API-TLS-W08a | MISSING | `api_request_stream_tls_http2` | Pass a null handler and keep remaining arguments valid. Require rejection before transport. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W08b | MISSING | `api_request_stream_tls_http2` | Pass a null host and keep remaining arguments valid. Require rejection before transport. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W08c | MISSING | `api_request_stream_tls_http2` | Pass a null method and keep remaining arguments valid. Require rejection before transport. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W08d | MISSING | `api_request_stream_tls_http2` | Pass a null path and keep remaining arguments valid. Require rejection before transport. Check that the supplied used_http2 flag becomes false. |
| API-TLS-W09–12 | TRACKED | TLS async guards, outputs, allocation | AP-08–17 and AP-20–21 cover the corresponding independent cases in [the promise and async inventory](api_promise_async_followup.md). |
| API-TLS-W13a | MISSING | `api_request_string_tls_bearer` | Pass a null credential and verify the hook receives the existing header unchanged. |
| API-TLS-W14a | MISSING | `api_request_string_tls_bearer` | Fail the header-buffer allocation with valid local credentials. Verify the precise site and zero hook calls. |
| API-TLS-W13b | MISSING | `api_request_string_tls_basic` | Pass a null credential and verify the hook receives the existing header unchanged. |
| API-TLS-W14b | MISSING | `api_request_string_tls_basic` | Fail the header-buffer allocation with valid local credentials. Verify the precise site and zero hook calls. |
| API-TLS-W15a | MISSING | `api_request_stream_tls` | Use an active handler and policy. Assert hook identity and verification-option forwarding, including the initial false protocol flag for HTTP/2. |
| API-TLS-W15b | MISSING | `api_request_stream_tls_http2` | Use an active handler and policy. Assert hook identity and verification-option forwarding, including the initial false protocol flag for HTTP/2. |
| API-TLS-W16 | MISSING | `api_request_https_http2` | A hook that returns null observes the HTTP/2 output false. Verify null return and final output false. |
| API-TLS-W17a | MISSING | `api_request_https` | Assert CA path and verification flag forwarding through the capturing hook, including the initial false protocol flag for HTTP/2. |
| API-TLS-W17b | MISSING | `api_request_https_http2` | Assert CA path and verification flag forwarding through the capturing hook, including the initial false protocol flag for HTTP/2. |

The plain TLS string wrappers (`api_request_string_tls`, JSON delegation, bearer/basic fallback) do not initialize the status output before their required-argument guard. Preserve that untouched-output behavior in the invalid-argument tests; do not copy the HTTP/2 `used_http2` rule onto status. The HTTP/2 async wrappers currently only delegate to TLS async and initialize `used_http2` false; there is no asynchronous HTTP/2 negotiation result to assert.

## Additional TLS owner and worker cases

| ID | Status | Entry point | Required result |
|---|---|---|---|
| API-TLS-L18 | MISSING | `initialize(host, port, timeout)` | Duplicate configured initialization aborts on a valid active owner before host acquisition. |
| API-TLS-L19 | MISSING | `initialize(const api_tls_client&)` | A default source causes an abort before changing a distinct live destination. |
| API-TLS-L20 | MISSING | `initialize(api_tls_client&&)` | A default source causes an abort before changing a distinct live destination. |
| API-TLS-L21 | MISSING | `move` | A default source causes an abort before changing a distinct live destination via the named helper. |
| API-TLS-L22 | MISSING | `initialize(const api_tls_client&)` | A destroyed source propagates D to a fresh destination and leaves the source D. |
| API-TLS-L23 | MISSING | `initialize(api_tls_client&&)` | A destroyed source propagates D to a fresh destination and leaves the source D. |
| API-TLS-L24 | MISSING | `move` | A destroyed source propagates D and releases the prior resource of a distinct live destination exactly once. |
| API-TLS-L25 | MISSING | `initialize(const api_tls_client&)` | Self-copy initialization on an active owner leaves its existing SSL and socket owners unchanged. |
| API-TLS-L26 | MISSING | `initialize(api_tls_client&&)` | Self-rvalue initialization on an active owner leaves its existing SSL and socket owners unchanged. |
| API-TLS-L27 | MISSING | `move` | Named self-move on an active owner leaves its existing SSL and socket owners unchanged. |
| API-TLS-L28 | MISSING | `move` | Move a live owner into a destroyed destination and verify SSL/context identity and source D using the established local owner fixture. |
| API-TLS-L29 | MISSING | `initialize(const api_tls_client&)` | Reconnect to a cooperative local TLS server accepting two sessions. Verify direct copy can perform a request through a separate owned TLS session and the source remains usable. |
| API-TLS-A10 | MISSING | `request_async` | Deny the exact async_worker allocation after acquiring the client lock. Verify no worker is published, no callback runs, and the same client can submit a later request. |

## Existing coverage and exact failure exclusions

- `test_api_tls_client_reads_counted_responses_over_tls` covers a local in-memory established TLS peer, request serialization, fixed/chunked/binary response bodies, async success, moved-from state, and several parsing failures. It does not assert class request null-argument behavior, guard aborts, worker-allocation failure, or the listed wrappers' early-output rules.
- `test_api_tls_client_verifies_dns_and_ip_with_trusted_peer` covers positive DNS/IP verification and mismatch outcomes through cooperative TLS fixtures.
- `test_api_request_string_tls_success` covers one direct TLS wrapper success and caller-provided headers.
- `test_api_request_authorization_headers_across_transports` covers non-null TLS bearer/basic credentials and header append behavior. Its paired allocation-failure registration covers only plain Basic.
- API-TLS-F01–F05 in `api_tls_owner_failures.md` are the accepted exact move/thread-safety failure stages. Do not re-count their mutex allocation, mutex lock, or move rollback cases here. The exact owner failure rows are retained there.
- No portable deterministic seam was found for forcing OpenSSL `SSL_CTX_new`, trust-store load, `SSL_new`, certificate formatting, or native socket-connect failures at each internal stage. Do not invent per-native-call allocation rows without an injectable seam. The wrapper hook cases above use only the already-supported `api_transport_hooks` seam.

## Counts

**67 missing cases**, including **33 lifecycle or ownership cases** (owner L01–29 and configured initializer A01–04). There is **one new existing-body correction** for null host rejection. TLS async aliases and the previously recorded diagnostics fixture repair do not add new registrations. Local socket transfer in the historical API-04 scope remains open.
