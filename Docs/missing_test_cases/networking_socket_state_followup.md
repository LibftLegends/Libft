# Networking socket receiver and configuration states

[Networking socket state boundaries draft registrations](networking_socket_state_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#networking_socket_state_followup-59) lists 59 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

The [socket baseline](networking_socket_transport.md) owns existing accepted copy/move success, duplicate initialization, and close postcondition cases. This companion inventories additional public state and targeted ownership paths. Use the [native child fixture](errno_diagnostic_cases.md) for abort assertions. U is default uninitialized and D is explicitly destroyed. Use valid small fixture buffers, initialized configuration and fixture-owned descriptors or an observed local socket stub.

## Receiver states

TCP rows apply to `ft_socket`, UDP rows to `udp_socket`, and FD rows to `ft_socket_handle`. The current TCP fixture uses explicit thread-safety setup before socket initialization, so the TCP cases preserve that setup and require safe cleanup. Safety queries can report false across inactive states without attempting to acquire a mutex. The UDP configured initializer opens a socket on an already initialized owner, while the TCP configured initializer initializes a fresh owner.

| ID | Status | Method | State | Test case |
|---|---|---|---|---|
| NET-TCP-01-U | MISSING | `send_data` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-01-D | MISSING | `send_data` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-02-U | MISSING | `send_data(file_descriptor)` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-02-D | MISSING | `send_data(file_descriptor)` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-03-U | MISSING | `send_all` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-03-D | MISSING | `send_all` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-04-U | MISSING | `receive_data` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-04-D | MISSING | `receive_data` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-05-U | MISSING | `close_socket` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-05-D | MISSING | `close_socket` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-06-U | MISSING | `broadcast_data` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-06-D | MISSING | `broadcast_data` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-07-U | MISSING | `broadcast_data(exception)` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-07-D | MISSING | `broadcast_data(exception)` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-08-U | MISSING | `disconnect_client` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-08-D | MISSING | `disconnect_client` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-09-U | MISSING | `disconnect_all_clients` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-09-D | MISSING | `disconnect_all_clients` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-10-U | MISSING | `get_client_count` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-10-D | MISSING | `get_client_count` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-11-U | MISSING | `is_client_connected` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-11-D | MISSING | `is_client_connected` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-12-U | MISSING | `get_file_descriptor` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-12-D | MISSING | `get_file_descriptor` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-13-U | MISSING | `get_address` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-13-D | MISSING | `get_address` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-14-U | MISSING | `join_multicast_group` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-14-D | MISSING | `join_multicast_group` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-TCP-15-U | MISSING | `enable_thread_safety` | U | Enable synchronization before setup and let the owner leave scope without opening a socket. Assert the acquired mutex is released. |
| NET-TCP-15-D | MISSING | `enable_thread_safety` | D | Enable synchronization after a prior destroy, then initialize the owner again. Verify the same installed mutex survives setup and is eventually released. |
| NET-TCP-16-U | MISSING | `disable_thread_safety` | U | Enable before socket setup, then explicitly disable without opening a socket. Assert one mutex release and preserved U state. |
| NET-TCP-16-D | MISSING | `disable_thread_safety` | D | Call on an explicitly destroyed owner with no installed mutex. Assert no-op and unchanged state before reuse. |
| NET-TCP-17-U | MISSING | `is_thread_safe` | U | Assert false and that the state query performs no allocation. |
| NET-TCP-17-D | MISSING | `is_thread_safe` | D | Assert false and that the state query performs no allocation. |
| NET-UDP-01-U | MISSING | `initialize(config)` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-01-D | MISSING | `initialize(config)` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-02-U | MISSING | `send_to` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-02-D | MISSING | `send_to` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-03-U | MISSING | `receive_from` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-03-D | MISSING | `receive_from` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-04-U | MISSING | `close_socket` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-04-D | MISSING | `close_socket` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-05-U | MISSING | `get_fd` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-05-D | MISSING | `get_fd` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-06-U | MISSING | `get_address` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-06-D | MISSING | `get_address` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-07-U | MISSING | `enable_thread_safety` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-07-D | MISSING | `enable_thread_safety` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-08-U | MISSING | `disable_thread_safety` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-08-D | MISSING | `disable_thread_safety` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-UDP-09-U | MISSING | `is_thread_safe` | U | Assert false and that the state query performs no allocation. |
| NET-UDP-09-D | MISSING | `is_thread_safe` | D | Assert false and that the state query performs no allocation. |
| NET-FD-01-U | MISSING | `reset` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-01-D | MISSING | `reset` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-02-U | MISSING | `close` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-02-D | MISSING | `close` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-03-U | MISSING | `is_valid` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-03-D | MISSING | `is_valid` | D | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-04-U | MISSING | `get` | U | Assert receiver lifecycle abort before any native call or output change. |
| NET-FD-04-D | MISSING | `get` | D | Assert receiver lifecycle abort before any native call or output change. |

## Configuration and transfer arguments

For receiver methods, initialize the receiver according to its own lifecycle. Keep nullable raw arguments separate from live objects with inactive states. Use a valid config everywhere except the one selected argument. A case must observe the named public entry point and the diagnostic for its rejected source or config.

| ID | Status | Method | Argument or source state | Test case |
|---|---|---|---|---|
| NET-CFG-01-U | MISSING | `ft_socket::initialize(config)` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-01-D | MISSING | `ft_socket::initialize(config)` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-02-U | MISSING | `udp_socket::initialize(config)` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-02-D | MISSING | `udp_socket::initialize(config)` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-03-U | MISSING | `ft_socket::join_multicast_group(config)` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-03-D | MISSING | `ft_socket::join_multicast_group(config)` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-04-U | MISSING | `socket_config_prepare_thread_safety` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-04-D | MISSING | `socket_config_prepare_thread_safety` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-05-U | MISSING | `socket_config_teardown_thread_safety` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-05-D | MISSING | `socket_config_teardown_thread_safety` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-06-U | MISSING | `socket_config_lock` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-06-D | MISSING | `socket_config_lock` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-07-U | MISSING | `socket_config_unlock` | U | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-CFG-07-D | MISSING | `socket_config_unlock` | D | Assert the configuration argument lifecycle abort before mutation, descriptor creation or output change. |
| NET-SRC-11 | MISSING | `SocketConfig` copy initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-12 | MISSING | `SocketConfig` rvalue initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-13 | MISSING | `SocketConfig` rvalue initializer | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-14 | MISSING | `SocketConfig` explicit move | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-15 | MISSING | `SocketConfig` explicit move | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-21 | MISSING | `ft_socket` copy initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-22 | MISSING | `ft_socket` rvalue initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-23 | MISSING | `ft_socket` rvalue initializer | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-24 | MISSING | `ft_socket` explicit move | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-25 | MISSING | `ft_socket` explicit move | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-31 | MISSING | `udp_socket` copy initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-32 | MISSING | `udp_socket` rvalue initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-33 | MISSING | `udp_socket` rvalue initializer | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-34 | MISSING | `udp_socket` explicit move | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-35 | MISSING | `udp_socket` explicit move | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-41 | MISSING | `ft_socket_handle` copy initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-42 | MISSING | `ft_socket_handle` rvalue initializer | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-43 | MISSING | `ft_socket_handle` rvalue initializer | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |
| NET-SRC-44 | MISSING | `ft_socket_handle` explicit move | U | Assert a source-state abort before a distinct live destination loses its prior state. |
| NET-SRC-45 | MISSING | `ft_socket_handle` explicit move | D | Assert successful destruction of a distinct live destination and propagation of destroyed source state. |

## Targeted mutex setup errors

| ID | Status | Test case |
|---|---|---|
| NET-SO01 | MISSING | Fail the TCP owner's recursive mutex object allocation. Observe the rejected allocation and require no-memory, no published mutex and successful retry. |
| NET-SO02 | MISSING | Fail TCP native mutex initialization after the candidate has been allocated. Observe the one-shot failure and release of the candidate, then retry. |
| NET-SO03 | MISSING | Fail the UDP owner's recursive mutex object allocation. Assert the exact object allocation, no published mutex and usable ownership state. |
| NET-SO04 | MISSING | Fail UDP native mutex initialization after the candidate has been allocated. Verify the setup error, candidate release and successful retry. |

These are separate from socket creation, descriptor transfer and platform I/O errors. The source currently checks receiver state for many I/O calls but generally reads configuration fields without a source-state guard. The `SocketConfig` lock helpers currently accept any non-null object without checking its state. Keep valid initialized compatibility calls unchanged. [TCP owner](../../Modules/Networking/networking_socket_class.cpp), [UDP owner](../../Modules/Networking/networking_setup_udp.cpp), [descriptor owner](../../Modules/Networking/networking_socket_handle.cpp), [configured multicast](../../Modules/Networking/networking_setup_server.cpp), [configuration helpers](../../Modules/Networking/networking_socket_config_thread_safety.cpp)

**Count.** 98 additional lifecycle or ownership cases. Native Windows execution is pending.
