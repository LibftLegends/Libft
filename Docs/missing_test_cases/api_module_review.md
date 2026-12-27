# API broader review

**Writing progress**  All 404 accepted cases have registrations awaiting compilation and execution. The original ten fixture corrections and API-34 are drafted. Conditional AP-26 is supplemental and excluded from this total.

[API TLS copy draft registrations](api_copy_drafts.md) are awaiting compilation and execution. The original audit follows.

[API signing contracts draft registrations](api_signing_drafts.md) are awaiting compilation and execution. The original audit follows.

[API retry loopback draft registrations](api_retry_drafts.md) are awaiting compilation and execution. The original audit follows.

[API streaming and metrics draft registrations](api_metrics_drafts.md) are awaiting compilation and execution. The original audit follows.

[API promise and async draft registrations](api_async_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS owner failures draft registrations](api_owner_failures_drafts.md) are awaiting compilation and execution. The original audit follows.

[API core owners draft registrations](api_core_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS wrappers draft registrations](api_tls_wrappers_drafts.md) are awaiting compilation and execution. The original audit follows.

[API TLS owner boundaries draft registrations](api_tls_owner_drafts.md) are awaiting compilation and execution. The original audit follows.

[API plain requests draft registrations](api_plain_drafts.md) are awaiting compilation and execution. The original audit follows.

[API pool allocation failures draft registrations](api_pool_allocations_drafts.md) are awaiting compilation and execution. The original audit follows.

[API pool transfers draft registrations](api_pool_transfers_drafts.md) are awaiting compilation and execution. The original audit follows.

[API pool guards draft registrations](api_pool_guards_drafts.md) are awaiting compilation and execution. The original audit follows.

[API request arguments draft registrations](api_arguments_drafts.md) are awaiting compilation and execution. The original audit follows.

[API receiver guards draft registrations](api_receiver_drafts.md) are awaiting compilation and execution. The original audit follows.

The existing [streaming and retry inventory](api_lifecycle.md), [TLS lifecycle review](api_tls_lifecycle_followup.md), and [TLS owner failures](api_tls_owner_failures.md) contribute 56 accepted missing cases and one existing-body correction.

| Checklist | New cases | Lifecycle subset | Existing registrations to correct |
|---|---:|---:|---:|
| [Connection pool and handle](api_connection_pool_followup.md) | 43 | 41 | 0 |
| [Signing outputs and failure stages](api_request_signing_followup.md) | 24 | 6 | 3 |
| [Promises and async submission](api_promise_async_followup.md) | 42 | 8 | 3 |
| [Request handler and retry-policy boundaries](api_request_argument_state_followup.md) | 124 | 124 | 0 |
| [Plain request and output ownership](api_plain_request_followup.md) | 13 | 5 | 1 |
| [Retry, streaming and metrics](api_retry_streaming_followup.md) | 35 | 18 | 1 |
| [TLS client and wrappers](api_tls_broader_followup.md) | 67 | 33 | 1 |
| **Additional accepted cases** | **348** | **235** | **9** |

The module has 404 accepted missing cases, including 285 lifecycle or ownership cases, and ten existing-body corrections. TLS async wrapper aliases were removed from the new TLS count. Replacing a connected native TLS socket remains open under API-04, and the known OpenSSL diagnostics fixture repair remains tracked in the owner ledger.

The promise wrappers currently perform transport work before reaching an inherited lifecycle guard. The new receiver cases require an abort at the entry point even if the request would later fail. Three existing positive registrations also need explicit initialization. Signing outputs have a similar setup gap in three positive registrations. The native worker creation failure itself needs a deterministic test seam. The API inventory separately specifies the worker allocation failures that precede it. Request wrappers need to reject inactive retry policies and streaming handlers before entering a transport hook. Header builders that deliberately initialize their destination retain that output contract.
