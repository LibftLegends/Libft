# Networking broader review

The [socket and transport baseline](networking_socket_transport.md) and [HTTP/2 baseline](networking_http2.md) contribute 251 accepted cases. The checklists below add independent lifecycle, ownership and ordinary fault cases. They use local cooperative dependencies and targeted failure selectors.

| Checklist | Additional missing cases | Existing registrations to correct |
|---|---:|---:|
| [Socket receivers and configuration](networking_socket_state_followup.md) | 98 | 0 |
| [NAT traversal and relay ownership](networking_nat_followup.md) | 73 | 1 |
| [Experimental QUIC ownership](networking_quic_ownership_followup.md) | 37 | 1 |
| [Replication lifecycle](networking_replication_state_followup.md) | 108 | 0 |
| [Replication behavior](networking_replication_followup.md) | 26 | 1 |
| [TLS wrapper and provider failures](networking_tls_wrapper_followup.md) | 17 | 0 |
| [Event loop, DNS and simulator](networking_event_dns_followup.md) | 38 | 1 |
| [HTTP/2 facade and stream behavior](networking_http2_facade_followup.md) | 33 | 1 |
| [HTTP/1 and WebSocket operations](networking_http_ws_followup.md) | 27 | 2 |
| [HTTP/1 and WebSocket lifecycle](networking_http_ws_state_followup.md) | 112 | 0 |
| [Transport owners, adapters and argument states](networking_transport_lifecycle_followup.md) | 167 | 0 |
| **Verified additions** | **736** | **7** |

- Enforce receiver and argument state at public boundaries. Some socket paths read inactive configuration fields, and several replication and NAT owners return ordinary statuses where the lifecycle contract calls for an abort. [Socket state](networking_socket_state_followup.md), [replication lifecycle](networking_replication_state_followup.md), [NAT lifecycle](networking_nat_followup.md)
- Destroy the experimental session's four vector owners after clearing their contents. Clearing alone leaves the children initialized, which blocks reuse of the same session. Provider errors also need a coherent multi-output failure state. [Experimental session](networking_quic_ownership_followup.md), [TLS provider helpers](networking_tls_wrapper_followup.md)
- Observe the actual requested allocation rather than inferring it from a generic status. Cache-copy and queue fixtures must prove earlier work succeeded before the selected allocation is denied. [Loop, resolver and simulator](networking_event_dns_followup.md)

- Preserve ownership during a live HTTP or WebSocket move. The existing rvalue paths can destroy the source resource while leaving a destination with no connection or listener. [HTTP/WebSocket lifecycle](networking_http_ws_state_followup.md)

Networking has 987 accepted missing cases, including 736 additions in this review (629 lifecycle or ownership). Control operations on inactive transport receivers now have separate specifications. The datagram base interface has no readiness contract for concrete adapters passed polymorphically. Its argument-state design remains open. Unix backend evidence in this inventory is source-only. Production changes and native Windows verification remain pending.
