# API Promise and Async Follow-up Inventory

[API promise and async draft registrations](api_async_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-to-test-body inventory for `api_promise`, the four promise wrappers, and asynchronous request submission/callback ownership. Read `Libft/AGENTS.md`, `Modules/API/README.md`, `promise.hpp`, `api_promise.cpp`, `api_request_async.cpp`, `api_request_tls.cpp`, and the targeted test bodies. Inventory only; no tests/builds or code changes were made.

## Existing verified bodies

| Existing registration | What its body verifies |
|---|---|
| `test_api_promise_publishes_text_and_json` | Non-TLS string and JSON promise success, response readiness/ownership, body contents, and status output. |
| `test_api_promise_tls_provider_behavior` | TLS string and JSON success when OpenSSL is enabled; unsupported-provider return-false/not-ready behavior otherwise. |
| `test_api_promise_releases_unpublished_response` | Successful transport followed by publication lock failure; response is not published and allocated response is freed. |
| `test_api_async_submit_snapshots_text_in_one_allocation` | Internal submit allocation boundary (one byte short fails; exact request storage succeeds), text snapshotting, and borrowed payload identity. |
| `test_api_async_measures_large_body_and_keeps_submitted_text` | Cooperative async fixture checks copied text, borrowed payload, callback response/status, and request sizing/timeouts. |
| `test_api_request_async_alloc_failure_sets_errno` | Public string async request-storage allocation failure returns false. |
| `test_api_request_async_missing_callback_sets_errno` | Public string async null callback returns false. |
| `test_api_request_async_success_resets_errno` | Public string async submission/error callback path resets errno. |

`api_lifecycle.md` covers streaming handler and retry-policy lifecycles, not these promise/async surfaces. README contract says failed submission starts no worker and invokes no callback; text fields are copied at submission, while payload and callback context remain borrowed until callback.

## Missing registrations

One row means one independent FT_TEST registration. Null-invalid rows must use an otherwise valid cooperative fixture and test one argument at a time; assert false and no callback. Do not combine independent failures in one registration.

| ID | Owner/entry point | Missing assertion | Evidence / boundary |
|---|---|---|---|
| AP-01 | `api_request_string_async` | Null `ip_address` returns false without callback. | Source has a distinct first-argument guard; existing body covers only null callback. |
| AP-02 | `api_request_string_async` | Null `method` returns false without callback. | Distinct guard branch. |
| AP-03 | `api_request_string_async` | Null `path` returns false without callback. | Distinct guard branch. |
| AP-04 | `api_request_json_async` | Null `ip_address` returns false without callback. | JSON entry point validates independently before allocating wrapper context. |
| AP-05 | `api_request_json_async` | Null `method` returns false without callback. | Distinct guard branch. |
| AP-06 | `api_request_json_async` | Null `path` returns false without callback. | Distinct guard branch. |
| AP-07 | `api_request_json_async` | Null JSON callback returns false without callback/context leak. | JSON-specific validation/allocation entry point is not covered by string callback case. |
| AP-08 | `api_request_string_tls_async` | Null host returns false without callback (OpenSSL-enabled build). | TLS source has its own host validation; provider-disabled code omits these guards and returns false unconditionally. |
| AP-09 | `api_request_string_tls_async` | Null method returns false without callback (OpenSSL-enabled build). | TLS distinct guard. |
| AP-10 | `api_request_string_tls_async` | Null path returns false without callback (OpenSSL-enabled build). | TLS distinct guard. |
| AP-11 | `api_request_string_tls_async` | Null callback returns false without callback (OpenSSL-enabled build). | TLS distinct guard. |
| AP-12 | `api_request_json_tls_async` | Null host returns false without callback/context leak (OpenSSL-enabled build). | JSON TLS validates before allocating wrapper context. |
| AP-13 | `api_request_json_tls_async` | Null method returns false without callback/context leak (OpenSSL-enabled build). | Distinct guard. |
| AP-14 | `api_request_json_tls_async` | Null path returns false without callback/context leak (OpenSSL-enabled build). | Distinct guard. |
| AP-15 | `api_request_json_tls_async` | Null JSON callback returns false without callback/context leak (OpenSSL-enabled build). | Distinct guard. |
| AP-16 | `api_request_json_async` | Exact wrapper-context allocation failure returns false, invokes no callback, and leaves no pending worker. | `cma_malloc(sizeof(api_json_async_data))` failure is separate from request block failure; no current public JSON async allocation-failure body. |
| AP-17 | `api_request_json_tls_async` | Exact wrapper-context allocation failure returns false, invokes no callback, and leaves no pending worker (OpenSSL-enabled build). | Separate TLS JSON allocation site. |
| AP-18 | `api_request_string_http2_async` | Non-null `used_http2` is initialized to false when argument validation rejects submission. | Wrapper explicitly initializes this output before delegation; no direct assertion. |
| AP-19 | `api_request_json_http2_async` | Non-null `used_http2` is initialized to false when argument validation rejects submission. | JSON HTTP2 wrapper output contract, independent entry point. |
| AP-20 | `api_request_string_tls_http2_async` | Non-null `used_http2` is initialized to false on rejected request, including unsupported-provider branch. | Explicit initialization precedes conditional provider path. |
| AP-21 | `api_request_json_tls_http2_async` | Non-null `used_http2` is initialized to false on rejected request, including unsupported-provider branch. | Explicit initialization precedes conditional provider path. |
| AP-22 | `api_request_string_http2_async` | Null `used_http2` is accepted without dereference while valid submission succeeds. | Optional output guard exists; directly test the null-output success path. |
| AP-23 | `api_request_json_http2_async` | Null `used_http2` is accepted without dereference while valid submission succeeds. | Optional output guard exists; distinct JSON entry point. |
| AP-24 | `api_request_string_tls_http2_async` | Null `used_http2` is accepted without dereference on a valid submission with an OpenSSL-enabled build. | Optional output guard and TLS provider branch. |
| AP-25 | `api_request_json_tls_http2_async` | Null `used_http2` is accepted without dereference on a valid submission with an OpenSSL-enabled build. | Distinct JSON TLS wrapper. |
| AP-26 (conditional) | `api_async_submit` / public string async | Worker launch failure frees copied request storage, returns false, and invokes no callback. | `ft_thread` construction/detach path catches `std::bad_alloc` and frees storage, but there is no deterministic thread-launch failure hook in the reviewed surface. Add only if the existing test seam can induce it deterministically; do not rely on resource exhaustion. |
| AP-27 | `api_request_json_async` | Underlying string submission rejection frees wrapper context and invokes no callback. | Source has explicit rollback after delegated false; current allocation-failure test is on string submission only. Exercise via deterministic failing async hook or request allocation controller. |
| AP-28 | `api_request_json_tls_async` | Underlying TLS string submission rejection frees wrapper context and invokes no callback (OpenSSL-enabled build). | Distinct TLS rollback path. |
| AP-29 | `api_request_string_async` | Async transport hook returning false does not cause a callback from the library and returns false unchanged. | Hook dispatch directly returns hook result; current bodies do not assert failed-hook lifecycle. |
| AP-30 | `api_request_string_tls_async` | TLS async transport hook returning false does not cause a callback from the library and returns false unchanged (OpenSSL-enabled build). | Separate TLS hook path. |
| AP-31 | `api_request_json_async` | Malformed response body still invokes callback with null parsed JSON and original status, and frees body/context. | JSON wrapper parses only when body is non-null and always invokes supplied callback when context/callback are intact. Current async body tests text callback only. |
| AP-32 | `api_request_json_async` | Null response body invokes callback once with null JSON and original status, then releases context. | Distinct wrapper branch from malformed non-null body. |
| AP-33 | `api_request_json_tls_async` | Null TLS response body invokes callback once with null JSON and original status, then releases context (OpenSSL-enabled build). | TLS JSON wrapper uses separate allocated context path. |

AP-01 through AP-33 contribute 32 missing registrations. AP-26 remains conditional. TLS-specific rows use the OpenSSL-enabled build unless the assertion explicitly covers the provider-disabled branch.

## Promise receiver and worker setup cases

Each wrapper inherits an explicit lifecycle from `ft_promise`. Its `request` must reject inactive receivers before the transport is entered. Today the wrapper can perform the request and only reaches the inherited guard during successful publication. A failing request skips that guard altogether. Use a valid local request and an observer on the cooperative transport hook. For the TLS cases, run the enabled-provider path and apply the same guard before the provider branch.

| ID | Entry point or site | Required assertion |
|---|---|---|
| AP-34U | `api_promise::request` | Default-constructed receiver aborts before invoking the JSON transport. |
| AP-34D | `api_promise::request` | Destroyed receiver aborts before invoking the JSON transport. |
| AP-35U | `api_string_promise::request` | Default-constructed receiver aborts before invoking the text transport. |
| AP-35D | `api_string_promise::request` | Destroyed receiver aborts before invoking the text transport. |
| AP-36U | `api_tls_promise::request` | Default-constructed receiver aborts before invoking the TLS JSON transport. |
| AP-36D | `api_tls_promise::request` | Destroyed receiver aborts before invoking the TLS JSON transport. |
| AP-37U | `api_tls_string_promise::request` | Default-constructed receiver aborts before invoking the TLS text transport. |
| AP-37D | `api_tls_string_promise::request` | Destroyed receiver aborts before invoking the TLS text transport. |
| AP-38 | Worker start payload allocation | Permit the async request storage allocation and deny the worker's `start_payload` allocation. Verify exact fault selection, false result, no callback and request storage released. |
| AP-39 | Worker shared ownership control block | Permit request storage and `start_payload` allocation and deny the allocation that throws `std::bad_alloc` in the `std::shared_ptr` constructor. Verify payload and request storage cleanup independently, and no callback. |

The three existing promise registrations need explicit inherited initialization before checking readiness, preparing thread safety, or calling a request. Their remaining assertions describe the intended behavior after the fixture is corrected.

**Count.** 42 missing cases, including eight lifecycle cases. Three existing test registrations need fixture corrections. AP-26 is held until the native launch failure can be injected independently of worker allocation failures.

## Promise request argument validation

Promise wrappers forward arguments to the synchronous API request functions. Their input-rejection behavior is not a promise-specific check, and current promise tests only cover valid response and publication-failure paths. Track argument rejection at the underlying request API owner; do not duplicate it as four more promise rows unless a promise-specific guarantee (for example status-output mutation or readiness after rejection) is explicitly required. For each of the four promise types, a failed request should leave the promise not-ready and must not publish ownership; source supports that by returning before `try_set_value`.

## Intentional output initialization and excluded cases

- The HTTP/2 async wrappers deliberately initialize a supplied `used_http2` output to `FT_FALSE` before delegation, including validation failure and unsupported TLS-provider return. The rows above test that defined output behavior. A null output pointer is intentionally optional and should not be rejected.
- Promise `status` is passed to the synchronous transport and is not initialized by `api_promise.cpp`; on a request failure the underlying API owns its status semantics. Do not assert a wrapper-invented sentinel.
- `payload`, `headers`, and `user_data` are optional borrowed inputs according to the public API shape; do not treat null as invalid or require deep-copy semantics. The text snapshot is covered by existing bodies.
- Detached worker creation failure is an implementation failure path but not countable as a deterministic test until an existing seam can induce it without exhausting OS resources. AP-26 is conditional on such a seam.
- No destructive, remote, or adversarial network fixture is needed; use the local transport hooks and deterministic allocators already present.
