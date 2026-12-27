# Parser HTTP document backend contracts

[Parser HTTP backends draft registrations](parser_http_drafts.md) are awaiting compilation and execution. The original audit follows.

The [backend implementation](../../Modules/Parser/parser_document_backend.cpp) and [registered backend tests](../../Test/Test/test_parser_document_backend.cpp) establish the conditional HTTP configuration and fixture transport paths. Use the existing compile-time stand-in transport and small ordinary payloads. Configuration and lifecycle tests only need the OpenSSL-enabled backend build. No live endpoint is involved.

## Receiver-state guards

Construct actual source and sink owners in the shared Windows child fixture. For D cases, initialize and explicitly destroy the real owner before invoking the selected public method. Call with valid ordinary configuration/data while keeping all companion data alive. Each ID selects one method and state; initialize twice independently for each type. Shared base lifecycle methods and the already counted no-op destroy variants have their existing IDs.

| ID | Receiver state | Concrete call |
|---|---|---|
| PHG-01U | U | `ft_http_document_source::configure` |
| PHG-01D | D | `ft_http_document_source::configure` |
| PHG-02U | U | `ft_http_document_source::get_host` |
| PHG-02D | D | `ft_http_document_source::get_host` |
| PHG-03U | U | `ft_http_document_source::get_path` |
| PHG-03D | D | `ft_http_document_source::get_path` |
| PHG-04U | U | `ft_http_document_source::get_port` |
| PHG-04D | D | `ft_http_document_source::get_port` |
| PHG-05U | U | `ft_http_document_source::is_ssl_enabled` |
| PHG-05D | D | `ft_http_document_source::is_ssl_enabled` |
| PHG-06U | U | `ft_http_document_source::read_all` |
| PHG-06D | D | `ft_http_document_source::read_all` |
| PHG-07U | U | `ft_http_document_sink::configure` |
| PHG-07D | D | `ft_http_document_sink::configure` |
| PHG-08U | U | `ft_http_document_sink::get_host` |
| PHG-08D | D | `ft_http_document_sink::get_host` |
| PHG-09U | U | `ft_http_document_sink::get_path` |
| PHG-09D | D | `ft_http_document_sink::get_path` |
| PHG-10U | U | `ft_http_document_sink::get_port` |
| PHG-10D | D | `ft_http_document_sink::get_port` |
| PHG-11U | U | `ft_http_document_sink::is_ssl_enabled` |
| PHG-11D | D | `ft_http_document_sink::is_ssl_enabled` |
| PHG-12U | U | `ft_http_document_sink::write_all` |
| PHG-12D | D | `ft_http_document_sink::write_all` |

| Single ID | Lifecycle outcome |
|---|---|
| PHG-13 | Source duplicate initialize aborts after a successful initialize. |
| PHG-14 | Sink duplicate initialize aborts after a successful initialize. |

## Ordinary configuration, locking, and transport fixture cases

| ID | Independent test |
|---|---|
| PHO-01 | Deny the new host string growth during source reconfiguration. Require old endpoint and SSL mode retained, then retry. |
| PHO-02 | Deny new port growth in source reconfiguration after successful staged host and path. Verify no endpoint component has been published. |
| PHO-03 | Deny new host string growth through the sink configuration entry point. |
| PHO-04 | Deny new port growth through the sink configuration entry point after staging host and path. |
| PHO-05 | Inject source configuration lock error with safety enabled. Require no staged allocation and old endpoint preserved. |
| PHO-06 | Inject sink configuration lock error with safety enabled. Require unchanged endpoint and normal retry. |
| PHO-07 | Inject first source read lock failure with valid configuration and a preseeded output. Require exact status, unchanged output, and no stand-in request. |
| PHO-08 | Inject sink write lock failure with valid configuration and ordinary payload. Require exact status and no stand-in request. |
| PHO-09 | Use an enabled source with an endpoint snapshot exceeding its inline storage. Deny only the snapshot allocation, require the exact status and unchanged old output. The current bounded-copy failure test uses the sink. |
| PHO-10 | Verify the synchronized source can capture an endpoint whose combined host/path/port storage is exactly 256 bytes without heap allocation for the endpoint. Use a transport fixture that checks bytes but supplies output via a prearranged allocation outside the endpoint tracking window. |
| PHO-11 | Use the same source with total storage 257 bytes, and observe exactly one 257-byte snapshot request before the transport fixture runs. |
| PHO-12 | Ask the stand-in sink transport to return a chosen ordinary I/O error after seeing the configured endpoint and exact input bytes. Require unchanged error forwarding. |
| PHO-13 | Configure the source with a valid host and an empty path. Require the exact invalid-state read result and unchanged caller output before transport. Existing unconfigured tests exercise the absent-host check first. |
| PHO-14 | Configure the sink with a valid host and an empty path. Require invalid state before any stand-in request. |

For PHO-01–04 use the [CMA test controller](../../Test/Test/test_cma_failure_injection.hpp) to target specific reallocations by their observed stage. The existing long-path case covers path growth during configure; it does not select host or port. For PHO-10/11 include each string terminator when setting lengths. Scope the observation to configuration capture and record it at transport entry before response assignment. This can be done without any live network I/O. Use valid configured endpoint strings and a [native child process](errno_diagnostic_cases.md) to isolate abort checks.

**Count.** 26 lifecycle guards and 14 ordinary cases. Existing binary and reentrant source fixture cases keep their original coverage.
