# Plain API request follow-up inventory

[API plain requests draft registrations](api_plain_drafts.md) are awaiting compilation and execution. The original audit follows.

Source and test-body inventory for the synchronous plain HTTP request path, URL wrappers, transport hooks, HTTP header construction, content-length append, and resolver error mapping. TLS, async, retry-policy, metrics, pool, and signing cases are owned elsewhere and are omitted. Rows below are independent runnable specs; fixtures should use transport hooks and deterministic local allocations, with no external network dependency.

## Existing coverage checked

- `test_api_request_url.cpp`: parse HTTP/HTTPS defaults and explicit port, borrowed path identity, bad scheme; original path dispatch; long path no-allocation; host lengths 127/128 allocation boundary; ports 0 and 65535 through buffered/streaming hooks.
- `test_api_request_errors.cpp`: null host/method/path and null/malformed URL/null method are each asserted, though grouped in two bodies; known resolver code mappings and configuration-error classification are asserted. `test_api_request_set_resolve_error_handles_system_errno` does not assert mapped results; its Windows branch is only `FT_ASSERT_EQ(1, 1)`.
- `test_api_http_request_header.cpp`: wire format, JSON length, allocation-failure preservation for an initialized output, aliasing path from output, and a single write of header plus JSON.
- `test_api_content_length.cpp`: uninitialized output allocation failure, success auto-initialization, existing prefix, zero and full-width integer formatting.
- `test_api_http_plain.cpp`: one cross-thread hook replacement/snapshot test; it also checks `set(nullptr)` clears hooks. Existing-body assertions do not verify by-value hook-table copying after caller mutation or exact callback forwarding for all plain request entry points.
- `test_api_http_common.cpp`: existing HTTP framing, parsing, chunking, and JSON stream/measure cases were considered; rows below are limited to uncovered argument/output semantics and do not duplicate parser/chunk cases.

## Accepted missing cases

| ID | Independent test spec | Expected result / exact assertion | Existing seam / overlap |
|---|---|---|---|
| API-PL-01 | COVERED | Existing wire-format body starts with a default-constructed output and asserts the exact resulting header. | Ownership-producing output accepts U. |
| API-PL-02 | `api_http_build_request_header` with a destroyed output | Transfer the staged buffer into the output and verify the exact bytes and initialized state. | Document this adoption boundary; `ft_string_take_owned_buffer` initializes an inactive destination before adoption. |
| API-PL-03 | `api_http_build_authorization_headers` with uninitialized output and valid credentials, allocation permitted | Success and exact `Authorization` header. This is a deliberate output initialization path via `ft_string_take_owned_buffer`. | No direct API common authorization output-state test identified; authorization test suite covers content/signing behavior. |
| API-PL-04 | `api_http_build_authorization_headers` with initialized output and forced CMA failure | `FT_ERR_NO_MEMORY`; prior output remains byte-for-byte unchanged. | Distinct from request-header allocation failure because it exercises the authorization builder’s own owned-buffer commit. |
| API-PL-05 | `api_append_content_length_header` with a destroyed output | Verify reinitialization and exact content-length record. | The established output-producing path explicitly initializes an inactive output, with U success already tested. Document the U/D output exception. |
| API-PL-06 | `api_request_parse_url` with uninitialized `host` output | Expected abort because `api_internal.hpp` explicitly says host must be initialized; use abort shim. | Current URL tests initialize host; no receiver-state guard proof. |
| API-PL-07 | `api_request_parse_url` malformed URL with initialized outputs preloaded to sentinel values | Return `FT_ERR_INVALID_ARGUMENT`; preserve `host`, `path`, `port`, and `tls` exactly. | Implementation returns from split before assigning outputs. Existing bad-scheme assertion does not check output preservation. |
| API-PL-08 | `api_request_parse_url` valid URL whose host assignment fails under deterministic CMA cap | Return the string assignment error; preserve `path`, `port`, and `tls`; ensure no partial host result is exposed beyond `ft_string`’s documented failed-assignment state. | Existing 127/128 host boundary covers successful long assignment and allocation denial through URL dispatch, not parse-output failure preservation. |
| API-PL-09 | Plain `api_request_string_host` hook forwarding with one cooperative mock | Callback receives exact host, port, method, path, payload/header identities, timeout, retry pointer, and `user_data`; callback’s allocated body and status propagate unchanged. | Existing URL dispatch checks a subset of values and path identity; this directly covers host entrypoint forwarding. Use callback returning `cma_malloc`-owned body and free it in the test. |
| API-PL-10 | Plain host hook returns null and writes a distinctive status | Wrapper returns null and preserves the callback-written status exactly. | No explicit hook failure/status forwarding assertion identified. No network access. |
| API-PL-11 | `api_set_transport_hooks(&table)` then mutate caller’s table before query/request | Installed callback and `user_data` remain the copied original values; clearing removes it. | Existing snapshot test checks replacement across threads, not caller table lifetime/copy semantics. |
| API-PL-12 | CORRECTION | Replace vacuous checks in `test_api_request_set_resolve_error_handles_system_errno` with exact return assertions on platforms defining `EAI_SYSTEM`. Restore the prior native error before asserting. | On Windows SDKs without the constant, mark the branch unavailable. The platform-neutral fallback still has separate coverage. |
| API-PL-13 | `api_request_string_url` through a plain `http://` hook with status sentinel; hook returns null after setting status | Status written by callback propagates; verify original URL path pointer remains borrowed from URL buffer and host/port/method are expected. | Current original-path test returns a successful body and checks status, but does not check null-body status propagation or exact default port/host together. |
| API-PL-14 | `api_request_parse_url` with destroyed host output | Lifecycle abort before modifying primitive outputs on a valid URL. | The header explicitly requires an initialized host output. U uses its own registration. |
| API-PL-15 | `api_http_build_authorization_headers` with destroyed output | Transfer the staged buffer and verify initialized output and exact header. | The owned-buffer producer has the same U/D output contract as request-header construction. |

## Contract decisions

- Document the intentional output initialization of the header producers and content-length builder. Ordinary caller-prepared host output still requires an active string.
- `api_request_parse_url` is documented to require initialized host output. Primitive/reference outputs are only assigned after host assignment succeeds. Allocation-failure expectations for `ft_string::assign` should follow its own documented failure semantics.
- URL parser behavior for malformed ports, empty authority, uppercase schemes, query-only URLs, and scheme validation beyond `://` is not specified in the reviewed docs. No new contract tests are proposed for these implementation-shaped cases.

## Counts

**13 missing cases**, including five lifecycle or ownership cases (API-PL-02/05/06/14/15). API-PL-01 is covered. API-PL-12 is one existing-body correction and is excluded from new registrations.
