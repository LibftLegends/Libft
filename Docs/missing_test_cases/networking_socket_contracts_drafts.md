# Networking socket ownership tests awaiting verification

43 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

NET-S24 refuses one specific close in a test build, keeping both live descriptors valid through the failed replacement. Move cases expect ownership transfer and a cleared source.

| Checklist | Registration |
| --- | --- |
| [NET-S01](networking_socket_transport.md) | [test_networking_socket_contract_config_self](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S02](networking_socket_transport.md) | [test_networking_socket_contract_config_dead_source](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S03](networking_socket_transport.md) | [test_networking_socket_contract_config_rvalue](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S04](networking_socket_transport.md) | [test_networking_socket_contract_config_move](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S05](networking_socket_transport.md) | [test_networking_socket_contract_config_fresh](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S06](networking_socket_transport.md) | [test_networking_socket_contract_config_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S07](networking_socket_transport.md) | [test_networking_socket_contract_tcp_copy](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S08](networking_socket_transport.md) | [test_networking_socket_contract_tcp_self_copy](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S09](networking_socket_transport.md) | [test_networking_socket_contract_tcp_dead_source](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S10](networking_socket_transport.md) | [test_networking_socket_contract_tcp_rvalue](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S11](networking_socket_transport.md) | [test_networking_socket_contract_tcp_self_move](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S12](networking_socket_transport.md) | [test_networking_socket_contract_tcp_replace](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S13](networking_socket_transport.md) | [test_networking_socket_contract_tcp_close](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S14](networking_socket_transport.md) | [test_networking_socket_contract_tcp_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S15](networking_socket_transport.md) | [test_networking_socket_contract_tcp_enable](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S16](networking_socket_transport.md) | [test_networking_socket_contract_tcp_disable](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S17](networking_socket_transport.md) | [test_networking_socket_contract_handle_invalid_duplicate](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S18](networking_socket_transport.md) | [test_networking_socket_contract_handle_self_copy](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S19](networking_socket_transport.md) | [test_networking_socket_contract_handle_dead_source](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S20](networking_socket_transport.md) | [test_networking_socket_contract_handle_empty_source](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S21](networking_socket_transport.md) | [test_networking_socket_contract_handle_rvalue](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S22](networking_socket_transport.md) | [test_networking_socket_contract_handle_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S23](networking_socket_transport.md) | [test_networking_socket_contract_handle_replace](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S24](networking_socket_transport.md) | [test_networking_socket_contract_handle_refused_close](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S25](networking_socket_transport.md) | [test_networking_socket_contract_handle_close](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S26](networking_socket_transport.md) | [test_networking_socket_contract_udp_config_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S27](networking_socket_transport.md) | [test_networking_socket_contract_udp_self_copy](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S28](networking_socket_transport.md) | [test_networking_socket_contract_udp_dead_source](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S29](networking_socket_transport.md) | [test_networking_socket_contract_udp_copy_empty](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S30](networking_socket_transport.md) | [test_networking_socket_contract_udp_rvalue](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S31](networking_socket_transport.md) | [test_networking_socket_contract_udp_self_move](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S32](networking_socket_transport.md) | [test_networking_socket_contract_udp_replace](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S33](networking_socket_transport.md) | [test_networking_socket_contract_udp_destroy](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S34](networking_socket_transport.md) | [test_networking_socket_contract_udp_destroy_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S35](networking_socket_transport.md) | [test_networking_socket_contract_udp_close](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S36](networking_socket_transport.md) | [test_networking_socket_contract_udp_twice](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S37](networking_socket_transport.md) | [test_networking_socket_contract_udp_enable](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S38](networking_socket_transport.md) | [test_networking_socket_contract_udp_disable](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S39](networking_socket_transport.md) | [test_networking_socket_contract_live_socketconfig_39](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S40](networking_socket_transport.md) | [test_networking_socket_contract_live_ft_socket_40](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S41](networking_socket_transport.md) | [test_networking_socket_contract_live_ft_socket_handle_41](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S42](networking_socket_transport.md) | [test_networking_socket_contract_live_ft_socket_handle_42](../../Test/Test/test_networking_socket_contracts.cpp) |
| [NET-S43](networking_socket_transport.md) | [test_networking_socket_contract_live_udp_socket_43](../../Test/Test/test_networking_socket_contracts.cpp) |
