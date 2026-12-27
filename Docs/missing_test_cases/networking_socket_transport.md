# Networking lifecycle atomic count (transport + socket subset)

[Networking transport duplicate initialization draft registrations](networking_transport_duplicate_drafts.md) are awaiting compilation and execution. The original audit follows.

[Networking socket ownership draft registrations](networking_socket_contracts_drafts.md) are awaiting compilation and execution. The original audit follows.

Windows-native, count-only review of the six transport duplicate-initialize proposals plus `SocketConfig`, `ft_socket`, `ft_socket_handle`, and `udp_socket` additional lifecycle families. Compared public declarations, production implementations, and current FT_TEST bodies; read `Libft/AGENTS.md`. No source/test/build files changed and no tests/builds run.

## Contract rule used

The authoritative lifecycle section in `Libft/AGENTS.md` requires an abort on duplicate lifecycle initialization unless the class explicitly documents a different contract. The six owner initializers below currently return `FT_ERR_ALREADY_INITIALISED`, so the inventory records the required abort and the source mismatch. `ft_socket`, `SocketConfig`, `ft_socket_handle`, and `udp_socket` default `initialize()` already use the abort convention. The configured `udp_socket::initialize(config)` requires prior default initialization and documents `FT_ERR_ALREADY_INITIALISED` when its socket is already open.

## Transport: six verified one-test cases

Each row is one public method on one initialized instance. Production source explicitly returns `FT_ERR_ALREADY_INITIALISED`; no matching FT_TEST body asserts that result. Existing functional, move, reinitialize-after-destroy, or integration tests do not count as this assertion.

