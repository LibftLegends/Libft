# Networking event loop, DNS, and simulator follow-up

[Networking simulator draft registrations](networking_simulator_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking DNS draft registrations](networking_dns_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking event loop draft registrations](networking_event_loop_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source-to-test inventory, with Unix backend cases labeled as source-only pending platform execution. Scope is the public `event_loop`/UDP coordination API, `nw_poll` select/epoll/kqueue backends, DNS resolver functions, and `networking_simulated_datagram_io`. Reviewed `Libft/AGENTS.md`, the Networking socket/transport and HTTP/2 ledgers, relevant source and actual FT_TEST bodies. Socket/transport IDs (including simulator duplicate initialize `NET-T06`) are not duplicated. Fixtures are local loopback sockets, numeric addresses, deterministic CMA/test hooks, and in-memory datagram adapters. No hostile protocol data or external host dependency is proposed. No source, tests, builds, or rollups were changed or run.

## Event loop and UDP coordination

Existing `test_networking_event_loop.cpp` bodies cover initialization success, add allocation failure, missing socket removal, readiness and mixed interests, low-allocation paths, snapshot allocation recovery, interrupt/wakeup races, finite timeouts, single waiter, peer close, and UDP wait/read/write coordination. `test_networking_epoll_readiness.cpp` (Linux-only) covers duplicate descriptor filtering/readiness. `test_networking_kqueue_readiness.cpp` (Apple/BSD-only) covers duplicate readiness and one invalid-change error with `EBADF`. These backend bodies are excluded from native Windows execution counts except where the shared event-loop API uses Windows select.

| ID | Status | One independent test case and assertion | Evidence / fixture |
|---|---|---|---|
| NED-E01 | MISSING | `event_loop_initialize(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit null guard; no matching assertion. |
| NED-E02 | MISSING | `event_loop_destroy(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit null guard; no matching assertion. |
| NED-E03 | MISSING | Force first mutex allocation failure during `event_loop_initialize`; assert `FT_ERR_NO_MEMORY` and all partial mutex/backend/wakeup handles are absent or closed. | `event_loop_initialize` funnels setup through `event_loop_init`, which cleans earlier allocations on each failure. Use the CMA allocation limit at the mutex-allocation stage; existing setup body covers success only. |
| NED-E04 | MISSING | Destroy an initialized loop twice; assert success and cleared resource fields after both calls. | `event_loop_destroy` delegates to idempotent `event_loop_clear`; current tests clear/destroy once. |
| NED-E05 | MISSING | `event_loop_add_interest` rejects a nonnegative descriptor with zero interest bits, without changing registrations. | Source has an explicit interest-mask guard; current tests use valid masks. |
| NED-E06 | MISSING | `event_loop_remove_interest` rejects an unknown interest mask without changing a valid registration. | Separate public method and validation path. |
| NED-E07 | MISSING | `event_loop_wait` with null `event_count` returns `FT_ERR_INVALID_ARGUMENT` before changing event output. | Explicit internal guard; current wait tests use a valid count pointer. |
| NED-E08 | MISSING | `event_loop_wait` rejects timeout below -1 and sets a valid `event_count` to zero only according to the precondition ordering. | The timeout guard is explicit; check source ordering: invalid timeout returns before `*event_count = 0`, so sentinel count remains unchanged. |
| NED-E09 | MISSING | `event_loop_interrupt(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit guard; current interrupt tests use an initialized local loop. |
| NED-E10 | MISSING | `event_loop_prepare_thread_safety(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | Explicit guard; no direct null assertion. |
| NED-E11 | MISSING | `event_loop_lock(nullptr, ...)` returns `FT_ERR_INVALID_ARGUMENT` without reporting a lock acquired. | Valid output flag; explicit null receiver guard. |
| NED-E12 | MISSING | `udp_event_loop_wait_read(nullptr, valid_socket, timeout)` returns -1. | The UDP adapter's internal helper rejects a null loop; current tests use a live loop. |
| NED-E13 | MISSING | `udp_event_loop_wait_write(nullptr, valid_socket, timeout)` returns -1. | Independent public wrapper over the same helper and distinct direction. |
| NED-E14 | MISSING | `udp_event_loop_send` with null data and positive size returns -1 before waiting or sending. | Explicit guard; use local UDP socket and valid destination. |
| NED-E15 | MISSING | `udp_event_loop_receive` with null buffer and positive size returns -1 before waiting or receiving. | Explicit guard; use local bound UDP socket and valid output metadata. |
| NED-E16 | MISSING (Unix source-only) | `nw_poll` with a closed nonnegative descriptor fails and leaves that input descriptor unchanged on epoll. | Direct Linux backend currently has only the ready/duplicate case. Use a local socketpair, close one end, and assert error; no external resources. |
| NED-E17 | COVERED (Unix source-only) | kqueue poll preserves ready descriptors and reports `EBADF` for invalid change. | `test_networking_kqueue_preserves_readiness_and_change_errors` asserts the error and unchanged inputs. |
| NED-E18 | MISSING | Reject an unsupported interest flag on a valid local descriptor. | Test separately from the empty-mask case. |

## DNS resolver

Existing DNS tests use numeric loopback addresses, verify first/full-result cache agreement, exercise cache-storage allocation failure, and toggle shared/thread-local cache behavior. `test_networking_dns_clear_cache_resets_error_state` only calls clear; `test_networking_dns_set_error_unknown_status_maps_to_failed` only calls the setter and asserts `true`. `networking_push_failure` is currently a no-op and no public resolver-error query is declared, so error-state expectations cannot be observed through this API and are held separately.

| ID | Status | One independent test case and assertion | Evidence / fixture |
|---|---|---|---|
| NED-D01 | MISSING | Resolve with empty host into a prepopulated output vector; assert false and output cleared. | The current null-host test starts with empty output, so it does not assert cleanup. Empty host has a deterministic early-return path. |
| NED-D02 | MISSING | `networking_dns_resolve_first` on a deterministic resolver failure leaves a sentinel output address unchanged. | Use numeric-only flags with a nonnumeric host (no external lookup) and compare the full sentinel struct after false. |
| NED-D03 | MISSING | A nonempty output vector is cleared when numeric-only resolution fails for a nonnumeric host. | Distinct full-results API cleanup behavior; use a prepopulated vector and deterministic `AI_NUMERICHOST` failure. |
| NED-D04 | MISSING | `networking_resolved_address_to_string` formats a known IPv4 loopback address exactly as `127.0.0.1`. | No direct address-formatting FT_TEST body found; use an in-memory `sockaddr_in`. |
| NED-D05 | MISSING | `networking_resolved_address_to_string` formats a known IPv6 loopback address exactly as `::1`. | Separate family path; no DNS or network access required. |
| NED-D06 | MISSING | Address formatting rejects null buffer and leaves no output claim beyond the source's null guard. | Null buffer is an explicit invalid-pointer path; no direct assertion exists. |
| NED-D07 | MISSING | Address formatting rejects zero-size buffer and returns false with a valid non-null buffer. | Separate explicit size guard; source initializes `buffer[0]` only after this guard. |
| NED-D08 | MISSING | Address formatting rejects an unsupported address family and leaves an initialized output buffer empty. | Explicit family branch; construct a zeroed address with an unsupported family value. |
| NED-D09 | MISSING | Cached-address copy allocation failure returns false and leaves the destination vector empty. | Populate the cache from a cooperative resolver stub with enough ordinary addresses to exceed the output vector's inline capacity. Then deny the exact cached-result reserve. This differs from failure during cache insertion. |
| NED-D10 | HOLD | Assert DNS resolver error mapping after `networking_dns_set_error` or a failed lookup. | Current `networking_push_failure` discards the code and the header exposes no error getter; existing FT_TEST bodies do not observe a result. Do not invent a public assertion without an observable contract/seam. |
| NED-D11 | MISSING | Pass an uninitialized vector to the public full-results resolver. Require a lifecycle abort before a lookup. | This API clears and fills caller-owned initialized output. |
| NED-D12 | MISSING | Pass an explicitly destroyed vector to the public full-results resolver. Require a lifecycle abort before a lookup. | Use valid numeric loopback input and no external lookup. |

## Simulated datagram I/O

Existing `test_networking_message_simulation.cpp` covers deterministic latency/seeding, scripted outcomes, duplicate-ordinal precedence, corruption/duplication/MTU, pending and bandwidth limits, move of pending order, send failure recovery, and maximum jitter. `networking_socket_transport.md` already counts `networking_simulated_datagram_io::initialize(config)` duplicate initialization as `NET-T06`; it is excluded here.

| ID | Status | One independent test case and assertion | Evidence / fixture |
|---|---|---|---|
| NED-S01 | MISSING | Reject `loss_parts_per_million > 1,000,000` with `FT_ERR_CONFIGURATION`; then initialize with a valid config successfully. | Distinct configuration validation bound; no body covers invalid configuration. Use public behavior to establish state; simulator internals are not test-visible. |
| NED-S02 | MISSING | Reject `duplicate_parts_per_million > 1,000,000` with `FT_ERR_CONFIGURATION`. | Separate field guard. |
| NED-S03 | MISSING | Reject `corruption_parts_per_million > 1,000,000` with `FT_ERR_CONFIGURATION`. | Separate field guard. |
| NED-S04 | MISSING | Reject `reorder_parts_per_million > 1,000,000` with `FT_ERR_CONFIGURATION`. | Separate field guard. |
| NED-S05 | MISSING | Reject `maximum_datagram_size == 0` with `FT_ERR_CONFIGURATION`. | Separate explicit configuration invariant. |
| NED-S06 | MISSING | Reject `maximum_pending_datagrams == 0` with `FT_ERR_CONFIGURATION`. | Separate explicit configuration invariant. |
| NED-S07 | TRACKED | Covered by the planned NET-LM01-U case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S08 | TRACKED | Covered by the planned NET-LM02-U case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S09 | TRACKED | Covered by the planned NET-LM03-U case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S10 | TRACKED | Covered by the planned NET-LM04-U case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S11 | TRACKED | Covered by the planned NET-LM01-D case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S12 | TRACKED | Covered by the planned NET-LM02-D case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S13 | TRACKED | Covered by the planned NET-LM03-D case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S14 | TRACKED | Covered by the planned NET-LM04-D case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S15 | MISSING | Move an initialized simulator into itself and assert success/no-op with pending datagrams retained. | No self-move body found. |
| NED-S16 | MISSING | Move an initialized source into an initialized destination; destination's old queue is replaced and source becomes inactive. | Existing move body uses an uninitialized destination. Assert inactivity through public operations because simulator state is private. |
| NED-S17 | TRACKED | Covered by the planned NET-LX26 case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S18 | TRACKED | Covered by the planned NET-LX27 case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S19 | TRACKED | Covered by the planned NET-LX28 case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S20 | TRACKED | Covered by the planned NET-LX11 case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S21 | TRACKED | Covered by the planned NET-LX12 case in the transport lifecycle ledger. | Single authoritative test registration. |
| NED-S22 | STRENGTHEN | Extend `test_networking_simulator_and_nat_queues_fail_after_ordinal` by proving that the rejected script action is absent after the allocation fault. | The existing body already asserts exact queue failure and ordinal. |
| NED-S23 | MISSING | Inject simulator queue failure after constructing a pending packet; assert `send_datagram` returns `FT_ERR_NO_MEMORY`, packet is cleaned, and a later send/receive succeeds. | Same hook, but distinct datagram queue site and cleanup behavior. |
| NED-S24 | MISSING | Have an in-memory underlying adapter fail `receive_datagram`; assert simulator propagates its status and sets `received_size` to zero. | Existing adapter failure test exercises send failure only. |
| NED-S25 | COVERED | Failed underlying send is propagated and remaining pending packets are reconsidered after simulated time advances. | `test_networking_simulator_rechecks_remaining_datagrams_after_send_failure` checks failure status, queue progression, and retry delivery. |

## Counts and execution boundary

**Count.** 38 additional cases, including six lifecycle or ownership cases, and one existing-body correction. Thirteen simulator rows are tracked in [the transport lifecycle ledger](networking_transport_lifecycle_followup.md). Epoll and kqueue checks retain their source-only platform labels. The raw event-loop structure has explicit setup and cleanup functions.
