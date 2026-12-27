# Networking NAT traversal lifecycle and local failures

[Networking NAT provider errors draft registrations](networking_nat_provider_errors_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking NAT lifecycle draft registrations](networking_nat_owners_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking NAT and relay receivers draft registrations](networking_nat_receivers_drafts.md) are awaiting compilation and execution. The original audit follows.

Use the cooperative fixture providers and memory relay from the existing suite. This inventory covers the public owners and defensive handling of ordinary mocked failures. Keep all endpoints fixture-owned. For lifecycle aborts, use the [native child fixture](errno_diagnostic_cases.md) and check the receiver or source diagnostic. U means default uninitialized. D means successfully initialized and explicitly destroyed.

## Traversal and relay adapter receiver states

| ID | Status | Method | State | Test case |
|---|---|---|---|---|
| NET-NR01-U | MISSING | `add_local_candidate` | U | Use a valid fixture candidate. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR01-D | MISSING | `add_local_candidate` | D | Use a valid fixture candidate. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR02-U | MISSING | `gather_candidates` | U | Use a cooperative local candidate provider. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR02-D | MISSING | `gather_candidates` | D | Use a cooperative local candidate provider. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR03-U | MISSING | `set_peer_ticket(ticket, now)` | U | Use a valid fixture ticket. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR03-D | MISSING | `set_peer_ticket(ticket, now)` | D | Use a valid fixture ticket. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR04-U | MISSING | `set_peer_ticket(ticket, now, verifier)` | U | Use a valid fixture ticket and cooperative verifier. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR04-D | MISSING | `set_peer_ticket(ticket, now, verifier)` | D | Use a valid fixture ticket and cooperative verifier. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR05-U | MISSING | `begin` | U | Use a local clock value and cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR05-D | MISSING | `begin` | D | Use a local clock value and cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR06-U | MISSING | `probe_next` | U | Use a local clock value and cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR06-D | MISSING | `probe_next` | D | Use a local clock value and cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR07-U | MISSING | `probe_batch` | U | Use a valid batch limit, cooperative recorder, and a seeded sent-count output. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR07-D | MISSING | `probe_batch` | D | Use a valid batch limit, cooperative recorder, and a seeded sent-count output. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR08-U | MISSING | `fallback_to_relay` | U | Use a local clock value and cooperative relay recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR08-D | MISSING | `fallback_to_relay` | D | Use a local clock value and cooperative relay recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR09-U | MISSING | `mark_direct_path_lost` | U | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR09-D | MISSING | `mark_direct_path_lost` | D | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR10-U | MISSING | `mark_relay_path_lost` | U | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR10-D | MISSING | `mark_relay_path_lost` | D | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR11-U | MISSING | `send_keepalive` | U | Use a cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR11-D | MISSING | `send_keepalive` | D | Use a cooperative probe recorder. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR12-U | MISSING | `mark_probe_success` | U | Use valid fixture endpoints and attempt metadata. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR12-D | MISSING | `mark_probe_success` | D | Use valid fixture endpoints and attempt metadata. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR13-U | MISSING | `get_selected_pair` | U | Use two seeded ordinary candidate outputs. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR13-D | MISSING | `get_selected_pair` | D | Use two seeded ordinary candidate outputs. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR14-U | MISSING | `needs_relay` | U | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR14-D | MISSING | `needs_relay` | D | Use a valid local clock value. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR15-U | MISSING | `has_direct_path` | U | Use no arguments. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR15-D | MISSING | `has_direct_path` | D | Use no arguments. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR16-U | MISSING | `using_relay` | U | Use no arguments. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NR16-D | MISSING | `using_relay` | D | Use no arguments. Require receiver abort before a callback, output change or ordinary state return. |
| NET-NA01-U | MISSING | `send_datagram` | U | Use a valid fixture endpoint and small buffer. Require receiver abort before returning an adapter result. |
| NET-NA01-D | MISSING | `send_datagram` | D | Use a valid fixture endpoint and small buffer. Require receiver abort before returning an adapter result. |
| NET-NA02-U | MISSING | `receive_datagram` | U | Use fixture output storage and seeded source and count. Require receiver abort before returning an adapter result. |
| NET-NA02-D | MISSING | `receive_datagram` | D | Use fixture output storage and seeded source and count. Require receiver abort before returning an adapter result. |
| NET-NA03-U | MISSING | `now_milliseconds` | U | Use a cooperative fixture clock. Require receiver abort before returning an adapter result. |
| NET-NA03-D | MISSING | `now_milliseconds` | D | Use a cooperative fixture clock. Require receiver abort before returning an adapter result. |

The overload without a verifier retains its unsupported result for live arguments. Its lifecycle guards should still enforce their public argument contract. The peer ticket's `is_initialised()` query is a lifecycle diagnostic and may be used in either inactive state.

## Ticket and owner transitions