| ID | Method | Production behavior | Evidence checked |
|---|---|---|---|
| `NET-T01` | `networking_message_transport::initialize(config, io)` | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_message_transport.cpp:2636–2647`; declared in `message_transport.hpp`; no direct duplicate-init test body found in message transport suites. |
| `NET-T02` | `networking_message_connection::initialize()` | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_message_transport.cpp:1868–1871`; declaration in `message_transport.hpp`; tests operate through transport but do not assert this handle's duplicate init. |
| `NET-T03` | `networking_handshake::initialize(role, ...)` | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_handshake.cpp:110–116`; `networking_handshake.hpp`; state-machine/move tests do not assert duplicate init. |
| `NET-T04` | `networking_secure_channel::initialize_directional(...)` (also reached by ordinary `initialize`) | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_secure_channel.cpp:42–50`; public declaration in `networking_secure_channel.hpp`; rotation/auth tests do not assert duplicate init. |
| `NET-T05` | `networking_udp_datagram_io::initialize(config)` | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_message_transport.cpp:1704–1710`; declaration in `message_transport.hpp`; adapter functional tests do not assert duplicate init. |
| `NET-T06` | `networking_simulated_datagram_io::initialize(underlying, ...)` | Lifecycle abort before setup or replacement. Current source returns `FT_ERR_ALREADY_INITIALISED`. | `networking_simulator.cpp:52–58`; declaration in `networking_simulator.hpp`; simulation move/reuse tests do not assert duplicate init. |

**Transport subtotal: 6 MISSING.** Each native child test starts with a live owner and verifies the required lifecycle abort. Where an operation observer is available, check that the duplicate call never starts setup or changes existing ownership.

## Socket classes: stable one-behavior IDs

IDs below refine the temporary 24-family list to distinct state/result behaviors. The source-state triplets that were previously grouped are split. Distinct states (self, destroyed source, initialized-empty source) receive separate IDs. Each `MISSING` means a matching public method/result assertion was not found in the named/current networking test bodies; ordinary socket I/O is not lifecycle evidence.

| ID | One behavior for a future FT_TEST | Production contract / evidence | Status |
|---|---|---|---|
| `NET-S01` | `SocketConfig::initialize(const&)` self-copy | Self-copy returns success; `networking.cpp`; no assertion in `test_networking_socket_config.cpp`. | MISSING |
| `NET-S02` | Copy-initialize config from destroyed source | Destination becomes destroyed and returns success; same source; no assertion. | MISSING |
| `NET-S03` | `SocketConfig::initialize(&&)` transfers distinct initialized source and destroys source | Rvalue overload copies then destroys source; no body tests this overload. | MISSING |
| `NET-S04` | `SocketConfig::move` transfers distinct source and destroys source | Helper delegates to rvalue initialize; existing config tests cover self-move only. | MISSING |
| `NET-S05` | `SocketConfig::destroy()` on uninitialized object | No-op success; separate source state from repeated destroy on a destroyed object. | MISSING |
| `NET-S06` | `SocketConfig::destroy()` on destroyed object | Repeated destroy is no-op success; current destroy test checks only initialized-to-destroyed. | MISSING |
| `NET-S07` | `ft_socket::initialize(const&)` copies a distinct initialized source | Copies address/config state, does not duplicate descriptor; no direct lifecycle assertion. | MISSING |
| `NET-S08` | `ft_socket::initialize(const&)` self-copy | Success no-op; distinct from source-state propagation. | MISSING |
| `NET-S09` | `ft_socket::initialize(const&)` from destroyed source | Destination ends destroyed, success; no direct assertion. | MISSING |
| `NET-S10` | `ft_socket::initialize(&&)` distinct source transfer | Moves socket/connected state and clears source; no body directly calls rvalue overload. | MISSING |
| `NET-S11` | `ft_socket::move(self)` | Success no-op; no direct assertion. | MISSING |
| `NET-S12` | `ft_socket::move` into initialized destination | Destination cleanup plus ownership transfer; no lifecycle move body. | MISSING |
| `NET-S13` | `ft_socket::close_socket()` closes descriptor and leaves its descriptor invalid | Public method lifecycle result/postcondition is not asserted by concurrency tests. | MISSING |
| `NET-S14` | `ft_socket::close_socket()` repeated close | Close helper treats invalid descriptor as success; no explicit second-close assertion. | MISSING |
| `NET-S15` | `ft_socket` enable thread safety and query enabled state | Enable is idempotent; current concurrency body enables but does not assert `is_thread_safe()`. | MISSING |
| `NET-S16` | `ft_socket` disable thread safety and query disabled state | Disable is idempotent; no explicit disable/query-off assertion found. | MISSING |
| `NET-S17` | `ft_socket_handle::initialize_duplicate(invalid descriptor)` | Returns an error and leaves destroyed state; no failure-state body. | MISSING |
| `NET-S18` | `ft_socket_handle::initialize(const&)` self-copy | Success no-op; no assertion. | MISSING |
| `NET-S19` | Copy-initialize socket handle from destroyed source | Destination becomes destroyed; no assertion. | MISSING |
| `NET-S20` | Copy-initialize socket handle from initialized empty source | Produces initialized empty handle; distinct from destroyed source. | MISSING |
| `NET-S21` | `ft_socket_handle::initialize(&&)` transfers ownership and destroys source | `move()` tests do not invoke the overload directly. | MISSING |
| `NET-S22` | `ft_socket_handle::destroy()` repeated after initialized destroy | No-op success / no second close; current lifecycle tests destroy once. | MISSING |
| `NET-S23` | `ft_socket_handle::reset(new_descriptor)` replaces and owns new descriptor | Current reset body tests same-descriptor preservation only. | MISSING |
| `NET-S24` | `ft_socket_handle::reset` when closing old descriptor fails | Returns false and preserves old descriptor/state; no failure assertion found. | MISSING |
| `NET-S25` | `ft_socket_handle::close()` then assert invalid/closed state through `is_valid()` and `get()` | Guard permits queries while initialized even after fd close; no post-close query assertion. | MISSING |
| `NET-S26` | `udp_socket::initialize(config)` called a second time with live fd | Returns `FT_ERR_ALREADY_INITIALISED`; assert original fd/state preserved. No existing UDP FT_TEST makes a second configured call on a live socket. | MISSING |
| `NET-S27` | `udp_socket::initialize(const&)` self-copy | Success no-op; no assertion. | MISSING |
| `NET-S28` | Copy-initialize UDP socket from destroyed source | Destination becomes destroyed; no assertion. | MISSING |
| `NET-S29` | Copy-initialize UDP socket from initialized empty source | Produces initialized socket with no fd; distinct from destroyed source. | MISSING |
| `NET-S30` | `udp_socket::initialize(&&)` distinct source | Existing method calls copy-init then destroys source; no body calls overload. | MISSING |
| `NET-S31` | `udp_socket::move(self)` | Current move helper delegates to rvalue init; no self-move body. | MISSING |
| `NET-S32` | `udp_socket::move` into initialized destination | Destination cleanup/transfer behavior; no body asserts it. | MISSING |
| `NET-S33` | `udp_socket::destroy()` from initialized state | Assert fd invalid, connected false and destroyed-state result; current tests use fixture/destructor cleanup, not explicit postconditions. | MISSING |
| `NET-S34` | `udp_socket::destroy()` repeated after initialized destroy | No-op success; no repeated-destroy assertion. | MISSING |
| `NET-S35` | `udp_socket::close_socket()` then assert fd invalid/connection state | No explicit close postcondition assertion. | MISSING |
| `NET-S36` | `udp_socket::close_socket()` repeated close | No explicit second-close assertion. | MISSING |
| `NET-S37` | `udp_socket` enable thread safety and query enabled state | No direct UDP thread-safety lifecycle body. | MISSING |
| `NET-S38` | `udp_socket` disable thread safety and query disabled state | No direct UDP thread-safety lifecycle body. | MISSING |

**Socket subtotal: 43 MISSING, 0 PROVISIONAL** in the explicitly scoped rows above. `NET-01` (ft_socket duplicate default initialize abort) and `NET-02` (ft_socket destroy repeat) are already durable protocol IDs and intentionally excluded from the new subtotal. `NET-03` socket-handle destination-close failure is already covered and excluded.

## Combined exact subtotal and remaining scope

| Classification | Count |
|---|---:|
| New confirmed missing behaviors completed here | **49** (6 transport + 43 socket) |
| Provisional within completed subset | **0** |
| Existing durable overlapping rows excluded | 3 (NET-01, NET-02, NET-03; NET-03 is covered) |

This completes only the six transport guards and the 43 socket-family behaviors represented by the checked method ledger. It does not settle the transport ledger's repeat-destroy/reinitialize or duplicate-close candidates (NET-08/NET-10), nor broader `event_loop`, WebSocket, HTTP/2, NAT, QUIC or other Networking lifecycle surfaces. These remain outside this exact subtotal. The six transport guards all use returned `FT_ERR_ALREADY_INITIALISED`; socket `initialize()` no-argument methods that explicitly call `errno_abort_lifecycle` require abort cases if added later, while configured `udp_socket` duplicate setup is a returned error.

### Additional method-specific duplicate-initialize guards

The prior 38-row socket list omitted distinct initialize overloads because the source ledger focused other lifecycle paths. They are separate public methods and need separate runnable assertions; the existing durable `NET-01` only owns `ft_socket::initialize()` with no configuration. Production uses an abort guard for the first four listed default/handle/config paths and returns the documented error for the UDP configured operation.

| ID | One behavior | Production/result evidence | Status |
|---|---|---|---|
| `NET-S39` | `SocketConfig::initialize()` on initialized config | `networking.cpp`: `errno_abort_lifecycle`; no duplicate-init FT_TEST. | MISSING |
| `NET-S40` | `ft_socket::initialize(const SocketConfig&)` on initialized socket | `networking_socket_class.cpp`: `errno_abort_lifecycle`; distinct from already-counted NET-01 no-arg overload; no direct body. | MISSING |
| `NET-S41` | `ft_socket_handle::initialize()` on initialized handle | `networking_socket_handle.cpp`: `errno_abort_lifecycle`; no duplicate-init body. | MISSING |
| `NET-S42` | `ft_socket_handle::initialize_duplicate()` on initialized handle | Same implementation has its own initialized-state abort guard; distinct public entry point and no matching body. | MISSING |
| `NET-S43` | `udp_socket::initialize()` on initialized UDP object | `networking_setup_udp.cpp`: `errno_abort_lifecycle`; distinct from configured live-fd `NET-S26`; no duplicate-init body. | MISSING |

Revised socket subtotal: **43 MISSING, 0 PROVISIONAL**. Revised combined completed subset: **49 MISSING, 0 PROVISIONAL**. NET-01 remains excluded because the no-argument `ft_socket::initialize()` duplicate guard is already present in the durable ledger. Other overloads are counted once each because they are independently callable public entry points with separate guards.

Remaining in-scope review caveat: this completed subset atomizes every case listed by the existing socket method ledger and the five distinct duplicate-init entry points above. It does not claim exhaustive enumeration of all replacement-destination variants in copy/rvalue initialize overloads; those are not proposed as separate findings in the existing method ledger and should be a later targeted pass if the count is being expanded beyond these audited rows.