| ID | Status | Test case |
|---|---|---|
| NET-NL01 | MISSING | Initialize a live peer ticket twice. Require lifecycle abort before replacing the vectors. |
| NET-NL02 | MISSING | Destroy a fresh peer ticket. Assert successful no-op and false state query. |
| NET-NL03 | MISSING | Destroy a peer ticket again after explicit destruction. Assert successful no-op and both vectors stably destroyed. |
| NET-NL04 | MISSING | Reinitialize a destroyed populated peer ticket. Assert empty candidate/signature vectors and reset peer and attempt metadata. |
| NET-NL05 | MISSING | Move from a distinct uninitialized peer ticket. Assert source-state lifecycle abort before destroying a live destination. |
| NET-NL06 | MISSING | Move from a distinct destroyed peer ticket into a live destination. Assert successful propagation and release of its previous vectors. |
| NET-NL07 | MISSING | Move a populated live ticket into a separate live destination. Verify the copied metadata, staged candidates, signature ownership and destroyed source. |
| NET-NL08 | MISSING | Self-move a live peer ticket. Assert preservation of the candidate and metadata values. |
| NET-NL09 | MISSING | Fail allocation of the copied signature when moving a ticket after candidate staging. Assert cleanup of the staged destination, destroyed destination and an unchanged usable source. |
| NET-NL10 | MISSING | Initialize a live traversal owner twice with ordinary positive inputs. Assert lifecycle abort before resetting a selected pair. |
| NET-NL11 | MISSING | Destroy a fresh traversal owner. Assert no-op success. |
| NET-NL12 | MISSING | Destroy an explicitly destroyed traversal owner. Assert no-op success and no adapter teardown call. |
| NET-NL13 | MISSING | Reinitialize a traversal owner after explicit destruction. Verify an empty selection and successful new cooperative setup. |
| NET-NL14 | MISSING | Move from a distinct uninitialized traversal owner. Require source-state lifecycle abort before any destination cleanup. |
| NET-NL15 | MISSING | Move from a distinct destroyed traversal owner. Require successful propagation and a destroyed destination. |
| NET-NL16 | MISSING | Move a live traversal owner with a selected fixture pair into an initialized destination. Assert exact state and ownership transfer, and a source that can be reinitialized. |
| NET-NL17 | MISSING | Self-move a traversal owner with a selected fixture pair. Assert no-op and pair preservation. |
| NET-NL18 | MISSING | Initialize a live relay adapter again. Require lifecycle abort before touching the adapter's existing relay. |
| NET-NL19 | MISSING | Destroy a fresh relay adapter. Assert successful no-op and no fixture close call. |
| NET-NL20 | MISSING | Destroy a relay adapter a second time. Verify the same relay is closed exactly once across both calls. |
| NET-NL21 | MISSING | Move from a distinct uninitialized relay adapter. Require abort before closing a destination's fixture relay. |
| NET-NL22 | MISSING | Move from a distinct destroyed relay adapter. Require destroyed-state propagation and one cleanup of the old destination. |
| NET-NL23 | MISSING | Move a live relay adapter into a distinct live destination. Confirm the former destination closes once, the source relinquishes the relay, and destination teardown closes the transferred relay once. |
| NET-NL24 | MISSING | Fail destination relay closure during a move using an ordinary local close fault. Require the exact error and unchanged source ownership. The current move ignores the teardown result. |
| NET-NL25 | MISSING | Pass an uninitialized ticket to the verifier overload on an initialized traversal owner. Assert an argument lifecycle abort before verifier dispatch. |
| NET-NL26 | MISSING | Pass a destroyed ticket to the verifier overload on an initialized traversal owner. Assert an argument lifecycle abort before verifier dispatch. |
| NET-NL27 | MISSING | Pass an uninitialized ticket to the overload without a verifier on an initialized traversal owner. Assert argument lifecycle abort before the unsupported-case return. |
| NET-NL28 | MISSING | Pass an explicitly destroyed ticket to the overload without a verifier on an initialized traversal owner. Assert argument lifecycle abort before the unsupported-case return. |

## Ordinary adapter outcomes

| ID | Status | Test case |
|---|---|---|
| NET-NO01 | MISSING | Fail candidate gathering from a local provider after it stages a valid candidate. Verify exact error, unchanged prior selection and release of the staged vector. |
| NET-NO02 | MISSING | Have a cooperative relay open return an ordinary connection failure. Assert the error is propagated, no relay path is selected and the original pair remains. |
| NET-NO03 | MISSING | Fail a keepalive send from a verified direct fixture path. Assert exact provider error and stable selection for a successful retry. |
| NET-NO04 | MISSING | Fail a relay datagram send with a cooperative adapter. Assert exact provider error and a successful retry without acquiring new relay ownership. |
| NET-NO05 | MISSING | Fail a relay datagram read through a cooperative adapter. Assert the returned error, zero byte count, and unchanged source endpoint. |
| NET-NO06 | MISSING | Fail explicit relay close in a local adapter fixture. Assert exact error and no duplicate close during destructor or subsequent destroy. |
| NET-NO07 | MISSING | Fail a later probe callback within a batch after one successful send. Assert the sent count reflects only completed work and a retry resumes from the remaining pair. |
| NET-NO08 | STRENGTHEN | In `test_networking_nat_relay_datagram_adapter_forwards_lifecycle`, assert exact close count and the receive-error output count and source preservation immediately. |

Existing NAT tests cover candidate limits, verifier rejection, expiry, ordinary paced probes, relay fallback and recovery. The relay record allocation failure and first-probe failure have separate registered fixtures. A documented policy is still needed for a provider that cannot release a resource before reporting failure on close. The ordinary close-error fixture can report its error after the mock has released the resource, so it checks state reporting without forcing unsafe lifetime assumptions. [Implementation](../../Modules/Networking/networking_nat_traversal.cpp), [NAT tests](../../Test/Test/test_networking_message_nat.cpp), [relay and transport fixtures](../../Test/Test/test_networking_message_transport.cpp), [allocation fault tests](../../Test/Test/test_networking_failure_injection.cpp)

**Count.** 73 additional cases, including 66 lifecycle or ownership cases and seven ordinary cases, plus one existing-body correction. Native execution is pending.
