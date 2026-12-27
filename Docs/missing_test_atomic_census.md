# Atomic test-case census

**Windows regression run, 2026-12-27**  The unfiltered runner passed **25,390/25,390** registered tests and exited with code 0. This includes the legacy tests and all 164 CMA registrations. CMA also passed 164/164 under Ubuntu WSL. The Windows configuration lacked OpenSSL headers, so the four conditional OpenSSL test files were outside this run. The audit counts below track individual case review separately from platform execution.

**Written, awaiting verification**  [Game resistance](missing_test_cases/game_resistance_drafts.md) (4 drafted), [Encryption file and key](missing_test_cases/encryption_file_and_key_drafts.md) (18 drafted), [Encryption hmac stream](missing_test_cases/encryption_hmac_stream_drafts.md) (32 drafted), [Encryption digest provider](missing_test_cases/encryption_digest_provider_drafts.md) (14 drafted), [Encryption dispatch](missing_test_cases/encryption_dispatch_drafts.md) (22 drafted), [Encryption aead operations](missing_test_cases/encryption_aead_operations_drafts.md) (34 drafted), [Encryption aead provider](missing_test_cases/encryption_aead_provider_drafts.md) (23 drafted), [Encryption aead lifecycle](missing_test_cases/encryption_aead_lifecycle_drafts.md) (72 drafted), [Encryption rsa](missing_test_cases/encryption_rsa_drafts.md) (5 drafted), [Encryption hash](missing_test_cases/encryption_hash_drafts.md) (30 drafted), [Crypto backend](missing_test_cases/crypto_backend_drafts.md) (52 drafted), [Crypto cipher](missing_test_cases/crypto_cipher_drafts.md) (27 drafted), [Crypto session](missing_test_cases/crypto_session_drafts.md) (30 drafted), [Crypto primitives](missing_test_cases/crypto_primitives_drafts.md) (15 drafted), [Crypto sha256](missing_test_cases/crypto_sha256_drafts.md) (29 drafted), [Template vector](missing_test_cases/template_vector_drafts.md) (44 drafted), [Template container serialization](missing_test_cases/template_container_serialization_drafts.md) (44 drafted), [Template unique ptr](missing_test_cases/template_unique_ptr_drafts.md) (62 drafted), [Template sharedptr followup](missing_test_cases/template_sharedptr_followup_drafts.md) (46 drafted), [Template graph](missing_test_cases/template_graph_drafts.md) (48 drafted), [Template matrix](missing_test_cases/template_matrix_drafts.md) (56 drafted), [Template event emitter](missing_test_cases/template_event_emitter_drafts.md) (42 drafted), [Template pool](missing_test_cases/template_pool_drafts.md) (43 drafted), [Template string view](missing_test_cases/template_string_view_drafts.md) (56 drafted), [Template variant](missing_test_cases/template_variant_drafts.md) (40 drafted), [Template tuple](missing_test_cases/template_tuple_drafts.md) (38 drafted), [Template optional](missing_test_cases/template_optional_drafts.md) (39 drafted), [Template trie](missing_test_cases/template_trie_drafts.md) (33 drafted), [Template set](missing_test_cases/template_set_drafts.md) (40 drafted), [Template iterator](missing_test_cases/template_iterator_drafts.md) (31 drafted), [Template map followup](missing_test_cases/template_map_followup_drafts.md) (37 drafted), [Template unordered map iterators and proxy](missing_test_cases/template_unordered_nested_drafts.md) (37 drafted), [Template unordered map owner](missing_test_cases/template_unordered_owner_drafts.md) (54 drafted), [Template future void](missing_test_cases/template_future_void_drafts.md) (30 drafted), [Template future value](missing_test_cases/template_future_value_drafts.md) (28 drafted), [Template promise void](missing_test_cases/template_promise_void_drafts.md) (19 drafted), [Template promise value](missing_test_cases/template_promise_value_drafts.md) (24 drafted), [Template priority queue](missing_test_cases/template_priority_queue_drafts.md) (51 drafted), [Template circular buffer](missing_test_cases/template_circular_buffer_drafts.md) (42 drafted), [Template deque](missing_test_cases/template_deque_drafts.md) (50 drafted), [Template stack](missing_test_cases/template_stack_drafts.md) (39 drafted), [Template queue](missing_test_cases/template_queue_drafts.md) (46 drafted), [Template utility headers](missing_test_cases/template_utility_headers_drafts.md) (33 drafted), [Template result](missing_test_cases/template_result_drafts.md) (28 drafted), [Template function](missing_test_cases/template_function_drafts.md) (25 drafted), [Threading scheduler timers](missing_test_cases/threading_scheduler_timers_drafts.md) (19 drafted), [Threading scheduler submission](missing_test_cases/threading_scheduler_submission_drafts.md) (24 drafted), [Threading scheduler operations](missing_test_cases/threading_scheduler_operations_drafts.md) (9 drafted), [Threading scheduler lifecycle](missing_test_cases/threading_scheduler_lifecycle_drafts.md) (16 drafted), [Threading scheduled handle transfers](missing_test_cases/threading_handle_transfer_drafts.md) (27 drafted), [Threading scheduled state and handle lifecycle](missing_test_cases/threading_scheduled_owners_drafts.md) (66 drafted), [Threading scheduled record arguments](missing_test_cases/threading_scheduler_records_drafts.md) (16 drafted), [Threading thread start and transfer](missing_test_cases/threading_thread_transfer_drafts.md) (39 drafted), [Threading thread lifecycle](missing_test_cases/threading_thread_lifecycle_drafts.md) (36 drafted), [Threading RAII acquisitions and rollback](missing_test_cases/threading_raii_acquire_drafts.md) (21 drafted), [Threading RAII guard lifecycle](missing_test_cases/threading_raii_lifecycle_drafts.md) (34 drafted), [Threading guard arguments and release](missing_test_cases/threading_guard_release_drafts.md) (25 drafted), [Threading unique lock ownership](missing_test_cases/threading_unique_locks_drafts.md) (39 drafted), [Threading pool worker handoffs](missing_test_cases/threading_pool_workers_drafts.md) (10 drafted), [Threading pool resource failures](missing_test_cases/threading_pool_failures_drafts.md) (12 drafted), [Threading pool lifecycle and moves](missing_test_cases/threading_pool_lifecycle_drafts.md) (21 drafted), [Threading blocking queue parked consumers](missing_test_cases/threading_blocking_waiters_drafts.md) (5 drafted), [Threading blocking queue failure recovery](missing_test_cases/threading_blocking_faults_drafts.md) (16 drafted), [Threading blocking queue lifecycle and dispatch](missing_test_cases/threading_blocking_lifecycle_drafts.md) (32 drafted), [Threading waiter handoff and barrier](missing_test_cases/threading_handoff_drafts.md) (34 drafted), [Threading queue allocation and transfer](missing_test_cases/threading_queue_transfer_drafts.md) (13 drafted), [Threading concurrency lifecycle](missing_test_cases/threading_concurrency_lifecycle_drafts.md) (42 drafted), [Threading asynchronous cancellation](missing_test_cases/threading_async_cancellation_drafts.md) (16 drafted), [Threading cancellation owners](missing_test_cases/threading_cancellation_owners_drafts.md) (30 drafted), [Threading trace registry](missing_test_cases/threading_trace_registry_drafts.md) (21 drafted), [SCMA direct proxies](missing_test_cases/scma_direct_proxies_drafts.md) (4 drafted), [SCMA runtime](missing_test_cases/scma_runtime_drafts.md) (15 drafted), [CPP_class file owners](missing_test_cases/cpp_class_file_owners_drafts.md) (32 drafted), [CPP_class stream mutexes](missing_test_cases/cpp_class_stream_mutexes_drafts.md) (8 drafted), [CPP_class string transfers](missing_test_cases/cpp_class_string_transfers_drafts.md) (25 drafted), [CPP_class data buffer diagnostics](missing_test_cases/cpp_class_data_diagnostics_drafts.md) (15 drafted), [CPP_class data records and proxies](missing_test_cases/cpp_class_data_records_drafts.md) (19 drafted), [CPP_class data buffer lifecycle and locks](missing_test_cases/cpp_class_data_lifecycle_drafts.md) (26 drafted), [CPP_class data buffer ownership](missing_test_cases/cpp_class_data_ownership_drafts.md) (22 drafted), [CPP_class file stream copy](missing_test_cases/cpp_class_stream_copy_drafts.md) (16 drafted), [CPP_class file output streams](missing_test_cases/cpp_class_output_streams_drafts.md) (24 drafted), [CPP_class file operations](missing_test_cases/cpp_class_file_operations_drafts.md) (22 drafted), [CPP_class file lifecycle](missing_test_cases/cpp_class_file_lifecycle_drafts.md) (16 drafted), [CPP_class string input streams](missing_test_cases/cpp_class_string_input_drafts.md) (23 drafted), [CPP_class descriptor input streams](missing_test_cases/cpp_class_fd_input_drafts.md) (13 drafted), [CPP_class base input streams](missing_test_cases/cpp_class_input_streams_drafts.md) (20 drafted), [CPP_class string buffers](missing_test_cases/cpp_class_string_buffers_drafts.md) (33 drafted), [CPP_class number owners and queries](missing_test_cases/cpp_class_number_owners_drafts.md) (43 drafted), [CPP_class number formatting and serialization](missing_test_cases/cpp_class_number_formatting_drafts.md) (6 drafted), [CPP_class number arithmetic](missing_test_cases/cpp_class_number_arithmetic_drafts.md) (32 drafted), [CPP_class number arithmetic locks](missing_test_cases/cpp_class_number_arithmetic_locks_drafts.md) (21 drafted), [CPP_class number proxies](missing_test_cases/cpp_class_number_proxies_drafts.md) (21 drafted), [CPP_class bitset](missing_test_cases/cpp_class_bitset_followup_drafts.md) (37 drafted), [CPP_class string proxies](missing_test_cases/cpp_class_string_proxies_drafts.md) (24 drafted), [CPP_class string ownership](missing_test_cases/cpp_class_string_ownership_drafts.md) (27 drafted), [CPP_class string mutation results](missing_test_cases/cpp_class_string_mutation_results_drafts.md) (26 drafted), [CPP_class string boundaries](missing_test_cases/cpp_class_string_boundaries_drafts.md) (9 drafted), [CPP_class string accessors](missing_test_cases/cpp_class_string_accessors_drafts.md) (56 drafted), [Networking TLS wrappers](missing_test_cases/networking_tls_wrappers_drafts.md) (17 drafted), [Networking web recovery](missing_test_cases/networking_web_recovery_drafts.md) (7 drafted), [Networking web owner lifecycle](missing_test_cases/networking_web_owner_lifecycle_drafts.md) (21 drafted), [Networking simulator](missing_test_cases/networking_simulator_drafts.md) (10 drafted), [Networking DNS](missing_test_cases/networking_dns_drafts.md) (11 drafted), [Networking event loop](missing_test_cases/networking_event_loop_drafts.md) (17 drafted), [Networking NAT provider errors](missing_test_cases/networking_nat_provider_errors_drafts.md) (7 drafted), [Networking NAT lifecycle](missing_test_cases/networking_nat_owners_drafts.md) (28 drafted), [Networking NAT and relay receivers](missing_test_cases/networking_nat_receivers_drafts.md) (38 drafted), [Networking QUIC session ownership](missing_test_cases/networking_quic_drafts.md) (37 drafted), [Networking HTTP/2 facade and streams](missing_test_cases/networking_h2_facade_drafts.md) (33 drafted), [Networking transport cleanup and transfer](missing_test_cases/networking_transport_ownership_drafts.md) (42 drafted), [Networking transport duplicate initialization](missing_test_cases/networking_transport_duplicate_drafts.md) (6 drafted), [Networking transport public boundaries](missing_test_cases/networking_transport_public_drafts.md) (21 drafted), [Networking session lifecycle guards](missing_test_cases/networking_session_guards_drafts.md) (42 drafted), [Networking transport and adapter receivers](missing_test_cases/networking_transport_receivers_drafts.md) (62 drafted), [Networking socket ownership](missing_test_cases/networking_socket_contracts_drafts.md) (43 drafted), [Networking socket state boundaries](missing_test_cases/networking_socket_state_drafts.md) (39 drafted), [Networking HTTP/2 owner lifecycle](missing_test_cases/networking_h2_lifecycle_drafts.md) (103 drafted), [Networking HTTP/2 operation guards](missing_test_cases/networking_h2_ops_drafts.md) (98 drafted), [Networking HTTP and WebSocket lifecycle guards](missing_test_cases/networking_web_guards_drafts.md) (40 drafted), [Networking HTTP and WebSocket transfers](missing_test_cases/networking_web_transfers_drafts.md) (72 drafted), [Networking replication outcomes](missing_test_cases/networking_rep_outcomes_drafts.md) (26 drafted), [Networking replication arguments](missing_test_cases/networking_rep_arguments_drafts.md) (36 drafted), [Networking replication owners](missing_test_cases/networking_rep_owners_drafts.md) (18 drafted), [Networking replication receivers](missing_test_cases/networking_rep_receivers_drafts.md) (54 drafted), [Math dual number and spline owners](missing_test_cases/math_owner_transfers_drafts.md) (45 drafted), [Math big number wrappers](missing_test_cases/math_big_wrappers_drafts.md) (62 drafted), [Math linear algebra mutex management](missing_test_cases/math_linear_mutex_drafts.md) (21 drafted), [Math polynomial and spline guards](missing_test_cases/math_polynomial_guards_drafts.md) (24 drafted), [Math transform and interval boundaries](missing_test_cases/math_transforms_drafts.md) (14 drafted), [Math spline ownership](missing_test_cases/math_spline_drafts.md) (45 drafted), [Math FFT and convolution](missing_test_cases/math_spectral_drafts.md) (41 drafted), [Math roll allocation](missing_test_cases/math_roll_allocation_drafts.md) (17 drafted), [Math roll expressions and helpers](missing_test_cases/math_roll_boundaries_drafts.md) (27 drafted), [Math integer classification](missing_test_cases/math_integer_drafts.md) (1 drafted), [Math statistics](missing_test_cases/math_statistics_drafts.md) (13 drafted), [Math automatic differentiation failures](missing_test_cases/math_ad_faults_drafts.md) (23 drafted), [Math automatic differentiation results](missing_test_cases/math_ad_results_drafts.md) (16 drafted), [Math automatic differentiation guards](missing_test_cases/math_ad_guards_drafts.md) (40 drafted), [Math dual number proxy](missing_test_cases/math_proxy_drafts.md) (18 drafted), [Math owner locks](missing_test_cases/math_transfer_drafts.md) (19 drafted), [Math single locks and transforms](missing_test_cases/math_unary_drafts.md) (30 drafted), [Math binary lock errors](missing_test_cases/math_binary_drafts.md) (45 drafted), [Geometry lock tracker](missing_test_cases/geometry_tracker_drafts.md) (2 drafted), [CLI completion](missing_test_cases/cli_completion_drafts.md) (3 drafted), [API TLS copy](missing_test_cases/api_copy_drafts.md) (1 drafted), [API signing contracts](missing_test_cases/api_signing_drafts.md) (24 drafted), [API retry loopback](missing_test_cases/api_retry_drafts.md) (4 drafted), [API streaming and metrics](missing_test_cases/api_metrics_drafts.md) (31 drafted), [API promise and async](missing_test_cases/api_async_drafts.md) (42 drafted), [API TLS owner failures](missing_test_cases/api_owner_failures_drafts.md) (11 drafted), [API core owners](missing_test_cases/api_core_drafts.md) (45 drafted), [API TLS wrappers](missing_test_cases/api_tls_wrappers_drafts.md) (28 drafted), [API TLS owner boundaries](missing_test_cases/api_tls_owner_drafts.md) (38 drafted), [API plain requests](missing_test_cases/api_plain_drafts.md) (13 drafted), [API pool allocation failures](missing_test_cases/api_pool_allocations_drafts.md) (2 drafted), [API pool transfers](missing_test_cases/api_pool_transfers_drafts.md) (18 drafted), [API pool guards](missing_test_cases/api_pool_guards_drafts.md) (23 drafted), [API request arguments](missing_test_cases/api_arguments_drafts.md) (82 drafted), [API receiver guards](missing_test_cases/api_receiver_drafts.md) (42 drafted), [Application login and signal transactions](missing_test_cases/application_transactions_drafts.md) (20 drafted), [Application scratch cleanup](missing_test_cases/application_scratch_drafts.md) (3 drafted), [Application session and audit queries](missing_test_cases/application_queries_drafts.md) (15 drafted), [Application accounts and approvals](missing_test_cases/application_accounts_drafts.md) (21 drafted), [Application service resource boundaries](missing_test_cases/application_service_resources_drafts.md) (21 drafted), [Application service transitions](missing_test_cases/application_service_transitions_drafts.md) (32 drafted), [Application service receiver guards](missing_test_cases/application_service_guards_drafts.md) (66 drafted), [Application settings transitions](missing_test_cases/application_settings_transitions_drafts.md) (57 drafted), [Application settings receiver guards](missing_test_cases/application_settings_guards_drafts.md) (34 drafted), [PThread lock tracking](missing_test_cases/pthread_tracking_drafts.md) (22 drafted), [PThread native rwlock boundaries](missing_test_cases/pthread_native_drafts.md) (17 drafted), [PThread rwlock and buffer outcomes](missing_test_cases/pthread_buffers_drafts.md) (44 drafted), [PThread synchronization outcomes](missing_test_cases/pthread_synchronization_drafts.md) (12 drafted), [PThread condition variable boundaries](missing_test_cases/pthread_condition_drafts.md) (24 drafted), [PThread cancel forwarding](missing_test_cases/pthread_cancel_drafts.md) (2 drafted), [PThread thread start](missing_test_cases/pthread_start_drafts.md) (5 drafted), [PThread join and detach](missing_test_cases/pthread_joins_drafts.md) (13 drafted), [PThread async submission](missing_test_cases/pthread_async_drafts.md) (3 drafted), [PThread workspace lifetime](missing_test_cases/pthread_workspace_drafts.md) (9 drafted), [PThread mutex utilities](missing_test_cases/pthread_mutex_drafts.md) (7 drafted), [PThread atomic and current thread utilities](missing_test_cases/pthread_utilities_drafts.md) (13 drafted), [Storage disk failures](missing_test_cases/storage_disk_drafts.md) (5 drafted), [Storage worker transitions](missing_test_cases/storage_workers_drafts.md) (14 drafted), [Storage mutex setup](missing_test_cases/storage_mutex_drafts.md) (9 drafted), [Storage transaction staging](missing_test_cases/storage_staging_drafts.md) (4 drafted), [Storage transfer faults](missing_test_cases/storage_transfer_faults_drafts.md) (6 drafted), [Storage replication and counter transactions](missing_test_cases/storage_listeners_drafts.md) (15 drafted), [Storage persistence boundaries](missing_test_cases/storage_persistence_drafts.md) (8 drafted), [Storage snapshot boundaries](missing_test_cases/storage_snapshots_drafts.md) (10 drafted), [Storage local operations](missing_test_cases/storage_local_drafts.md) (16 drafted), [Storage transaction inputs](missing_test_cases/storage_transaction_inputs_drafts.md) (14 drafted), [Storage store transitions](missing_test_cases/storage_store_transitions_drafts.md) (15 drafted), [Storage entry transitions](missing_test_cases/storage_entry_transitions_drafts.md) (26 drafted), [Storage records and entry arguments](missing_test_cases/storage_records_drafts.md) (8 drafted), [Storage argument states](missing_test_cases/storage_arguments_drafts.md) (38 drafted), [Parser argument guards](missing_test_cases/parser_argument_drafts.md) (43 drafted), [Parser allocation and partial writes](missing_test_cases/parser_allocation_drafts.md) (21 drafted), [Parser owner states](missing_test_cases/parser_owner_drafts.md) (45 drafted), [Parser I/O and assignment](missing_test_cases/parser_io_drafts.md) (25 drafted), [Parser HTTP backends](missing_test_cases/parser_http_drafts.md) (40 drafted), [Parser local backends](missing_test_cases/parser_local_drafts.md) (53 drafted), [Parser schemas and reports](missing_test_cases/parser_schema_drafts.md) (73 drafted), [Parser DOM operations](missing_test_cases/parser_dom_drafts.md) (44 drafted), [Logger workers](missing_test_cases/logger_worker_drafts.md) (9 drafted), [Logger files](missing_test_cases/logger_file_drafts.md) (24 drafted), [Logger remote sinks](missing_test_cases/logger_remote_drafts.md) (12 drafted), [Logger dispatch](missing_test_cases/logger_dispatch_drafts.md) (16 drafted), [Logger contention](missing_test_cases/logger_contention_drafts.md) (6 drafted), [Logger formatting](missing_test_cases/logger_format_drafts.md) (24 drafted), [Logger lifetime failures](missing_test_cases/logger_lifetime_drafts.md) (8 drafted), [Logger instance locks](missing_test_cases/logger_instance_drafts.md) (33 drafted), [Logger record mutexes](missing_test_cases/logger_mutex_drafts.md) (40 drafted), [Logger transitions](missing_test_cases/logger_transition_drafts.md) (24 drafted), [Logger arguments](missing_test_cases/logger_argument_drafts.md) (36 drafted), [DUMB playback](missing_test_cases/dumb_playback_drafts.md) (27 drafted), [DUMB rendering](missing_test_cases/dumb_render_drafts.md) (42 drafted), [DUMB console, controls and files](missing_test_cases/dumb_io_drafts.md) (27 drafted), [DUMB audio and WAV](missing_test_cases/dumb_audio_drafts.md) (77 drafted), [JSON bridge and serialization](missing_test_cases/json_bridge_drafts.md) (16 drafted), [JSON tree helpers and free I/O](missing_test_cases/json_tree_drafts.md) (32 drafted), [JSON document lifecycle](missing_test_cases/json_document_drafts.md) (44 drafted), [JSON document locks and I/O](missing_test_cases/json_document_io_drafts.md) (39 drafted), [JSON streaming](missing_test_cases/json_stream_drafts.md) (28 drafted), [JSON schema and migrations](missing_test_cases/json_schema_drafts.md) (24 drafted), [RNG engine and wrappers](missing_test_cases/rng_provider_drafts.md) (16 drafted), [RNG core](missing_test_cases/rng_core_drafts.md) (23 drafted), [RNG deck and loot](missing_test_cases/rng_owner_drafts.md) (134 drafted), [RNG stream lifecycle](missing_test_cases/rng_stream_drafts.md) (28 drafted), [RNG samplers](missing_test_cases/rng_sampler_drafts.md) (68 drafted), [RNG distributions and split seeds](missing_test_cases/rng_numeric_drafts.md) (42 drafted), [HTML documents](missing_test_cases/html_document_drafts.md) (96 drafted)

**Verified batches**  [Compatebility macOS rendering](missing_test_cases/compat_render_drafts.md) (8 verified), [HTML trees and writers](missing_test_cases/html_tree_batch.md) (74 verified and two existing tests strengthened), [ReadLine complete index](missing_test_cases/readline_final_batch.md) (41 further cases, 214 verified overall), [ReadLine state and registry](missing_test_cases/readline_state_batch.md) (102 verified and one existing test strengthened), [ReadLine scripted input](missing_test_cases/readline_script_batch.md) (45 verified and four fixture repairs), [ReadLine Unicode helpers](missing_test_cases/readline_unicode_batch.md) (26 verified), [GetNextLine file wrappers](missing_test_cases/get_next_line_wrapper_batch.md) (18 verified), [GetNextLine read failures](missing_test_cases/get_next_line_read_batch.md) (7 verified), [GetNextLine cache](missing_test_cases/get_next_line_cache_batch.md) (13 verified plus two support cases), [GetNextLine files](missing_test_cases/get_next_line_file_batch.md) (29 verified), [GetNextLine streams](missing_test_cases/get_next_line_stream_batch.md) (29 verified), [Time parser](missing_test_cases/time_parser_batch.md) (25 verified), [Time owners](missing_test_cases/time_owner_batch.md) (66 verified), [Time display](missing_test_cases/time_display_batch.md) (13 verified), [Timer, FPS and wall clock](missing_test_cases/time_pacing_batch.md) (27 verified), [Clock and timezone](missing_test_cases/time_clock_batch.md) (29 verified), [Time calendar](missing_test_cases/time_calendar_batch.md) (18 verified), [Time trace](missing_test_cases/time_trace_batch.md) (13 verified), [GPGR windows](missing_test_cases/gpgr_window_batch.md) (39 verified), [GPGR shaders and loader](missing_test_cases/gpgr_shader_batch.md) (8 verified), [Scripting](missing_test_cases/scripting_batch.md) (151 verified), [Observability](missing_test_cases/observability_batch.md) (87 verified), [Native entropy](missing_test_cases/compat_entropy_batch.md) (18 verified), [Socket adapters](missing_test_cases/compat_socket_batch.md) (20 verified), [CrossProcess and compatibility wrappers](missing_test_cases/cross_process_batch.md) (48 verified), [Software windows](missing_test_cases/compat_render_batch.md) (20 verified, eight open for macOS), [Sound devices](missing_test_cases/compat_sound_batch.md) (20 verified, ten pending macOS), [Native input controls](missing_test_cases/compat_controls_batch.md) (22 verified, four pending macOS), [Stack traces and syslog](missing_test_cases/compat_diagnostics_batch.md) (37 verified, three pending macOS), [Thread waits and wakes](missing_test_cases/compat_wait_batch.md) (23 verified, 16 pending native runs), [Terminal I/O](missing_test_cases/compat_terminal_batch.md) (30 verified), [Time and service](missing_test_cases/compat_time_service_batch.md) (36 verified), [Mapped storage and system queries](missing_test_cases/compat_mapped_query_batch.md) (44 verified and five awaiting macOS), [Environment variable helpers](missing_test_cases/compat_environment_batch.md) (six planned and one additional), [File I/O and memory protection](missing_test_cases/compat_io_batch.md) (31 planned, three additional and one duplicate reconciled), [Canonical paths and translation](missing_test_cases/compat_paths_batch.md) (19 planned and three additional), [Directory and temporary paths](missing_test_cases/compat_directory_batch.md) (29 verified and one pending native execution), [File metadata and mutations](missing_test_cases/compat_file_ops_batch.md) (38 planned and three additional), [Native watcher](missing_test_cases/compat_file_watch_batch.md) (16 verified and four simulation-only), [File resolution](missing_test_cases/file_resolution_batch.md) (6 and one duplicate reconciled), [Watcher workers](missing_test_cases/file_watch_worker_batch.md) (11), [File watcher and copy](missing_test_cases/file_watch_copy_batch.md) (64), [File public API](missing_test_cases/file_public_implementation_batch.md) (40 including two POSIX-only), [File](missing_test_cases/file_implementation_batch.md) (44 planned and three splits), [Filesystem](missing_test_cases/filesystem_implementation_batch.md) (79), [Regex](missing_test_cases/regex_implementation_batch.md) (71 new and one standalone), [System_utils regressions](missing_test_cases/system_utils_implementation_batch.md) (128 plus eight locale cases listed separately), [Advanced and System_utils locale](missing_test_cases/advanced_case_index.md) (82 and eight), [Analytics](missing_test_cases/analytics_implementation_batch.md) (173 planned and one additional), [Buffer](missing_test_cases/buffer_implementation_batch.md) (219 planned and two additional), [Command](missing_test_cases/command_implementation_batch.md) (28 planned and three corrections), [Compression](missing_test_cases/compression_implementation_batch.md) (124 and 17 corrections), [Config](missing_test_cases/config_implementation_batch.md) (119 and two coverage repairs), [Debug](missing_test_cases/debug_implementation_batch.md) (24), [Encoding](missing_test_cases/encoding_implementation_batch.md) (105 and five corrections), [Printf](missing_test_cases/printf_implementation_batch.md) (69 planned, one additional and one correction), [Sink](missing_test_cases/sink_implementation_batch.md) (13), [URI](missing_test_cases/uri_implementation_batch.md) (93 and three earlier tests strengthened), [Voxel](missing_test_cases/voxel_implementation_batch.md) (710 planned and eight corrections).

**Game and CardGame progress**  The [CardGame tracker](missing_test_cases/cardgame_module_review.md) records all 990 planned cases and seven corrections complete. The [1,000-test batch](missing_test_cases/game_cardgame_1000_implementation_batch.md) covers 598 Game cases, two remaining CardGame tests and 400 additional gameplay tests. The [second batch](missing_test_cases/game_cardgame_second_1000_implementation_batch.md) adds 57 planned Game cases, 143 graph tests and 800 additional CardGame tests. [Game](missing_test_cases/game_module_review.md) now has 1,421 of 1,425 planned cases implemented after the [spatial and inventory batch](missing_test_cases/game_spatial_inventory_regression_batch.md). The original totals below describe audit scope.

**Status: broader review complete.** The [review checkpoint](review_checkpoint.md) gives the independently specified additions and named existing-test changes. Production fixes, test authoring and native verification remain pending.

For module-by-module declaration and body-audit scope, see the [53-module scope completion matrix](missing_test_scope_matrix.md). It distinguishes scoped owner audits from full module coverage.

Historical grouped ID crosswalks are reconciliation notes only: [foundations](missing_test_cases/historical_grouped_foundations.md), [Game/Voxel](missing_test_cases/historical_grouped_game_voxel.md), [protocol/runtime](missing_test_cases/historical_grouped_protocol_runtime.md), [I/O/formats](missing_test_cases/historical_grouped_io_formats.md), and [C++/services](missing_test_cases/historical_grouped_cpp_services.md). They do not independently change the accepted count or the historical baseline.

## Counting rule

Count one case for each independently runnable behavior, lifecycle operation/state transition, input boundary, or failure site. Assertions that jointly prove one outcome belong in one test. Authoring may proceed in module/class batches, but independent cases must not be combined into one `FT_TEST`. `DRAFTED` means an actual new body exists; prose describing a proposed test is not drafted. `PROVISIONAL` means expected behavior, seam, scope, or body evidence still needs review. A parent grouped row is replaced by its child cases; never add parent and children together. Repeated prefixes are aliases until semantic overlap is checked.

Lifecycle expectations follow the [lifecycle contract cross-reference](missing_test_cases/lifecycle_contract_cross_reference.md): use the explicit DESTROYED-source propagation rule, and keep source/contract mismatches provisional until resolved.

## Review checkpoint before implementation

Finish the review and reconcile the inventory before writing source fixes or test bodies. At that checkpoint, report newly required lifecycle registrations, newly required ordinary regression registrations, their sum, the number of distinct existing registrations that need changes, and the sum of new and modified registrations. Count modification by existing `FT_TEST` identity. A fixture repair and stronger assertion on the same body contribute one modification. A helper-only change, compile-only assertion, or verification task has no registration count. For a test split, count the existing registration once under modifications and any separately required new registrations under additions.

Historical grouped arithmetic is preserved for lineage. The current module total is 15,829 independent production case specifications. An arithmetic difference of 37 historical slots remains outside that accepted register and does not specify another 37 tests.

Pause the goal once the review and count reconciliation are complete.

For Basic, the [declaration census](missing_test_cases/basic_declaration_census.md) indexes 79 distinct public `ft_` function names across both headers. This is a name cross-check only; it adds no test cases and does not establish body coverage.

## Snapshot and verified net contribution

| Measure | Current value | Interpretation |
|---|---:|---|
| Original grouped MISSING baseline | 239 | Historical, grouped; preserved as baseline |
| Original grouped lifecycle MISSING baseline | 140 | Historical subset; preserved as baseline |
| Accepted independent production cases | 15,829 | 9,149 lifecycle and ownership, 6,680 ordinary regression. See the [module split](review_checkpoint.md#production-additions-by-module). |
| Atomic case deltas | Not finalized | Reports below contain proposed replacements/splits; their subtotals are not cumulative additions |

Historical intake narrative before the final Voxel and argument reconciliation. The working values in this historical section are superseded by the checkpoint above. Game adds 1,309 cases including 1,265 lifecycle or ownership and 62 existing-body corrections. CardGame adds 985 cases including 702 lifecycle or ownership and seven existing-body corrections. GPGR adds 46 cases, net +44 overall and +38 lifecycle or ownership, with eight existing-body corrections. API adds 348 cases including 235 lifecycle or ownership and nine existing-body corrections. Networking adds 736 cases including 629 lifecycle or ownership and seven existing-body corrections. The Application broader review adds 223 cases including 148 lifecycle or ownership and seven existing-body corrections. The Scripting broader review adds 147 cases including 33 lifecycle and six distinct existing-body corrections. The DUMB broader review adds 167 cases including 85 lifecycle or ownership and ten existing-body corrections. The Storage broader review adds 229 net cases including 148 lifecycle or ownership, plus five existing-body corrections. The public CrossProcess review adds 20 cases including 17 ownership. The CLI broader review adds 108 cases including 10 ownership. The Command broader review adds 16 cases including eight setup or reset and three existing-body corrections. The Encryption broader review adds 209 cases including 77 lifecycle and four existing-body corrections. The Crypto broader review adds 129 net cases including 58 lifecycle and five existing-body corrections. Its earlier primitive review added two ordinary cases. The Threading lifecycle and worker follow-up adds 337 net cases, including +291 lifecycle and four existing-body corrections. The Analytics broader review adds 162 cases including 79 lifecycle, and Threading adds 34 cases including 15 lifecycle. Earlier accepted batches add HTML-02–05 as four lifecycle cases replacing the same historical rows 1:1, plus CFG-01, OBS-01, CP-WIN-01, CG-LIFE-01, and SCR-L01; these six module audits contribute nine accepted cases, +5 net overall and +3 lifecycle. The next batch adds 12 Command cases (CMD-01/03/04/05a–f and CMD-S01–03), replacing four grouped parents for +8 overall (+5 lifecycle), plus DUMB-OWN-01 and GPG-L01 (+1 lifecycle each). API now has 45 accepted cases: API-14a/15a replace the two historical rows one-for-one, API-16–53 except API-34 add 37 lifecycle cases, API-54–59 add six ordinary cases, and API-34 strengthens an existing streaming move body. The final accepted batch adds SNK-S01 (+1 ordinary, no retirement), Parser (36 lifecycle, +30 after six parent retirements), BMP (102 MISSING, +99/+56 lifecycle after three retirements), and the initial Regex slice (25 ordinary, +25 before the later parent retirements). REG-O08/O10 add two strengthening assertions to one existing test. The CrossProcess CP-06/07 cases replace their historical parents one-for-one. The next protocol/runtime batch adds 18 cases: NET-17a and API-02a replace their parents one-for-one; SC-L06 replaces itself, with two distinct SC-L07 U/D cases added while the broader parent scope remains held; DUMB adds five ordinary cases while replacing DU-O13; CardGame adds four lifecycle cases while replacing CARDGAME-L04; Config adds two lifecycle allocation-retry cases replacing FS-L-18 and one ordinary CFG-O-01 while retaining FS-O-27; OBS-L6 replaces itself one-for-one. This batch adds +11 net overall and +6 lifecycle. The foundation and Parser follow-ups add eight ordinary foundation cases (seven parent replacements) and seven lifecycle guards, for +8 overall and +7 lifecycle. The two Time formatter allocation cases replace FS-O-22, for +1 overall. System_utils adds three cases and replaces SU-G02, for +2 overall. Four inventory guards replace their historical entries one-for-one. Voxel adds 17 ordinary cases and replaces VX-O06 and VX-O08, for +15 overall. The nested Voxel configuration audit adds 96 lifecycle cases while retaining the unresolved part of VX-L13. TLS adds ten lifecycle cases and replaces two historical entries, for +8 overall and lifecycle. Parser adds 18 allocation and three file-sink cases. PAR-88 and PAR-89 retain unresolved scope. String buffer and base input stream auditing adds 27 lifecycle cases and replaces two historical entries, for +25 overall and lifecycle. String initialization and boundary review adds nine cases and replaces three historical entries, for +6 overall and +3 lifecycle. File copy and DataBuffer add 12 cases and exclude obsolete CPP-L19, for +11 overall and +4 lifecycle. The Advanced allocation/hash, numeric, join, and transform follow-ups add 30 missing cases, including two lifecycle, and 13 existing-body corrections. The final Advanced pass adds 13 ordinary cases and three existing-body corrections. The Buffer follow-ups add 64 missing cases, including seven lifecycle, and three existing-body corrections. The Buffer rollback and boundary follow-up adds another 11 cases, including three lifecycle, and three existing-body corrections. GetNextLine adds 21 cases, including seven lifecycle, and one existing-body correction. The final GetNextLine pass adds 18 cases, including seven lifecycle, and seven existing-body corrections. File adds 33 missing cases, including two lifecycle, and five existing-body corrections. The final File pass adds 19 cases, including four lifecycle. The Filesystem follow-ups add 58 missing cases, including three lifecycle. RNG scalar, distribution and seed splitting add 43 ordinary cases and seven existing-body corrections. The final CPP_class review adds 63 cases, including three lifecycle. The first Math broader-review slices add 35 cases, including 16 lifecycle. The next Math pass adds 194 cases, including 86 lifecycle, and five existing-body corrections. Linear algebra and roll add 326 cases, including 172 lifecycle, and four existing-body corrections. The final Math pass adds 139 cases, including 62 lifecycle, and three existing-body corrections. The first ReadLine broader-review cases add 24 cases, including ten lifecycle, and one existing-body correction. The final ReadLine pass adds 149 cases, including 11 lifecycle, and four existing-body corrections. Compression adds 46 cases, including seven lifecycle, and two existing-body corrections. Thirteen options validation aliases retain their prior count. Regex adds four ordinary cases, REG-R01 and REG-A01–03, for destination reallocation and separate output-buffer aliases. The final Regex pass adds 42 ordinary cases and one existing-body correction, replacing PAR-98 and PAR-100 for a net increase of 40. Geometry adds eight ordinary cases for point and shape queries. The final Geometry pass adds 106 cases, including 25 lifecycle, and six existing-body corrections. CSV adds one lifecycle case for the diagnostic preserved by destruction and eight ordinary parser and writer cases. The final CSV pass adds 76 more cases, including 17 lifecycle and no new retirements. JSON adds 112 document cases, including 64 lifecycle. Fifty-two of the accepted lifecycle cases require source guard changes first. The final JSON pass adds 100 cases, including 13 lifecycle and two existing-body corrections. Replacing PAR-10 adds 99 net overall and 12 net lifecycle. XML starts its broader pass with four ownership and synchronization cases, including two lifecycle. The final XML pass adds 71 more cases, including 11 lifecycle, with one existing-body correction. The YAML broader review adds three ordinary ownership and callback cases. The final YAML pass adds 85 more cases, including 13 lifecycle and four existing-body corrections. Parser adds two initial DOM ownership lifecycle cases, then completes its broader review with 305 more cases, including 203 lifecycle. PAR-88–90 retain unresolved scope. BMP adds 88 broader-review cases including 28 lifecycle, with three provisional I/O proposals resolved into individual cases. The Big Number arithmetic and guard pass with bitset and string proxy additions adds 137 cases, including 93 lifecycle, and five existing-body corrections. The DataBuffer and Big Number pass adds 22 cases, including 12 lifecycle, and one existing-body correction. CPP_class file and stream follow-ups add 127 cases, including 64 lifecycle, and two existing-body corrections. CPP_class adds 148 cases, including 93 lifecycle, and five existing-body corrections. URI adds 43 cases, including six lifecycle, and two existing-body corrections. Encoding adds 29 ordinary cases and four existing-body corrections. Debug and compatibility diagnostics add 18 ordinary cases. Printf adds 66 ordinary cases and one existing-body correction. The final RNG pass adds 108 cases, including 28 lifecycle, and four existing-body corrections. Time adds 159 missing cases, including four lifecycle, and three existing-body corrections. The verified intake totals 10,039 accepted cases across all 53 modules, a hybrid backlog of 10,083/4,831, a residual overall estimate of 50, 344 strengthen-existing tasks, and 240 fixture/evidence repairs. Other accepted case histories and limits remain as recorded below: the RNG and CLI slices add 22 and 51 cases without retiring parents; RNG-47 is lifecycle, the other RNG cases and current CLI cases are ordinary behavior. Errno has 50 accepted cases, including seven production lifecycle diagnostics and six registry and fixture follow-up cases. Native child-process verification remains open. Advanced has 38 accepted cases: 12 core and 26 UTF/grapheme outcomes, plus two strengthening tasks. The three FND cases replace two historical entries. FND-04b.p1/p2 alias ADV-UTF-02a/03c, and AC-14 remains held. CMA has 65 accepted production-path cases, including CMA-32c for the valid one-slot empty pointer array; CMA-13, CMA-16, CMA-47, and SCMA-05 strengthen existing bodies. SCMA has 120 accepted production-path cases after the eight low-level cases; BIO-12 and the statistics lock-error sentinel strengthen existing bodies. Time's earlier owner and allocation slice contributed 69 accepted cases (42 lifecycle, 27 ordinary); the Timer/FPS supplement adds 23 lifecycle cases, FGU-06–08 alias FLC-15–17, FLC-14 strengthens one body, with later Time slices reconciled in the module review. Filesystem adds ten canonical-path API cases plus one existing fixture strengthening. PThread adds 41 focused rwlock/buffer cases (15 lifecycle, 26 ordinary). Storage adds 22 cases (four lifecycle, 18 other) after its core slice. Basic has 168 accepted cases, including two FND replacements; five compile-time-only BHS checks are tracked separately and excluded from FT_TEST totals; BSC-01/02 add two null-destination cases, BNUM-01 covers the uint64 no-conversion cursor/value outcome, FND-01f is covered, and numeric parsing adds three existing-body strengtheners (the uint32 assertion aliases BTXT-16). BTXT-16 and the existing printf body remain separate strengthening tasks, with BHS-08/09 assertions together in the printf registration. Encoding's earlier slice accepted 76 cases after 21 independently reviewed addendum outcomes; URI's earlier slice accepted 50 atomic cases after 18 additional bracket/endpoint/error-propagation cases (three lifecycle); URI-R15 strengthens an existing query body, and R19/22 remain provisional and R18 is reconciled as UDI-01. CPP_class adds 11 `ft_fd_istream` cases (six lifecycle, five ordinary); FDI-M04 is covered specifically with an initialized empty destination, and FDI-M06 is a separate fixture repair. GetNextLine adds 11 FILE ownership cases and FND-10h2; its three covered FILE assertions remain evidence only, not additional accepted covered references, and the two lock-failure fixtures each need a cleanup-strengthening edit. Math adds 45 dual-number/spline lifecycle cases, 29 quaternion guards, and 115 linear-algebra lifecycle cases, replacing MATH-01/03 with covered return assertions; 11 body postconditions need strengthening. Threading adds 61 scheduler cases (58 lifecycle and 3 operational allocation outcomes) plus 25 scheduled-state/handle cases (13 lifecycle, 12 ordinary, one strengthener). SB-IO04/09/10 add three CPP string-buffer cases while SB-IO05/07/12 strengthen existing bodies; BUF-QE-01 adds one Buffer diagnostic query case. Compatebility adds six low-level environment guard cases (CENV-01–04/07/10); CENV-11 is an alias to SU-PE-S01 and CENV-13 strengthens an existing body. The new blocking-queue slice adds 26 cases (16 lifecycle, 10 ordinary); the previously counted PS-C01 wait/reacquire behavior is covered by the registered blocking-queue burst wake test and is retired from the PThread MISSING count. File and Filesystem gain nine canonical-path cases (six File, three Filesystem); symlink privilege-sensitive branches remain held. File Watch contributes 48 accepted cases (29 lifecycle and 19 other) with no historical MISSING-parent retirement; FS-L-04/COMP-C02 are mapped to existing covered evidence rather than counted again, while native COMP-G02/RES-06 remains held. Other recent changes include 19 thread-pool follow-up cases, 24 Storage core cases replacing four grouped parents (net +20 overall / +21 lifecycle), 53 YAML cases replacing six parents (net +47), 25 string cases replacing four parents (net +21), six Geometry cases replacing five grouped parents (net +1 overall / −3 lifecycle), 11 Analytics cases replacing four grouped parents (net +7 overall / +3 lifecycle), 46 Application cases replacing four parents (net +42/+40), and 47 XML cases replacing four parents (net +43 lifecycle). Eight covered intake references remain; 126 existing test bodies need strengthening. Big Number adds 42 source/body-verified cases: 32 lifecycle and 10 ordinary. It replaces historical CPP-L28 (net +41 overall / +31 lifecycle); six existing bodies require stronger assertions, and seven source/contract rows remain excluded. Four raw-storage callbacks are fixture repairs, not production MISSING cases. Compression adds 44 cases (one lifecycle and 43 ordinary), retires CMP-O05/O06 into strengthening (net +42), and contributes 15 strengthening tasks. Four provisional cases and ten source/contract holds remain; one unmatched historical grouped MISSING row is preserved pending reconciliation. Crypto adds 22 MISSING (10 lifecycle, 12 ordinary) and replaces CRY-L06/L07 (net +20/+8 lifecycle); its eight covered rows, two provisional cases, and eleven source/contract holds stay separate, with no strengthen increment. Encryption adds 41 lifecycle MISSING and replaces ENC-L03/04 (net +39); ENC-L03b is one existing-body strengthener. ENC-L28 and O04/O05 remain provisional, three static-only ownership/self-U contract holds remain excluded, and OpenSSL-enabled build inclusion is not established by source discovery. ReadLine contributes 41 accepted cases (net +39 after replacing FS-L-10 and retiring FS-O-13 as covered), with three lifecycle cases and two body-strengthening tasks. Debug contributes 13 ordinary cases (net +9 after retiring DB-O04–07); its two covered outcomes are evidence only, not additional covered references. Historical VX-L13 remains grouped for unresolved scope; The later JSON document review counts the implementation guard obligations and destroyed-state diagnostic regressions. Copy-failure behavior in the existing body remains a contract correction.

The [Voxel review closeout](missing_test_cases/voxel_module_review.md) accepts 710 production cases, including 602 lifecycle and ownership and 108 ordinary cases. Its two superseded grouped historical rows contribute no additional registrations.

## Supporting fixture-evidence audits (excluded from production MISSING totals)

The [raw-storage fixture/evidence index](missing_test_cases/raw_storage_low_level_evidence_index.md) tracks 112 existing evidence or fixture repairs (82 generic, 7 inline, 23 other Windows-specific), including 20 Math replay repairs after removing the quaternion overlap. The [remaining raw-storage evidence index](missing_test_cases/raw_storage_remaining_evidence_index.md) adds 85 unique repairs for a 197-item raw-index subtotal; with the separate FDI-M06 repair, the previous fixture subtotal was 198. The [Game inventory fixture review](missing_test_cases/game_inventory_fixture_review.md) adds 23 existing-registration repairs, bringing that subtotal to 221. The [TLS owner audit](missing_test_cases/api_tls_owner_failures.md#existing-openssl-test-repair) adds one existing OpenSSL test repair for a subtotal of 222. The [string buffer and input stream follow-up](missing_test_cases/cpp_stream_lifecycle_followup.md) adds two existing abort-fixture repairs, giving 224. These repairs add no independently missing production behaviors. The [CMA test-support API audit](missing_test_cases/cma_leak_api_audit.md) lists 18 missing, 2 provisional, and 1 held test-support helper cases; these are not production API registrations and are excluded from the hybrid MISSING total.

The [System_utils test runner review](missing_test_cases/system_utils_test_runner.md) specifies 20 separate test-support cases for selection, reporting, setup, descriptor restoration, and watchdog cleanup. The production MISSING count and existing-fixture repair count exclude these cases.

The [GetNextLine cache audit](missing_test_cases/get_next_line_cache_followup.md#test-support-teardown) tracks two teardown cases under GNL-SUP-01/02. These are excluded from production and fixture-repair totals.

The [review checkpoint identity manifest](review_checkpoint_existing_registrations.md) supersedes these historical raw task sums for the count of distinct existing registered tests. It includes a separate conditional fixture list.

## Scope roster

“Authored” means an atomic report covers the named modules. “Pending reconciliation” means its detailed rows still need the cross-ledger/body/arithmetic checks before they affect the rollup. No module is marked fully reconciled yet.

| Report | Authored module scope | Current state |
|---|---|---|
| `missing-tests-atomic-foundations.md` | Basic, Errno, Advanced, Buffer, GetNextLine | Authored; draft/body mapping and GetNextLine/status totals need reconciliation |
| `missing-tests-atomic-resources.md` | CMA, SCMA, Compatebility, System_utils, Threading, PThread, Template-related resource rows, Sink | Authored; aliases and overlaps (notably Threading/Template and barrier filename attribution) need reconciliation |
| `missing-tests-atomic-game-network-baseline.md` | Game, CardGame, Networking, API | Authored baseline; newer world-delta/network method supplements are under QA and must not be merged as raw estimates |
| `missing-tests-atomic-io-codecs.md` | File, Filesystem, ReadLine, URI, Time, Config, Compression, Crypto, Encryption, BMP, Encoding, Printf | Authored proposal; no new body checks, and some grouped sweeps / failure branches require atomicity and source-path review |
| `missing-tests-atomic-cpp.md` | CPP_class, Template | Authored proposal; overlap and confirmed-coverage mapping need reconciliation |
| Durable focused slices | Basic/Errno, GetNextLine, Networking HTTP/2, Networking socket/transport, CPP file streams, Template vector/shared pointer, Threading core, Voxel configuration, Game inventory, Logger, CMA/SCMA | Linked below; row-level counts retained per slice, not summed where they replace or overlap grouped parents |
| `missing-tests-atomic-formats.md` | JSon, CSV, XML, YAML, HTML | Authored; cross-prefix and format-specific arithmetic/body review pending |
| `missing-tests-atomic-math-services.md` | Math, Geometry, RNG, CLI, Application, Analytics, Logger, Observability, Sink, Storage | Authored proposal; stale subtotals and lineage overlaps must be reconciled |
| `missing-tests-atomic-runtime.md` | Voxel, Scripting, DUMB, GPGR, Debug, CrossProcess, Command, Parser, Regex | Authored proposal; broad grouped assertions and exact split points need review |

The authored reports collectively touch all 53 module names represented by the baseline, with cross-report overlaps (for example Sink and Template lineage); that scope claim is not equivalent to verified atomic completion. Current known follow-up areas include Game world-delta, Networking/API method-level cases, native Windows threading/container failure seams, and remaining contract/body verification. New findings may increase the backlog.

## Verified-case intake

Only the scoped rows listed below are accepted. Before accepting other cases, record the atomic ID, retired parent ID, module, source/test evidence, status, and arithmetic effect here. A report that says “missing” based on a name search or unresolved body sweep remains a candidate, not an accepted row.

| Accepted change | Atomic IDs and retired parents | Evidence required in this record | Rollup effect |
|---|---|---|---|
| Game world delta | `GAME-L11-a`–`GAME-L13-e`, `GAME-MC02-a`–`GAME-MC07-g`; replaces grouped `GAME-L11`–`GAME-L13` | `Libft/Modules/Game/game_world_delta.hpp/.cpp`; `Libft/Test/Test/test_game_world_delta.cpp:438–450` proves 2 covered behaviors; remaining case outcomes are direct source guards/no-op contracts and absent focused bodies | 57 atomic cases: 55 MISSING, 2 COVERED; replace 3 MISSING grouped rows = net +52 MISSING |
| Game inventory destroyed-state guards | GAME-L05a through GAME-L08a replace GAME-L05 through GAME-L08 | [Inventory fixture review](missing_test_cases/game_inventory_fixture_review.md#four-missing-registrations) | All four implemented and 23 fixtures repaired. The guard now precedes staging. |
| Voxel registry and tree placement | VX-R01–09, VX-T01–08 | [Registry and tree placement audit](missing_test_cases/voxel_registration_and_placement.md) | 17 ordinary MISSING, net +15 after replacing VX-O06 and VX-O08. VX-O07 retains its native read remainder. |
| Voxel nested configuration lifecycle | VXN-B/F/O/U/W/L01–16 | [Nested lifecycle audit](missing_test_cases/voxel_nested_config_lifecycle.md#independent-missing-cases) | 96 lifecycle MISSING, net +96 overall and lifecycle. VX-L13 remains open for unresolved contract and failure scope. |
| Basic/Errno focused slice | `B-MEM-02a/b`, `B-MEM-03a–d`, `ERR-O-01`, `ERR-O-02a/b`; new | `basic_memmem.cpp`, `basic_memswap.cpp`, `errno_exit.cpp`, `errno_perror.cpp`; cited matching bodies in `test_basic_memmem.cpp`, `test_basic_memswap.cpp`, and `test_errno.cpp` do not assert these cases | 9 MISSING rows; net +9 from the original grouped baseline; ERR-O-03 remains PROVISIONAL |
| Errno public contract table | `ERR-MAC-01–06` with `05a/b`, `ERR-REG-01–15`, `ERR-STD-01/02`, `ERR-LC-02`; preserves prior six active IDs | [Errno public-contract audit](missing_test_cases/errno_public_contracts.md); public `errno.hpp` enums, strerror mappings, perror fragment buffer behavior, and abort helper body evidence matched | 25 new MISSING cases (24 ordinary, one lifecycle); active Errno count 31 with prior six; `ERR-LC-01` is expanded in the diagnostic follow-up. One error-string table assertion strengthens an existing test. FND aliases are not additive. |
| Basic byte/memory and text/numeric additions | `B-MEM-04a/b`, `BTXT-01–15` | [byte/memory audit](missing_test_cases/basic_byte_memory.md), [text/UTF/numeric audit](missing_test_cases/basic_text_utf_numeric.md); `ft_memcpy_fixed` boundary branches and cited Basic predicate/UTF/strtol bodies reviewed | 17 ordinary MISSING; `BTXT-16` strengthens an existing parse test; no grouped parent retired. |
| Basic header support | `BHS-01/02` | [Header support audit](missing_test_cases/basic_header_support.md) and [final low-level/header audit](missing_test_cases/basic_final_low_level.md); typed `class_nullptr` conversions have direct runtime gaps | 2 runnable MISSING cases. BHS-03–07 are five compile-time-only assertions retained as separate audit tasks, excluded from FT_TEST totals; BHS-08/09 strengthen one existing printf body. |
| Basic final low-level/header audit | `B-MEM-04a/b` aliases; `BHS-03–07` compile-time checks | [Final low-level audit](missing_test_cases/basic_final_low_level.md); [Basic declaration census](missing_test_cases/basic_declaration_census.md); fixed-copy template routing, constexpr string checks, and header identity assertions reconciled | No additional runnable missing registrations; all 79 distinct `ft_` function names in the headers are indexed, a name cross-check only, not declaration/body coverage. |
| Basic secure string copy/append | `BSC-01/02`; `FND-01f` retired to COVERED | [Secure bounded string audit](missing_test_cases/basic_secure_string_copy_append.md); source and direct bodies for all four secure string APIs checked | 2 ordinary MISSING; FND-01f is directly covered by `test_basic_strcat_s_preserves_bytes_outside_declared_capacity`; one existing strcpy_s null-source body is strengthened; net +1 MISSING and +1 COVERED reference |

| Advanced allocation helpers and hash | `ADV-AL-01–08`, `ADV-AL-L01/L02`, `ADV-AL-S01–07` | [Allocation helper review](missing_test_cases/advanced_allocation_helpers.md) | 10 new MISSING, including two lifecycle, and seven existing-body corrections |
| Advanced numeric conversion | `AN-01–06` | [Numeric conversion follow-up](missing_test_cases/advanced_numeric_followup.md) | Six ordinary MISSING and one existing-body correction |
| Advanced join and range | `AJR-01–03` | [Join and range follow-up](missing_test_cases/advanced_join_range_followup.md) | Three ordinary MISSING and three existing-body corrections. FND-05b retains its existing count. |
| Advanced transforms and wide conversion | `ATF-01–11` | [Transform and wide-conversion follow-up](missing_test_cases/advanced_transform_followup.md) | 11 ordinary MISSING and two existing-body corrections. Basic reverse conversion IDs retain existing ownership. |
| Advanced result construction and formatting | `ADV-R01–13` | [Advanced module review](missing_test_cases/advanced_module_review.md) | 13 ordinary MISSING and three existing-body corrections |
| Advanced UTF transform/grapheme slice | `ADV-UTF-02a/b`, `ADV-UTF-05`, `ADV-UTF-09`, `ADV-UTF-13a/b` | [Advanced UTF audit](missing_test_cases/advanced_utf8_grapheme.md); `advanced_utf8.cpp` transform, allocation, grapheme decode and duplicate wrappers; cross-prefix tests in Basic and ReadLine reviewed | 6 ordinary MISSING. `ADV-UTF-02a` is the canonical child for old provisional FND-04b.p1; other FND aliases remain baseline references. No historical MISSING row retired. |
| Remaining Basic slice | `BR-01..06`, `BR-09..11`, `BR-12a/b/c`, `BR-13/14`, `BR-16a/b` new; `BR-15` strengthen existing | `Libft/Modules/Basic` source and named `test_basic_*` bodies cited in [basic_remaining.md](missing_test_cases/basic_remaining.md); independent QA confirmed no baseline overlap | 16 net-new MISSING registrations; 1 existing exact-capacity FT_TEST gets stronger error/output-preservation assertions; BR-07/08 removed as already covered |
| Basic arithmetic follow-up | `BR-19`, `BR-21` | `Libft/Modules/Basic` arithmetic source and direct size-add/checked-multiply bodies independently reviewed | 2 unique ordinary MISSING; `BR-17` covered; strengthen three existing add/multiply/align fixtures for BR-18/20/22/23 status preservation |
| Basic numeric parse and status assertions | `BNUM-01`; three strengthening tasks, one alias to `BTXT-16` | [Numeric parse audit](missing_test_cases/basic_numeric_parse_audit.md); exact `ft_parse_uint64` no-conversion cursor/value branch and directly named parser bodies checked | 1 ordinary MISSING; 3 existing-body strengthenings, with the uint32 assertion not double-counted from BTXT-16 |
| GetNextLine focused slice | `FND-09k1–s5`, `FND-10a1–h2`; supersedes grouped FND-09k/l/m/n and FND-10a/b/d/e/f/h | `gnl_stream.hpp`, `get_next_line_stream.cpp`, `Compatebility_file_io.cpp`; reviewed `test_get_next_line_stream_mutex.cpp` and `test_get_next_line.cpp`; exact children/statuses are in [get_next_line.md](missing_test_cases/get_next_line.md) | 35 MISSING, 2 COVERED, 4 UNDECIDABLE; 35 cases replace five historical MISSING entries (09k/l and 10a/d/e), and FND-10c is excluded pending a verified EINTR retry contract. Net +29 overall and +27 lifecycle |
| Template vector | `VEC-003/015`, `VEC-027–030`, `VEC-033–036`, `VEC-041/042`, `VEC-053–056`, `VEC-058–067`, `VEC-091–098` | `ft_vector` source guards independently observed; checked against historic TPL-L02 scope | 34 unique lifecycle MISSING; other VEC rows remain pending/contract-mismatched |
| File owner | `FILE-OWN-01–10`, `FILE-OWN-09a`, `FILE-OWN-12–27`, `FILE-OWN-13a/b`, `FILE-OWN-29–31` | `cpp_class_file.cpp`, file stream and system I/O implementations; inspected FT_TEST bodies in `test_cpp_class_file_lifecycle.cpp`, `test_cpp_class_file_copy_move.cpp`, `test_file_utils.cpp`, `test_file_copy.cpp` | 32 unique MISSING (4 lifecycle, 28 ordinary); retire historical `FS-L-02` to provisional `FILE-OWN-28`, net +31 overall / +3 lifecycle |
| DataBuffer | `DB-L01/05/10/14/15/17/18/25/28/29`, `DB-G17/19/29/30`, `DB-R02/04/05/08/14/19/20/22/23`, `DB-T02/03/04/08/09/10/11` | `class_data_buffer.hpp`, `cpp_class_data_buffer.cpp`; inspected DataBuffer lifecycle, record-failure, and cross-prefix lifecycle bodies | 30 unique MISSING (17 lifecycle, 13 ordinary); `DB-L26` strengthens existing populated self-move body; the subsequent DB-R16/17 cases are in the CPP_class follow-up below |
| Networking socket/transport | `NET-T01–06`, `NET-S01–43`; excludes baseline NET-01/02/03 | Networking public methods and implementation; existing method bodies reviewed in [networking_socket_transport.md](missing_test_cases/networking_socket_transport.md) | 49 MISSING, 0 PROVISIONAL; scoped net +49 |
| HTTP/2 header-field lifecycle | `NET-H2-HF-03–06`, `HF-08–15`, `HF-18–23`, `HF-25/26`, `HF-28–35` | `networking_http2_client.cpp:43–209`; direct lifecycle/copy assertions in `test_http2_header_codec.cpp` and `test_api_request.cpp:2315` plus its helper; three owner test files cross-prefix searched | 28 unique MISSING lifecycle cases; HF-02/HF-07 COVERED by repeated destroy→initialize and copy preservation; HF-24 strengthens existing fixture; other HTTP/2 owners remain uncounted |
| HTTP/2 header-field operation guards | `NET-H2-OPS-HF01-U/D` through `HF12-U/D` | `networking_http2_client.cpp:210–437`; actual initialized-field bodies in `test_http2_header_codec.cpp:9–99`, `test_api_request.cpp:2315+`, and streaming helper at `:438+` use valid initialized fields; API abort helpers near `:2443` target other owners | 24 unique MISSING lifecycle-guard cases; no historical parent |
| HTTP/2 settings lifecycle and operation guards | `NET-H2-ST-02–09`, `ST-11–15`, `ST-17–24`, `NET-H2-OPS-ST01-U/D` through `ST10-U/D` | `networking_http2_client.cpp:1695–1904`; direct settings bodies in `test_http2_settings.cpp` and `test_api_request.cpp:2679+` use initialized settings objects | 41 unique MISSING lifecycle cases; ST-10/ST-16 remain provisional due AGENTS/source mismatch |
| HTTP/2 frame lifecycle and operation guards | `NET-H2-FR-02–05`, `FR-08/09/11/12/14/15`, `FR-17–23`, `FR-25/26`, `FR-28–34`, `FR-40`, `NET-H2-OPS-FR01-U/D` through `FR10-U/D` | `networking_http2_client.cpp:444–791`; frame bodies in `test_api_request.cpp:2444+`, `:2558`, `:2603`, and codec/streaming tests | 47 unique lifecycle MISSING cases; FR-10/16 provisional; FR-41 strengthens existing destroy fixture |
| HTTP/2 stream-manager lifecycle and operation guards | `NET-H2-SM-03–05`, `SM-08–12`, `SM-14/15`, `SM-18–23`, `SM-26/27`, `SM-29–35`, `SM-40/44`, `NET-H2-OPS-SM01-U/D` through `SM17-U/D` | `networking_http2_client.cpp:823–1653`; direct owner bodies in `test_api_request.cpp:2470+`, `:2620+`, `test_http2_stream_append.cpp`, and `test_http2_settings.cpp` | 61 unique lifecycle MISSING cases; SM-25/43 one strengthening task for SM-24 fixture; SM-42 aliases SM-32 |
| File stdio and descriptor failure follow-up | `FIO-06–10/18/19`, `FSI-01–12` | [Exact stdio and descriptor fixtures](missing_test_cases/file_stdio_failure_followup.md) | 19 missing cases, including two lifecycle, and four existing-body corrections |
| File directory, path, and atomic follow-ups | `FDIR-M01–08`, `FPF-02`, `FAR-12a/b`, `FAS-01–03` | [Directory](missing_test_cases/file_directory_followup.md), [path](missing_test_cases/file_path_followup.md), [atomic](missing_test_cases/file_atomic_followup.md) | 14 ordinary missing cases and one existing-body correction. FPF-01 aliases FPH-04. |
| File Watch worker startup and cleanup | `FWW-01–09`, `FWW-L01/L02` | [Worker failure and callback review](missing_test_cases/file_watch_worker_failures.md) | 11 missing cases, including two lifecycle. Resolves the inactive cleanup, startup and first-stop-lock portions of the owner provisional inventory. |
| File secure-temp ownership and wrapper residual | `FMR-01–05`, `FMR-L01/L02`, `FWR-M01` | [Module review](missing_test_cases/file_module_review.md), [wrapper residuals](missing_test_cases/file_wrapper_residuals.md) | Eight missing cases, including two lifecycle. FAPI-S01/S03 remain existing-body corrections. |
| File/Filesystem stdio and path helpers | `FIO-05/13/16/17`, `FPH-04/17/17a/18/27` | [Owner checklist](missing_test_cases/file_stdio_path_helpers.md), source/body review; FIO-05 exact `fopen` allocation cap, FPH-27 normalized segment join capacity boundary | 9 unique ordinary MISSING cases (5 File, 4 Filesystem); retires historical FS-O-08 (+8 net); FPH-11/12/14 strengthen one existing fixture; FS-O-05/09 remain provisional |
| Thread-pool core | `TP-G01`, `TP-G02a/b/c`, `TP-G03–06`, `TP-G07a/b`, `TP-G08–11`, `TP-G12a/b`, `TP-G13a/b`, `TP-G14a/b/c`, `TP-G15` | `threading_thread_pool.cpp:15–125,211–412`, `thread_pool.hpp:86–139`; bodies in `test_thread_pool.cpp:21–285` and thread-pool safety fixtures reviewed | 22 unique MISSING (21 lifecycle/worker lifetime/toggle, TP-G10 ordinary operation). TP-G06 is a distinct source-reuse transition; TP-G14b should assert post-destroy diagnostic (typically SUCCESS). No historical M parent; old TH-C01 covered and TH-G03 provisional |
| Thread-pool follow-up | `TP-G14d`, `TP-G17a/b`, `TP-G18a/b`, `TP-G20a/b`, `TP-G21a/b`, `TP-G22a/b`, `TP-G23a/b`, `TP-G24a/b`, `TP-G25a/b`, `TP-G30/31` | `threading_thread_pool.cpp:204–412`, `thread_pool.hpp` submit overloads, inspected `test_thread_pool.cpp` and thread-pool safety bodies; `cma_global_overloads.cpp:16`, `pthread_recursive_mutex.cpp:65` | 19 unique lifecycle/safety/helper/setup MISSING. TP-G30 requires cleanup after global nothrow-new cap; TP-G31 uses one-shot native-storage flag and requires cleanup. TP-G16 strengthens existing move fixture; G19a/b and G26–29 remain held; TP-P01 replaced, TH-G03 remains provisional |
| Storage core | `STO-L5a/L5b`, `STO-L9–16`, `STO-L7a–c`, `STO-L8a–i`, `STO-I1/I2` | `Storage` constructor and entry source (`constructor.cpp:76–170,275–362`, `entry.cpp:144–305`); reviewed lifecycle, entry, expiration/copy/move and snapshot bodies | 24 new MISSING cases; retire grouped `STO-L5/L7/L8` lifecycle and `STO-O3` ordinary rows, net +20 overall / +21 lifecycle. STO-L17 and I3 strengthen existing bodies; L8b mutex policy and L8j/T/P remain held. |
| Storage transaction, mutex, and staging additions | `STO-E-P3a/b`, `STO-T2`, `STO-T3a–f`, `STO-T4`, `STO-T5a–e`, `STO-T6`, `STO-T7a–c`, `STO-P1`, `STO-L8j/k` | [Storage audit](missing_test_cases/storage.md); reviewed mutex enable/disable rollback, transaction methods and snapshot staging against direct Storage test bodies; native allocation seams and object ownership are identified per row | 22 additional MISSING (4 lifecycle, 18 other); no historical parent retired. STO-T1a–c are covered cross-prefix and excluded; L8b is narrowed to data/expiration/ownership, and L8j/k are distinct thread-safety toggles. |
| YAML lifecycle/value slice | `YAMLL-02–05/07–10/13–15/17–18/20–25/27–28`, `YAMLG-001–028`, `YAMLO-10–13` | `yaml_value.cpp:57–495`; bodies in `test_yaml.cpp:119–200`, reader tests, and parser DOM/cross-format fixtures; YAMLO-13 uses the existing one-shot native recursive-mutex failure flag | 53 lifecycle MISSING; replace six grouped PAR parents (PAR-38/39/40/41/45/47), net +47. YAMLL-12 is covered by existing fail-then-retry copy assertions; YAMLL-06 strengthens an existing body. |
| CPP string constructor/method slice | `STR-CI03/04/06/07/08/09/11/12`, `STR-MI04/05/06/07/08/11`, `STR-M01/02/04/05/06/07`, `STR-CA05/10/11`, `STR-MA06/11` | `constructors.cpp:88–268`, `methods.cpp:463–546`; bodies in `test_cpp_class_string_constructors_and_operators.cpp:14–59` and `test_cpp_class_string_operator_edges.cpp:52–98` | 25 lifecycle MISSING; retire grouped CPP-L05/06/07/09, net +21. CA08/MA09/M03 and MI09 are covered; fold MI03/MA03 postconditions into two existing strengthening tasks. |
| Geometry ray/intersection cases | `GEOM-Q01–Q06` | `geometry_3d.cpp:133–247`; focused bodies in `test_geometry_3d.cpp:73–131,243–268` cover hits and snapshot failures but not the six independently enumerated rejection outcomes; `GEOM-Q03` uses a negative `u` barycentric coordinate | 6 MISSING; retire old GEOM-01/02/03 repeated-destroy gaps as covered and replace grouped GEOM-08/09; net +1 overall / −3 lifecycle. GEOM-Q07/08 remain provisional. |
| Analytics session/configuration | `AN-L5a`, `AN-L5u`, `AN-L6`, `AN-L7b`, `AN-O1a–e`, `AN-I1/I2` | `analytics.cpp:558–738,911+`; direct Analytics bodies in `test_analytics.cpp:957+,1098,1272,1356/1373`; documented shutdown-before-registration guidance in `Analytics/README.md` | 11 MISSING (6 lifecycle, 5 other); replace four grouped parents AN-L5/L6/L7/O1, net +7 overall / +3 lifecycle. Write/close failure stays provisional. |
| RNG argument, vector, lock, deck, and loot-table cases | `RNG-20–25`, `RNG-26a/b`, `RNG-27a/b`, `RNG-28–31`, `RNG-35–38`, `RNG-45/45b/46/47` | [RNG audit](missing_test_cases/rng.md): direct guards in `RNG_stream_split.cpp`, `RNG_random_vector.cpp`, deck and loot table; existing RNG vector/core/secure-wrapper/loot bodies checked | 22 MISSING (21 ordinary, 1 lifecycle); no historical MISSING parent retired. The remaining 11 HOLD rows and statistical thresholds are excluded. |
| Application settings and auth services | `APP-L5a/L6a/L7a/L8a`, `APP-SET-C01–04/M01/M02`, `APP-SET-G01–17-U/D`, `APP-SET-O01/O02` | [Application lifecycle audit](missing_test_cases/application_lifecycle.md); `application_settings.cpp:55–432`, `application_auth_service.cpp:131–222`; actual settings/auth lifecycle, ownership and path-safety test bodies reviewed | 46 MISSING; retire four old parents APP-L5–8, net +42 overall / +40 lifecycle. APP-SET-C04 remains the accepted initialized-destination case. A fresh destination follows a separate source mismatch: `destroy()` leaves UNINITIALISED unchanged, so propagation to DESTROYED remains unresolved. APP-L8b remains provisional. |
| XML lifecycle/value/guard slice | `XMLL-03/04/05/08/09/10/14/17–22/24/26–28`, `XMLG-001–023/025` | [XML document audit](missing_test_cases/xml_document.md); source paths in `xml_document.cpp`, direct XML bodies and `test_xml_copy_move_deleted.cpp:86–184` reviewed | 41 MISSING; retire four grouped M parents (PAR-22/23/24/28), net +37. XMLL-06/07 strengthen existing bodies; XMLL-23/29/31 split candidates remain pending confirmation. |
| XML additional state splits | `XMLL-23a/b`, `XMLL-29a/b`, `XMLL-31a/b` | [XML document audit](missing_test_cases/xml_document.md); owner confirmed distinct independently assertable state cases | 6 additional MISSING cases; total XML slice 47, all six add to lifecycle scope. |
| CLI validate and getter API | `CLI-N01–11`, `CLI-N13–32` (former grouped labels A01/A02/A03/A05/A06/A08 map to N09–11/N13–15) | [CLI ledger](missing_test_cases/cli.md); `cli_validate.cpp:86–180`, CLI getter/finder wrappers and actual CLI bodies including `test_cli.cpp:138–164,247–255`; cross-prefix API call search | 31 ordinary MISSING; first six plus 25 additionally verified rows. `CLI-N12` is not assigned; `CLI-A04` is covered via recursive validation. No historical M parent retired. |
| CLI overload/state refinements | `CLI-N33–52` | [CLI ledger](missing_test_cases/cli.md); existing pointer-hit body `test_cli.cpp:197`, declared option getter branches and output-pointer validations | 20 additional ordinary MISSING; total CLI slice 51. Former N23–27 absent-option rows are narrowed; N38–42 separately cover not-present option state, and N43–52 separate null command/name with valid output cases. |
| Threading blocking queue | `BQ-03–06`, `BQ-08`, `BQ-10`, `BQ-12–18`, `BQ-20/21`, `BQ-23–31`, `BQ-35/36` | [Blocking queue audit](missing_test_cases/blocking_queue.md); queue source/state transitions, wait/push/pop/clear behavior and direct registered Threading/PThread-prefixed bodies reviewed | 26 MISSING (16 lifecycle, 10 ordinary), no historical grouped parent retired; six covered rows excluded. BQ-02 remains held for AGENTS/source mismatch. |
| Errno exit diagnostics | `ERR-O-03b/c/d`; suppression assertion remains in the `ERR-O-01` status fixture | `errno_exit.cpp`, `errno_perror.cpp`, and `ft_exit`/`ft_perror` status/output paths; native Windows child-process stderr capture remains an explicit platform constraint | 3 ordinary MISSING output cases: nonnull message with zero errno; null message with nonzero errno; nonnull message plus nonzero errno. Keep the Windows source-inclusion-only evidence distinct from a runtime capture claim. |
| SCMA accessor lifecycle | `SACC-L04`, `SACC-L13`, `L14`, `L15`, `L17`, `L41`, `L42`; independent lifecycle IDs | Inline source `Libft/Modules/SCMA/SCMA.hpp`; existing accessor move/lock bodies reviewed and call sites searched per [scma_accessor.md](missing_test_cases/scma_accessor.md) | 7 MISSING; SACC-L11 remains PROVISIONAL due AGENTS/implementation cleanup disagreement; SACC-L07/L16/L18 are three existing DRAFTED registrations and are non-additive aliases |
| Buffer public guard matrix | `BUF-G01-U/D` through `BUF-G24-U/D`, plus `BUF-G26-U`, `BUF-G27-U`; excludes helper G25 and existing draft append U/D/duplicate-init | `Libft/Modules/Buffer/byte_buffer.hpp`, `buffer_byte_buffer.cpp`; QA searched registered `ft_byte_buffer`-using tests across prefixes and found no matching assertions for these receiver/method pairs | 50 unique lifecycle MISSING registrations accepted; 48 direct public method × state guards plus `get_error`/`get_error_str` on uninitialized state |
| Buffer forwarded public guards | `BUF-G28-U/D` through `BUF-G44-U/D` | Forwarders in `buffer_byte_buffer.cpp:509` and `:808–1011`; registered buffer-using test bodies searched across prefixes | 34 unique lifecycle MISSING registrations; invalid-output cases excluded |
| Buffer lifecycle | `BUF-LC-01/02/03/04/06/10/11` | Source lifecycle/allocation paths in `buffer_byte_buffer.cpp:308–416`; independent body QA found no FND growth-parent overlap | 7 unique lifecycle MISSING registrations; LC-05/07 held on contract mismatch, LC-08 mismatch, LC-09 drafted alias |
| Buffer operations and thread-safety | `BUF-OP-01a/b`, `02`, `04–08`, `10`, `12–18`, `20`, `22a/b`, `23–32`, `BUF-OP-P1a/P1b/P2a/P2b`, `BUF-TS-01/02/03` | Owner source and test-body QA in [buffer checklist](missing_test_cases/buffer.md); exclude helper/invalid cases and keep P1b/P2b distinct because later operand has null first mutex | 37 unique MISSING (3 lifecycle TS cases); `BUF-OP-03` strengthens existing body, `BUF-OP-19` is COVERED |
| Buffer typed serialization and sized append | `BSR-01–41`, `BUF-G25-U/D` | [Serialization audit](missing_test_cases/buffer_serialization_followup.md) | 41 ordinary cases, two lifecycle cases and two strengthen-existing tasks. FND-08c and P5a–g were provisional. |
| Buffer transfer lock failures | `BUF-XF-01–13/15–17` | [Transfer audit](missing_test_cases/buffer_transfer_followup.md) | 16 ordinary cases. Prior two-buffer failure IDs remain separate. |
| Buffer lifecycle and failure contracts | `BUF-LC-05/07/08/12`, `BUF-TS-P2` | [Lifecycle follow-up](missing_test_cases/buffer_lifecycle_followup.md) | Five lifecycle cases accepted. FND-06b is an existing-body correction. |
| Buffer rollback, transfer and lifecycle closure | `BMR-01–06`, `BUF-OP-P1c/P2c`, `BUF-LC-09`, `BMR-L01/L02` | [Buffer module review](missing_test_cases/buffer_module_review.md) | 11 missing cases, including three lifecycle, and three existing-body corrections. Six existing allocation recipes and two compile-time checks add no registrations. |
| Buffer/FND atomic expansion | `FND-06l.1/.2`, `FND-07b/c/d/e.1`, `FND-08a.1–.7`, `FND-08b.1/.2` | Buffer owner validated each child; exact parent replacement documented in the checklist | 15 MISSING; replaces six grouped MISSING parents (net +9 overall), and splits prior provisional FND-06l into two lifecycle cases |
| Buffer state accessor | `BUF-QE-01` | [State accessor evidence](missing_test_cases/buffer_state_accessors.md); exact `get_error_str()` production outcome and direct call-site assertions checked | 1 ordinary MISSING case after a non-success operation; distinct from covered numeric `get_error()` |
| CPP string-buffer I/O | `SB-IO04`, `SB-IO09`, `SB-IO10`; `SB-IO05/07/12` strengthen existing bodies | [String-buffer I/O audit](missing_test_cases/cpp_stringbuf_io.md); direct `ft_stringbuf` source and registered bodies checked | 3 ordinary MISSING; 3 existing-body strengthening tasks; no parent retirement |
| CPP `ft_fd_istream` lifecycle and read outcomes | `FDI-L10`, `FDI-M05`, `FDI-M07/08`, `FDI-D03/04`, `FDI-D05–09`; `FDI-M06` fixture repair only | [fd_istream audit](missing_test_cases/cpp_fd_istream_lifecycle.md); source and focused stream/cross-prefix bodies checked; read errors must be captured before getters overwrite TLS state | 11 MISSING (6 lifecycle, 5 ordinary); no grouped parent retired; FDI-M04 is COVERED for an initialized empty destination, not a fresh destination; FDI-M06 is a fixture repair and excluded from strengthen counts |
| Math quaternion runtime guards | `QG-01–29` | [Quaternion guard audit](missing_test_cases/math_quaternion_guards.md); exact public receiver/operand method-state sites and direct test bodies checked | 29 lifecycle MISSING cases; existing destroyed-normalize assertion requires a Windows fixture repair tracked separately, not a new registration or strengthener |
| Math linear-algebra lifecycle and state outcomes | `MATH-LA-01–126`, excluding `05`, `08`, `42`, `51`, and `78–84` | Seven linear-algebra owners, public lifecycle/state overloads, and matching FT_TEST bodies reviewed in [math_owners.md](missing_test_cases/math_owners.md); fixture repairs are separately indexed | 115 lifecycle MISSING; 9 existing bodies need stronger return/state assertions; LA-42 is a fixture repair only; no grouped MISSING parent retired |
| Threading task scheduler | `TS-L02–L06`, `TS-G01–36`, `TS-A01–10`, `TS-R01–10` | [Scheduler lifecycle/guard audit](missing_test_cases/task_scheduler_lifecycle_guards.md); direct scheduler and cross-prefix bodies/source branches checked | 61 MISSING cases (58 lifecycle, 3 operational allocation paths); TS-R11 folded into TS-R03, TS-R12 provisional, TS-R13 held; no parent retired |
| Scheduled state and handle | `ST-03–10`, `HD-01–06`, `HD-08–11`, `HD-14–18`, `HD-21`, `HD-23` | [Scheduled-task state/handle audit](missing_test_cases/scheduled_task_state_handle.md); direct scheduled-task tests and scheduler integration bodies reviewed | 25 MISSING (13 lifecycle/resource/mutex, 12 ordinary); HD-12 strengthens existing body; HD-13a/b and HD-22 held; no parent retired |
| System_utils descriptor wrappers | `IO-M01/02/03/04/05/23/24/25/27/28/29/30`, `IO-S04` | `System_utils_file_io.cpp:59–167`, `System_utils_file_open.cpp:62+`; direct `*_with_error` bodies in `test_system_utils_file_io.cpp:281/289/303/318` | 13 unique ordinary MISSING cases; IO-C11 and IO-S02 strengthen existing tests; IO-M26 remains provisional. Stdio/FWRITE/flush/fclose suite not included. |
| JSON document lifecycle | `JDL-01–08`, `JDL-10/11`, `JDL-13–25`, `JDL-28–31`, `JDL-59`, `JDL-83–91` | `json_document.cpp:176–423,1160–1197`; body/source audit in [durable JSON ledger](missing_test_cases/json_document.md) | 37 accepted lifecycle MISSING; replaces PAR-01–06/PAR-08/09 (net +29); PAR-07 is a contract mismatch via JDL-12, not a missing test |
| Compatebility direct I/O | `CIO-05/06/07/08/09/13/14/19/20/25/26/27` | `Compatebility_file_io.cpp:69–217,332–443`; direct test bodies in system-utils, compatibility file-ops, and mutex-failure suites | 12 unique ordinary API/failure cases; POSIX-only CIO-06/26, Windows-only CIO-19/20; Windows now rejects negative descriptors before CRT conversion for CIO-25. CIO-27 duplicates FCP-C05 in the baseline. CIO-01/02/03/04/10/15 strengthen existing bodies |
| Compatebility memory and file-size fixtures | CMF-01–19 and CIO-29 | [Memory protection and file-size review](missing_test_cases/compat_memory_and_file_size.md) | 20 ordinary missing and two existing-body corrections; CIO-29 promoted from provisional and no historical MISSING retirement. |
| Compatebility mapped storage read/write | CMW-01–12 and CMR-01–11 | [Mapped storage audit](missing_test_cases/compat_mapped_storage_io.md) | 23 ordinary missing and one existing caller-body correction. No historical MISSING retirement. |
| Compatebility time and service wrappers | CTM-01-26 and CSV-01-10 | [Time and service audit](missing_test_cases/compat_time_and_service.md) | 36 ordinary missing and one existing-body correction. No historical MISSING retirement. |
| Compatebility cross-process wrappers | CXP-01-25 | [Cross-process wrapper audit](missing_test_cases/compat_cross_process.md) | 25 ordinary missing and two existing-body corrections. Public CP-06/07 and CP-WIN-01 stay with CrossProcess, with no historical MISSING retirement. |
| Compatebility native entropy | CER-01-18 | [Native entropy audit](missing_test_cases/compat_entropy.md) | 18 ordinary missing. RNG-32 aliases CER-01; RNG-17b remains an existing correction. No historical MISSING retirement. |
| Compatebility thread wait and wake wrappers | CWT-01-18 and CWT-20-40 | [Thread wait audit](missing_test_cases/compat_thread_wait.md) | 39 ordinary missing and two existing-body corrections. CWT-19 is provisional. No historical MISSING retirement. |
| Compatebility stack traces and syslog | CDI-01-33 | [Diagnostics wrapper audit](missing_test_cases/compat_diagnostics.md) | 33 ordinary missing and three existing-body corrections. No historical MISSING retirement. |
| Compatebility capture and renderer follow-up | `DT-F08`, `DT-F10–15` | [Compatibility ownership](missing_test_cases/debug_trace_followup.md#compatibility-ownership) | Seven ordinary cases. DT-F05/06/07/09 alias CDI-01/02/03/09 and add zero. |
| Compatebility terminal and write adapters | CTI-01-30 | [Terminal and write-adapter audit](missing_test_cases/compat_terminal_io.md) | 30 ordinary missing and two existing-body corrections. ReadLine RDN-08/09 supersede provisional RDL-P01 for session cleanup. No historical MISSING retirement. |
| Compatebility directory enumeration | CDR-01-20 | [Directory enumeration audit](missing_test_cases/compat_directory.md) | 20 ordinary missing and two existing-body corrections. Directory close-error ownership contract remains open. No historical MISSING retirement. |
| Compatebility temporary path and comparison follow-up | CPT-01-10 | [Path follow-up audit](missing_test_cases/compat_path_followup.md) | 10 ordinary missing. The former provisional CPATH-22 is resolved as an alias. No historical MISSING retirement. |
| Compatebility socket adapters | CSK-01-20 | [Socket adapter audit](missing_test_cases/compat_socket_adapters.md) | 20 ordinary missing and one existing-body correction. No historical MISSING retirement. |
| Compatebility native file-watch failures | CFW-01-20 | [Native watch audit](missing_test_cases/compat_file_watch.md) | 20 ordinary missing. Native adapter coverage is separate from the held public worker cleanup and error contract. No historical MISSING retirement. |
| Compatebility platform sound devices | CSD-01-30 | [Native sound adapter audit](missing_test_cases/compat_sound_devices.md) | 30 ordinary missing and one existing-body correction. DUMB public factory and lifecycle cases remain separate. No historical MISSING retirement. |
| Compatebility platform controls | CIN-01-26 | [Native controls audit](missing_test_cases/compat_controls.md) | 26 ordinary missing and one existing-body correction. DUMB wrapper state tests remain separate. No historical MISSING retirement. |
| Compatebility native rendering windows | CRW-01-28 | [Native rendering window audit](missing_test_cases/compat_render_windows.md) | 28 ordinary missing. DUMB owner lifecycle and registered coverage remain separate. No historical MISSING retirement. |
| Compatebility system queries and small adapters | CSY-01-26 | [System query audit](missing_test_cases/compat_system_queries.md) | 26 ordinary missing and one existing-body correction. Borrowed home-path ownership remains an open contract question. No historical MISSING retirement. |
| Compatebility native file mutations and sync | CFM-01-20 | [File mutation and sync audit](missing_test_cases/compat_file_mutations.md) | 20 ordinary missing. Native retry/sync cases complement the public atomic-transaction assertions. No historical MISSING retirement. |
| Compatebility file metadata and permissions | CFMETA-01-18 | [File metadata and module cross-reference](missing_test_cases/compat_file_metadata.md) | 18 ordinary missing and two existing-body corrections. The broader source/test-body review is recorded across all compiled families. No historical MISSING retirement. |
| PThread mutex lifecycle follow-up | PML-01-20 | [Mutex lifecycle follow-up](missing_test_cases/pthread_mutex_lifecycle_followup.md) | 20 MISSING (14 lifecycle, 6 ordinary) and three existing-body corrections. One existing grouped abort body is marked for splitting. No historical MISSING retirement. |
| PThread condition-variable follow-up | PCV-01-24 | [Condition-variable follow-up](missing_test_cases/pthread_condition_followup.md) | 24 MISSING (6 lifecycle, 18 ordinary) and two existing-body corrections. PS-C05 was provisional and is now counted once as PCV-06. No historical MISSING retirement. |
| PThread thread primitives | PTP-01-20 | [Thread primitive review](missing_test_cases/pthread_thread_primitives.md) | 20 ordinary missing and two existing-body corrections. Threading owner cases remain separate. No historical MISSING retirement. |
| PThread lock-tracking follow-up | PLT-01-22 | [Lock-tracking audit](missing_test_cases/pthread_lock_tracking_followup.md) | 22 ordinary missing and one existing-body correction. No historical MISSING retirement. |
| PThread rwlock native failures and buffer growth | PRN-01-20 | [Rwlock and buffer follow-up](missing_test_cases/pthread_rwlock_native_followup.md) | 20 MISSING (4 lifecycle, 16 ordinary) and two existing-body corrections. PRW-P02 and PTM-P01a/b/c were provisional and now map to the specified cases. No historical MISSING retirement. |
| PThread workspaces, atomics, and utilities | PTU-01-24 | [Workspace and utility audit](missing_test_cases/pthread_workspace_and_utilities.md) | 24 MISSING (6 lifecycle, 18 ordinary). Broader source/test-body review complete for the compiled PThread surface. No historical MISSING retirement. |
| System_utils environment snapshot and sandbox follow-up | SEN-01-20 | [Environment follow-up](missing_test_cases/system_utils_environment_followup.md) | 20 MISSING (5 lifecycle, 15 ordinary) and two existing-body corrections. No historical MISSING retirement. |
| System_utils health registry and locale helpers | SHL-01-18 | [Health and locale audit](missing_test_cases/system_utils_health_locale.md) | 18 MISSING (3 lifecycle, 15 ordinary) and two existing-body corrections. No historical MISSING retirement. |
| System_utils service setup and signal follow-up | SSD-01-17 | [Service and signal audit](missing_test_cases/system_utils_service_followup.md) | 17 ordinary missing and one existing-body correction. No historical MISSING retirement. |
| System_utils file copy and permission helpers | SUF-01-18 | [File-copy follow-up](missing_test_cases/system_utils_file_copy_followup.md) | 18 ordinary missing and one existing-body correction. No historical MISSING retirement. |
| File remaining public API | `FAPI-M01–23`, `FAPI-M24a/b`, `FAPI-M25–30`; `FAPI-S01–03` strengthen existing bodies | [Remaining File API audit](missing_test_cases/file_public_api_remaining.md); source branches and direct File wrapper bodies checked, including negative descriptors, pointer preflight, hash output preservation, zero-size write, and path metadata behavior | 31 ordinary MISSING, no historical parent retired; three existing body-strengthening tasks. FAPI-P01/02 remain provisional; native Windows fixture behavior is not executed or claimed |
| File Watch owner lifecycle and API outcomes | `WATCH-OWN-M01–M29`, `M31–M38`, `M40–M50` (MISSING); `WATCH-OWN-S01/S20/S21` (strengthen existing) | [File Watch owner audit](missing_test_cases/file_watch_owner.md); `File/file_watch.hpp/.cpp` and compatibility backend topology matched to all eight direct registrations and the Config factory teardown body | 48 MISSING (29 lifecycle, 19 ordinary), no historical MISSING parent retired. COMP-C02/FS-L-04 are aliases to existing covered evidence; native setup/read failure COMP-G02/RES-06 remains held. Three strengthening tasks span two existing bodies. Six provisional rows include one alias, so five distinct provisional cases remain outside the rollup. |
| Big Number public API/lifecycle | `BN-L03/04/07/10/14–18/20/23–27/32a/33/35/36/38a/40/41/49–51`, `BN-O02/04a/b/07/13a–d/14a–e/25/30–32`; replaces historical `CPP-L28` with `BN-L20` lineage | [Big Number checklist](missing_test_cases/cpp_big_number.md); public lifecycle, data, arithmetic, serialization and error paths matched against direct Big Number test bodies | 42 MISSING (32 lifecycle/state, 10 ordinary); retire one parent for net +41 overall / +31 lifecycle. Six existing bodies need strengthening; seven source/contract rows stay held. Four raw-storage callbacks are counted only in fixture review. |
| Compression public API/resources | `CMP-LM03`, `CMP-MM01–09`, `CMP-OM01–08/10–16/18–32`, `CMP-AM01–03`, `CMP-OP03`; historical `CMP-O05/O06` reclassified as strengthening | [Compression audit](missing_test_cases/compression.md); source/API paths matched to direct compression, memory, stream, and Base64 test bodies; deterministic allocation sites and destination growth are distinguished | 44 MISSING (1 lifecycle, 43 ordinary), net +42 after retiring CMP-O05/O06 into strengthening; 15 existing-body strengtheners. Four provisional cases and ten source/contract holds remain. One unmatched grouped historical MISSING row is preserved until the detailed-vs-aggregate baseline discrepancy is reconciled. |
| Crypto lifecycle, backend and standalone method outcomes | `CRY-L06/L07`, `CRY-BL01/02/04-U/04-D/05/06/07/09`, `CRY-BO01–07/10/12/13/15`, `CRY-O04`; replaces `CRY-L06/L07` historical parents | [Crypto lifecycle/backend audit](missing_test_cases/crypto_lifecycle_backend.md); registered Crypto lifecycle, backend wrapper, standalone primitive/session bodies and implementation branches checked | 22 MISSING (10 lifecycle, 12 ordinary); retires two historical lifecycle M rows for net +20 overall / +8 lifecycle. Eight COVERED, two PROVISIONAL, and eleven HOLD rows remain separate; standalone O04 exercises output clearing after invalid role, whereas adapter BO02 rejects before forwarding and keeps output sentinels unchanged. O05 is the remaining alias-matrix provisional; no strengthening delta. |
| Encryption AEAD context lifecycle/guards | `ENC-L03a/c/d/e/f`, `ENC-L04`, `ENC-L08–27`, `ENC-L29–43`; replaces historical `ENC-L03/L04` parents | [Encryption audit](missing_test_cases/encryption.md); source and `test_encryption_*.cpp` bodies checked for AEAD context state/guards, with TLS client moves and free/provider calls kept distinct | 41 lifecycle MISSING; retires two historical M rows for net +39. ENC-L03b is one strengthening task on an existing recovery body; ENC-L28 and O04/O05 remain provisional; three static-only ownership/self-U contract holds are excluded. OpenSSL feature-gated test group/build inclusion is not established by source discovery. |
| API streaming-handler/retry-policy lifecycle | `API-14a`, `API-15a`; replaces historical grouped `API-14/15` one-for-one | [API lifecycle audit](missing_test_cases/api_lifecycle.md); each duplicate `initialize()` branch and corresponding direct class test-file coverage were inspected | 2 independently runnable lifecycle MISSING cases; 0 net change to the grouped baseline, no strengthening/fixture delta. Other copy/move/safety/API states remain open. |
| HTML document lifecycle guards | `HTML-02–05`; replaces identical historical rows 1:1 | [HTML audit](missing_test_cases/html.md); document lifecycle bodies and exact historical row mapping checked | 4 lifecycle MISSING cases; +0 overall and +0 lifecycle |
| Config JSON-writer null value | `CFG-01`; new | [Config audit](missing_test_cases/config.md); JSON config writer rejects a null value | 1 ordinary MISSING; +1 overall |
| Observability counter-query null output | `OBS-01`; new | [Observability audit](missing_test_cases/observability.md); `observability_get_counters` rejects a null output pointer | 1 ordinary MISSING; +1 overall |
| CrossProcess Windows lifecycle | `CP-WIN-01`; new | [CrossProcess audit](missing_test_cases/cross_process.md); Windows-specific gap is distinct from the covered POSIX analog `CP-04` | 1 lifecycle MISSING; +1 overall / +1 lifecycle |
| CrossProcess descriptor transport failures | `CP-06`, `CP-07`; replaces historical grouped `CP-06/07` one-for-one | [CrossProcess audit](missing_test_cases/cross_process.md); direct source/body review confirms partial-frame receive preserves destination and invalid-descriptor send preserves input | 2 ordinary MISSING; +0 net overall / +0 lifecycle |
| Networking duplicate HTTP server initialization | `NET-17a`; replaces historical `NET-17` one-for-one | [Networking HTTP/2 audit](missing_test_cases/networking_http2.md); source guard and direct test-body evidence checked | 1 lifecycle MISSING; +0 net overall / +0 lifecycle |
| API default request pre-initialization | `API-02a`; replaces historical `API-02` one-for-one | [API TLS lifecycle follow-up](missing_test_cases/api_tls_lifecycle_followup.md); exact source branch and fixture evidence checked; other TLS proposals remain held | 1 lifecycle MISSING; +0 net overall / +0 lifecycle |
| TLS client validation, destroy, and owner failure outcomes | API-01a/b, API-03a/b, API-04a, API-TLS-F01–05 | [TLS owner audit](missing_test_cases/api_tls_owner_failures.md) | 10 lifecycle MISSING, net +8 after replacing API-01 and API-03. API-04 live transport ownership stays open. One existing OpenSSL test repair. |
| Scripting destroy and no-op lifecycle | `SC-L06` replaces itself one-for-one; `SC-L07-U/D` are separate new cases; retain remaining `SC-L07` scope | [Scripting runtime follow-up](missing_test_cases/runtime_followup.md#scripting); direct engine destroy/reinitialize and default/destroyed no-op paths reviewed | 3 lifecycle MISSING; +2 net overall / +2 lifecycle; one historical `SC-L07` parent remains held for broader scope |
| DUMB selected ordinary outcomes | `DU-O06-RIFF-SHORT`, `DU-O07-ZERO-CHANNELS`, `DU-O09-INVALID-SPEC`, `DU-O13-IS-DOWN-COUNT`, `DU-O13-WAS-PRESSED-COUNT`; replaces narrow `DU-O13` parent with its two children | [DUMB/CardGame follow-up](missing_test_cases/dumb_cardgame_followup.md); fixed-input WAV/backend source guards and separate public control-query bodies checked | 5 ordinary MISSING; +4 overall; other DU-O06/07/09 scenarios remain within their historical parents |
| CardGame destroy lifecycle outcomes | `CARDGAME-L04a`, `CARDGAME-L12a`, `CARDGAME-L13a`, `CARDGAME-L14a`; replaces only historical `CARDGAME-L04` | [DUMB/CardGame follow-up](missing_test_cases/dumb_cardgame_followup.md); destroy no-op/repeated-destroy bodies and state observations checked; post-destroy method probes remain held | 4 lifecycle MISSING; +3 overall / +3 lifecycle; CARDGAME-L12/13/14 remain open for other scope |
| Config allocation cleanup and writer cases | `CFG-L-01/02` replace `FS-L-18`; `CFG-O-01` new | [Config reconciliation](missing_test_cases/config_observability_sink_reconciliation.md); both allocation cases require failure followed by no-cap successful retry; retain `FS-O-27` | 3 new MISSING (2 lifecycle, 1 ordinary); +2 overall / +1 lifecycle; CFG-01 was counted in the prior intake |
| Observability lifecycle cleanup | `OBS-L6`; replaces historical `OBS-L6` one-for-one | [Config/Observability/Sink reconciliation](missing_test_cases/config_observability_sink_reconciliation.md); source and cleanup-state body evidence checked | 1 lifecycle MISSING; +0 net overall / +0 lifecycle; OBS-01 was counted in the prior intake |
| CardGame initialized engine self-move | `CG-LIFE-01`; new | CardGame source and matching lifecycle body verified | 1 lifecycle MISSING; +1 overall / +1 lifecycle |
| Scripting initialized destination move | `SCR-L01`; new | Scripting source and matching body verified for an initialized destination owning a literal buffer and source-to-destination transfer | 1 lifecycle MISSING; +1 overall / +1 lifecycle |
| Command independently runnable runtime cases | `CMD-01/03/04`, `CMD-05a–f`, `CMD-S01–03`; replaces grouped `CMD-01/03/04/05` | [Command audit](missing_test_cases/command.md); null initialization/clear/query and stack state/setup behaviors matched to source and test bodies | 12 MISSING (9 lifecycle/setup/query, 3 ordinary); four old MISSING parents retired, net +8 overall / +5 lifecycle |
| DUMB ownership factory lifecycle | `DUMB-OWN-01`; new | [DUMB ownership audit](missing_test_cases/dumb.md); factory requires nonnull exact initialized state and observable CMA cleanup; no audio open | 1 lifecycle MISSING; +1 overall / +1 lifecycle |
| GPGR shader move lifecycle | `GPG-L01`; new | [GPGR audit](missing_test_cases/gpgr.md); both shaders initialize through existing fake-GL fixture and destination is explicitly destroyed before move | 1 lifecycle MISSING; +1 overall / +1 lifecycle; native create failure remains unresolved |
| API streaming-handler/retry-policy method and state cases | `API-16–53` except `API-34`, plus `API-54–59`; new | [API lifecycle audit](missing_test_cases/api_lifecycle.md); direct streaming and retry-policy source/body review; API-34 maps to an assertion already present in the streaming move body | 43 new MISSING (37 lifecycle, 6 ordinary); +43 overall / +37 lifecycle; API-34 adds one strengthen-existing task |
| Sink counted-string zero-length behavior | `SNK-S01`; new | [Sink audit](missing_test_cases/sink.md); direct source review confirms zero-length counted-string behavior | 1 ordinary MISSING; +1 overall; SNK-O3 was resolved in the later review row |
| Sink final broader review | `SNK-BR-01–12` | [Sink module review](missing_test_cases/sink_module_review.md) | 12 additional ordinary cases; SNK-O3 is replaced by SNK-BR-03 for +11 overall this pass. |
| Parser lifecycle and bounds slice | `PR-L01/02/L06–11`, `PR-B10–21`, `PR-TS22–25`, `PR-F26–37`; retires historical `PAR-75–79/PAR-81` | [Parser module audit](missing_test_cases/parser_module.md); source/body review matched these lifecycle, bounds, thread-safety, and failure cases | 36 lifecycle MISSING; retire six historical lifecycle parents for +30 overall / +30 lifecycle; PR-L03–05 strengthen one existing body; PAR-88–90 remain grouped historical MISSING |
| Foundation conversion, lookup, output, and grapheme cases | FND-02a.1/b.1, FND-03d.1/f.1/g.1, FND-04c.1/.2, FND-04e.1 | [Foundation fixture review](missing_test_cases/foundation_fixture_review.md) | 8 ordinary MISSING replace 7 historical entries, +1 overall. Alias IDs add zero. |
| Parser owner and getter guards | PF-G01–07 | [Parser follow-up](missing_test_cases/parser_followup.md#additional-accepted-ownerstate-cases) | 7 lifecycle MISSING, +7 overall and lifecycle. PF-88-S01 strengthens one existing body. PAR-88–90 retain their outstanding scopes. |
| Parser allocation and partial I/O | PF-88-01–18, PF-89-01–03 | [Allocation and I/O case audit](missing_test_cases/parser_allocation_and_io_cases.md) | 21 ordinary MISSING. PAR-88/89 retain unresolved allocation and read scope. |
| String buffer and base input stream lifecycle | CSB-01–13, CIS-01–14 replace CPP-L13 and CPP-L14 | [Stream lifecycle audit](missing_test_cases/cpp_stream_lifecycle_followup.md) | 27 lifecycle MISSING, net +25 overall and lifecycle. Two existing abort fixtures need repair. |
| String initialization, aliasing, and size boundaries | CSI-01–04, CSA-01–03, CSZ-01–02 replace CPP-L02 and CPP-O01/02 | [String initialization and boundary audit](missing_test_cases/cpp_string_boundary_failures.md) | 9 MISSING (4 lifecycle, 5 ordinary), net +6 overall and +3 lifecycle. Existing self-append, oversized append, and resize_length assertions remain credited. |
| File copy and DataBuffer failure stages | CFC-01–07, CDB-01–05 | [Failure stage audit](missing_test_cases/cpp_file_copy_data_buffer_followup.md) | 7 ordinary and 5 lifecycle MISSING. CPP-L19 is excluded as an obsolete class entry. The later DataBuffer review replaces CPP-L24. The path-level copy follow-up replaces FS-O-04. Net +11 overall and +4 lifecycle. |
| RNG stream lifecycle and failures | RGS-G01-U/D through RGS-G15-U/D, RGS-L01–31, RGS-F01–06 | [RNG stream audit](missing_test_cases/rng_stream_lifecycle.md), including exact guard and injected-failure sites | 67 additional MISSING (61 lifecycle and six ordinary). RGS-L03 replaces historical RNG-01. Net +66 overall and +60 lifecycle. |
| RNG deck and loot owners | RLO-DKG01–06 U/D, RLO-LTG01–04 U/D, six source-guard rows with U/I/D receivers, RLO-DKL01–22, RLO-LTL01–24, RLO-LEL01–30, RLO-LF01–09, RLO-O01–34 | [Deck and loot owner audit](missing_test_cases/rng_deck_loot_lifecycle.md), covering three owners and separate failure stages | +157 overall / +123 lifecycle. Nine proposal-only holds resolved in this scope and 24 source or contract checks tracked separately. |
| Errno production lifecycle diagnostics and internal writer | ERD-L01–07, ERD-O01–03 | [Errno diagnostic audit](missing_test_cases/errno_diagnostic_cases.md) | +10 overall and +7 lifecycle. ERR-LC-01 was held and subtracts nothing. The release-linked child fixture still needs implementation and native runtime proof. |
| Basic trim, predicates and tokenizer | BTE-01–24 and BTE-S01 | [Basic text boundaries](missing_test_cases/basic_text_boundaries.md) | +24 ordinary cases and one strengthen-existing task. No historical parent retired. |
| Basic memory contracts and arithmetic boundaries | BMB-01–19 | [Memory contract and body audit](missing_test_cases/basic_memory_body_audit.md) | 19 ordinary missing, no historical MISSING retirement, four existing-body corrections. B-MEM-03b.1 keeps its existing count with a stronger setup. |
| Basic numeric boundaries and exact parser assertions | BNB-01–20 | [Numeric boundary and body audit](missing_test_cases/basic_numeric_boundary_bodies.md) | 20 ordinary missing and eight existing-body corrections; no historical MISSING retirement. |
| Basic UTF-8 boundaries and exact output assertions | BUB-01–32, BUB-C01 | [UTF-8 boundary and body audit](missing_test_cases/basic_utf8_boundary_bodies.md) | 32 ordinary missing, ten existing-body corrections and one compile-only check excluded from the runtime total. No historical MISSING retirement. |
| Basic string and ASCII boundary audit | BSB-01–25 | [String and ASCII boundary audit](missing_test_cases/basic_string_boundary_bodies.md) | 25 ordinary missing and three existing-body corrections; no historical MISSING retirement. |
| Errno fixture and registry follow-up | ERC-O01–06 and ERC-C01–05 | [Fixture and registry follow-up](missing_test_cases/errno_fixture_and_registry_followup.md) | Six ordinary missing and five existing-body corrections; five compile-only assertions excluded. No historical MISSING retirement. |
| BMP public API, lifecycle, and promoted guard cases | `BMP-L01–11/L14–60`, `BMP-D01–03/D06–15/D19–23`, `BMP-F01–07`, `BMP-R06–07`, `BMP-E01–04/E10–16/E18–20/E25–27`; retires historical `BMP-L04/L05/O06` | [BMP audit](missing_test_cases/bmp.md); direct implementation and test-body review, including the verified constructed-object Windows lifecycle guards BMP-L20–60 | 102 MISSING (58 lifecycle, 44 ordinary); retire three historical M rows for +99 overall / +56 lifecycle; 5 strengthen-existing tasks; BMP-F08/BMP-P42/BMP-P43 remain provisional |
| BMP final broader review | `BMP-LK/LM/LG/LD/QD/FIO/BD` | [BMP module review](missing_test_cases/bmp_module_review.md) | 88 additional cases including 28 lifecycle. Three earlier provisional I/O proposals resolved into individual cases. No new historical MISSING parent retirements. |
| HTML selector and traversal review | `HTML-SL-01–33` | [HTML selector review](missing_test_cases/html_selector_followup.md) | 33 additional ordinary cases; no historical MISSING parent retirement. |
| HTML final broader review | `HL/HO, HTML-DLK/DC/DO/ND/AT/RM/WR` | [HTML module review](missing_test_cases/html_module_review.md) | 180 additional cases beyond the selector batch, including 82 lifecycle. Three existing-body corrections. No new historical retirement. |
| Regex API outcomes | `REG-O01–07`, `REG-O11–28`, `REG-L01`; new, no historical parent retired | [Regex audit](missing_test_cases/regex.md); direct regex source and test-body outcomes checked | 26 MISSING (2 lifecycle, 24 ordinary); +26 overall; REG-O08/O10 add two strengthening assertions to one existing body, REG-O09 is covered, and the broader review below replaces PAR-98/PAR-100 |
| Regex broader review | `REG-R01/A01–03`, `REG-G01–08`, `REG-B01–13`, `REG-C01–05`, `REG-F01–03/F05–06/F07a–b/F08–16` | [Regex module review](missing_test_cases/regex_module_review.md) | 46 ordinary cases beyond the original baseline. Replaces PAR-98 and PAR-100, for +44 overall beyond the original baseline. One existing capture-body correction. |
| Geometry point and shape queries | `GEO-POINT-01`, `GEOM-SI01–07` | [Point query audit](missing_test_cases/geometry_coordinates_followup.md) and [shape audit](missing_test_cases/geometry_shapes_followup.md) | Eight ordinary additions, no baseline retirement. |
| Geometry final broader review | `GPA-*`, primitive `GPL-[ACS]*`, accepted `GEO-SNAP-*`, `GQB-01–14`, and lock-helper `GPL-07–15` | [Geometry module review](missing_test_cases/geometry_module_review.md) | 106 additional cases, including 25 lifecycle. Six existing-body corrections and no new retirements. |
| CSV ownership follow-up | `CSVO-01` | [CSV ownership follow-up](missing_test_cases/csv_owner_broader_followup.md) | One new lifecycle case, no retirements. |
| CSV ordinary format follow-up | `CSVB-01/02a–d/03–05` | [CSV format follow-up](missing_test_cases/csv_format_broader_followup.md) | Eight ordinary cases, no retirements. |
| CSV final broader review | `CSVL-31–33/35–37`, `CVC-01–09`, `CVP-01–10`, `CSVA-01–06/08–27`, `CSVIO-01–11`, and `CSVD-01–13/15` | [CSV module review](missing_test_cases/csv_module_review.md) | 76 new registrations, including 17 lifecycle. CSVA-07 is covered; CSVD-14 extends CSVIO-05. |
| JSON broader document review | 52 operational JDL guards, `JDL-26/27`, `JLC-01–10`, `JLK-01–28`, nine JOWN cases and `JDI-01–11` | [Lifecycle](missing_test_cases/json_document_contract_followup.md), [lock](missing_test_cases/json_document_lock_followup.md), [ownership](missing_test_cases/json_document_ownership_cases.md), and [I/O](missing_test_cases/json_document_io_followup.md) | 112 additional cases, including 64 lifecycle. No new historical retirement. |
| JSON final broader review | `JSC/JSE`, `JSR/JSW/JSI`, `JBS`, `JFT/JTS`, and `JFIO` | [JSON module review](missing_test_cases/json_module_review.md) links the accepted ledgers | 100 additional cases, including 13 lifecycle. Two existing-body corrections. PAR-10 retired and replaced. |
| XML final broader review | `XAF/XLC/XLK`, `XBS`, `XMLIO/XMLFMT`, and `XIO` | [XML module review](missing_test_cases/xml_module_review.md) links the accepted ledgers | 71 additional missing outcomes, including 11 lifecycle. One child-allocation fixture correction; no new parent retirements. |
| YAML final broader review | `YLK/YLC/YAC`, `YAMLRB/YRP`, `YWGEN/YWN`, and `YAMLDOM` | [YAML module review](missing_test_cases/yaml_module_review.md) links accepted ledgers | 85 additional cases, including 13 lifecycle. Four existing-body corrections; no new parent retirements. |
| Parser initial DOM ownership | `PDOM-OWN-01/02` | [DOM ownership cases](missing_test_cases/parser_dom_owner_broader_followup.md) | Two lifecycle cases, no new retirement. |
| Parser final broader review | `PDN/PDD/PDL/PDOM-PN`, `PSRL/PSS/PSV/PSF/PSR`, `PLB/PHG/PHO/PIO` | [Parser module review](missing_test_cases/parser_module_review.md) | 305 additional cases including 203 lifecycle. No new historical parent retirements. |
| Parser lifecycle-class arguments | `PAR-ARG-01U/D–21U/D and 22D` | [Parser argument inventory](missing_test_cases/parser_argument_lifecycle_cases.md) | 43 additional lifecycle cases. No new historical retirement. |
| SCMA and PThread lifecycle-class arguments | `SCMA-ARG-01U/D–02U/D` and `PTH-ARG-01U/D–08U/D, 09D` | [Foundations](missing_test_cases/foundation_argument_lifecycle_followup.md) and [PThread](missing_test_cases/pthread_argument_lifecycle_followup.md) | 21 additional lifecycle cases. Basic, Errno, and CMA add no cases in this pass. |
| Config final broader review | `CPE, CPS, CFM/CFP-I, CFR, CFER, CFWR` | [Config module review](missing_test_cases/config_module_review.md) | 40 additional cases, including 18 ownership/lifecycle. Existing linkage and index evidence repairs remain separately tracked. |
| Template vector additional slice | `VEC-004/006/007/008/014/016/017/018/022/025/026/038/043/044/045/046/052/076/077/079` | `vector.hpp:256–422,427–575,582–666,804–840,956–1028,1324–1367`; source/body and deterministic CMA size-cap failure paths reviewed | 20 unique MISSING cases; 14 lifecycle, 6 ordinary; retire historical TPL-L02 and TPL-O01 (net +18 overall / +13 lifecycle); `VEC-020` strengthens existing error-preservation body |
| Template vector remaining fault seams | `VEC-039`, `VEC-040`, `VEC-084`, `VEC-086`; provisional `VEC-085/087` | [Vector remaining audit](missing_test_cases/vector_remaining.md); direct wrapper failure sites and recursive-mutex override reachability reconciled against vector and PThread FT_TEST bodies | 4 new MISSING cases (2 lifecycle, 2 ordinary); no historical MISSING parent retired; VEC-085/087 remain PROVISIONAL because the persistent override cannot target the second lock acquisition |
| Template vector lifecycle and element construction | VEC-009/010/031/032/078/080/082, VF-L01–02 and VF-O01–05 | [Vector follow-up](missing_test_cases/template_vector_followup.md) | 14 missing (six lifecycle, eight ordinary); no historical parent retired. VEC-011 is one existing-body correction. |
| Template utility headers | TAL-O01–13, TPR-O01–10, TUT-O01–10 | [utility headers](missing_test_cases/template_utility_headers.md) | 33 ordinary missing, no historical MISSING retirement; correct the existing Pair rvalue factory body and track six compile-only checks outside this count. |
| Template map guard slice | `MAP-G01–30-U/D`, `MAP-G31–35-U`, `MAP-G36-U/D` | `map.hpp:216–245,311–426,507,686–1507`; direct map abort tests checked in `test_template_map_thread_safety.cpp:110`; visitor/find forwarding and valid noexcept callbacks reviewed | 67 unique lifecycle MISSING cases; `MAP-G31–35-D` held for destroyed-source propagation mismatch; TPL-L07 reconciled by the map ownership follow-up |
| Template unordered_map owner slice | `UMAP-LC-002/014/020/033/036/040/045/048`, `UMAP-FIND-056M/C`, `UMAP-LC-060/064U/064D/069/073/077/081/088a/089/090/091/095/097/099/101/052` | `unordered_map.hpp:527–567,612–1305`; `test_template_unordered_map_uninitialized_abort.cpp:177–310`; second raw-occupied allocation failure targeted after setup | 26 unique MISSING (25 lifecycle guards, one allocation failure); `LC-052` is ordinary; no historical M parent; remaining guard/copy-state candidates stay in owner ledger |
| Template unordered map lifecycle and capacity follow-up | UMAP-LC-005/007/012/013/019/021/031/034, UMAP-TS-034, UMAP-LF-01 and UMAP-OF-01–09 | [unordered map follow-up](missing_test_cases/template_unordered_map_followup.md) | 19 missing (10 lifecycle, nine ordinary), net +18 overall and +9 lifecycle after replacing TPL-L09. |
| Template vector and unordered map reconciliation | 33 UMAP owner cases and VC-L01–03/VC-O01–05 | [Container reconciliation](missing_test_cases/template_container_reconciliation.md) | 41 missing (15 lifecycle, 26 ordinary); no historical MISSING retirement. |
| Template unordered map nested types | UMI-L01–29/O01–08, UCI-L01–29/O01–09, UMP-O01–06 | [Nested types](missing_test_cases/template_unordered_map_nested_types.md) | 81 missing (58 lifecycle, 23 ordinary); no historical MISSING retirement. Four existing destroy bodies need direct return assertions. |
| CSV document lifecycle and guards | `CSVG-001–042`, `CSVL-02–05/07–09/11–12/14–15/17–19/21–23/25–26/28–30/34/38–53` | [Current CSV owner ledger](missing_test_cases/csv_document.md); actual `test_csv.cpp` bodies plus parser backend synthetic native-free read failure reviewed; CSVL-21 exact first-field allocation failpoint verified | 81 unique lifecycle MISSING; replaces eight PAR-56–63 grouped M rows (net +73); CSVL-01/06/20/24/27 strengthen existing bodies; CSVL-31–33/35–37 remain source mismatches |
| Logger focused slice | `LOG-L01/02`, `LOG-L03a/b`, `LOG-L04/05/07`, `LOG-L08a/b`, `LOG-L10/12/13/14/15/18`, `LOG-O3a` | `logger.cpp` state/sink paths and direct logger test bodies reviewed; `su_set_write_syscall_hook` reaches negative file-write path | 16 unique MISSING (15 lifecycle, 1 other); replace historical LOG-L10 and LOG-O3 M rows (net +14 overall / +14 lifecycle); `LOG-L09` strengthens existing test |
| Logger final broader review | `LOG-G/LT/A/ARG/IL/OR/HLP/FMT/SNK/FILE/REM/W, LOGC-I` | [Logger module review](missing_test_cases/logger_module_review.md) | 303 additional cases, including 172 lifecycle or ownership. Three new existing-body corrections. No new historical retirement. |
| Observability final broader review | `OBS-OC/OT/CT/HG, OBS-BF/BO/GM/NM/BR` | [Observability module review](missing_test_cases/observability_module_review.md) | 85 additional cases including 30 lifecycle; retires OBS-L7 and OBS-O2 for a net +83 overall and +29 lifecycle. One existing-body correction. |
| Analytics exporter, worker and session review | AN-LA, AN-EX-01–18, AN-IO-01–16, AN-SO-01–48, AN-MA-01–10 | [Analytics module review](missing_test_cases/analytics_module_review.md) | 98 additional independent cases, including 15 lifecycle, with no historical MISSING retirement. |
| Threading scheduler trace registry | TH-TR-01–19 | [Trace registry and span review](missing_test_cases/threading_trace_followup.md) | 19 ordinary MISSING with no historical retirement; TH-TR-20/21 are tracked separately as test-support cases. |
| Analytics receiver and typed lifecycle arguments | AN-SL-R, AN-SL-I, AN-SL-P, AN-SL-O, AN-SL-C | [Session lifecycle review](missing_test_cases/analytics_session_lifecycle_followup.md) | 64 lifecycle MISSING with no historical retirement; 22 inactive diagnostic or sentinel query combinations remain held. |
| Threading start, transfer and scheduler records | TH-OW-01–11, TS-ARG-01–04 | [Thread owner follow-up](missing_test_cases/threading_thread_start_and_transfer.md) and [scheduler record arguments](missing_test_cases/threading_scheduler_argument_followup.md) | 15 lifecycle MISSING with no historical retirement. Thread/pool argument reconciliation adds no duplicate rows. |
| Threading lifecycle migration and operation failures | CAN-X14–17, TH-AS, TH-CU, TH-BQ/BQ-02/32/33, TH-MIG, TH-GA/GR-X, TH-RG, TPO/TH-G03 and TP-G promotions | [Threading module review](missing_test_cases/threading_module_review.md) | 194 net cases including +163 lifecycle and three existing-body corrections. Supersedes TCO-L01/L10 and UL-L04–07; reclassifies UL-O01–04. |
| Threading scheduler ownership, submissions and cancellation | TH-SM, TH-SF, TH-STF, CAN-X01–08/X11–13, TS-OP-01–09, TS-ARG-05–16 | [Threading module review](missing_test_cases/threading_module_review.md) | 143 further net cases including +128 lifecycle and one existing-body correction. Supersedes two historical accepted handle-assignment cases and reclassifies two handle setup failures. |
| Crypto stateless primitives follow-up | CRY-P01/02 | [Primitive review](missing_test_cases/crypto_primitives_followup.md) | Two ordinary MISSING with no historical retirement. CRY-P03 remains provisional. |
| Crypto final broader review | CRY-L/BL/BO promotions, CRY-SH, CRY-BF, CCF, CRY-HL, CS-F, CRYR-04 | [Crypto module review](missing_test_cases/crypto_module_review.md) | 130 new cases, 58 lifecycle. CRY-O04 is covered and removed, for 129 net; five existing-body corrections and five test-support specifications tracked separately. |
| Encryption final broader review | ENC-L28, ENC-AL, ENC-AP, ENC-AO, ENC-H, ENC-HS, ENC-DP, ENC-D, EFK and RSA-F | [Encryption module review](missing_test_cases/encryption_module_review.md) | 209 new cases, 77 lifecycle and four existing-body corrections. Resolves the grouped AEAD provider hold; RSA is stack-based and its exponent fallback remains provisional. |
| Command final broader review | CMD-ST-01/03–11, CMD-O01–03, CMD-C01/05/06 | [Command storage](missing_test_cases/command_storage_followup.md) and [operations](missing_test_cases/command_operations_followup.md) | 16 added cases including eight setup or reset; three existing-body corrections. CMD-ST-02 refines CMD-03 without a new count. CMD-C05 resolves CMD-10. |
| CLI final broader review | CLI-PA/CF/P promotions, CLI-NUM-F, CLI-VH, CLC | [CLI module review](missing_test_cases/cli_module_review.md) | 108 added cases including 10 ownership. Existing completion size, direct lookup and getter guards are credited once. Positional rollback refines CLI-N08 without another registration. |
| CrossProcess final public review | CP-RS-01–07, CP-MC-01–07, CP-WIN-02–07 | [Public review](missing_test_cases/cross_process.md) | 20 additional cases including 17 lifecycle or ownership. Native Compatibility cases are tracked separately. |
| Storage receiver, owner setup and transaction follow-up | KSR-01-58, STO-C01-C11, STO-W01-W21, STO-X01-X12 | [Receiver states](missing_test_cases/storage_store_receiver_followup.md), [transfer](missing_test_cases/storage_store_transfer_followup.md), [worker](missing_test_cases/storage_worker_followup.md), [transactions](missing_test_cases/storage_transaction_followup.md) | +102 overall / +69 lifecycle and three existing-body corrections. STO-L9 remains the sole path-initializer reentry case. |
| Storage entry and operation follow-up | STO-EF06/09/12/14/19/20/23-26/28/29, STO-X15-20, STO-N01-N16, STO-S01-S10, STO-IO04-IO13 | [Broader review](missing_test_cases/storage_module_review.md) | +54 overall / +10 lifecycle or ownership and two existing-body corrections. Baseline aliases are excluded. |
| Storage entry and argument states | STO-G-U01-U09, STO-G-D01-D09, STO-G-C01-C02, STO-G-M01-M02, STO-G-X01-X02, STO-G-Q01-Q04, STO-G-S01/S02/S04, STO-VR01-VR06, STO-A01-A38; retire grouped STO-T3d/f | [Entry guards and records](missing_test_cases/storage_entry_guard_followup.md), [store arguments](missing_test_cases/storage_argument_followup.md) | 75 cases; +73 overall / +69 lifecycle or ownership. |
| DUMB WAV, playback, wrappers and render owner | DU-W01-W34 except W13/W34, DU-P01-P13 except P12, DCC missing rows, DRW-R01-R19 and DRW-O01-O23 | [Broader review](missing_test_cases/dumb_module_review.md) | +111 overall / +29 lifecycle or ownership and three existing-body corrections. |
| DUMB audio lifecycle and destroyed-source evidence | DUMB-AL missing rows; DUMB-AL-F11 and DU-LS01-LS06 corrections | [Audio checklist](missing_test_cases/dumb_audio_lifecycle_followup.md), [broader review](missing_test_cases/dumb_module_review.md) | +56 overall / +56 lifecycle and seven existing-body corrections. |
| Scripting lifecycle and serialized envelope | SCR-R01-R28, SCR-L02/L05-L08, SC-BE01-BE12 | [Lifecycle](missing_test_cases/scripting_lifecycle_followup.md), [serialization](missing_test_cases/scripting_bytecode_envelope_followup.md) | +45 overall / +33 lifecycle and one existing-body correction. The three baseline references keep their prior counts. |
| Scripting source, natives, verifier and executor | SCR-S missing rows, SCRN rows, SC-VE01-VE25, SC-EX01-EX14/EX17-EX19 | [Scripting broader review](missing_test_cases/scripting_module_review.md) | +102 ordinary cases and five distinct additional existing-body corrections. Five source rows alias executor rows. |
| Application broader public owner and failure review | ASF-01-ASF-47 and APP-SET-I01; APP-AUTH, APP-AR, APP-TX, APP-A and APP-CRED missing rows | [Application broader review](missing_test_cases/application_module_review.md) | +223 overall / +148 lifecycle or ownership and seven existing-body corrections. |
| Networking state, resource and facade follow-ups | NET socket, NAT, QUIC and replication rows; NRP, NTLS, NED, H2F and NW accepted rows | [Networking broader review](missing_test_cases/networking_module_review.md) | +569 overall / +462 lifecycle or ownership and seven existing-body corrections. |
| Networking transport and concrete datagram adapter lifecycle | NET-LT/LC/handshake/secure-channel/datagram receiver rows; NET-LX and NET-LP missing rows | [Transport lifecycle review](missing_test_cases/networking_transport_lifecycle_followup.md) | +167 lifecycle cases after reconciliation with NED and NET-T cases. |
| API pool, signing and promise/async follow-ups | API-POOL, API-SIGN and AP accepted rows | [API broader review](missing_test_cases/api_module_review.md) | +109 overall / +55 lifecycle and six existing-body corrections. |
| API request argument boundaries, plain request, retry, metrics and TLS | API-BOUND, API-PL, API-RS and API-TLS accepted rows | [API broader review](missing_test_cases/api_module_review.md) | +239 overall / +180 lifecycle or ownership and three existing-body corrections. TLS async wrappers defer to the existing AP case IDs. |
| GPGR shader, window and GL loader | GPW-01–39, GPS-04–08 and GPS-10–11 | [GPGR broader review](missing_test_cases/gpgr_module_review.md) | 46 accepted additions. Replace GP-L08 and GP-L09 through GPW-15 and GPW-20. Net +44 overall / +38 lifecycle or ownership. Eight existing-body corrections. |
| Game runtime, progression, effects, and persistence | GAME-PRE, QAG accepted rows, GES, GBED, GAME-CORE, GAME-RARG and GIP | [Game broader review](missing_test_cases/game_module_review.md) | +552 overall / +539 lifecycle or ownership and nine new existing-body corrections. |
| Game snapshots, spatial APIs, item owners, world composition, and Game-side voxel operations | GSNP, GSP, GILF/GILA, GWO, GVB accepted rows | [Game broader review](missing_test_cases/game_module_review.md) | +369 overall / +358 lifecycle or ownership and 49 existing-body corrections. |
| Game economy, crafting and equipment | GEA, nested component numbered rows, and crafting accepted rows | [Game broader review](missing_test_cases/game_module_review.md) | +388 overall / +368 lifecycle or ownership and four existing-body corrections. |
| CardGame broader engine and public owner review | CGE, CGHO, CG-FMT/COL/DECK/RNG, CGZR and associated transitions, replay/bridge cases, CSF | [CardGame broader review](missing_test_cases/cardgame_module_review.md) | 985 additional registrations. CARDGAME-L12/L13/L14 replaced by their specific cases. Net +982 overall / +699 lifecycle or ownership. Seven existing-body corrections. |
| Atomic file replacement | `FAR-01/04/05/06/06a/07/08/09/13/14/18/18a` | Native temp/open/write/replace paths and direct `FT_TEST` bodies reviewed in [file replacement checklist](missing_test_cases/file_atomic_replace.md); wrapper boundaries separated | 12 unique MISSING (4 Filesystem, 8 File); retire historical `FS-L-07` as covered at native replacement site (net +11 overall / −1 lifecycle); FAR-02/03/10/11/17/22/27 strengthen existing bodies |
| File/Filesystem canonical path ownership | `FPATH-M01/M02/M08` (Filesystem); `FPATH-M04/M05/M06/M09/M10/M11` (File) | [Canonicalization ownership audit](missing_test_cases/filesystem_canonicalization_ownership.md); wrapper preflight and resolution stages checked against exact APIs and existing whole-tree call sites | 9 ordinary MISSING (6 File, 3 Filesystem); no parent retirement. POSIX and Windows missing-path error codes are documented separately; no native Windows runtime claim. FPATH-M03/M07 remain held for symlink privilege/platform constraints. |
| PThread synchronization | `PS-M01`, `PS-M02c`, `PS-M05a/b`, `PS-R01`, `PS-R04b`, `PS-R07b`, `PS-C02/04/08/10/11` | `pt_mutex`, `pt_recursive_mutex`, and `pt_condition_variable` sources plus direct class test bodies; eight prior candidates retired as cross-prefix covered; PS-C01 covered by blocking-queue burst wake; PS-C03 is not separately counted | 12 unique MISSING registrations; 2 condition-variable safety enable/disable failure transitions are lifecycle; other 10 are ordinary method/state behaviors |
| PThread condition wait coverage retirement | `PS-C01` | [Blocking queue body](missing_test_cases/blocking_queue.md) burst wake behavior delivers queued items through the condition wait and asserts completion; wait must reacquire/unlock the returned mutex before delivery | Retire one previously counted ordinary MISSING case as COVERED; do not increment the shared covered-intake total. |
| CMA remaining reviewed cases | `CMA-10/11`, `CMA-18a/b`, `CMA-20a/b`, `CMA-21`, `CMA-29`, `CMA-32a/b`, `CMA-45c`, `CMA-46b`, `CMA-48a–e`, `CMA-58a–d`, `CMA-61a/b` | [Allocator audit](missing_test_cases/allocators.md); production branches and cross-prefix FT_TEST bodies reconciled; CMA-20b uses `alignment=2^63`, `size=MAX-80`; stat failures use the recursive-mutex override with sentinels | 23 unique MISSING registrations (other behavior); CMA-13, CMA-16, and CMA-47 strengthen existing bodies; CMA-55c/d are COVERED aliases |
| CMA `cma_free_double` empty allocated list | `CMA-32c` | [String-array cleanup audit](missing_test_cases/cma_free_double_audit.md); valid one-slot CMA-owned pointer array with immediate null terminator and live-slot baseline | 1 ordinary MISSING; distinct from null input CMA-32a and iteration-bearing CMA-32b |
| SCMA remaining operations | `SCMA-01`, `SCMA-03a`, `SCMA-08a/b`, `SCMA-50a` | `scma_state.cpp`, `scma_allocator.cpp`, `scma_io.cpp`; direct source and test body comparisons | 5 unique MISSING; SCMA-03a/08a/b lifecycle (+3), SCMA-01/50a other (+2); `SCMA-05` strengthens existing lock-failure body and retires one historical grouped MISSING row |
| SCMA batch I/O and allocator rows | `BIO-07/08/09/10/13/14/16R`, `SCMA-50b`, `SCMA-51a–d` | [Batch I/O audit](missing_test_cases/scma_batch_io.md) and [allocator checklist](missing_test_cases/allocators.md); `scma_io.cpp` validates handle, pointers, and logical extents before transfer; direct batch/scalar bodies cross-checked | 12 new ordinary MISSING; BIO-01–04 and BIO-06 alias SCMA-51/50 rows and are counted once. BIO-12 strengthens an existing scalar read body. SCMA-50a was already counted and is not included again. |
| CMA backend and statistics follow-up | `CMA-62a/b`, `CMA-63a–c`, `CMA-64`, `CMA-65a–c` | [Allocator audit](missing_test_cases/allocators.md); [backend state/allocation audit](missing_test_cases/cma_backend_state_audit.md); public transitions and operation branches checked against source and existing assertions | 9 new MISSING (2 lifecycle, 7 ordinary); `CMA-47` strengthens the existing seeded-payload comparison; no parent retired; backend ownership evidence and source-only policy holds do not change totals |
| CMA allocator transitions and backend dispatch | CMT-L01–06 and CMT-O01–12 | [CMA transition and dispatch follow-up](missing_test_cases/cma_transition_and_dispatch.md) | 18 missing (six lifecycle, 12 ordinary) and two existing-body corrections. No historical MISSING retirement. |
| CMA native failure paths and leak review | CNP-L01–02/O01–12; separate test support CNP-T01–05 | [Native failures and leak scope](missing_test_cases/cma_native_failures_and_leak_scope.md) | 14 production-path missing (two lifecycle, 12 ordinary). The five new leak support cases and 18 existing leak support cases are tracked separately and excluded here. |
| SCMA low-level statistics/synchronization | `SCMA-52U`, `SCMA-53`, `SCMA-54a/b`, `SCMA-59a–d` | [Low-level residual audit](missing_test_cases/scma_low_level_residuals.md); source and complete Test call-site search; stdout uses existing pipe-capture infrastructure | 8 new MISSING (5 lifecycle, 3 ordinary); one existing stats lock-error sentinel case strengthens; test-build leak-helper candidates remain excluded |
| SCMA runtime lifecycle and allocation sites | SCRT-L01–11/O01–04 | [Runtime lifecycle and allocation-site review](missing_test_cases/scma_runtime_lifecycle_followup.md) | 15 missing (11 lifecycle, four ordinary), and five existing-body corrections. No historical MISSING retirement. |
| SCMA typed accessor and proxy behavior | SAC-G01–11 U/D, SAC-L01, SACC-L11/43/45, SAC-O01–35 | [Accessor and proxy follow-up](missing_test_cases/scma_accessor_proxy_followup.md) | 61 missing (26 lifecycle, 35 ordinary), three existing-body corrections, no historical MISSING retirement. |
| SCMA batch I/O and leak-helper closure | SCB-O01–12; separate test support SCB-T01–07 and SCMA-LH-13 | [Batch and leak review](missing_test_cases/scma_batch_and_leak_closure.md) | 12 ordinary production-path cases and one existing-body correction. Eight newly admitted test-support cases join the prior 14 and are excluded from this total. |
| Time clock and calendar boundaries | `TCK-01–22`, `TAR-01–32`, `TTZ-01–07` | [Clock](missing_test_cases/time_clock_boundary_followup.md), [arithmetic](missing_test_cases/time_arithmetic_followup.md), [timezone](missing_test_cases/time_timezone_followup.md) | 61 ordinary missing cases and two existing-body corrections |
| Time parsing, formatting and owner synchronization | `TIME-PRF-01–25`, `TIME-SYNC-01` | [Parser and formatter](missing_test_cases/time_format_parse_followup.md), [synchronization](missing_test_cases/time_synchronization_followup.md) | 26 ordinary missing cases and one existing-body correction. Timer/FPS overlap retains earlier IDs. |
| RNG core, densities and split seeds | `RCF-01`, `RDF-01–37`, `RSS-01–05` | [Scalar](missing_test_cases/rng_core_followup.md), [densities and CDFs](missing_test_cases/rng_distribution_followup.md), [split seeds](missing_test_cases/rng_seed_split_followup.md) | 43 ordinary missing cases and seven existing-body corrections. Entropy-provider and nonfinite-parameter contracts remain open. |
| RNG broader review | `RGSAMP-01–21`, `RSO-01–47`, `RLO-X01–X12 U/D`, `RGE-L01–04`, `RGE-01–12` | [Module review and case links](missing_test_cases/rng_module_review.md) | 108 additional independent cases, including 28 lifecycle, and four existing-body corrections. Unresolved policies remain outside the case count. |
| Printf broader review | `PRA-01–18`, `PFE-01–27`, `PFC-01–12`, `PRT-B01/02`, `PFH-01–07` | [Module review and case links](missing_test_cases/printf_module_review.md) | 66 additional ordinary cases and one FILE write-stage fixture correction. PRT-O08/O09 grouped proposals resolve into accepted route and argument cases. |
| Time broader review | `TOP-01–17`, `TOP-L01–04`, `TWL-01–06`, `TTR-01–13`, `TIME-SB-02/03/07/08/09a–g/10–19`, `TDB-01–11` | [Module review and case links](missing_test_cases/time_module_review.md) | 72 additional cases including four lifecycle. TIME-SB-01, TTR-H01–06, and source/contract holds remain outside the counted cases. |
| Time owner slice | `TIME-OWN-01–27`, `TIME-OWN-28a/b`, `TIME-OWN-29–33`, `TIME-OWN-35–36`, `TIME-OWN-37–44` | [Time owner checklist](missing_test_cases/time_owners.md); three struct owners and direct assertion bodies checked, including deterministic clock/async, counter, and allocation paths | 44 accepted MISSING overall; prior intake added 12 (10 lifecycle, two ordinary), replaced historical lifecycle `FS-L-16`, and marked `TIME-OWN-34` COVERED; remaining Timer/FPS method coverage is partial |
| Time formatter allocation | TIME-FMT-01/02 replace FS-O-22 | [Formatter allocation audit](missing_test_cases/time_formatter_allocation.md) | 2 ordinary MISSING for separate wrapper and backing-buffer allocation sites, net +1 overall. |
| System_utils stream and tracer failures | SU-G01a, SU-TR-01/02 | [Stream/tracer failure audit](missing_test_cases/system_utils_stream_tracer.md) | 3 ordinary MISSING, net +2 after SU-G02 replacement. Residual SU-G01 was later replaced by SFS-L01. SU-G01c-S01 strengthens one existing body. |
| System_utils descriptor stream boundaries | SFS-L01–09, SFS-M01–10, SFS-O01–13 | [Descriptor stream review](missing_test_cases/system_utils_stream_boundaries.md) | +32 missing cases, +31 net and +8 lifecycle. SFS-L01 replaces residual SU-G01, classified historically as lifecycle. Three existing registrations need stronger assertions. |
| Thread owner, barrier and scheduled cancellation | TCB-01–11, TCO-L01–24, TCO-O01–06, TCS-L01 | [Threading boundary review](missing_test_cases/thread_owner_barrier_cancel.md) | 42 missing, +41 net overall and +35 lifecycle. TCS-L01 replaces TH-G02. Future terminal behavior requires a contract decision. |
| Threading once, countdown latch and thread-safe queue | ON-L01–11, ON-O01–07, CL-L01–17, CL-O01–08, TQ-L01–21, TQ-O01–14 | [Once, latch and queue review](missing_test_cases/threading_once_latch_queue.md) | +78 overall and +49 lifecycle. Two parked-waiter bodies need stronger setup. No historical parent retired. |
| Threading cancellation state, source, token and async | CAN-STG01–04 U/D, CAN-SOG05–07 U/D, CAN-STM and CAN-SOM with U/I/D receivers, CAN-SL01–16, CAN-OL01–13, CAN-O01–19 | [Cancellation owner review](missing_test_cases/threading_cancellation.md) | +68 overall and +49 lifecycle. Seventeen fix or fixture cases are tracked separately. No historical parent retired. |
| Threading lock guard ownership | UL-L01–26, UL-O01–14, EG-O01–06 | [Guard ownership review](missing_test_cases/threading_lock_guards.md) | +46 overall and +26 lifecycle. Includes 24 separately tracked compile/ownership/contract prerequisites. No historical parent retired. |
| File copy path wrapper and compatibility destination preparation | FCP-01–11, FCP-C01–05 | [File copy failure audit](missing_test_cases/file_copy_public_failures.md) | 16 ordinary cases and one existing test improvement. FS-O-04 replaced by FCP-05–10. Net +15 overall. FCP-05/06 need a precise read seam. |
| Config persistence and ownership | CFP-W01–23, CFP-L01–10, CFP-P01–05 | [Config persistence audit](missing_test_cases/config_persistence_boundaries.md) | 38 cases (10 lifecycle, 28 ordinary), +37 overall and +10 lifecycle after replacing FS-O-27. One shared fixture/evidence repair for shadowed Config runtime symbols. |
| Compression options guards, state and lock errors | CSO-G01–03 U/D, CSO-L01–08, CSO-O01–20 | [Compression options review](missing_test_cases/compression_options_lifecycle.md) | 34 missing cases (14 lifecycle and 20 ordinary). CMP-L03 replaced. Net +33 overall and +13 lifecycle. Forty source-dependent access guards tracked separately. |
| DataBuffer ownership, recovery and proxies | DBN-L01–14, DBN-O01–12 | [DataBuffer ownership audit](missing_test_cases/cpp_data_buffer_ownership_recovery.md) | 26 missing cases (14 lifecycle, 12 ordinary). CPP-L24 replaced. Net +25 overall and +13 lifecycle. Nine exact source/fixture cases tracked separately, with existing raw-storage repairs preserved. |
| Template string view lifecycle and subviews | TV-G01–15 with the stated U/D combinations, TV-L01–29, TV-O01–27 | [String view case audit](missing_test_cases/template_string_view.md) | 84 missing (57 lifecycle, 27 ordinary), net +82 overall and +56 lifecycle. TPL-L32/O12 replaced. One existing strengthening and 14 pending source/fixture cases recorded. |
| Template unique pointer ownership and failures | UP-G01U/D–11U/D, UP-L01–30, UP-O01–32 | [Unique pointer case audit](missing_test_cases/template_unique_ptr.md) | 84 missing (52 lifecycle, 32 ordinary), net +82 overall and +51 lifecycle. TPL-L18/O11 replaced. Ten additional cases pending source, contract, or fixture work. |
| Template ordered set lifecycle and failure paths | SET-G01U/D–12U/D, SET-L01–19, SET-O01–25 | [Ordered set case audit](missing_test_cases/template_set.md) | 68 missing (43 lifecycle, 25 ordinary), net +66 overall and +42 lifecycle. TPL-L10/O07 replaced. One existing fixture repair and ten source, contract, or fixture decisions tracked. |
| Template deque lifecycle and node ownership | DEQ-G01U/D–17U/D, DEQ-L01–18, DEQ-O01–36 | [Deque case audit](missing_test_cases/template_deque.md) | 88 missing (52 lifecycle, 36 ordinary), net +86 overall and +51 lifecycle. TPL-L05/O03 replaced. One existing fixture repair, 15 source or fixture decisions. |
| Template circular buffer lifecycle and wraparound | CBUF-G01U/D–11U/D, CBUF-G12U/13U, CBUF-L01–22, CBUF-O01–24 | [Circular buffer case audit](missing_test_cases/template_circular_buffer.md) | 70 missing (46 lifecycle, 24 ordinary), net +68 overall and +45 lifecycle. TPL-L15/O04 replaced. 14 source or fixture decisions tracked. |
| Template queue lifecycle, node ownership, and proxy | QUE-G01–14, QUE-L01–16, QUE-O01–30 | [Queue case audit](missing_test_cases/template_queue.md) | 60 missing (30 lifecycle, 30 ordinary), net +59 overall and +29 lifecycle. TPL-L13 replaced. Queue component of TPL-O08 resolved. Two existing fixture repairs and 13 source or fixture decisions tracked. |
| Template priority queue lifecycle, allocation, and heap ownership | PQU-G01U/D–16U/D, PQU-G17U/18U, PQU-L01–22, PQU-O01–33 | [Priority queue case audit](missing_test_cases/template_priority_queue.md) | 89 missing (56 lifecycle, 33 ordinary), net +88 overall and +55 lifecycle. TPL-L14 replaced. Priority queue component of TPL-O08 resolved. Two existing fixture repairs and 17 source or fixture decisions tracked. |
| Template stack lifecycle and node ownership | STK-G01U/D–12U/D, STK-L01–20, STK-O01–24 | [Stack case audit](missing_test_cases/template_stack.md) | 68 missing (44 lifecycle, 24 ordinary), net +66 overall and +43 lifecycle. TPL-L11 and shared TPL-O08 replaced. Three strengtheners, one fixture repair, 11 source or fixture decisions. |
| Template callable wrapper value semantics and failures | FN-O01–25 | [Callable wrapper case audit](missing_test_cases/template_function.md) | 25 ordinary missing, net +25 overall. TPL-L35 was provisional and is resolved without a MISSING retirement. Five source decisions tracked. |
| Template optional lifecycle, proxy access and failures | OPT-G01U/D–11U/D, OPT-G12U/13U, OPT-L01–25, OPT-O01–21 | [Optional case audit](missing_test_cases/template_optional.md) | 70 missing (49 lifecycle, 21 ordinary), net +68 overall and +48 lifecycle. TPL-L19/O17 replaced. One fixture repair, one strengthener, 12 source or fixture decisions tracked. |
| Template variant lifecycle, type dispatch and storage | VAR-G01U/D–10U/D, VAR-L01–22, VAR-O01–24 | [Variant case audit](missing_test_cases/template_variant.md) | 66 missing (42 lifecycle, 24 ordinary), net +64 overall and +41 lifecycle. TPL-L20/O18 replaced. Eighteen source or fixture decisions tracked. |
| Template tuple lifecycle, field access and storage | TUP-G01U/D–09U/D, TUP-L01–21, TUP-O01–20 | [Tuple case audit](missing_test_cases/template_tuple.md) | 59 missing (39 lifecycle, 20 ordinary), net +57 overall and +38 lifecycle. TPL-L21/O19 replaced. Four compile-time checks and 13 source/fixture decisions separate. |
| Template graph lifecycle, staged allocations and traversal | GRF-G01U/D–12U/D, GRF-L01–20, GRF-O01–32 | [Graph case audit](missing_test_cases/template_graph.md) | 76 missing (44 lifecycle, 32 ordinary), net +74 overall and +43 lifecycle. TPL-L29/O15 replaced. Two strengthening tasks, one fixture repair, 16 source/fixture decisions separate. |
| Template matrix lifecycle, guarded operands, and storage | TMX-G01U/D–16U/D, TMX-G17U/18U, TMX-L01–22, TMX-O01–38 | [Matrix case audit](missing_test_cases/template_matrix.md) | 94 missing (56 lifecycle, 38 ordinary), net +92 overall and +55 lifecycle. TPL-L30/O16 replaced. Twenty source or fixture decisions separate. |
| Template event emitter lifecycle, registry and dispatch | EME-G01U/D–10U/D, EME-G11U/12U, EME-L01–22, EME-O01–24 | [Event emitter case audit](missing_test_cases/template_event_emitter.md) | 68 missing (44 lifecycle, 24 ordinary), net +67 overall and +43 lifecycle. TPL-L28 replaced; TPL-O22 was provisional. Two existing fixture repairs and 18 source/fixture decisions separate. |
| Template pool lifecycle, handle ownership and staged growth | POL-G01U/D–04U/D, POL-G05U–07U, POL-L01–16, POL-HL01–12, POL-O01–17 | [Pool case audit](missing_test_cases/template_pool.md) | 56 missing (39 lifecycle, 17 ordinary), net +53 overall and +37 lifecycle. TPL-L22/L23/O09 replaced. Two fixture repairs, three strengthening tasks and 22 source/fixture decisions separate. |
| Template trie lifecycle, lookup and insertion allocation | TRI-G01U/D–05U/D, TRI-L01–18, TRI-O01–18 | [Trie case audit](missing_test_cases/template_trie.md) | 46 missing (28 lifecycle, 18 ordinary), net +44 overall and +27 lifecycle. TPL-L34/O21 replaced. One fixture repair and ten source or fixture decisions separate. |
| Template result lifetime, value access and factory allocation | RES-L01–16, RES-O01–12 | [Result case audit](missing_test_cases/template_result.md) | 28 missing (16 lifetime/state, 12 ordinary), net +26 overall and +15 lifecycle. TPL-L33/O20 replaced. Seven source decisions separate. |
| Template standalone iterator lifecycle and pointer boundaries | ITR-G01U/D–09U/D, ITR-L01–15, ITR-O01–16 | [Iterator case audit](missing_test_cases/template_iterator.md) | 49 missing (33 lifecycle, 16 ordinary), net +49 overall and +33 lifecycle. TPL-L31/O13 were provisional. Thirteen source or fixture decisions separate. |
| Template container serialization adapters | CSZ-S01–12, CSZ-J01–16, CSZ-Y01–16 | [Serialization case audit](missing_test_cases/template_container_serialization.md) | 44 ordinary missing, net +44 overall. TPL-O26 was provisional. Nineteen source or fixture decisions separate. |
| Template void promise lifecycle and readiness publication | VPR-G01–07, VPR-L01–08, VPR-O01–11 | [Void promise case audit](missing_test_cases/template_promise_void.md) | 26 missing (15 lifecycle, 11 ordinary), net +25 overall and +14 lifecycle. TPL-L27 replaced. Eleven source or fixture decisions separate. |
| Template value promise lifecycle and publication | VAP-G01–08, VAP-L01–09, VAP-O01–15 | [Value promise case audit](missing_test_cases/template_promise_value.md) | 32 missing (17 lifecycle, 15 ordinary), net +32 overall and +17 lifecycle. TPL-L26 was provisional. Fifteen source or fixture decisions separate. |
| Template void future lifecycle, binding, and wait errors | VFU-G01U/D–04U/D, VFU-G05U/06U, VFU-L01–20, VFU-O01–14 | [Void future case audit](missing_test_cases/template_future_void.md) | 44 missing (30 lifecycle, 14 ordinary), net +44 overall and +30 lifecycle. TPL-L25 was provisional. Two strengthenings and 17 source or fixture decisions separate. |
| Template value future lifecycle, binding, and wait vs. retrieval | VAF-G01U/D–04U/D, VAF-G05U/06U, VAF-L01–18, VAF-O01–14 | [Value future case audit](missing_test_cases/template_future_value.md) | 42 missing (28 lifecycle, 14 ordinary), net +41 overall and +28 lifecycle. Replaces remaining TPL-O23 parent. Three strengthenings and 19 source or fixture decisions separate. |
| Template shared pointer guards, ownership, and exact failures | SHR-G01U/D–14U/D, SHR-L01–24, SHR-O01–24 | [Shared pointer case reconciliation](missing_test_cases/template_sharedptr_followup.md) | 76 missing (52 lifecycle, 24 ordinary), net +76 overall and +52 lifecycle. TPL-L16 was provisional. TPL-O27/O28 already have drafted bodies. Eleven source or fixture decisions separate. |
| Template map lifecycle, capacity and staged failure follow-up | MPO-L01–12, MPO-O01–26 | [Map ownership follow-up](missing_test_cases/template_map_followup.md) | 38 missing (12 lifecycle, 26 ordinary), net +36 overall and +11 lifecycle. TPL-L07/O05 replaced. Two strengths and one fixture repair tracked. |
| Config merge, environment and watcher | CFM-O01–13, CFM-L01–08, CFE-O01–05, CFE-L01–04, CFV-O01–04, CFV-L01–03 | [Config remaining entry points](missing_test_cases/config_merge_environment_watch.md) | +37 overall and +15 lifecycle. One existing optional-index failure test needs stronger evidence. No historical parent retired. |
| Time Timer/FPS lifecycle supplement | `FGU-01–05`, `FLC-01–09`, `FLC-10a/b`, `FLC-11`, `FLC-12a/b`, `FLC-13`, `FLC-15–17` | [Timer/FPS lifecycle audit](missing_test_cases/time_timer_fps_lifecycle.md); public declaration/state-transition and guard matrix cross-checked against direct FT_TEST bodies | 23 MISSING lifecycle cases; FGU-06–08 alias FLC-15–17 and add zero; FLC-14 strengthens one existing body; no parent retired |
| System_utils failure/capture cases | `SU-PE-01–15` | [Process/signal/environment audit](missing_test_cases/system_utils_process_env.md); source/body verification from the reviewed focused batch | 15 ordinary MISSING; `SU-PE-S01` strengthens an existing body; no grouped parent retired |
| Compatebility canonical-path cases | `CPATH-01–04`, `CPATH-07–20`, `CPATH-23` | [Canonical path compatibility audit](missing_test_cases/compat_path_canonicalization.md); public wrapper/source and direct test evidence reconciled | 19 ordinary MISSING; CPATH-05 aliases counted `FPATH-M12`; CPATH-06 verified separately after a POSIX fix, CPATH-22 aliases CPT-01-04/07; `CPATH-21` strengthens an existing test; no parent retired |
| Compatebility environment shims | `CENV-01–04`, `CENV-07`, `CENV-10`; `CENV-13` strengthens | [Environment shim audit](missing_test_cases/compat_environment_shims.md); direct low-level guard call sites distinguished from wrapper preflight | 6 ordinary MISSING; CENV-11 aliases SU-PE-S01; CENV-06 verified separately as a supplemental case; one existing putenv failure body strengthened |
| Encoding codec and UTF-8 cases | `EN-M01a/b` through `EN-M46`, including split `EN-M44a/b` | [Encoding audit](missing_test_cases/encoding.md); exact `test_encoding.cpp` / `test_encoding_base32.cpp` bodies reviewed, with `test_basic_utf8.cpp` distinguished from Encoding wrappers | 55 ordinary MISSING; retires historical MISSING `ENO-O06` and `ENO-O07` (net +53); `ENO-O08` was PROVISIONAL and subtracts nothing; `EN-P01` is reconciled in the broader review and `EN-X01` is source-only HOLD |
| Encoding remaining public/internal outcomes | `ER-M01–ER-M21`; `ER-S01` strengthens existing | [Encoding remaining outcomes addendum](missing_test_cases/encoding_remaining.md); empty/null-size/caller-buffer and TLS outcomes compared against base ledger and exact test bodies | 21 ordinary MISSING, no retired parents; `ER-S01` strengthens an existing caller-buffer body; subtotal before the broader review is 76 MISSING |
| Encoding broader review | `EBF-M01–06`, `EBT-01–03`, `EHP-01–11`, `EUF-M01–09` | [Module review and case links](missing_test_cases/encoding_module_review.md) | 29 additional ordinary cases and four existing-body corrections. EN-P01 is specified by EHP-10/11; ten prior allocation fixtures are refined without recounting. EN-X01 remains source-only. |
| URI broader review | `UPN-L01–06`, `UPN-01–22`, `URI-CF01–07`, `UQF-01–07`, `UDI-01` | [Module review and case links](missing_test_cases/uri_module_review.md) | 43 additional cases, including six lifecycle, and two existing-body corrections. UDI-01 resolves URI-R18. Fourteen allocation fixtures keep their original IDs. |
| CPP_class string, bitset and serialization follow-up | `CSG-01–27`, `CSM-01–26`, `CSW-01–27`, `SA-01–56`, `BITSET-01–10`, `BN-S01/02` | [CPP_class broader review and case links](missing_test_cases/cpp_class_review_progress.md) | 148 additional cases, including 93 lifecycle, and five existing-body corrections. Null-pointer conversions retain the Basic BHS IDs. |
| CPP_class file and stream follow-ups | `CFL-01–15`, `CFO-01–21`, `FILE-OWN-11/28`, `CFS-05/07/08/10–12/14–16`, `CIM-01–06/L01–05`, `FDI-MTH01–05`, [output stream cases](missing_test_cases/cpp_ofstream_followup.md), `ISF-01–09/L01–14`, `CSMB-01–06/L01–11` | [CPP_class review and case links](missing_test_cases/cpp_class_review_progress.md) | 127 additional cases, including 64 lifecycle, and two existing-body corrections. FILE-OWN-11/28 are promoted without retiring another parent. |
| CPP_class DataBuffer teardown, records and Big Number checkpoints | `DBN-X03–07`, `DBD-L01–06`, `DBD-O01–04`, `DB-R16/17`, `BN-F02/04/05/06`, `BN-OF01` | [CPP_class review and case links](missing_test_cases/cpp_class_review_progress.md) | 22 additional cases, including 12 lifecycle. BN-F03 adds one existing-body correction and BN-F01 keeps the prior BN-O23 correction. DBRF-01–04 alias accepted record rows. |
| CPP_class arithmetic, defined guards and proxy forwarding | `BNAR-01–32`, accepted `BNG` rows, `BITSET-R01–27`, `SPF-01–06` | [CPP_class review and case links](missing_test_cases/cpp_class_review_progress.md) | 137 additional cases, including 93 lifecycle. Four existing Big Number body corrections and one bitset fixture correction. Twelve previous guard proposals already have coverage, accepted IDs, or fixture repair accounting. |
| CPP_class final broader review | `BNLK-01–21`, `PC-01–33` with 17a–e and 21a–c, `DBD-L07–09` | [CPP_class review and case links](missing_test_cases/cpp_class_review_progress.md) | 63 additional cases, including three lifecycle. DBN-X01/X02 resolve to a coherent checked source copy with separate receiver cases. |
| Math statistics and Big Number wrappers | `MATH-STAT-FU-01/02`, `MATH-IC-01`, `MBN-G01–16`, `MBN-F01–16` | [Math broader review and case links](missing_test_cases/math_module_review_progress.md) | 35 additional cases, including 16 lifecycle. No historical MISSING retirement. |
| Math transforms, interval, autodiff and polynomial/spline | `MFST-01–57`, `MATH-INT-R01–11`, `MATH-AD-01–16`, `MADF-01–23`, `MADG-01–40`, `POLY-R-01–16/A1–A7`, `POLY-G-01–24` | [Math broader review and case links](missing_test_cases/math_module_review_progress.md) | 194 additional cases, including 86 lifecycle, and five existing-body corrections. No historical MISSING retirement. |
| Math linear algebra and roll | `MLAG-001–172`, `MLK-01–75`, accepted `VEC-ORD`, `MM`, and `QO` rows, `MROLL-01–13`, `MRAF-01–17` | [Math broader review and case links](missing_test_cases/math_module_review_progress.md) | 326 additional cases, including 172 lifecycle, and four existing-body corrections. No historical MISSING retirement. |
| Math final broader review | `MSOWN-01–45`, `MBAR-01–30`, accepted `MATH-DP` and `MLAF` rows, `MRHF-01–12` with 10a–c, `MSTS-01–13` | [Math module review](missing_test_cases/math_module_review_progress.md) | 139 additional cases, including 62 lifecycle and three existing-body corrections. No historical MISSING retirement. |
| ReadLine native session, editing and history | `RDN-01–14`, `RDL-K01–06/08/09`, `RDL-H01/02` | [ReadLine review progress](missing_test_cases/readline_module_review_progress.md) | 24 additional cases, including ten lifecycle and one existing-body correction. RDN-08/09 specify the earlier provisional RDL-P01. |
| ReadLine final broader review | `RLSF-01–34`, `RLR-01–29`, `RLEF-01–26`, `RDU-01–41`, `RDL-C01–04`, and accepted backend IDs | [ReadLine review progress](missing_test_cases/readline_module_review_progress.md) | 149 additional cases, including 11 lifecycle, and four existing-body corrections. |
| Compression broader review | `CSF-01–22`, `CMP-LM01/02a/02b`, `CSK-01–05`, `CBM-01–02`, `CMP-CB01–05`, `CBB-M01–09` | [Compression module review](missing_test_cases/compression_module_review.md) | 46 additional cases, including seven lifecycle. Two existing-body corrections; CSB-V01–13 are aliases. CMP-OP02 is resolved by CMP-CB03–05. |
| URI method/state/failure outcomes | `URI-L01–L09`, `URI-O01–O23` | [URI ledger](missing_test_cases/uri.md); method bodies/source, fixture setup, and independently sized parse-allocation sites reviewed | 32 MISSING (9 lifecycle, 23 ordinary); retires MISSING parents `FS-L-13` and `FS-O-17` (net +30); FS-L-12 was COVERED and FS-O-18 PROVISIONAL, so neither subtracts |
| URI bracketed authority and endpoint supplement | `URI-R01–14`, `URI-R16/17`, `URI-R20/21`; `URI-R15` strengthens | [URI remaining-path audit](missing_test_cases/uri_remaining.md); bracket parser, normalization endpoints, query spans, and error propagation checked against source/body evidence | 18 MISSING (3 lifecycle, 15 ordinary); no historical parent retired; R15 strengthens existing query body, R18/19/22 remain provisional |
| Filesystem safe join and lexical ownership | `FSN-01–19` | [Normalization and ownership review](missing_test_cases/filesystem_normalization_ownership_followup.md) | 19 ordinary missing cases. The precise FPH-27 recipe remains one already counted case. |
| Filesystem path and glob | `FPG-M01–M20` | [Path and glob follow-up](missing_test_cases/filesystem_path_glob_followup.md) | 20 ordinary missing cases |
| Filesystem walk, temporary path and output adoption | `FST-01–14`, `FST-L01–03`, `FSAPI-M08/P02` | [Walk and temp failures](missing_test_cases/filesystem_walk_temp_failure_cases.md) | 19 missing cases, including three lifecycle. Earlier CPATH aliases are separate native-adapter cases. |
| Filesystem API and canonical-copy cases | `FSAPI-M01–M07`, `FSAPI-M09/M10`, `FPATH-M12` | [Canonical path ownership audit](missing_test_cases/filesystem_canonicalization_ownership.md); null and nested path behavior checked against existing canonicalization bodies; FPATH-M12 uses first-allocation failure distinct from existing fail-second case | 10 new ordinary MISSING; `FSAPI-S01` strengthens an existing nested-path assertion; privilege-sensitive symlink and post-open prefix cases remain excluded |
| PThread rwlock and buffer outcomes | `PTM-G01a–e/G02a–e`; `PRW-M02a–h`, `M03`, `M04a/b`, `M05a/b`, `M06`, `M07a/b`, `M08–M11`, `M12a–e`, `M13a–f` | [PThread rwlock/buffer audit](missing_test_cases/pthread_rwlock_buffer.md); native target applicability and primary test bodies reviewed; no cross-module receiver overlap | 41 new MISSING (15 lifecycle, 26 ordinary); no historical grouped parent retired; invalid enum and test-source-only inclusion remain outside the count |
| Math FFT/convolution/integer cases | `MATH-FFT-01–08`, `MATH-CONV-01–03`, `MATH-INT-01–03` | [Math audit](missing_test_cases/math.md); source branches and direct test bodies checked | 14 new ordinary MISSING; no parent retired; prior MATH-13 provisional material is resolved as children |
| Math dual-number and spline lifecycle cases | `MATH-DL-01`, `MATH-DL-03–20`, `MATH-DL-F1–F3`; `MATH-CS-01`, `MATH-CS-03–19`, `MATH-CS-F1–F5` | [Owner audit](missing_test_cases/math_owners.md); direct lifecycle bodies and production branches checked | 45 new lifecycle MISSING cases; retire historical MATH-01/03 as COVERED; MATH-DL-22 and MATH-CS-21 are two strengthen-existing tasks; two covered references document only the return result |
| Printf confirmed output/failure cases | `PRT-O07`, `PRT-O10`, `PRT-O11` | [Printf audit](missing_test_cases/printf.md); direct source and FT_TEST bodies reviewed | 3 ordinary MISSING; PRT-O07 replaces one historical grouped MISSING parent, so net +2; no lifecycle delta |
| Advanced core | `AC-01/02/03/04/05/08–14`, `FND-05b`; `FND-05c` retired as covered | [Advanced core audit](missing_test_cases/advanced_core.md); source and cross-prefix bodies inspected; `test_basic_strjoin_multiple.cpp` covers the old null allocation outcome for FND-05c | 13 unique MISSING registrations, net +12 to grouped baseline. AC-04 and AC-14 are lifecycle argument guards. |
| Advanced join and range | `AJR-01–03` | [Join and range follow-up](missing_test_cases/advanced_join_range_followup.md) | Three ordinary MISSING and three existing-body corrections. FND-05b retains its existing count. |
| Advanced transforms and wide conversion | `ATF-01–11` | [Transform and wide-conversion follow-up](missing_test_cases/advanced_transform_followup.md) | 11 ordinary MISSING and two existing-body corrections. Basic reverse conversion IDs retain existing ownership. |
| Advanced result construction and formatting | `ADV-R01–13` | [Advanced module review](missing_test_cases/advanced_module_review.md) | 13 ordinary MISSING and three existing-body corrections |
| Advanced UTF transform/grapheme slice | `ADV-UTF-02a/b`, `03a–c`, `04b–e`, `05`, `06/06a–c`, `09`, `13a/b`, `14a–f` | [Advanced UTF audit](missing_test_cases/advanced_utf8_grapheme.md); `advanced_utf8.cpp` transform, allocation, grapheme decode and duplicate wrappers; cross-prefix tests in Basic and ReadLine reviewed | 23 ordinary MISSING. `ADV-UTF-02a/03c` replace provisional aliases FND-04b.p1/p2; no historical MISSING rows retired. ADV-UTF-01/04a strengthen existing coverage. |
| GetNextLine C API verified subset | `GNL-CA-GNL-M01/02/03`, `GNL-CA-RFL-M01/02`, `GNL-CA-OFR-M01/02/04`, `GNL-CA-CLR-M03`, `GNL-CA-RST-M03` | `get_next_line.hpp/.cpp`, `get_next_line_stream_helpers.cpp`; individual test-body evidence and per-ID QA in [get_next_line_c_api.md](missing_test_cases/get_next_line_c_api.md) | 10 unique MISSING registrations accepted after owner/body review; 2 lifecycle (populated-cache clear, multi-fd reset), 8 other; no FND-09/10 duplicate |
| GetNextLine cache and join follow-up | `GNL-CA-STR-P01`, `GNL-CA-CLR-P01/P02/P07/P08`, `GNL-CA-RST-P01/P02` | [Cache follow-up](missing_test_cases/get_next_line_cache_followup.md) | Seven accepted cases, including six lifecycle, and one existing-body correction |
| GetNextLine file wrapper failures | `GFW-01–07`, `GNL-CA-RFL-P01/P02`, `GNL-CA-OFR-P01/P02/P05/P06` | [File wrapper audit](missing_test_cases/get_next_line_file_wrapper_followup.md) | 13 ordinary missing cases. OFR-P03/P04 are assertions in existing success/failure setups. |
| GetNextLine move from destroyed source | `GNL-STREAM-MOVE-DST-INIT-01` | [Stream follow-up](missing_test_cases/get_next_line_stream_followup.md) | One lifecycle case, separate from FND-09l2 with a fresh destination |
| GetNextLine exact allocation, read and lifecycle cases | `GNR-01–11`, `GNR-L01–05`, `GNL-FOWN-P01`, `FND-09l5` | [Module review](missing_test_cases/get_next_line_module_review.md) and [existing allocation evidence](missing_test_cases/get_next_line_existing_allocation_evidence.md) | 18 missing cases, including seven lifecycle, and seven existing-body corrections |
| GetNextLine FILE ownership | `GNL-FOWN-M01–M11` | `gnl_stream` FILE ownership transitions; complete expected assertions, contract/source evidence and existing body search in [get_next_line_file_ownership.md](missing_test_cases/get_next_line_file_ownership.md) | 11 unique lifecycle MISSING cases; no retirement against FND-09 rows. Three COVERED assertions are evidence only; P01 provisional and U01 undecidable are excluded |
| GetNextLine nested mutex allocation | `FND-10h2` | [Focused deterministic hook/live-slot recipe](missing_test_cases/get_next_line_thread_safety_failure.md) | 1 lifecycle MISSING case; the one-shot native mutex-storage allocation hook, wrapper cleanup, initialized/disabled state, retry, and live-slot restoration are specified; distinct from already counted FND-10h1 |
| ReadLine public API | `RDL-M01–M36`, `RDL-M09b/M10b/M13b/M21b/M22b` | [ReadLine audit](missing_test_cases/readline.md); public owner methods and direct bodies reviewed for separate lifecycle, output, failure, and retry outcomes | 41 MISSING (3 lifecycle). RDL-M30 replaces historical `FS-L-10` 1:1; `FS-O-13` retires as COVERED; net +39 overall / +2 lifecycle. Two existing bodies strengthen; four cases remain provisional. |
| Debug public API | `DB-Q01–Q13` | [Debug audit](missing_test_cases/debug.md); direct public source outcomes and registered Debug bodies reviewed | 13 ordinary MISSING; retires four historical parents `DB-O04–07`, net +9. Four cases remain provisional; two covered outcomes support evidence only and do not increase the shared covered-reference subtotal. |
| Debug broader review | `DB-S01–07`, `DT-F01–04` | [Module review and case links](missing_test_cases/debug_module_review.md) | 11 additional ordinary cases. Direct capture and renderer calls remain with Compatebility. |

## Durable scoped checklists

These native-source case sheets are the current durable working checklist. Their cases remain separate from the accepted intake above unless that table names them. “No total imported” means the sheet has not been normalized against all parent IDs, overlap, and status semantics; do not sum its local rows into the hybrid count.

| Sheet | Scope | Reported scope/status information | Index status |
|---|---|---|---|
| [basic_errno.md](missing_test_cases/basic_errno.md) | Basic and Errno public behavior | 9 unique new MISSING IDs | Accepted; net +9 against original grouped baseline |
| [basic_remaining.md](missing_test_cases/basic_remaining.md) | Additional Basic search/range/string/numeric/UTF behavior | 17 reviewed IDs: 16 net-new MISSING registrations plus `BR-15` strengthen-existing; `BR-12` has three child cases; BR-07/08 removed after body review | Accepted after independent QA; net +16 MISSING, +1 strengthen-existing task |
| [get_next_line.md](missing_test_cases/get_next_line.md) | `gnl_stream` plus adjacent per-descriptor C API cases | 35 MISSING, 2 COVERED, 4 UNDECIDABLE | Accepted; replaces old grouped parents; net +29 overall / +27 lifecycle |
| [get_next_line_c_api.md](missing_test_cases/get_next_line_c_api.md) | Remaining `get_next_line` C APIs, excluding the stream/FND-09/10 ledger | 19 local MISSING rows, 8 PROVISIONAL, 5 COVERED; 10 exact M IDs independently accepted, 9 M IDs still held; unestimated count conflicts (4 vs 5) | Accepted subset only: +10 overall, +2 lifecycle. Remaining IDs need ownership/contract/seam review |
| [networking_socket_transport.md](missing_test_cases/networking_socket_transport.md) | Transport and socket/config/handle/UDP lifecycle | 49 unique IDs (`NET-T01–06`, `NET-S01–43`), all MISSING; excludes NET-01/02/03 | Accepted scoped delta after unique-ID and source/body QA; +49 lifecycle |
| [networking_http2.md](missing_test_cases/networking_http2.md) | HTTP/2 header field, frame, stream manager, settings state | Current broader ledger has 363 rows; 201 accepted HTTP/2 MISSING cases (28 header lifecycle + 24 header operation guards + 41 settings + 47 frame + 61 stream manager); HF-02/HF-07 COVERED, HF-24/FR-41/SM-25/43 strengthen existing; ST-10/ST-16/FR-10/FR-16 provisional | Verified header-field, settings, frame, and stream-manager slices accepted; remaining methods and source/contract questions are held |
| [cpp_file_streams.md](missing_test_cases/cpp_file_streams.md) | `ft_fd_istream`, `ft_ofstream`, and inherited stream behavior | Per-obligation evidence includes COVERED, DRAFTED, UNCOVERED, and pending injection | Detailed checklist; statuses need normalization and parent-ID mapping |
| [cpp_string_lifecycle.md](missing_test_cases/cpp_string_lifecycle.md) | `ft_string` copy/move initialization and assignment | 67 obligations: 9 COVERED, 37 UNCOVERED, 11 PENDING INJECTION, 2 CONTRACT AMBIGUITY, 8 CONTRACT MISMATCH | Pending reconciliation against CPP-L02/other parents; resolve authoritative-contract mismatches before counting as test gaps |
| [file_owner.md](missing_test_cases/file_owner.md) | `ft_file` lifecycle, ownership, IO and copy | 31 candidate behaviors: 29 MISSING, 2 PROVISIONAL; covered bodies separately evidenced | Pending dedupe with Filesystem/Compatebility and broader owner scope review |
| [template_vector.md](missing_test_cases/template_vector.md) | `ft_vector` public API and failure sites | Bounded ledger with accepted source/body-verified slices; held contract mismatches and other method/failure cases remain | 80 accepted MISSING across the base ledger and follow-ups, including the container reconciliation; the 20-case slice retires TPL-L02/O01; VEC-011 and VEC-020 correct distinct postconditions in the existing failure body |
| [template_map.md](missing_test_cases/template_map.md) | `ft_map` declaration-wide API/state ledger | 67 direct public guard cases accepted; 5 destroyed-source rows held on AGENTS/source mismatch | Accepted guard slice is partial; ownership follow-up reconciles TPL-L07 |
| [template_sharedptr.md](missing_test_cases/template_sharedptr.md) | Legacy lifecycle, ownership and failure proposal | Superseded for counting by [the reconciled intake](missing_test_cases/template_sharedptr_followup.md) | No additional subtotal. TPL-O27/O28 already have drafted bodies. |
| [threading_core.md](missing_test_cases/threading_core.md) | `ft_barrier`, `ft_thread_safe_queue`, `ft_thread` | 39 residual checklist behaviors; no new `FT_TEST` bodies | Checklist wording is not DRAFTED tests; keep proposal-only |
| [pthread_synchronization.md](missing_test_cases/pthread_synchronization.md) | `pt_mutex`, `pt_recursive_mutex`, `pt_condition_variable` | Corrected local report: 22 MISSING, 5 PROVISIONAL; two native destroy and two native construction sites unresolved | Pending independent body QA and target-inclusion check; no rollup addition |
| [voxel_configuration.md](missing_test_cases/voxel_configuration.md) | Seven voxel config types and generation context | 199 rows: 177 MISSING, 22 COVERED, 0 PROVISIONAL | Replaces configuration/context part of VX-L13; not additive |
| [game_inventory.md](missing_test_cases/game_inventory.md) | `game_inventory` public lifecycle and methods | 61 accepted method/state cases | Includes 57 earlier cases and four GAME-L05–08 replacements. The fixture review separately lists 23 existing repairs. |
| [logger.md](missing_test_cases/logger.md) | `ft_logger` lifecycle and failure transitions | Scope ledger exists; no aggregate imported | Pending case total and overlap review |
| [allocators.md](missing_test_cases/allocators.md) | CMA, SCMA, accessor/proxy non-lifecycle rows | 161 identified behaviors; excludes lifecycle rows now in scma_accessor.md | Local totals remain pending residual audit queue and Buffer overlap; do not merge yet |
| [scma_accessor.md](missing_test_cases/scma_accessor.md) | `scma_handle_accessor<T>` lifecycle/state | Seven accepted MISSING cases; SACC-L11, L01, L43–L45 are PROVISIONAL; L07/L16/L18 are three existing unrun drafts | Accepted +7 lifecycle MISSING. ACC-01–13 are aliases; do not double count |
| [pthread_rwlock_buffer.md](missing_test_cases/pthread_rwlock_buffer.md) | `s_pt_rwlock` and `pt_buffer<T>` | 13 proposed cases; 5 reuse existing Threading/resource proposals | Pending alias/status QA; do not add these 13 to any rollup yet |
| [cpp_string_lifecycle.md](missing_test_cases/cpp_string_lifecycle.md) | `ft_string` copy/move/assignment | 67 obligations: 9 C / 37 uncovered / 11 pending injection / 2 contract ambiguity / 8 mismatch | Pending contract and parent-ID reconciliation; do not treat mismatches as missing tests |
| [file_owner.md](missing_test_cases/file_owner.md) | `ft_file` low-level API | 31 candidate behaviors: 29 M / 2 P | Pending FS/Compatebility dedupe and ownership-scope review |
| [foundation_baseline.md](missing_test_cases/foundation_baseline.md) | Basic, Errno, Advanced, Buffer, GetNextLine | 69 MISSING, 8 PROVISIONAL, 11 DRAFTED, including 35 GNL cases | Replacement baseline; do not add its subtotals to accepted deltas |

### Pending candidates and corrections

- **I/O/codecs:** the refreshed report estimates 53 parent groups → 93 atomic rows (53 MISSING, 39 PROVISIONAL, 1 COVERED). It remains a proposal: no new body checks and some sweeps may not be independently runnable. Keep its local total out of the accepted count until reconciled.
- **Game/network:** the baseline report and newer supplements overlap. Game world-delta is accepted only as a bounded three-owner slice: 57 atomic rows, with 55 MISSING and 2 COVERED. The 18-way parent expansion and 39 unique residuals produce +52 MISSING over the three old grouped missing rows. This does not claim complete Game module coverage. Do not combine with the baseline's Game rows until each ID and overlap is traced.
- **Formats:** JSON/CSV arithmetic and cross-prefix QA remain unresolved; the separate XML/YAML/HTML subtotals are report assertions, not a fully reconciled combined delta.
- **Math/services:** report totals had conflicting intermediate subtotals; only final row arithmetic and exact parent replacement mapping can be imported.
- **Resources:** preserve the latest row statuses, but reconcile alias IDs before counting. A barrier test filename under PThread does not by itself make Threading/PThread separate cases.
- **Foundations:** distinguish actual drafted registrations from atomic scenario assertions. For example, an existing Buffer draft body groups multiple assertions; it must be split if the behaviors are independently runnable. Invalid-call abort behavior also requires native Windows semantics review. `ERR-O-01` is included in the Basic/Errno accepted slice; `ERR-O-03` remains provisional because native child-process stderr capture is not established.
- **Runtime:** treat reported rows as candidate replacement cases; split combined malformed-field/input assertions where each is independently runnable, and retain unresolved contracts as PROVISIONAL.

## Draft split tracking

The source reports contain proposed child IDs for grouped parents, but no global mapping is accepted until every child is shown to replace a parent without duplicating another lineage. Maintain the mapping in the intake table above when QA resolves a family. In particular, do not promote broad `methods-*` or census reports as atomic counts unless they identify each independently runnable behavior and reconcile it to the parent ledger.

## Reconciliation gate

For each module, the final ledger must show (1) parent rows retired, (2) child atomic IDs and statuses, (3) exact test-body evidence for COVERED/DRAFTED claims, (4) source contract or deterministic failure site for MISSING claims, (5) provisional reasons, and (6) row arithmetic by lifecycle/other and status. Resolve semantic overlaps across prefixes before summing. The resulting total is a bounded, reviewed case inventory, not all conceivable tests and not a count of lexical or runtime registrations.




## Verified atomic detail: Game world delta

The following scoped case ledger is copied into this durable document so the evidence survives outside the temporary review directory. Its 57 IDs are individually runnable behaviors; 55 are MISSING and 2 COVERED. The report's broader scope limit still applies.

# Game world delta lifecycle: atomic reconciliation

**Implementation update**  All 55 original gaps have individual registrations in [world delta owner states](../Test/Test/test_game_world_delta_owner_states.cpp). The original review counts below include two earlier cases.

Count-only, read-only audit of `game_world_delta_history`, `game_world_delta_interest_set`, and `game_world_delta_channel`. Unit is one independently runnable FT_TEST behavior: one method plus one lifecycle state/transition and its expected result. Distinct methods, states, and transitions receive separate cases. Multiple assertions may verify one outcome, but do not combine cases below into one FT_TEST. No source/test/build files were edited or run.

## Evidence and status result

Read `Libft/AGENTS.md` lifecycle/error rules, `Libft/Modules/Game/game_world_delta.hpp/.cpp` (public declarations and every method implementation), the only focused body file `Libft/Test/Test/test_game_world_delta.cpp`, and baseline rows GAME-L11–L13 in `Libft/Docs/missing_test_case_count.md`.

The focused tests cover initialized behavior for these three owners. The history wrap test (`test_game_world_delta_history_wraps_and_recovers_suffix`) has initialized `destroy()` then `initialize()`, but does not assert a post-destroy method or repeated destroy. No focused test body invokes history, interest set, or channel methods in uninitialized/destroyed states, calls their initialize-twice paths, or tests default/repeated destroy. Thus the absent-behavior rows below are MISSING, while `GAME-L11-a` and `GAME-L11-h` are COVERED by the cited body; no candidate remains unresolved within this three-class scope.

## Atomic split of already-counted baseline rows

These behaviors were previously grouped under three already-counted secondary rows. Their expanded atomic count replaces the three grouped units; it is not also added on top of them.

| Atomic ID | One runnable behavior | Status / direct source contract |
|---|---|---|
| GAME-L11-a | Initialized history `destroy()` returns success. | COVERED — `test_game_world_delta.cpp:438` asserts `history.destroy()` returns success. |
| GAME-L11-b | Destroyed history `destroy()` again returns success. | IMPLEMENTED `test_game_delta_history_destroyed_destroy` — `game_world_delta_history::destroy` |
| GAME-L11-c | Destroyed history `append(delta)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_history_destroyed_append` — `append` state guard |
| GAME-L11-d | Destroyed history `get_since(revision, output)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_history_destroyed_get_since` — `get_since` state guard |
| GAME-L11-e | Destroyed history `get_oldest_revision()` returns zero. | IMPLEMENTED `test_game_delta_history_destroyed_get_oldest_revision` — `get_oldest_revision` state guard |
| GAME-L11-f | Destroyed history `get_latest_revision()` returns zero. | IMPLEMENTED `test_game_delta_history_destroyed_get_latest_revision` — `get_latest_revision` state guard |
| GAME-L11-g | Destroyed history `size()` returns zero. | IMPLEMENTED `test_game_delta_history_destroyed_size` — `size` state guard |
| GAME-L11-h | After history destruction, initialize it again and verify it is usable. | COVERED — `test_game_world_delta.cpp:440–450` asserts reinitialize, append, and subsequent history queries. |
| GAME-L12-a | Initialized interest set `destroy()` returns success. | IMPLEMENTED `test_game_delta_interest_set_active_destroy` — `game_world_delta_interest_set::destroy` |
| GAME-L12-b | Destroyed interest set `destroy()` again returns success. | IMPLEMENTED `test_game_delta_interest_set_destroyed_destroy` — `destroy` is a no-op success outside initialized state. |
| GAME-L12-c | Destroyed interest set `subscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_subscribe` — `subscribe` state guard |
| GAME-L12-d | Destroyed interest set `size()` returns zero. | IMPLEMENTED `test_game_delta_interest_set_destroyed_size` — `size` state guard |
| GAME-L12-e | After interest set destruction, initialize it again and verify it is usable. | IMPLEMENTED `test_game_delta_interest_set_reuse_reinitialize` — `initialize` accepts non-initialized state; no reuse body exists. |
| GAME-L13-a | Initialized channel `destroy()` returns success. | IMPLEMENTED `test_game_delta_channel_active_destroy` — `game_world_delta_channel::destroy` |
| GAME-L13-b | Destroyed channel `destroy()` again returns success. | IMPLEMENTED `test_game_delta_channel_destroyed_destroy` — `destroy` is a no-op success outside initialized state. |
| GAME-L13-c | Destroyed channel `apply_request(request, delta)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_apply_request` — `apply_request` state guard |
| GAME-L13-d | Destroyed channel `subscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_subscribe` — `subscribe` state guard |
| GAME-L13-e | After channel destruction, initialize it again and verify it is usable. | IMPLEMENTED `test_game_delta_channel_reuse_reinitialize` — `initialize` accepts non-initialized state; no reuse body exists. |

**Baseline split:** 3 grouped rows become 18 atomic cases, a replacement increases the case-row total by 15; two are COVERED, so the MISSING count increases by 13.

## Net-new cases beyond GAME-L11–L13

These do not overlap the rows above. `initialize()` twice is distinct from destroy/reuse; default-state destroy is distinct from initialized and repeated destroy; residual post-destroy methods are only those not named in the baseline row.

| Atomic ID | One runnable behavior | Status / direct source contract |
|---|---|---|
| GAME-MC02-a | Uninitialized history `append(delta)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_history_fresh_append` — `append` |
| GAME-MC02-b | Uninitialized history `get_since(revision, output)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_history_fresh_get_since` — `get_since` |
| GAME-MC02-c | Uninitialized history `get_oldest_revision()` returns zero. | IMPLEMENTED `test_game_delta_history_fresh_get_oldest_revision` — `get_oldest_revision` |
| GAME-MC02-d | Uninitialized history `get_latest_revision()` returns zero. | IMPLEMENTED `test_game_delta_history_fresh_get_latest_revision` — `get_latest_revision` |
| GAME-MC02-e | Uninitialized history `size()` returns zero. | IMPLEMENTED `test_game_delta_history_fresh_size` — `size` |
| GAME-MC02-f | Initialized history `initialize()` again returns `FT_ERR_ALREADY_INITIALISED`. | IMPLEMENTED `test_game_delta_history_active_initialize` — `initialize` |
| GAME-MC02-g | Default/uninitialized history `destroy()` returns `FT_ERR_SUCCESS`. | IMPLEMENTED `test_game_delta_history_fresh_destroy` — `destroy` no-op path |
| GAME-MC04-a | Uninitialized interest set `subscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_fresh_subscribe` — `subscribe` |
| GAME-MC04-b | Uninitialized interest set `unsubscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_fresh_unsubscribe` — `unsubscribe` |
| GAME-MC04-c | Uninitialized interest set `acknowledge_snapshot(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_fresh_acknowledge_snapshot` — `acknowledge_snapshot` |
| GAME-MC04-d | Uninitialized interest set `acknowledge_revision(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_fresh_acknowledge_revision` — `acknowledge_revision` |
| GAME-MC04-e | Uninitialized interest set `collect_live_clients(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_fresh_collect_live_clients` — `collect_live_clients` |
| GAME-MC04-f | Uninitialized interest set `is_snapshot_pending(...)` returns `FT_FALSE`. | IMPLEMENTED `test_game_delta_interest_set_fresh_is_snapshot_pending` — `is_snapshot_pending` |
| GAME-MC04-g | Uninitialized interest set `size()` returns zero. | IMPLEMENTED `test_game_delta_interest_set_fresh_size` — `size` |
| GAME-MC04-h | Initialized interest set `initialize()` again returns `FT_ERR_ALREADY_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_active_initialize` — `initialize` |
| GAME-MC04-i | Default/uninitialized interest set `destroy()` returns `FT_ERR_SUCCESS`. | IMPLEMENTED `test_game_delta_interest_set_fresh_destroy` — `destroy` no-op path |
| GAME-MC05-a | Destroyed interest set `unsubscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_unsubscribe` — `unsubscribe`; L12 covers only destroyed `subscribe` and `size`. |
| GAME-MC05-b | Destroyed interest set `acknowledge_snapshot(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_acknowledge_snapshot` — `acknowledge_snapshot` |
| GAME-MC05-c | Destroyed interest set `acknowledge_revision(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_acknowledge_revision` — `acknowledge_revision` |
| GAME-MC05-d | Destroyed interest set `collect_live_clients(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_collect_live_clients` — `collect_live_clients` |
| GAME-MC05-e | Destroyed interest set `is_snapshot_pending(...)` returns `FT_FALSE`. | IMPLEMENTED `test_game_delta_interest_set_destroyed_is_snapshot_pending` — `is_snapshot_pending` |
| GAME-MC06-a | Uninitialized channel `apply_request(request, delta)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_apply_request` — `apply_request` |
| GAME-MC06-b | Uninitialized channel `subscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_subscribe` — `subscribe` |
| GAME-MC06-c | Uninitialized channel `unsubscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_unsubscribe` — `unsubscribe` |
| GAME-MC06-d | Uninitialized channel `acknowledge_snapshot(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_acknowledge_snapshot` — `acknowledge_snapshot` |
| GAME-MC06-e | Uninitialized channel `acknowledge_revision(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_acknowledge_revision` — `acknowledge_revision` |
| GAME-MC06-f | Uninitialized channel `collect_live_clients(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_collect_live_clients` — `collect_live_clients` |
| GAME-MC06-g | Uninitialized channel `recover_from(revision, output)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_recover_from` — `recover_from` |
| GAME-MC06-h | Uninitialized channel `serialize_snapshot(buffer)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_fresh_serialize_snapshot` — `serialize_snapshot` |
| GAME-MC06-i | Uninitialized channel `get_revision()` returns zero. | IMPLEMENTED `test_game_delta_channel_fresh_get_revision` — `get_revision` |
| GAME-MC06-j | Initialized channel `initialize(...)` again returns `FT_ERR_ALREADY_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_active_initialize` — `initialize` |
| GAME-MC06-k | Default/uninitialized channel `destroy()` returns `FT_ERR_SUCCESS`. | IMPLEMENTED `test_game_delta_channel_fresh_destroy` — `destroy` no-op path |
| GAME-MC07-a | Destroyed channel `unsubscribe(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_unsubscribe` — `unsubscribe`; L13 covers only `apply_request` and `subscribe`. |
| GAME-MC07-b | Destroyed channel `acknowledge_snapshot(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_acknowledge_snapshot` — `acknowledge_snapshot` |
| GAME-MC07-c | Destroyed channel `acknowledge_revision(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_acknowledge_revision` — `acknowledge_revision` |
| GAME-MC07-d | Destroyed channel `collect_live_clients(...)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_collect_live_clients` — `collect_live_clients` |
| GAME-MC07-e | Destroyed channel `recover_from(revision, output)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_recover_from` — `recover_from` |
| GAME-MC07-f | Destroyed channel `serialize_snapshot(buffer)` returns `FT_ERR_NOT_INITIALISED`. | IMPLEMENTED `test_game_delta_channel_destroyed_serialize_snapshot` — `serialize_snapshot` |
| GAME-MC07-g | Destroyed channel `get_revision()` returns zero. | IMPLEMENTED `test_game_delta_channel_destroyed_get_revision` — `get_revision` |

## Totals and limits

- Already-counted GAME-L11–L13 after atomic split: **16 MISSING and 2 COVERED cases** (history 6 MISSING/2 COVERED, interest set 5 MISSING, channel 5 MISSING), replacing 3 grouped MISSING cases: **+13 MISSING** to the old baseline representation.
- Net-new atomic cases beyond those split rows: **39 MISSING cases** (7 history, 14 interest set, 18 channel).
- Total cases represented by this three-class slice: **55 MISSING, 2 COVERED** (57 total atomic rows). If the durable baseline currently counts GAME-L11–L13 as 3 MISSING, updating only this slice changes the missing baseline by **+52** (replace 3 with 55). This is not a full-project missing-case total.
- **PROVISIONAL: 0. COVERED: 2.** The two covered behaviors are evidenced by the history wrap/reuse body at lines 438 and 440–450; the remaining 55 behaviors are absent from focused bodies, and source establishes their expected outcomes. Initialized normal success/error cases already present in those bodies are outside this lifecycle delta.
- Scope is limited to these three owners. Inventory, other Game classes, CardGame, ordinary input boundaries, and broader integration tests were not audited here.




## Verified atomic detail: Errno terminal API

| Atomic ID | Status | Independently runnable behavior | Source and existing-test evidence | Rollup effect |
|---|---|---|---|---:|
| `ERR-O-01` | MISSING | Call `ft_exit` in a child process with a non-success exit code; assert the child exits with that exact code. Keep OS-specific diagnostic text out of the assertion. | `Libft/Modules/Errno/errno_exit.cpp` forwards the requested code to `su_exit`; scoped Errno test bodies contain no matching child-process exit-code assertion, as recorded in `tmp/libft_perf_review/missing-tests-basic-errno-coverage-scope.md`. | +1 MISSING; no grouped parent row existed. |

## Detailed atomic proposals (not yet consolidated)

The following ledgers are retained below as durable row-level checklists. They preserve case IDs, proposed statuses, expected behavior, and cited evidence/lineage. Their individual subtotals are **not** included in the reconciled rollup above unless a row is explicitly listed in the verified-case intake table. Where a report itself identifies unresolved seams, body review, stale arithmetic, or parent overlap, keep those rows pending rather than treating a reported MISSING label as accepted.


## Proposed checklist: missing-tests-atomic-foundations.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic missing-case count: foundation modules

Snapshot date: 2026-12-05. This is a planning count of independently runnable `FT_TEST` scenarios, with one controlled setup per case. Assertions that describe consequences of that same setup may stay together. Case IDs retain the prior FND lineage; suffixes identify split cases. Existing bodies were consulted to keep already-covered behavior out of the add count. No production code, tests, or builds were changed.

## Counting rule

Split when a test needs a different method, source/receiver state, failure site, or platform-specific behavior setup. For example, each distinct allocation failure checkpoint and each uninitialized-versus-destroyed receiver guard is its own case. Multiple postcondition assertions after the same call remain one case. A grouped ledger row can therefore yield multiple cases, while one old `FT_TEST` registration can contain multiple atomic cases. `DRAFTED` means an existing draft body corresponds to that setup; it is not verified coverage.

## Basic — 5 additions

| New atomic ID | Lineage | Independent setup and assertions | Status |
|---|---|---|---|
| FND-01f.1 | FND-01f | Call `ft_strcat_s` with destination lacking NUL within declared size; assert invalid argument and only declared destination range cleared. | COVERED by `test_basic_strcat_s_preserves_bytes_outside_declared_capacity`; retained as a historical covered reference, not a missing test. |
| FND-02a.1 | FND-02a | Fail CMA allocation for `ft_utf8_to_utf16`; assert null and output-length contract. | MISSING |
| FND-02b.1 | FND-02b | Fail CMA allocation for `ft_utf8_to_utf32`; assert null and output-length contract. | MISSING |

FND-02a and FND-02b remain separate because these are different conversion entry points, each with its own call/setup. The former group's paired reverse-direction tests do not cover either call.

## Errno — 3 additions

| New atomic ID | Lineage | Independent setup and assertions | Status |
|---|---|---|---|
| FND-03f.1 | FND-03f | Call `ft_strerror(INT32_MAX)` and assert the platform-appropriate documented unknown/system fallback. | MISSING |
| FND-03d.1 | FND-03d | Capture `ft_perror("", non-success)`; assert `": "`, strerror text, newline. | MISSING |
| FND-03g.1 | FND-03g | Capture `ft_perror` with an embedded-newline prefix; assert prefix bytes are preserved before suffix. | MISSING |

The empty-prefix and embedded-newline checks are separate because they require different input and output assertions. They do not duplicate the existing long/ordinary-prefix or stderr-write-failure bodies.

## Advanced — 7 additions, 2 unresolved provisional setups

| New atomic ID | Lineage | Independent setup and assertions | Status |
|---|---|---|---|
| FND-04c.1 | FND-04c | `ft_utf8_next_grapheme` with index exactly at end; assert out-of-range and stable index/length outputs. | MISSING |
| FND-04c.2 | FND-04c | Same API with index past end; assert out-of-range and stable outputs. | MISSING |
| FND-04e.1 | FND-04e | Force `ft_utf8_duplicate_grapheme` allocation failure after valid grapheme scan; assert error/null output and index contract. | MISSING |
| FND-05c.1 | FND-05c | Force `adv_strjoin_multiple` result allocation failure; assert null, reset allocator, retry succeeds. | MISSING |
| FND-04b.p1 | FND-04b | `ft_utf8_transform` malformed input behavior and external state preservation. | PROVISIONAL |
| FND-04b.p2 | FND-04b | `ft_utf8_transform` null-hook behavior, with expected error/state result confirmed against contract. | PROVISIONAL |

Evidence correction: invalid locale and invalid/null arguments for `adv_locale_casefold` already have distinct `FT_TEST` bodies in `test_basic_locale.cpp` (`test_locale_casefold_invalid_locale`, `test_locale_casefold_invalid_argument`); the equivalent invalid locale/null-argument behavior in `test_advanced_strings.cpp` is also present. Thus old FND-05f is covered, not an addition. Likewise the end and past-end positions under FND-04c need separate receiver/index setups. The existing valid grapheme duplication and combining-mark tests remain covered.

## Buffer — 11 missing additions; 3 provisional; 12 drafted atomic scenarios

### Missing allocation and read cases

| New atomic ID | Lineage | Independent setup and assertions | Status |
|---|---|---|---|
| FND-07b.1 | FND-07b | Force `reserve` growth allocation failure; old bytes/capacity stay intact; reset and retry. | MISSING |
| FND-07c.1 | FND-07c | Force `append` growth allocation failure; bytes/size/cursor unchanged; reset and retry. | MISSING |
| FND-07d.1 | FND-07d | Force destination growth failure in `append_buffer`; source and destination unchanged. | MISSING |
| FND-07e.1 | FND-07e | Force `shrink_to_fit` allocation failure; old allocation/data remains usable, then retry. | MISSING |
| FND-08a.1 | FND-08a | Truncated `read_u8`; output and cursor unchanged. | MISSING |
| FND-08a.2 | FND-08a | Truncated `read_u16_be`; output and cursor unchanged. | MISSING |
| FND-08a.3 | FND-08a | Truncated `read_u16_le`; output and cursor unchanged. | MISSING |
| FND-08a.4 | FND-08a | Truncated `read_u32_be`; output and cursor unchanged. | MISSING |
| FND-08a.5 | FND-08a | Truncated `read_u32_le`; output and cursor unchanged. | MISSING |
| FND-08a.6 | FND-08a | Truncated `read_u64_be`; output and cursor unchanged. | MISSING |
| FND-08a.7 | FND-08a | Truncated `read_u64_le`; output and cursor unchanged. | MISSING |
| FND-08b.1 | FND-08b | `read_varuint64` on unterminated continuation bytes; output/cursor unchanged. | MISSING |
| FND-08b.2 | FND-08b | `read_varuint64` on >10-byte/overflow encoding; output/cursor unchanged. | MISSING |

Correction to subtotal: FND-08a and FND-08b split into 9 cases; together with the four independent FND-07 setups above, Buffer's missing other-behavior add count is **13**, not 11.

### Drafted lifecycle cases: split count from actual bodies

The ledger's 10 `DRAFTED` rows correspond to **12 atomic setups**, currently grouped in seven `FT_TEST` registrations in `test_buffer_byte_buffer_lifecycle.cpp`:

| New atomic ID | Existing lineage/body | Setup counted as one case | Status |
|---|---|---|---|
| FND-06a.1 | FND-06a / `...destroy_is_idempotent_and_reinitializes` | Fresh default state then `initialize(capacity,fixed)` succeeds. | DRAFTED |
| FND-06c.1 | FND-06c / same | Destroyed object tolerates repeated `destroy()`, with error queries valid. | DRAFTED |
| FND-06d.1 | FND-06d / same | Initialize after destroy restores empty/default fields. | DRAFTED |
| FND-06f.1 | FND-06f / `...copy_replaces_destination_and_preserves_source` | Copy-initialize over initialized destination; assert source and copied data/capacity/cursor. | DRAFTED |
| FND-06k.1 | FND-06k / same | Self-copy initialize is a no-op preserving content. | DRAFTED |
| FND-06g.1 | FND-06g / `...copy_from_destroyed_source...` | Copy from destroyed source clears initialized destination; destination can reinitialize. | DRAFTED |
| FND-06h.1 | FND-06h / `...move_transfers_ownership...` | Move initialized source into initialized destination; assert storage/cursor/fixed/mutex ownership and source reset. | DRAFTED |
| FND-06h.2 | FND-06h / same | Reinitialize moved-from source successfully. | DRAFTED |
| FND-06i.1 | FND-06i / `...move_from_destroyed_source...` | Move from destroyed source clears initialized destination; destination can reinitialize. | DRAFTED |
| FND-06j.1 | FND-06j / `...move_initialization_overload...` | Rvalue `initialize` transfers initialized source data and resets source. | DRAFTED |
| FND-06e.1 | FND-06e / `...guards_invalid_state_operations` | `append` on uninitialized receiver aborts. | DRAFTED |
| FND-06e.2 | FND-06e / same | `append` on destroyed receiver aborts. | DRAFTED |

The seventh body attempts repeated `initialize()` through a helper that calls `initialize()` once and then calls it again, so it does exercise the already-initialized guard. It uses the correct target. However, the Windows abort helper catches the signal in-process, so the first initialization mutates the real target before the second call aborts; the enclosing test then expects that target to remain uninitialized. This Windows-specific postcondition conflicts with the actual helper behavior. Count FND-06b once as PROVISIONAL pending a Windows-safe isolated target/postcondition; do not also count it as a DRAFTED case. The other six registrations yield 11 atomic DRAFTED cases.

### Provisional Buffer setups

| New atomic ID | Lineage | Unresolved setup | Status |
|---|---|---|---|
| FND-06b.p1 | FND-06b | Call initialize twice on one receiver and assert abort without relying on mutated object state after the Windows in-process signal capture. | PROVISIONAL (existing setup is correct; postcondition is platform-incompatible) |
| FND-06l.1 | FND-06l | `move` from an uninitialized source aborts, as required by the explicit production guard. | MISSING |
| FND-06l.2 | FND-06l | Self-move succeeds without changing contents/state, as required by the explicit self-source no-op. | MISSING |

FND-08c remains provisional as one setup containing both signed extrema: one successful round-trip setup can assert `INT64_MIN` and `INT64_MAX` together, so no split is needed. The seven fixed-width truncation cases and two varuint malformed forms are distinct encodings and one-call failure sites.

## GetNextLine

The verified child ledger is `missing-tests-delta-gnl-verified.md`. It replaces the former grouped missing portions of FND-09/10. Its 35 independent missing cases are the individually listed FND-09k1–k5, 09l1–l4, 09m2a–m3b, 09n1–n3, 09p1–p3, 09q1–q3, 09r1–r2, 09s1–s5, plus FND-10a1, 10b2, 10d1, 10e1, 10f1, and 10h1. Keep those IDs and their individual setup descriptions in the linked child ledger; do not retain the old grouped rows as extra cases. Covered child cases FND-09m1 and FND-10b1 add zero; FND-10g1 remains covered. Four undecidable child cases remain excluded: FND-09l5, 10c1, 10f2, and 10h2. Child-ledger corrections also promote reset-destroyed, repeated-disable, and post-destroy lifecycle guards to MISSING where the explicit implementation guard/branch establishes expected behavior.

## Foundation subtotal

### Baseline lineage disposition

| Earlier baseline IDs | Final treatment |
|---|---|
| FND-01f, FND-02a/b, FND-03d/f/g, FND-04b/c/e, FND-05c/f | Retain IDs as lineage roots but replace each grouped row with the child cases above; FND-05f is COVERED after inspecting the locale FT_TEST bodies, so it contributes zero. FND-04b remains two PROVISIONAL setups. |
| FND-06a–j | Expand drafted rows into 11 valid DRAFTED cases; FND-06b is one PROVISIONAL case due to Windows in-process signal capture and postcondition conflict (not a wrong receiver); FND-06g/h/i/j remain one case each, with the explicitly separated source reinitialize outcome under FND-06h. |
| FND-06k | Retain as one DRAFTED self-copy case, separate from ordinary copy-to-destination. |
| FND-06l | Replace the grouped row with two MISSING cases, FND-06l.1 (uninitialized-source abort) and FND-06l.2 (self-move success); implementation specifies both outcomes directly. |
| FND-07a–e; FND-08a–c | Keep FND-07a covered; split missing FND-07b–e into four failure-site cases, FND-08a into seven typed-read cases and FND-08b into two malformed-varuint cases. Keep FND-08c as one PROVISIONAL extrema round-trip setup. |
| FND-09k–n; FND-10a–h | Remove the former grouped missing/provisional rows from this ledger and use only the numbered children in `missing-tests-delta-gnl-verified.md`: 35 MISSING, 4 UNDECIDABLE (excluded), covered children retained at zero add. |

| Module | Missing atomic additions | Provisional atomic setups | Drafted atomic setups | Covered retained rows in earlier ledger |
|---|---:|---:|---:|---:|
| Basic | 3 | 0 | 0 | 8 |
| Errno | 3 | 0 | 0 | 4 |
| Advanced | 4 | 2 | 0 | 8 (including FND-05f correction) |
| Buffer | 15 | 2 (includes FND-08c) | 11 | 2 |
| GetNextLine | 35 | 4 | 0 | existing covered cases retained |
| **All assigned modules** | **58** | **8** | **11** | **at least 22** |

Note: Buffer provisional total comprises FND-06b (1) and FND-08c (1); GNL contributes four undecidable setups. The old consolidated ledger had 73 rows before this atomization. This file gives a prospective FT_TEST case count, not a replacement module-wide scenario census; covered case counts remain consolidated where their grouped behavior is already asserted. Buffer's current draft consists of 7 registrations whose assertions yield **11 valid atomic DRAFTED cases**. The repeated-initialize behavior is one separate provisional scenario, not an additional draft case. The explicit `move` implementation makes uninitialized-source abort and self-move success concrete contract cases, so both FND-06l children are MISSING. Therefore the revised missing total is 58; provisional 8; drafted 11.



## Proposed checklist: missing-tests-atomic-resources.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic missing-test cases: resource and thread modules

## Scope and method

Count-only expansion of the grouped resource rows in `Libft/Docs/missing_test_case_count.md` and the scoped resource ledger in `tmp/libft_perf_review/missing-tests-count-resources.md`. Each row below is one independently runnable `FT_TEST` behavior. Assertions in one row share one outcome. Statuses retain the underlying evidence assessment: COVERED means an inspected body asserts the behavior; DRAFTED means a body exists but has not been run; PROVISIONAL means contract, seam, scope, or exact assertion remains uncertain; MISSING means an independently assertable gap.

This is a delta ledger, not a replacement of the 750-row historical grouped snapshot. Grouped source rows are mapped and split below; later method-level audits are marked **Delta** and are not silently folded into the base normalization. Where the source grouped row overclaims a whole matrix, only directly evidenced portions are COVERED and the remainder is preserved as provisional/missing. No source or test files were changed and no tests/builds were run. Native Windows source scope; target inclusion was not established.

## Atomic ledger

| Atomic ID | Parent row | Module / behavior | Expected assertion in one test | Status | Evidence / lineage |
|---|---|---|---|---|---|
| CMA-C01a | CMA-C01 | CMA backend install and allocation | Install test backend; allocation reaches its allocation hook | COVERED | `test_cma_backend.cpp:test_cma_backend_hooks` |
| CMA-C01b | CMA-C01 | CMA backend free ownership | Free reaches the owning backend's free hook | COVERED | Same body; same installed-backend ownership outcome |
| CMA-C02a | CMA-C02 | realloc failure preservation | Inject realloc failure; original pointer and contents remain valid | COVERED | `test_cma_alloc.cpp:test_cma_realloc_failure_preserves_original_buffer` |
| CMA-G01a | CMA-G01 | backend transition rejection | Failed backend replacement returns failure | PROVISIONAL | `CMA.hpp`, `cma_backend.cpp`; failure seam/transactional contract unresolved |
| CMA-G01b | CMA-G01 | outstanding allocation ownership on rejection | After rejected replacement, old backend still frees its outstanding allocation | PROVISIONAL | Same row's distinct ownership postcondition; no direct body found in grouped review |
| CMA-G01c | CMA-G01 | later valid backend switch | Valid backend switch succeeds after rejection | PROVISIONAL | Same lineage; exact failure/retry contract unverified |
| CMA-G02a | CMA-G02 | aligned allocation failure | Fail aligned allocation backend call; assert null/error and unchanged allocation stats | MISSING | `test_cma_failure_injection.hpp/.cpp` exposes deterministic fail controls; base normalization of prior PROVISIONAL-to-MISSING correction |
| CMA-G02b | CMA-G02 | realloc backend failure | Fail realloc backend call; assert old pointer/content and stats remain valid | COVERED | Existing `test_cma_alloc.cpp` body covers pointer/content; stats assertion not established, so stats remains CMA-G02c |
| CMA-G02c | CMA-G02 | realloc failure stats | On injected realloc failure, assert allocation statistics unchanged | MISSING | Failure injection available; distinct postcondition from pointer preservation |
| CMA-G02d | CMA-G02 | aligned allocation input boundary | Assert accepted alignment/size boundaries | MISSING | Explicit boundary behavior was grouped with failures, no equivalent body found |
| SCMA-C01a | SCMA-C01 | initialization allocation rollback | Initial heap allocation failure leaves runtime offline | COVERED | `test_scma_allocation_failure.cpp:test_scma_initial_heap_allocation_allows_retry` |
| SCMA-C01b | SCMA-C01 | initialization retry | Retry succeeds and runtime is usable after initial allocation failure | COVERED | Same body; retry outcome |
| SCMA-C02a | SCMA-C02 | resize failure preservation | Heap growth allocation failure preserves old size and bytes | COVERED | `test_scma_allocation_failure.cpp:test_scma_resize_heap_allocation_failure_preserves_size_and_contents` |
| SCMA-C02b | SCMA-C02 | resize retry | Retry growth succeeds after injected failure | COVERED | Same body |
| SCMA-C03a | SCMA-C03 | block table growth dual failure | Both growth attempts fail without changing handle/size/capacity state | COVERED | `test_scma_allocation_failure.cpp:test_scma_block_table_growth_checks_both_failed_attempts` |
| SCMA-C03b | SCMA-C03 | prior handle after growth failure | Existing handle remains readable after both growth attempts fail | COVERED | Same body |
| SCMA-C03c | SCMA-C03 | block table growth retry | Retry allocates successfully after injected failures | COVERED | Same body |
| SCMA-C04a | SCMA-C04 | compaction order allocation fallback | Order allocation failure selects fallback compaction path | COVERED | `test_scma_compaction_failure.cpp:test_scma_compaction_order_allocation_failure_falls_back` |
| SCMA-C04b | SCMA-C04 | handles/bytes after fallback | Live handles and bytes remain valid after fallback compaction | COVERED | Same body |
| SCMA-G01a | SCMA-G01 | shutdown before init | Pre-init shutdown leaves runtime offline | PROVISIONAL | `scma_state.cpp`; `test_scma_lifecycle.cpp` lacks explicit assertion |
| SCMA-G01b | SCMA-G01 | repeated shutdown | Repeated shutdown leaves runtime offline and safe | PROVISIONAL | Same lineage; explicit contract assertion absent |
| SCMA-G01c | SCMA-G01 | initialize after shutdown calls | Initialize/use/shutdown succeeds after the above sequence | PROVISIONAL | Same lineage; composite retry state |
| SCMA-G02a | SCMA-G02 | initialization lock failure rollback | Mutex-lock failure after setup leaves runtime offline and heap/metadata released | MISSING | `test_scma_mutex_failure.cpp:test_scma_initialize_mutex_lock_failure` checks error/cleanup but not offline/resource rollback |
| SCMA-G02b | SCMA-G02 | initialization retry after lock failure | Clear injected lock failure; initialize and use successfully | MISSING | Deterministic lock override exists; current body does not assert retry |
| SCMA-D01a | SCMA-D01 | inactive handle initialization | Inactive handle returns `FT_ERR_INVALID_HANDLE`, destroyed state and matching error | DRAFTED | Existing `test_scma_accessor_lifecycle.cpp:test_scma_accessor_initialize_with_inactive_handle_leaves_destroyed_state`; unrun |
| SCMA-D01b | SCMA-D01 | accessor reuse after invalid handle | Reinitialize unbound accessor and destroy successfully | DRAFTED | Same existing body; separate state transition, body remains one independently runnable test only if independently runnable behavior permits; tracked as assertion subcase, not additive registration proposal |
| SCMA-D02 | SCMA-D02 | move from destroyed source | Both accessors remain destroyed with valid error queries; destination reinitializes/destroys | DRAFTED | Existing `test_scma_accessor_move_from_destroyed_source_propagates_destroyed_state`; unrun; one move outcome |
| SCMA-D03 | SCMA-D03 | move from uninitialized source | Lifecycle abort is observed and helper cleanup succeeds | DRAFTED | Existing `test_scma_accessor_move_from_uninitialised_source_aborts`; unrun |
| COMP-C01a | COMP-C01 | file copy invalid/missing/permission source or destination | Each distinct preflight failure maps to the documented error | COVERED | `test_compatebility_file_ops.cpp`; grouped coverage; exact error variants require separate registrations where independently asserted |
| COMP-C01b | COMP-C01 | file copy success/error reset | Successful copy clears prior error | COVERED | Same test family, successful-path assertion |
| COMP-C02a | COMP-C02 | file watch allocation retry | Allocation failure can be retried and watch starts | COVERED | `test_file_watch.cpp` |
| COMP-C02b | COMP-C02 | inactive watch stop | Stop on inactive watch is safe | COVERED | Same file; distinct API behavior |
| COMP-C02c | COMP-C02 | stop from callback | Callback can stop its own watch safely | COVERED | Same file |
| COMP-C02d | COMP-C02 | watch restart | Stopped watch can restart | COVERED | Same file |
| COMP-C02e | COMP-C02 | watch event delivery | Requested filesystem event is delivered | COVERED | Same file |
| COMP-C03a | COMP-C03 | service daemonize and pid file | Daemonize/pid-file shim outcome is asserted | COVERED | `test_system_utils_service.cpp`; preserve attribution to Compatebility shim |
| COMP-C03b | COMP-C03 | signal install/reject/dispatch/restore | Signal handler lifecycle and restoration behavior asserted | COVERED | Same test family; the grouped behavior remains one registration when body tests one service lifecycle outcome |
| COMP-G01a | COMP-G01 | copy/read/write failure after open | Inject late IO failure and assert descriptors close | PROVISIONAL | `Compatebility_file_ops.cpp`; deterministic short-write seam unverified |
| COMP-G01b | COMP-G01 | source preservation on late failure | Assert source stays intact after late failure | PROVISIONAL | Same seam/contract uncertainty |
| COMP-G01c | COMP-G01 | partial destination policy | Assert documented destination state after late failure | PROVISIONAL | Partial-file policy and seam unresolved |
| COMP-G02a | COMP-G02 | native watch setup failure | Failed native handle creation releases acquired handles/worker and permits retry | PROVISIONAL | `test_file_watch.cpp` does not establish syscall failure injection |
| COMP-G02b | COMP-G02 | native watch event-read failure | Event-read failure releases callback worker/handles | PROVISIONAL | Same evidence boundary |
| COMP-G03a | COMP-G03 | service setup rollback | Failure after pid-file acquisition restores prior pid-file/resource state | PROVISIONAL | `test_system_utils_service.cpp` success/reject paths; partial setup seam unresolved |
| COMP-G03b | COMP-G03 | service setup signal rollback/status | Failure after signal setup restores handler and maps status | PROVISIONAL | Same lineage |
| SU-C01a | SU-C01 | stream allocation failure cleanup | Allocation failure after open closes native descriptor | COVERED | `test_system_utils_file_stream.cpp` |
| SU-C01b | SU-C01 | stream mutex setup failure cleanup | Mutex initialization failure after open closes descriptor | COVERED | Same test family |
| SU-C01c | SU-C01 | stream retry | Retry succeeds after setup failure | COVERED | Same test family |
| SU-C02a | SU-C02 | environment restore failure recovery | Native restore failure is returned/recoverable | COVERED | `test_system_utils_env_sandbox.cpp:test_su_environment_sandbox_restore_can_retry_after_native_failure` |
| SU-C02b | SU-C02 | environment restore retry | Later restore succeeds after native failure | COVERED | Same body |
| SU-C03a | SU-C03 | tracer snapshot ordering/allocation limit | Ordered snapshot executes under allocation limit | COVERED | `test_system_utils_resource_tracer.cpp` |
| SU-C03b | SU-C03 | tracer registration boundaries | Duplicate, missing, and null registration/unregistration boundaries reported | COVERED | `test_system_utils_additional_coverage_2.cpp`; separate behaviors are distinct registrations if independently runnable |
| SU-G01a | SU-G01 | stream write failure after open | Inject a terminal write failure and check the same stream remains reusable before closing it. | MISSING | The `su_write` callback reaches `su_fwrite`. See the [accepted stream case](missing_test_cases/system_utils_stream_tracer.md#stream-operations). |
| SU-G01b | SU-G01 | stream flush failure | Flush failure during close | INAPPLICABLE | This descriptor wrapper has no buffered flush branch. |
| SU-G01c | SU-G01 | stream close failure | Native close failure for a nonnegative descriptor | Replaced by SFS-L01 | The observable stale-descriptor error is specified. A real I/O error on close with a live descriptor remains provisional. |
| SU-G02a | SU-G02 | tracer registry insertion failure | Fail insertion into a fresh empty registry and assert the callback is absent. | Replaced by SU-TR-01 | The [tracer audit](missing_test_cases/system_utils_stream_tracer.md#resource-tracer-operations) specifies the CMA cap and record. |
| SU-G02b | SU-G02 | unregister after insertion failure | An absent result verifies failed insertion left the registry unchanged. | Assertion in SU-TR-01 | Same insertion failure fixture. |
| SU-G02c | SU-G02 | tracer registration retry | Verify later registration and invocation after a rejected insertion. | Assertion in SU-TR-01 | Same insertion failure fixture. |
| PT-C01a | PT-C01 | mutex native allocation rollback | `pt_mutex` allocation failure leaves invalid/destroyed state; cleanup safe | COVERED | `test_pthread_mutex_allocation_failure.cpp`, native allocation retry cases |
| PT-C01b | PT-C01 | recursive mutex native allocation rollback | `pt_recursive_mutex` failure leaves invalid/destroyed state; cleanup safe | COVERED | Same test file |
| PT-C01c | PT-C01 | mutex allocation retry | `pt_mutex` initialize retry succeeds | COVERED | Same test family |
| PT-C01d | PT-C01 | recursive mutex allocation retry | `pt_recursive_mutex` initialize retry succeeds | COVERED | Same test family |
| PT-C02a | PT-C02 | ordinary mutex lifecycle/guards | Initialize/destroy/reinitialize, repeated destroy and guards asserted | COVERED | `test_pthread_mutex_lifecycle.cpp` |
| PT-C02b | PT-C02 | recursive mutex lifecycle/guards | Initialize/destroy/reinitialize, repeated destroy and guards asserted | COVERED | `test_pthread_recursive_mutex_lifecycle.cpp` |
| PT-C03a | PT-C03 | condition native init failure/retry | Failed native condition init can retry | COVERED | `test_pthread_condition_variable_thread_safety.cpp:test_pt_condition_variable_can_retry_after_native_condition_init_failure` |
| PT-C03b | PT-C03 | condition wait state/ownership guards | Wait ownership/state guards hold | COVERED | Same test family |
| PT-G01a | PT-G01 | native thread create failure output | Failure resets output handle and routine does not run | PROVISIONAL | `pthread_thread_create.cpp`; no deterministic native create seam established |
| PT-G01b | PT-G01 | native thread create error mapping | Exact error mapping on native create failure | PROVISIONAL | Same seam uncertainty |
| PT-G01c | PT-G01 | create retry after native failure | Subsequent create/join succeeds | PROVISIONAL | Same seam uncertainty |
| TH-C01a | TH-C01 | pool worker storage allocation failure | Worker storage allocation failure leaves pool retryable | COVERED | `test_thread_pool.cpp:test_threading_pool_can_retry_after_worker_storage_allocation_fails` |
| TH-C01b | TH-C01 | pool retry task execution | Retry and submitted task succeed | COVERED | Same body |
| TH-C02a | TH-C02 | scheduler queue allocation failure unlock | Queue allocation failure releases scheduler mutex | COVERED | `test_task_scheduler.cpp:test_task_scheduler_queue_failure_releases_mutex` |
| TH-C02b | TH-C02 | scheduler queue failure retry | Subsequent task submits and runs | COVERED | Same body |
| TH-C03 | TH-C03 | barrier normal generation | Required participants pass one barrier generation | COVERED | `test_pthread_barrier.cpp:test_pthread_barrier_releases_all_participants` |
| TH-C04a | TH-C04 | barrier zero participant rejection | Zero participants rejected | COVERED | `test_pthread_barrier.cpp:test_pthread_barrier_rejects_zero_and_observes_cancel` |
| TH-C04b | TH-C04 | pre-cancelled barrier waiter | Pre-cancelled waiter returns terminated | COVERED | Same body |
| TH-C05a | TH-C05 | barrier destroy/idempotence | Destroy twice and post-destroy operation reports not-initialized | DRAFTED | Existing `test_pthread_barrier_destroy_is_idempotent_and_reusable`; unrun |
| TH-C05b | TH-C05 | barrier reinitialize after destroy | Reinitialize and complete another generation | DRAFTED | Same body; one reuse outcome |
| TH-C06a | TH-C06 | delayed scheduler cancellation | Accepted delayed task cancellation prevents execution | COVERED | `test_pthread_task_scheduler_cancel.cpp:test_task_scheduler_cancel_after_handle` |
| TH-C06b | TH-C06 | periodic scheduler cancellation | Accepted periodic task cancellation prevents execution | COVERED | `test_pthread_task_scheduler_cancel.cpp:test_task_scheduler_cancel_periodic_handle` |
| TH-G01 | TH-G01 | destroy barrier with parked waiter | Destroy wakes waiter with `FT_ERR_TERMINATED`; fresh generation works | PROVISIONAL | `threading_concurrency.cpp` generation/notify behavior; existing bodies do not assert parked waiter outcome |
| TH-G02a | TH-G02 | delayed cancellation capture cleanup | Cancel far-future accepted task and assert captured resource released exactly once | Replaced by TCS-L01 | Existing body checks nonexecution. The new capture-cleanup case isolates the pending payload's release. |
| TH-G02b | TH-G02 | delayed cancellation terminal state | Assert terminal handle/future state after cancellation | PROVISIONAL | Existing cancellation bodies don't assert this state; contract/evidence needs checking |
| TH-G02c | TH-G02 | cancellation destroy/reinitialize | Scheduler destroys and reinitializes after cancellation | PROVISIONAL | Grouped proposal; assertion absent |
| TH-G03 | TH-G03 | pool partial native worker startup rollback | Fail native worker creation after first worker; join started worker, prevent task execution, retry and run once | PROVISIONAL | `threading_thread_pool.cpp`; prior resource ledger; no confirmed native create injection. Also lineage RES-12; do not count twice in combined inventory |

## Delta from later focused audits

These are not rows in the base grouped resource rollup. Preserve as separate delta IDs; do not merge them into base counts until shared-inventory overlap is reconciled.

| Atomic ID | Parent finding | Behavior | Status | Evidence / lineage |
|---|---|---|---|---|
| PTM-G01a | `missing-tests-methods-pthread-core.md:PTM-G01` | Strategy rwlock stored error equals representative failed operation result | MISSING | `pthread.hpp`, `pthread_rwlock.cpp`; reviewed strategy test bodies omit diagnostic getters |
| PTM-G01b | PTM-G01 | Strategy rwlock error string maps stored code; null-input result/string behavior | MISSING | Same source/body review; separate null-input outcome |
| PTM-G02a | PTM-G02 | `pt_buffer_init` establishes zeroed empty state | MISSING | `pt_buffer.hpp`; only test body uses init as setup |
| PTM-G02b | PTM-G02 | `pt_buffer_clear` preserves allocation/capacity and resets size | MISSING | Existing `test_pthread_buffer.cpp` never calls clear |
| PTM-G02c | PTM-G02 | `pt_buffer_destroy` resets fields/frees storage; repeated destroy safe | MISSING | Existing body uses destroy as cleanup only |
| PTM-G02d | PTM-G02 | Buffer init/reuse after destroy | MISSING | Same method audit |
| PTM-P01a | PTM-P01 | reserve allocation failure preserves pointer/capacity/size/content | PROVISIONAL | No deterministic native-Windows allocation seam |
| PTM-P01b | PTM-P01 | push allocation failure preserves existing buffer state | PROVISIONAL | Same seam uncertainty |
| PTM-P01c | PTM-P01 | copy allocation failure leaves destination valid | PROVISIONAL | Same seam uncertainty |
| THM-G01a | `missing-tests-methods-threading.md:ft_thread` | Move construction transfers a live joinable thread and source ownership is cleared | MISSING | Focused lifecycle body review found no direct ownership-transition test |
| THM-G01b | same | Move assignment transfers a live joinable thread and destination ownership is valid | MISSING | Same; distinct operation |
| THM-G02 | `missing-tests-methods-threading.md:ft_thread_safe_queue` | Destroy while consumer is blocked wakes with terminated, releases queued/captured values, then reinitialize/reuse succeeds | MISSING | `test_pthread_thread_safe_queue.cpp` covers blocking pop/timeout/cancel, not destroy-wakeup/reuse |
| THM-R12 | `missing-tests-methods-threading.md`, inventory RES-12 | Pool partial native worker startup rollback | PROVISIONAL | Same scenario as TH-G03; alias only, not another case |
| THM-R13 | `missing-tests-methods-threading.md`, inventory RES-13 | Scheduler accepted-work cancellation/capture cleanup/setup failure | PROVISIONAL | Overlaps TH-G02; keep one canonical TH-G02 family and do not add RES-13 again |

The focused threading audit also labels scheduler native worker/timer create rollback and blocking-queue initialization rollback unresolved, not confirmed missing; scheduled-task-handle copy/destructor behavior is outside explicit initialize/destroy/move lifecycle counts. Do not inflate this ledger with those unresolved candidates.

## Counts

Base grouped rows expand to **84 atomic assertion scenarios**: **46 COVERED, 6 DRAFTED, 25 PROVISIONAL, 7 MISSING**. This count includes evidence-backed split assertions from source rows, not runnable registration count. Three drafted SCMA behaviors share one existing body; their atomic cases should be separate registrations in future authoring, while this count preserves the existing DRAFTED lineage. Focused later-audit delta: **9 MISSING atomic cases** (PTM 6, THM 3), plus two alias rows retained for lineage and excluded from totals; **3 PROVISIONAL** failure-seam cases in the PT buffer group. THM-G01a/b and THM-G02 are newly confirmed fresh lifecycle gaps. THM-R12/R13 are aliases of base findings.




## Proposed checklist: missing-tests-atomic-cpp.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic missing-test ledger: `CPP_class` and `Template`

Scope: expand only grouped `MISSING` / `PROVISIONAL` rows from the CPP_class and Template baseline in `Libft/Docs/missing_test_case_count.md`. Each bullet is one independently runnable `FT_TEST` (one method, receiver/source state, and failure site). Assertions for one resulting behavior may remain together. Existing registrations and claims are not modified; this is a planning ledger, not authored tests. Status is based on source branches and inspected bodies, so a `PROVISIONAL` stays provisional until its contract or deterministic seam is confirmed. `DRAFTED` baseline cases are carried forward intact.

## CPP_class

### String and stream owners (priority)

| Atomic ID | Lineage | Independently runnable case / expected outcome | Evidence and status |
|---|---|---|---|
| CPP-L02a | CPP-L02 | `ft_string::initialize(const char*)` with null input succeeds as empty initialized string. | `cpp_class_string_constructors.cpp`; current constructors/operators coverage. **COVERED** |
| CPP-L02b | CPP-L02 | Empty C string initializes to empty initialized string. | Same source; inspect registration `test_ft_string_constructor_empty` equivalent before closing. **PROVISIONAL** |
| CPP-L02c | CPP-L02 | Ordinary C string initializes with exact bytes and terminator. | Existing string constructor tests likely cover; verify the body. **PROVISIONAL** |
| CPP-L02d | CPP-L02 | Inject `assign` allocation failure after initialize; return allocation error and leave receiver DESTROYED. | Source explicitly destroys after failed assign; `test_cpp_class_string_allocation_failure_paths.cpp` currently asserts failure of append/assign, not constructor rollback. **MISSING** |
| CPP-L03a | CPP-L03 | `initialize(0, ch)` produces empty string. | Count overload followed by assign. **PROVISIONAL** contract boundary |
| CPP-L03b | CPP-L03 | `initialize(1, ch)` produces one character. | Count overload; no distinct state case found. **PROVISIONAL** |
| CPP-L03c | CPP-L03 | Maximum supported count succeeds with exact length/terminator. | Capacity contract and feasible resource seam unconfirmed. **PROVISIONAL** |
| CPP-L03d | CPP-L03 | Count whose `count + terminator` overflows returns range error and leaves DESTROYED. | Overflow branch in `ft_string::assign(count, character)`; inspect exact implementation contract before finalizing. **PROVISIONAL** |
| CPP-L05 | CPP-L05 | Copy initialize from self is success/no-op and preserves value/capacity/state. | Source has explicit `this == &other`; no dedicated assertion located. **MISSING** |
| CPP-L06 | CPP-L06 | Copy initialize from DESTROYED source into fresh destination propagates DESTROYED and source error. | Source branch explicit; `test_cpp_class_data_buffer_lifecycle` is unrelated. **MISSING** |
| CPP-L06 | CPP-L06 | Copy initialize from DESTROYED source replaces initialized destination with DESTROYED. | Source branch explicitly destroys receiver first; no dedicated string assertion located. **MISSING** |
| CPP-L07 | CPP-L07 | Copy initialize from live source into initialized destination replaces old value with source value. | Source explicitly destroys then reinitializes; ordinary assignment tests are not proof for this API transition. **MISSING** |
| CPP-L07 | CPP-L07 | Replacement cleanup failure is returned and destination retains documented state. | Need deterministic mutex-destroy failure seam/body evidence. **PROVISIONAL** |
| CPP-L09 | CPP-L09 | Move initialize from self succeeds/no-op and preserves content/state. | Explicit self branch in `cpp_class_string_constructors.cpp`; no direct test identified. **MISSING** |
| CPP-L09 | CPP-L09 | Move initialize from DESTROYED source propagates DESTROYED state/error. | Explicit destroyed branch; no direct test identified. **MISSING** |
| CPP-L12 | CPP-L12 | `ft_stringbuf::initialize(live string)` copies content and becomes initialized. | `cpp_class_stringbuf.cpp`; `test_cpp_class_stringbuf_copy_move.cpp` has move-constructor coverage but not confirmed initialize body. **PROVISIONAL** |
| CPP-L12 | CPP-L12 | Nested string initialization allocation failure rolls buffer receiver back to DESTROYED. | Source/setup failure seam and assertions need exact body review. **PROVISIONAL** |
| CPP-L13 | CPP-L13 | `ft_stringbuf::move` self-source behavior. | Source `move` branch; existing body only names uninitialized self-abort and move constructor. **MISSING** |
| CPP-L13 | CPP-L13 | Move from DESTROYED source into fresh buffer propagates DESTROYED. | No direct FT_TEST found. **MISSING** |
| CPP-L13 | CPP-L13 | Move from DESTROYED source replaces initialized destination. | No direct FT_TEST found. **MISSING** |
| CPP-L14 | CPP-L14 | `ft_istream::initialize()` twice aborts. | `cpp_class_istream.cpp` explicit lifecycle guard; no assertion in `test_cpp_class_istream_copy_move.cpp`. **MISSING** |
| CPP-L14 | CPP-L14 | Destroy on fresh `ft_istream` is success/no-op. | Source explicit uninitialized branch; current copy/move file does not establish it. **MISSING** |
| CPP-L14 | CPP-L14 | Destroy twice after destruction is success/no-op. | Same method state branch; no direct FT_TEST identified. **MISSING** |
| CPP-L14 | CPP-L14 | Move from self succeeds/no-op. | `ft_istream::move` source branch; no direct FT_TEST. **MISSING** |
| CPP-L14 | CPP-L14 | Move from DESTROYED source into fresh receiver propagates DESTROYED. | Source branch explicit; no direct FT_TEST. **MISSING** |
| CPP-L14 | CPP-L14 | Move from DESTROYED source replaces initialized receiver. | Source branch explicit; no direct FT_TEST. **MISSING** |
| CPP-L14 | CPP-L14 | Source mutex lock failure leaves receiver in documented retryable state and source unchanged. | Existing `test_cpp_class_istream_read_preserves_state_when_lock_fails` is read behavior, not move failure. **MISSING** |
| CPP-L15 | CPP-L15 | `ft_istringstream::initialize(empty string)` yields initialized empty stream. | `test_cpp_class_istringstream_initialize_destroy_cycle` needs body confirmation for empty input specifically. **PROVISIONAL** |
| CPP-L15 | CPP-L15 | Initialization with ordinary text makes text extractable. | Existing lifecycle/extraction tests likely cover ordinary path. **COVERED** if body ties init to extraction |
| CPP-L15 | CPP-L15 | Failed nested buffer initialization rolls stream back to DESTROYED. | `test_cpp_class_istringstream_initialize_allocation_failure_can_be_retried` exists; confirm it asserts state as well as retry. **PROVISIONAL** |
| CPP-L15 | CPP-L15 | Initialize after destroy restores new input and cursor. | `test_cpp_class_istringstream_reinitialize_after_destroy_restores_content`. **COVERED** |
| CPP-L19 | CPP-L19 | Historical file-stream class lifecycle premise. | **EXCLUDED**. The header declares free copy helpers. The [file and DataBuffer follow-up](missing_test_cases/cpp_file_copy_data_buffer_followup.md) specifies seven applicable ordinary copy cases. |
| CPP-O05a | CPP-O05 | `ft_istream` mutex allocation/initialize failure leaves no mutex and retry works. | Owner-specific branch exists; current read-lock-failure test does not cover setup. **PROVISIONAL** |
| CPP-O05b | CPP-O05 | `ft_ofstream` mutex allocation/initialize failure leaves no mutex and retry works. | Must verify this owner’s enable path and failure hook. **PROVISIONAL** |
| CPP-O05c | CPP-O05 | `ft_stringbuf` mutex allocation/initialize failure leaves no mutex and retry works. | Must verify owner-specific hook/body. **PROVISIONAL** |
| CPP-O05d | CPP-O05 | `ft_fd_istream` mutex allocation/initialize failure leaves no mutex and retry works. | Lifecycle file has read lock failure; do not treat as mutex setup failure. **PROVISIONAL** |

### Other CPP_class low-level cases

| Atomic ID | Lineage | Independently runnable case / expected outcome | Evidence and status |
|---|---|---|---|
| CPP-O01a | CPP-O01 | `ft_string::append` source aliases own storage and growth succeeds with exact value. | `test_cpp_class_string_assignment.cpp:test_cpp_class_string_raw_append_rebases_a_slice_when_growing` appears to cover; inspect body. **COVERED** pending exact body |
| CPP-O01b | CPP-O01 | `ft_string::append` aliased source plus allocation failure preserves original bytes/length/capacity. | Existing growth failure test may use ordinary source; no aliased failure evidence. **MISSING** |
| CPP-O01c | CPP-O01 | `ft_string::assign` aliased source and successful replacement preserves expected slice. | Source `assign` alias handling distinct from append; no dedicated body located. **MISSING** |
| CPP-O01d | CPP-O01 | `ft_string::assign` aliased source plus allocation failure preserves original value. | Current allocation failure test is not confirmed to alias source. **MISSING** |
| CPP-O02a | CPP-O02 | Append length addition at representable boundary succeeds or returns documented cap result. | Implementation cap and portable fixture unclear. **PROVISIONAL** |
| CPP-O02b | CPP-O02 | Append length plus NUL terminator overflow returns range error without mutation. | `cpp_class_string_methods.cpp`; exact reachable input and error contract must be checked. **PROVISIONAL** |
| CPP-O11a | CPP-O11 | `ft_nullptr` conversion to object pointer yields null. | Utility contract in `class_nullptr.hpp`; no dedicated FT_TEST located. **MISSING** |
| CPP-O11b | CPP-O11 | `ft_nullptr` conversion to function pointer yields null. | Separate pointer category conversion; no dedicated FT_TEST located. **MISSING** |
| CPP-O11c | CPP-O11 | Assignment of `ft_nullptr` to object pointer resets pointer to null. | No dedicated FT_TEST located. **MISSING** |
| CPP-O11d | CPP-O11 | Assignment of `ft_nullptr` to function pointer resets pointer to null. | No dedicated FT_TEST located. **MISSING** |

### Existing DRAFTED cases retained without merging

| ID | Existing independent FT_TEST |
|---|---|
| CPP-L16a | `test_ft_ofstream_move_initialised_self_is_no_op` |
| CPP-L16b | `test_ft_ofstream_move_destroyed_source_replaces_initialised_destination` |
| CPP-L16c | `test_ft_ofstream_move_destroyed_source_to_fresh_destination` |
| CPP-L20a | `test_cpp_class_fd_istream_move_initialised_self_is_no_op` |
| CPP-L20b | `test_cpp_class_fd_istream_move_destroyed_source_replaces_initialised_destination` |
| CPP-L20c | `test_cpp_class_fd_istream_initialize_twice_aborts` |

## Template baseline

The Template lifecycle rows mostly group a method/state matrix. Each listed cell is its own test. Implementation semantics and matching bodies were checked in the listed production/test files; “not located” means the current FT_TEST registration inventory did not establish the exact state branch.

| Atomic ID | Lineage | Independent method/source/destination state | Evidence / status |
|---|---|---|---|
| TPL-L02a | TPL-L02 | vector move self-source | `vector.hpp`; `test_template_vector.cpp` has ordinary move only. **MISSING** |
| TPL-L02b | TPL-L02 | vector move from DESTROYED source to fresh destination | Exact state assertion not found. **MISSING** |
| TPL-L02c | TPL-L02 | vector move from DESTROYED source replaces initialized destination | Exact state assertion not found. **MISSING** |
| TPL-L04 | TPL-L04 | Deque initialization, destroy and reuse | Historical provisional parent resolved by the [deque case audit](missing_test_cases/template_deque.md). No historical MISSING retirement. |
| TPL-L05 | TPL-L05 | Deque move ownership and source states | Replaced by the [deque case audit](missing_test_cases/template_deque.md). |
| TPL-L06a | TPL-L06 | map operation on uninitialized receiver aborts | No direct test body established. **PROVISIONAL** |
| TPL-L06b | TPL-L06 | map destroy fresh and repeated | No dedicated lifecycle test located. **MISSING** |
| TPL-L06c | TPL-L06 | map reinitialize after destroy | No dedicated lifecycle test located. **MISSING** |
| TPL-L07 | TPL-L07 | Map lifecycle, capacity and rollback | Replaced by the [map guard census](missing_test_cases/template_map.md) and [ownership follow-up](missing_test_cases/template_map_followup.md). |
| TPL-L09a | TPL-L09 | unordered-map move self-source | `test_template_unordered_map_copy_move.cpp` has ctor/assignment, not self. **MISSING** |
| TPL-L09b | TPL-L09 | unordered-map move from DESTROYED source propagates state | No direct state assertion located. **MISSING** |
| TPL-L10 | TPL-L10 | Ordered set lifecycle and move states | Replaced by the [set case audit](missing_test_cases/template_set.md). |
| TPL-L11 | TPL-L11 | Stack lifecycle, cleanup and move ownership | Replaced by the [stack case audit](missing_test_cases/template_stack.md). |
| TPL-L13 | TPL-L13 | Queue explicit move, cleanup and receiver states | Replaced by the [queue case audit](missing_test_cases/template_queue.md). |
| TPL-L14 | TPL-L14 | Priority queue lifecycle, diagnostics and move ownership | Replaced by the [priority queue case audit](missing_test_cases/template_priority_queue.md). |
| TPL-L15 | TPL-L15 | Circular buffer lifecycle and move states | Replaced by the [circular buffer case audit](missing_test_cases/template_circular_buffer.md). |
| TPL-L16 | TPL-L16 | Shared pointer lifecycle, access and ownership | Historical provisional parent expanded by the [shared pointer case reconciliation](missing_test_cases/template_sharedptr_followup.md). No historical MISSING retirement. |
| TPL-L18 | TPL-L18 | Unique pointer lifecycle and reset | Replaced by the [unique pointer case audit](missing_test_cases/template_unique_ptr.md). |
| TPL-L19 | TPL-L19 | Optional lifecycle, move, reset and failed construction | Replaced by the [optional case audit](missing_test_cases/template_optional.md). |
| TPL-L20 | TPL-L20 | Variant lifecycle, move, empty state and construction | Replaced by the [variant case audit](missing_test_cases/template_variant.md). |
| TPL-L21 | TPL-L21 | Tuple lifecycle, owned fields and move | Replaced by the [tuple case audit](missing_test_cases/template_tuple.md). |
| TPL-L22 | TPL-L22 | Pool lifecycle and outstanding handle ownership | Replaced by the [pool case audit](missing_test_cases/template_pool.md), with outstanding-handle guarantees recorded as source decisions. |
| TPL-L23 | TPL-L23 | Pool handle move assignment states | Replaced by the [pool case audit](missing_test_cases/template_pool.md). |
| TPL-L25 | TPL-L25 | Void future lifecycle and promise ownership | Historical provisional parent expanded by the [void future case audit](missing_test_cases/template_future_void.md). No historical MISSING retirement. |
| TPL-L26 | TPL-L26 | Value promise lifecycle and publication | Historical provisional parent expanded by the [value promise case audit](missing_test_cases/template_promise_value.md). No historical MISSING retirement. |
| TPL-L27 | TPL-L27 | Void promise lifecycle, publication, and broken-promise contract | Replaced by the [void promise case audit](missing_test_cases/template_promise_void.md). |
| TPL-L28 | TPL-L28 | Event emitter lifecycle, removal and registration failure | Replaced by the [event emitter case audit](missing_test_cases/template_event_emitter.md). |
| TPL-L29 | TPL-L29 | Graph lifecycle, vertex ownership and insertion failures | Replaced by the [graph case audit](missing_test_cases/template_graph.md). |
| TPL-L30 | TPL-L30 | Matrix lifecycle, move, zero dimensions and element lifetime | Replaced by the [matrix case audit](missing_test_cases/template_matrix.md). |
| TPL-L31 | TPL-L31 | Standalone iterator lifecycle and pointer boundaries | Historical provisional parent expanded by the [iterator case audit](missing_test_cases/template_iterator.md). No historical MISSING retirement. |
| TPL-L32a | TPL-L32 | `ft_string_view` null+zero initialize/destroy/move | Replaced by the TV-L rows. The direct test file was identified and reviewed. |
| TPL-L32b | TPL-L32 | `ft_string_view` null+nonzero rejection | Source/contract work recorded as TV-X01/02 in the live audit. |
| TPL-L33 | TPL-L33 | Result value ownership and state transitions | Replaced by the [result case audit](missing_test_cases/template_result.md). |
| TPL-L34 | TPL-L34 | Trie lifecycle, key handling, and node allocation | Replaced by the [trie case audit](missing_test_cases/template_trie.md). |
| TPL-L35 | TPL-L35 | Callable wrapper allocation, copy, move and dispatch | Historical provisional parent expanded in the [callable wrapper case audit](missing_test_cases/template_function.md). No historical MISSING retirement. |

### Template non-lifecycle behavior rows

| Atomic ID | Lineage | Independent behavior / expected outcome | Evidence / status |
|---|---|---|---|
| TPL-O01a | TPL-O01 | vector initial allocation failure leaves empty vector. | `test_template_allocator_failures.cpp`; exact assertion body must be mapped. **PROVISIONAL** |
| TPL-O01b | TPL-O01 | vector growth allocation failure retains elements/capacity. | Existing allocator failures; exact growth case body. **PROVISIONAL** |
| TPL-O01c | TPL-O01 | vector copy of element k failing destroys partial copies and leaves source unchanged. | No complete index sweep evidenced. **MISSING** |
| TPL-O01d | TPL-O01 | aliased vector growth failure preserves referenced source and vector. | Success alias cases exist in `test_template_vector.cpp`, failure branch not evidenced. **MISSING** |
| TPL-O02a | TPL-O02 | vector capacity inline−1 and inline boundaries. | Inline boundary test exists. **COVERED** pending assertion confirmation |
| TPL-O02b | TPL-O02 | vector capacity inline+1 heap transition. | `test_ft_vector_small_buffer_inline_capacity`; confirm inline boundary assertions. **PROVISIONAL** |
| TPL-O02c | TPL-O02 | vector max-size arithmetic overflow rejects without mutation. | Contract/case not evidenced. **PROVISIONAL** |
| TPL-O03 | TPL-O03 | Deque node allocation and lifetime | Replaced by the [deque case audit](missing_test_cases/template_deque.md). The current API has no resize or copy. |
| TPL-O04 | TPL-O04 | Circular buffer boundaries and allocation | Replaced by the [circular buffer case audit](missing_test_cases/template_circular_buffer.md). Existing wraparound is credited and throwing element transfers are tracked separately. |
| TPL-O05 | TPL-O05 | Map lifecycle, capacity and rollback | Replaced by the [map guard census](missing_test_cases/template_map.md) and [ownership follow-up](missing_test_cases/template_map_followup.md). |
| TPL-O07 | TPL-O07 | Ordered set insertion allocation and key construction failure | Replaced by the [set case audit](missing_test_cases/template_set.md), including source-dependent SET-H08. |
| TPL-O08 | TPL-O08 | Stack, queue and priority queue allocation and construction failures | Replaced by the [stack](missing_test_cases/template_stack.md), [queue](missing_test_cases/template_queue.md) and [priority queue](missing_test_cases/template_priority_queue.md) audits. |
| TPL-O09 | TPL-O09 | Pool vector reserve and object acquire failures | Replaced by the [pool case audit](missing_test_cases/template_pool.md). Resize reserves slot and free-index vectors; acquire constructs the value. |
| TPL-O11 | TPL-O11 | Unique pointer empty access, reset, and allocation rollback | Replaced by the [unique pointer case audit](missing_test_cases/template_unique_ptr.md). |
| TPL-O12a | TPL-O12 | string_view oversized count clips to available length. | TV-O03 in the live audit. |
| TPL-O12b | TPL-O12 | string_view empty range at end returns empty view. | TV-O02 in the live audit. |
| TPL-O12c | TPL-O12 | string_view one-past-end invalid range rejects. | TV-O06 in the live audit. |
| TPL-O13 | TPL-O13 | Standalone iterator lifecycle and pointer boundaries | Historical provisional parent expanded by the [iterator case audit](missing_test_cases/template_iterator.md). No historical MISSING retirement. |
| TPL-O15 | TPL-O15 | Graph boundary, adjacency and traversal cases | Replaced by the [graph case audit](missing_test_cases/template_graph.md). Duplicate adjacency retention and configured overflow have existing assertions. |
| TPL-O16 | TPL-O16 | Matrix dimensions, boundary access and allocation | Replaced by the [matrix case audit](missing_test_cases/template_matrix.md). |
| TPL-O17 | TPL-O17 | Optional empty access and value construction failure | Replaced by the [optional case audit](missing_test_cases/template_optional.md). |
| TPL-O18 | TPL-O18 | Variant alternative access and construction | Replaced by the [variant case audit](missing_test_cases/template_variant.md). It documents type-based access, empty state and pending construction failure cases. |
| TPL-O19 | TPL-O19 | Tuple field access and contained construction | Replaced by the [tuple case audit](missing_test_cases/template_tuple.md). Invalid indices and unavailable types are compile-time checks. |
| TPL-O20 | TPL-O20 | Result access and factory failure | Replaced by the [result case audit](missing_test_cases/template_result.md). Wrapper move and contained exceptions require a source contract. |
| TPL-O21 | TPL-O21 | Trie lifecycle, key handling, and node allocation | Replaced by the [trie case audit](missing_test_cases/template_trie.md). |
| TPL-O22 | TPL-O22 | Event emitter listener allocation, callback exceptions and reentrancy | Historical provisional parent expanded by the [event emitter case audit](missing_test_cases/template_event_emitter.md). No historical MISSING retirement. |
| TPL-O23 | TPL-O23 | Value and void future/promise observability and integration | Replaced by the [value future intake and integration crosswalk](missing_test_cases/template_future_value.md#historical-integration-entry). Promise contracts and scheduler-owned cancellation and callbacks are tracked at their actual owners. |
| TPL-O25a–c | TPL-O25 | Map capacity thresholds | Reconciled by the [map ownership follow-up](missing_test_cases/template_map_followup.md). |
| TPL-O25d | TPL-O25 | unordered-map threshold−1/at/+1, each own boundary test. | Existing resize tests may cover some points; map each assertion to actual cap first. **PROVISIONAL** |
| TPL-O25e | TPL-O25 | set threshold−1/at/+1, each own boundary test. | Fixed-cap contract/test mapping unclear. **PROVISIONAL** |
| TPL-O25f | TPL-O25 | duplicate/missing lookup after failed resize returns documented outcome. | No explicit post-failure query located. **MISSING** |
| TPL-O26 | TPL-O26 | Container serialization, scalar conversion and staged failures | Historical provisional parent expanded by the [serialization case audit](missing_test_cases/template_container_serialization.md). No historical MISSING retirement. |

### Existing Template DRAFTED cases retained

| ID | Existing independent FT_TEST |
|---|---|
| TPL-O27 | `test_template_shared_ptr_copy_assignment_lock_failure_preserves_values_and_counts` |
| TPL-O28 | `test_template_shared_ptr_swap_lock_failure_preserves_values_and_counts` |

## Reconciliation notes

- The rows above retain each original lineage ID; suffixes only identify atomic children. They do not claim new cases beyond grouped baseline scope.
- Original `DRAFTED` entries remain separately runnable and are not absorbed into adjacent grouped cases.
- Existing ordinary coverage is only marked covered when its body checks the same method, receiver/source state, and outcome; similar methods do not normalize into coverage.
- Newer methods not covered by a grouped baseline row are not added here. This avoids treating normalization as a new independent delta.
- No source, test, or build files were changed; this file is the requested ledger artifact.



## Proposed checklist: missing-tests-atomic-formats.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic JSON and CSV lifecycle test gaps

## Scope and counting rule

This pass expands the existing JSON and CSV lifecycle rows in `Libft/Docs/missing_test_case_count.md` into behaviors that can each be asserted in one runnable `FT_TEST`. One test may assert several facts needed for one behavior (for example return code, source remains intact, and destination receives the tree). A distinct overload, receiver state, or guarded method is a separate behavior. “Missing” means no matching body was found in the reviewed test file; “provisional” means contract, API scope, or deterministic setup needs confirmation before writing the test. Counts below are atomic replacement IDs; remove the parent PAR IDs when importing them to avoid double counting.

## JSON (`json_document`)

Reviewed `Libft/Test/Test/test_json_document.cpp` bodies. Coverage there is JSON pointer/update behavior and one copy-init allocation failure/retry case. No body calls `destroy()`, `move()`, rvalue initialization, or expects an invalid-state abort. Normal `initialize()` is exercised as setup in multiple tests, which does not establish lifecycle behavior beyond successful initialization.

### Current owner-verified intake (supersedes the older proposal subtotal below)

- **37 stable MISSING registrations:** `JDL-01–08`, `JDL-10/11`, `JDL-13–25`, `JDL-28–31`, `JDL-59`, and `JDL-83–91`. These are independently runnable lifecycle cases with source-backed outcomes and inspected cross-prefix bodies. They replace eight historical MISSING rows, `PAR-01–06` and `PAR-08/09`, for a net +29.
- **52 guard implementation obligations held outside the stable test count:** `JDL-36–58` plus `JDL-60–82`, including the suffix cases `JDL-56a–d` and `JDL-80a–d`. The source lacks required lifecycle guards on these callable/state paths; review/fix the implementation contract before registering ordinary expected-abort tests.
- **Three contract mismatches/provisional rows:** `JDL-12`, `JDL-26`, and `JDL-27`; the implementation/test expectation conflicts with AGENTS. `JDL-09` is covered. `JDL-32–35` duplicate the same getter/state cases and are not counted twice.

### Historical proposal table (pre-reconciliation)

The detailed rows below retain earlier evidence but their old JSON status subtotal is not the current accepted count. Use the linked durable JSON ledger for current row-level status and scope.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| JDL-01 | `initialize()` from default state succeeds and yields an empty usable document | MISSING | `test_json_document.cpp` uses initialize as setup; no empty-state lifecycle assertion. PAR-01 |
| JDL-02 | `initialize()` from destroyed state succeeds and yields an empty usable document | MISSING | No destroy/reinitialize body found. PAR-04 |
| JDL-03 | `destroy()` from default state is success and remains safely destroyable | MISSING | No destroy call found. PAR-02 |
| JDL-04 | repeated `destroy()` from destroyed state succeeds | MISSING | No destroy call found. PAR-02 |
| JDL-05 | `destroy()` from initialized state releases document content and subsequent guarded use rejects it | MISSING | No destroy call found. PAR-03 |
| JDL-06 | `destroy()` while thread safety is enabled disables safety and completes cleanup | MISSING | Thread safety is enabled in the copy test, but source is not destroyed there. PAR-05 |
| JDL-07 | `initialize(const json_document&)` from uninitialized destination copies content | MISSING | Existing copy test initializes destination before copy. PAR-06 |
| JDL-08 | `initialize(const json_document&)` from destroyed destination copies content | MISSING | No destroy/reinitialize/copy sequence. PAR-06 |
| JDL-09 | copy initialization replaces an initialized destination and preserves source | COVERED | `test_json_document_copies_text_directly_and_preserves_destination_on_failure` copies into initialized destination and asserts content; retain PAR-06 as covered for this behavior only. |
| JDL-10 | copy initialization from an uninitialized source aborts through lifecycle helper | MISSING | `json_document.cpp:244–250` explicitly aborts; no test body calls copy initialization with uninitialized source. PAR-06 |
| JDL-11 | copy initialization from a destroyed source succeeds with destroyed destination | MISSING | `json_document.cpp:257–258, 282–284` defines propagation; no body asserts it. PAR-06 |
| JDL-12 | copy initialization allocation failure leaves destination in the authoritative required state and permits retry | PROVISIONAL | Existing body asserts preservation of initialized destination on failure. `Libft/AGENTS.md` requires failed copy/move destination to end destroyed. The body does not assert that contract, and implementation/test expectations conflict; resolve intended contract before counting as a simple coverage gap. PAR-07 |
| JDL-13 | `initialize(json_document&&)` transfers content into an uninitialized destination and leaves source in documented moved-from state | MISSING | No rvalue initialization call found. PAR-08 |
| JDL-14 | rvalue initialization replaces initialized destination and preserves source safety-state contract | MISSING | No rvalue initialization call found. PAR-08 |
| JDL-15 | rvalue initialization from destroyed source gives destination destroyed state | MISSING | `json_document.cpp:325–327` defines propagation; no body asserts it. PAR-08 |
| JDL-16 | explicit `move(json_document&)` transfers content into an uninitialized destination | MISSING | No explicit move call found. PAR-08 |
| JDL-17 | explicit move replaces initialized destination and preserves source safety-state contract | MISSING | No explicit move call found. PAR-08 |
| JDL-18 | self copy-initialize is a successful no-op | MISSING | No self-initialize call found; same public method but independent branch assertion. PAR-06 |
| JDL-19 | self rvalue-initialize is a successful no-op | MISSING | No self-rvalue-initialize call found. PAR-08 |
| JDL-20 | self explicit move is a successful no-op | MISSING | No self-move call found. PAR-08 |
| JDL-21 | destructor from uninitialized state completes silently | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-22 | destructor from destroyed state completes silently without double release | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-23 | destructor from initialized state releases owned tree and completes silently | MISSING | No lifecycle destructor body/assertion. PAR-09 |
| JDL-24 | `get_error()` on uninitialized receiver follows the required abort behavior | MISSING | Existing calls occur only after initialize. PAR-01 |
| JDL-25 | `get_error_str()` on uninitialized receiver follows the required abort behavior | MISSING | Existing calls occur only after initialize. PAR-01 |
| JDL-26 | `get_error()` on destroyed receiver returns the retained diagnostic without abort | MISSING | No destroyed receiver. PAR-03 |
| JDL-27 | `get_error_str()` on destroyed receiver returns the retained diagnostic without abort | MISSING | No destroyed receiver. PAR-03 |
| JDL-28 | `enable_thread_safety()` aborts on uninitialized receiver | MISSING | Guard in `json_document.cpp:382–383`; no invalid-state test. PAR-01 |
| JDL-29 | `disable_thread_safety()` aborts on uninitialized receiver | MISSING | Guard in `json_document.cpp:404–405`; no invalid-state test. PAR-01 |
| JDL-30 | `enable_thread_safety()` aborts on destroyed receiver | MISSING | Same method guard; no destroyed-receiver test. PAR-03 |
| JDL-31 | `disable_thread_safety()` aborts on destroyed receiver | MISSING | Same method guard; no destroyed-receiver test. PAR-03 |
| JDL-32 | `get_error()` aborts on uninitialized receiver | MISSING | Guard at `json_document.cpp:1168–1170`; no test. PAR-01 |
| JDL-33 | `get_error_str()` aborts on uninitialized receiver | MISSING | Guard at `json_document.cpp:1189–1191`; no test. PAR-01 |
| JDL-34 | `get_error()` works on destroyed receiver | MISSING | No destroyed-receiver test. PAR-03 |
| JDL-35 | `get_error_str()` works on destroyed receiver | MISSING | No destroyed-receiver test. PAR-03 |
| JDL-36 | `create_group()` aborts on uninitialized receiver | MISSING | Guarded operation; no invalid-state test. PAR-01 |
| JDL-37 | `create_item(const char *, const char *)` aborts on uninitialized receiver | MISSING | Guarded overload; no invalid-state test. PAR-01 |
| JDL-38 | `create_item(const char *, const ft_big_number &)` aborts on uninitialized receiver | MISSING | Guarded overload; no invalid-state test. PAR-01 |
| JDL-39 | `create_item(const char *, int32_t)` aborts on uninitialized receiver | MISSING | Guarded overload; no invalid-state test. PAR-01 |
| JDL-40 | `create_item(const char *, ft_bool)` aborts on uninitialized receiver | MISSING | Guarded overload; no invalid-state test. PAR-01 |
| JDL-41 | `add_item()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-42 | `append_group()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-43 | `write_to_file()` aborts on uninitialized receiver | MISSING | Guarded operation; no invalid-state test. PAR-01 |
| JDL-44 | `write_to_backend()` aborts on uninitialized receiver | MISSING | Guarded operation; no invalid-state test. PAR-01 |
| JDL-45 | `write_to_string()` aborts on uninitialized receiver | MISSING | Guarded operation; no invalid-state test. PAR-01 |
| JDL-46 | `read_from_file()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-47 | `read_from_file_streaming()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-48 | `read_from_backend()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-49 | `read_from_string()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-50 | `find_group()` aborts on uninitialized receiver | MISSING | Guarded query; no invalid-state test. PAR-01 |
| JDL-51 | `find_item()` aborts on uninitialized receiver | MISSING | Guarded query; no invalid-state test. PAR-01 |
| JDL-52 | `find_item_by_pointer()` aborts on uninitialized receiver | MISSING | Guarded query; no invalid-state test. PAR-01 |
| JDL-53 | `get_value_by_pointer()` aborts on uninitialized receiver | MISSING | Guarded query; no invalid-state test. PAR-01 |
| JDL-54 | `remove_group()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-55 | `remove_item()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-56a–d | Each `update_item` overload (string, int32, ft_bool, big number) aborts on uninitialized receiver | MISSING | Four distinct call cases; no invalid-state bodies. PAR-01 |
| JDL-57 | `clear()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-58 | `get_groups()` aborts on uninitialized receiver | MISSING | Guarded query; no invalid-state test. PAR-01 |
| JDL-59 | `set_manual_error()` aborts on uninitialized receiver | MISSING | Guarded mutation; no invalid-state test. PAR-01 |
| JDL-60a–aa | Each guarded stateful document method in JDL-36..59 aborts on destroyed receiver | MISSING | Same operation set with destroyed receiver is a separate assertion family per method; none found. Expand to stable per-method suffixes before ledger import. PAR-03 |

### JSON residual

JDL-01..27 have **25 missing, 1 provisional, 1 covered**. Adding 27 uninitialized-state operations, four thread-safety toggle/state pairs, and the same 27 destroyed-state operations yields **83 missing, 1 provisional, 1 covered** total. JDL-56a–d and JDL-60a–aa are shorthand for respectively four and 27 individual rows and must be assigned unique IDs before ledger import. Cross-prefix inspection of `test_parser_dom.cpp`, `test_template.cpp`, `test_json_schema_evolution.cpp`, `test_json_serializer.cpp`, `test_json_stream_reader.cpp`, `test_json_validate.cpp`, and `test_json_big_number.cpp` found JSON document initialization only as setup or in parser/conversion/serialization behavior. No additional lifecycle transition, `move`, `destroy`, rvalue initialization, or invalid-state guard assertion was found. PAR-10 (stream C APIs) remains outside class scope.

## CSV (`ft_csv_document`)

Reviewed all `FT_TEST` bodies in `Libft/Test/Test/test_csv.cpp`. The tests initialize through parser/content/file/backend paths and assert parsing/output behavior. Many call `destroy()` for cleanup at the end, but do not assert idempotence, post-destroy state, reuse, or destructor behavior. Bodies for malformed input assert parse errors but not the lifecycle state of the destination. `csv.hpp` exposes no thread-safety controls or mutex; the former PAR-63 safety portion is inapplicable to this class. PAR-64's safety applicability question is therefore resolved: do not count a safety test.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| CSVL-01 | default `initialize()` succeeds and leaves a usable empty document | MISSING | No test calls `ft_csv_document::initialize()` with no arguments. PAR-56 |
| CSVL-02 | `destroy()` from default state succeeds | MISSING | Cleanup destroys initialized instances only. PAR-57 |
| CSVL-03 | repeated `destroy()` from destroyed state succeeds | MISSING | Cleanup destroys once only. PAR-57 |
| CSVL-04 | initialized `destroy()` clears rows/header state and later query is rejected | MISSING | Existing cleanup calls do not inspect post-destroy behavior. PAR-58 |
| CSVL-05 | initialize after destroy creates a clean empty document | MISSING | No destroy/reinitialize test. PAR-59 |
| CSVL-06 | malformed content initialization leaves destination destroyed and permits retry | MISSING | malformed/unclosed quote tests assert parser error and then cleanup, not lifecycle state or retry. PAR-60 |
| CSVL-07 | backend-source initialization read failure leaves destination destroyed and permits retry | MISSING | Missing-file test covers file error, not source backend failure/retry lifecycle. PAR-61 |
| CSVL-08 | file initialization failure leaves destination destroyed and permits retry | MISSING | `test_csv_document_rejects_missing_file` asserts error; no lifecycle state/retry assertion. PAR-61 |
| CSVL-09 | copy initialization into uninitialized destination preserves source and copies rows/header metadata | MISSING | No document-to-document initialize call. PAR-62 |
| CSVL-10 | copy initialization into destroyed destination copies rows/header metadata | MISSING | No copy/reuse call. PAR-62 |
| CSVL-11 | copy initialization replaces initialized destination and preserves source | MISSING | No copy initialization call. PAR-62 |
| CSVL-12 | copy initialization from uninitialized source follows documented source-state behavior | PROVISIONAL | Verify class-specific invalid source contract before writing expectation. PAR-62 |
| CSVL-13 | copy initialization from destroyed source follows documented source-state behavior | PROVISIONAL | Verify class-specific destroyed-source contract. PAR-62 |
| CSVL-14 | copy initialization failure leaves destination in documented state and allows retry | MISSING | No copy allocation-failure body. PAR-62 |
| CSVL-15 | rvalue initialization transfers data into uninitialized destination and leaves source reusable/documented | MISSING | No rvalue initialization call. PAR-62 |
| CSVL-16 | rvalue initialization replaces initialized destination and leaves source in documented state | MISSING | No rvalue initialization call. PAR-62 |
| CSVL-17 | rvalue initialization from destroyed source follows documented behavior | PROVISIONAL | Verify source-state contract. PAR-62 |
| CSVL-18 | explicit `move()` transfers data into uninitialized destination and leaves source reusable/documented | MISSING | No explicit move call. PAR-62 |
| CSVL-19 | explicit `move()` replaces initialized destination and leaves source in documented state | MISSING | No explicit move call. PAR-62 |
| CSVL-20 | self copy-initialize is a successful no-op | MISSING | No self-copy call. PAR-62 |
| CSVL-21 | self rvalue-initialize is a successful no-op | MISSING | No self-rvalue call. PAR-62 |
| CSVL-22 | self explicit move is a successful no-op | MISSING | No self-move call. PAR-62 |
| CSVL-23 | destructor from uninitialized state completes safely | MISSING | No destructor-focused body. PAR-63 |
| CSVL-24 | destructor from destroyed state completes without double release | MISSING | No destructor-focused body. PAR-63 |
| CSVL-25 | destructor from initialized state releases rows/fields | MISSING | Existing explicit destroy cleanup does not assert destructor behavior. PAR-63 |

#### Current owner-verified CSV rollup (supersedes the older proposal subtotal below)

- **81 stable MISSING lifecycle registrations:** `CSVG-001–042` and `CSVL-02–05/07–09/11–12/14–15/17–19/21–23/25–26/28–30/34/38–53`. They replace historical `PAR-56–63` (eight MISSING parents), for a net +73.
- **Five existing bodies to strengthen:** `CSVL-01/06/20/24/27`.
- **Held source mismatches:** `CSVL-31–33/35–37`; do not turn these into assertions of current behavior until implementation/contract is resolved. `PAR-64` was PROVISIONAL, so its removal does not change historical M count.

### Historical CSV subtotal (pre-reconciliation)

This older **22 MISSING / 3 PROVISIONAL** subtotal is superseded by the current owner-verified CSV rollup above; it was based on an earlier bounded lifecycle selection. Do not combine it with the 81 current cases. PAR-64 remains non-applicable because the public class API has no safety controls.

## Incomplete scope

## XML (`xml_document`)

Reviewed `test_xml_document.cpp` and `test_xml_copy_move_deleted.cpp`. Concrete bodies cover default initialize/safety toggle, initialize after destroy, copy into an uninitialized destination, copy failure cleanup/retry, move into initialized destination, source reinitialization after move, and diagnostic queries after a successful destroy. There is no rvalue-initialize body and no explicit self-alias body. Repeated destroy and cleanup with safety enabled are not asserted.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| XMLL-01 | initialize from default state, then use an initialized document | COVERED | `test_xml_document_initialize_and_thread_guard`; PAR-20 |
| XMLL-02 | initialize after destroy yields a clean usable document | COVERED | `test_xml_document_initialize_after_destroy_succeeds`; PAR-21 |
| XMLL-03 | destroy from default state succeeds | MISSING | No test calls destroy before initialization; PAR-22 |
| XMLL-04 | repeated destroy from destroyed state succeeds | MISSING | No repeated-destroy assertion; PAR-22 |
| XMLL-05 | destroy initialized document clears root and guarded use rejects it | MISSING | No post-destroy operation assertion; PAR-23 |
| XMLL-06 | destroy while safety enabled disables safety and completes cleanup | MISSING | Existing move test enables destination safety, but move replaces the object; no destroy-while-enabled case; PAR-24 |
| XMLL-07 | copy initialization into uninitialized destination copies tree | COVERED | `test_xml_document_copy_preserves_attributes_and_namespace_ownership`; PAR-27 |
| XMLL-08 | copy initialization into initialized destination replaces prior tree | PROVISIONAL | Failure test starts with old tree but failed copy; successful replacement destination state not clearly asserted by reviewed test. PAR-27 |
| XMLL-09 | copy initialization transfers the source safety setting as expected | COVERED | same copy ownership test checks safety enabled; PAR-27 |
| XMLL-10 | copy initialization failure leaves destination destroyed and permits retry | COVERED | `test_xml_document_copy_failure_destroys_destination_and_allows_retry` asserts destroyed state/root null/source intact/retry; PAR-25 |
| XMLL-11 | copy initialization from uninitialized source follows source-state contract | PROVISIONAL | Confirm class-specific misuse behavior; PAR-27 |
| XMLL-12 | copy initialization from destroyed source yields documented destination state | PROVISIONAL | Confirm destroyed-source semantics; PAR-27 |
| XMLL-13 | copy self-initialization succeeds as a no-op | MISSING | No self-copy call; PAR-27 |
| XMLL-14 | rvalue initialization transfers tree into uninitialized destination | MISSING | No `initialize(ft_move(...))` body; PAR-26 |
| XMLL-15 | rvalue initialization replaces initialized destination | MISSING | No rvalue-init body; PAR-26 |
| XMLL-16 | explicit move replaces initialized destination and preserves required safety/source reuse behavior | COVERED | `test_xml_document_move_into_initialized_destination_preserves_source_thread_safety` checks replacement, safety disabled on destination, source reuse and destroy; PAR-26 |
| XMLL-17 | explicit move into uninitialized destination transfers tree and source can be reused | MISSING | Existing explicit move targets initialized destination; PAR-26 |
| XMLL-18 | move from destroyed source follows documented source-state behavior | PROVISIONAL | Confirm class-specific source-state contract; PAR-26 |
| XMLL-19 | self rvalue-initialize succeeds as a no-op | MISSING | No self-rvalue call; PAR-26 |
| XMLL-20 | self explicit move succeeds as a no-op | MISSING | No self-move call; PAR-26 |
| XMLL-21 | destructor from uninitialized state completes silently | MISSING | No state-specific destructor body; PAR-28 |
| XMLL-22 | destructor from destroyed state completes without double release | MISSING | No state-specific destructor body; PAR-28 |
| XMLL-23 | destructor from initialized state releases root/mutex silently | MISSING | No destructor-focused assertion; PAR-28 |
| XMLL-24 | `get_error()` on uninitialized receiver aborts as required | MISSING | Error queries appear only after initialize; PAR-20 |
| XMLL-25 | `get_error_str()` on uninitialized receiver aborts as required | MISSING | Same; PAR-20 |
| XMLL-26 | `get_error()` after destroy returns retained diagnostic | COVERED | Move test destroys destination then queries success; PAR-23 |
| XMLL-27 | `get_error_str()` after destroy returns diagnostic | COVERED | Same test compares to success diagnostic; PAR-23 |
| XMLL-28 | self-copy initialization is no-op success | MISSING | Same behavior as XMLL-13; deduplicate: XMLL-13 is the canonical row; remove this row from totals. |

**XML total (deduplicated): 13 missing, 4 provisional, 5 covered.** Replaces PAR-20..28 lifecycle rows (PAR-29 XML node remains provisional and outside the document-class baseline). XMLL-28 is explicitly excluded from the count as a duplicate of XMLL-13. `test_xml_document_copy_move_deleted` only establishes deleted copy/move constructors/assignments, not method-flow coverage.

## YAML (`yaml_value`)

Reviewed `test_yaml.cpp`. Its lifecycle bodies cover copy into uninitialized destination, move initialization into uninitialized destination, copy failure destroyed-state/retry, explicit destruction of the moved-from source, and normal thread-safety toggles. No body invokes the distinct `move(yaml_value&)` method or reinitializes after destroy. Error queries are not public on `yaml_value`; error-state accessor tests do not apply.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| YVL-01 | default initialize produces a usable empty value | COVERED | `test_yaml_scalar_initializes_without_cma_storage` plus lifecycle setup bodies; PAR-38 |
| YVL-02 | destroy from uninitialized state succeeds | MISSING | No uninitialized destroy body; PAR-39 |
| YVL-03 | repeated destroy succeeds | MISSING | Only one direct destroy of moved-from source; PAR-39 |
| YVL-04 | destroy initialized nested value releases owned children and blocks later use | MISSING | No initialized-tree destroy state assertion; PAR-40 |
| YVL-05 | initialize after destroy creates clean reusable empty value | MISSING | No reinitialize-after-destroy body; PAR-41 |
| YVL-06 | copy initialization into uninitialized destination preserves nested ownership/order | COVERED | `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order`; PAR-42 |
| YVL-07 | copy initialization into initialized destination replaces prior value | MISSING | Existing copy target is uninitialized; PAR-42 |
| YVL-08 | copy initialization failure leaves destination destroyed, source intact, and permits retry | COVERED | `test_yaml_value_copy_failure_cleans_destination_and_keeps_source`; PAR-44 |
| YVL-09 | copy initialization from uninitialized source follows source-state behavior | PROVISIONAL | Confirm class-specific contract; PAR-42 |
| YVL-10 | copy initialization from destroyed source propagates destroyed state | PROVISIONAL | Confirm source-state contract; PAR-42 |
| YVL-11 | self copy-initialize is a successful no-op | MISSING | No self-copy call; PAR-42 |
| YVL-12 | rvalue initialization transfers nested ownership into uninitialized destination | COVERED | move branch in `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order`; PAR-43 |
| YVL-13 | rvalue initialization replaces initialized destination | MISSING | Existing moved destination is uninitialized before call; PAR-43 |
| YVL-14 | rvalue initialization from destroyed source propagates destroyed state | PROVISIONAL | Confirm source-state contract; PAR-43 |
| YVL-15 | explicit `move(yaml_value&)` transfers into uninitialized destination | MISSING | Test invokes `initialize(ft_move(*source))`, not explicit `move`; PAR-43 |
| YVL-16 | explicit move replaces initialized destination | MISSING | No explicit move call; PAR-43 |
| YVL-17 | explicit self-move succeeds as a no-op | MISSING | No explicit move call; PAR-43 |
| YVL-18 | destroy while safety enabled disables safety and cleans nested state | MISSING | Existing toggle test disables before exit; PAR-45 |
| YVL-19 | enable/disable thread safety on initialized value | COVERED | `test_yaml_value_thread_safety_guard`; PAR-46 |
| YVL-20 | destructor from uninitialized state completes silently | MISSING | No destructor-focused assertion; PAR-47 |
| YVL-21 | destructor from destroyed state completes without double release | MISSING | No destructor-focused assertion; PAR-47 |
| YVL-22 | destructor from initialized nested value releases children silently | MISSING | No destructor-focused assertion; PAR-47 |

**YAML total: 14 missing, 3 provisional, 5 covered.** Replaces PAR-38..47 lifecycle rows; PAR-48 onward (reader/writer/parser behavior) is unchanged. PAR-55 empty-aggregate distinction remains outside lifecycle baseline.

## HTML (`html_document`)

Reviewed all `FT_TEST` bodies in `test_html_document_thread_safety.cpp` and `test_html.cpp`. Covered: manual initialize/toggle/destroy, safety-enable allocation failure/recovery, copy failure cleanup/retry and deep tree copy, and explicit move into initialized destination with old tree reclamation. There is no rvalue initialization, self-move, reinitialize-after-destroy, invalid-state death test, or error-query state test.

| Atomic ID | Behavior for one test | Status | Evidence / parent row |
|---|---|---|---|
| HDL-01 | initialize default document and use normally | COVERED | `test_html_document_manual_thread_safety_lifecycle`; HTML-02 |
| HDL-02 | initialize after destroy creates clean empty document | MISSING | Manual lifecycle body destroys once but does not reinitialize; HTML-01 |
| HDL-03 | destroy default/uninitialized document succeeds | MISSING | No such call; HTML-01 |
| HDL-04 | repeated destroy succeeds | MISSING | Only one destroy per body; HTML-01 |
| HDL-05 | destroy initialized document clears tree and subsequent operation is rejected | MISSING | No post-destroy access assertion; HTML-01 |
| HDL-06 | destroy while thread safety is enabled disables safety and completes cleanup | MISSING | Manual lifecycle test disables safety before destroy; HTML-01 |
| HDL-07 | copy initialization into uninitialized destination copies deep tree and sibling links | COVERED | `test_html_document_copies_deep_tree_and_resumes_siblings`; HTML-08 |
| HDL-08 | copy initialization failure cleans partial tree and permits retry | COVERED | Same body checks allocation/free delta, null copy root, source root and retry; HTML-08 |
| HDL-09 | successful copy replaces initialized destination and reclaims prior tree | MISSING | Existing copy target is default-constructed; HTML-08 |
| HDL-10 | copy from uninitialized source follows source-state behavior | PROVISIONAL | Confirm source-state contract; HTML-08 |
| HDL-11 | copy from destroyed source follows source-state behavior | PROVISIONAL | Confirm source-state contract; HTML-08 |
| HDL-12 | self copy-initialize succeeds as a no-op | MISSING | No self-copy call; HTML-08 |
| HDL-13 | rvalue initialization transfers tree into uninitialized destination | MISSING | No rvalue initialization body; HTML-08 |
| HDL-14 | rvalue initialization replaces initialized destination | MISSING | No rvalue initialization body; HTML-08 |
| HDL-15 | explicit move into initialized destination frees old tree and transfers root | COVERED | `test_html_document_move_releases_previous_tree`; HTML-08 |
| HDL-16 | explicit move into uninitialized destination transfers root and source can be reused | MISSING | Existing explicit move targets initialized destination and does not assert source reinitialization; HTML-08 |
| HDL-17 | explicit move from destroyed source follows documented state behavior | PROVISIONAL | Confirm contract; HTML-08 |
| HDL-18 | self explicit move succeeds as a no-op | PROVISIONAL | HTML-06 already records this exact behavior as provisional; merge there and exclude HDL-18 from total. |
| HDL-19 | self rvalue initialization succeeds as a no-op | MISSING | No rvalue/self body; HTML-08 |
| HDL-20 | `get_error()` on uninitialized receiver aborts | MISSING | No invalid-state query; HTML-02 |
| HDL-21 | `get_error_str()` on uninitialized receiver aborts | MISSING | No invalid-state query; HTML-03 |
| HDL-22 | `get_error()` after destroy returns retained diagnostic | MISSING | No after-destroy diagnostic query; HTML-04 |
| HDL-23 | `get_error_str()` after destroy returns diagnostic | MISSING | No after-destroy diagnostic query; HTML-05 |
| HDL-24 | enable safety allocation failure reports error and allows recovery/use | COVERED | `test_html_document_enable_thread_safety_allocation_failure`; HTML-07 |
| HDL-25 | destructor from uninitialized state completes silently | MISSING | No destructor state matrix; HTML lifecycle residual |
| HDL-26 | destructor from destroyed state completes without double release | MISSING | No destructor state matrix; HTML lifecycle residual |
| HDL-27 | destructor from initialized tree completes cleanup silently | MISSING | No destructor state matrix; HTML lifecycle residual |

**HTML total (deduplicated): 18 missing, 2 provisional, 5 covered.** Replaces HTML-01..08 lifecycle baseline. HDL-18 duplicates HTML-06's provisional self-move and is excluded. HTML-09..13 (node/attr allocation, writer, selector) are non-lifecycle and unchanged.

## Cross-module atomic totals

| Module | Baseline lifecycle rows replaced | Missing atomic | Provisional atomic | Covered atomic |
|---|---|---:|---:|---:|
| JSON | PAR-01..09 (PAR-10 stream APIs excluded) | 83 | 1 | 1 |
| CSV | PAR-56..63 (PAR-64 safety applicability resolved as not applicable) | 22 | 3 | 0 |
| XML | PAR-20..28 (PAR-29 xml_node scope excluded) | 13 | 4 | 5 |
| YAML | PAR-38..47 | 14 | 3 | 5 |
| HTML | HTML-01..08 | 18 | 2 | 5 |
| **Total** |  | **150** | **13** | **16** |

These are atomic expanded totals replacing parent rows; do not add them on top of existing durable ledger totals. JSON's shorthand IDs JDL-56a–d and JDL-60a–aa still require explicit stable IDs, so the JSON total is a counted expansion proposal pending that row-level normalization. Two duplicate rows (XMLL-28 and HDL-18) are explicitly excluded above. XMLL-08 and the source-state provisional rows need contract/baseline resolution before converting them to missing.

## Incomplete scope

This completes the five requested class baselines: JSON and CSV from the prior pass, plus XML, YAML, and HTML here. Other format classes and non-lifecycle parser/writer families are outside scope. Documentation-only; no source/tests/builds were changed or run.



## Proposed checklist: missing-tests-atomic-game-network-baseline.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic Game and Networking/API Baseline Test Cases

Scope: only already-counted `MISSING` and `PROVISIONAL` rows in `Libft/Docs/missing_test_case_count.md` for Game, CardGame, Networking, and API, plus the six matching confirmed secondary additions (GAME-L11–L13, NET-17, API-14–15). This is a count/normalization artifact. No source, tests, or builds were changed or run.

## Counting rule

One proposed case below means one independently runnable `FT_TEST` registration for one behavior at one method/state/failure site. Separate methods and distinct lifecycle/failure sites are separate registrations. Assertions that jointly prove one transition or one rollback stay together. The original ledger IDs are retained as lineage; splitting them does not create new backlog outside the already-counted baseline. Status is inherited unless this audit can substantiate a correction from cited evidence. `PROVISIONAL` stays unresolved where the exact contract, target test-body search, or deterministic failure seam remains unverified.

## Summary

| Area | Atomic registrations | Status breakdown | Source lineage |
|---|---:|---|---|
| Game | 11 | 9 original gaps reconciled, 2 provisional | GAME-L05–08, GAME-O05, GAME-L11–13 |
| CardGame | 46 | 10 MISSING, 36 PROVISIONAL | CARDGAME-L04–14, L17, O06–08 |
| Networking | 15 | 8 MISSING, 7 PROVISIONAL | NET-01,02,04,08,10,15,16, NET-17 |
| API | 11 | 8 MISSING, 3 PROVISIONAL | API-01–04,06,13, API-14–15 |
| **Total** | **83** | **35 MISSING, 48 PROVISIONAL** | Existing baseline rows only |

## Game

| Atomic case | Status | Parent ID | Independently runnable behavior / expected assertion | Evidence and unresolved scope |
|---|---|---|---|---|
| GAME-L05a | IMPLEMENTED | GAME-L05 | Destroyed `game_inventory::get_capacity()` aborts (SIGABRT). | [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_get_capacity_destroyed`. |
| GAME-L06a | IMPLEMENTED | GAME-L06 | Destroyed const `game_inventory::get_items()` aborts. | [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_get_items_const_destroyed`. |
| GAME-L07a | IMPLEMENTED | GAME-L07 | Destroyed `game_inventory::add_item(item)` aborts before mutation. | [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_add_item_destroyed`. |
| GAME-L08a | IMPLEMENTED | GAME-L08 | Destroyed `game_inventory::resize(capacity)` aborts. | [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_resize_destroyed`. |
| GAME-O05a | PROVISIONAL | GAME-O05 | `restore_snapshot`: `items.size()==capacity` boundary, exact result/error and state/output behavior. | Specific inventory restore body/value pair not verified; inspect contract and test bodies before promotion. |
| GAME-O05b | PROVISIONAL | GAME-O05 | `restore_snapshot`: `items.size()==capacity+1` boundary, exact result/error and state/output behavior. | Same unresolved target body/contract audit. |
| GAME-L11a | RECONCILED | GAME-L11 | `game_world_delta` destroy and repeated destroy; both results/status and empty scalar queries. | [Superseded by the atomic rows](#game-world-delta-lifecycle-atomic-reconciliation). |
| GAME-L11b | RECONCILED | GAME-L11 | On destroyed history, `append`/`get_since` status; then reinitialize and verify history can be used. | [Superseded by the atomic rows](#game-world-delta-lifecycle-atomic-reconciliation). |
| GAME-L12a | RECONCILED | GAME-L12 | Destroyed interest set: `subscribe` returns `FT_ERR_NOT_INITIALISED`, size is zero; reinitialize and subscribe. | [Superseded by the atomic rows](#game-world-delta-lifecycle-atomic-reconciliation). |
| GAME-L13a | RECONCILED | GAME-L13 | Destroyed channel: `apply_request` returns `FT_ERR_NOT_INITIALISED`. | [Superseded by the atomic rows](#game-world-delta-lifecycle-atomic-reconciliation). |
| GAME-L13b | RECONCILED | GAME-L13 | Destroyed channel: `subscribe` returns `FT_ERR_NOT_INITIALISED`; reinitialize channel. | [Superseded by the atomic rows](#game-world-delta-lifecycle-atomic-reconciliation). |



## CardGame

| Atomic case | Status | Parent ID | Independently runnable behavior / expected assertion | Evidence and unresolved scope |
|---|---|---|---|---|
| CARDGAME-L04a | MISSING | CARDGAME-L04 | `card_game_engine::destroy()` on default object returns success and leaves uninitialized. | Source `card_game_core.cpp::destroy`; ledger search says no destroy-on-uninitialized assertion. |
| CARDGAME-L04b | MISSING | CARDGAME-L04 | Repeated destroy on default object returns success. | Same source/search; separate call behavior from initial default destroy. |
| CARDGAME-L05a | PROVISIONAL | CARDGAME-L05 | Destroyed engine `get_turn(...)` returns the contractually correct error and preserves outputs. | Ledger explicitly says confirm exact return before promotion; no destroyed-query test. |
| CARDGAME-L06a | PROVISIONAL | CARDGAME-L06 | Ordered zone destroy twice is idempotent success. | Zone direct tests lack destroy assertions; lifecycle exactness not body-verified. |
| CARDGAME-L06b | PROVISIONAL | CARDGAME-L06 | Ordered zone `clear()` after destroy returns `FT_ERR_NOT_INITIALISED`. | Implementation says this result; direct test missing. |
| CARDGAME-L07a | PROVISIONAL | CARDGAME-L07 | Choice ledger destroy twice is idempotent success. | No direct destroy test; confirm concrete init/teardown contract. |
| CARDGAME-L07b | PROVISIONAL | CARDGAME-L07 | `pending_count` after destroy reports documented empty/error result and no stale entries. | Exact query contract unresolved. |
| CARDGAME-L08a | PROVISIONAL | CARDGAME-L08 | Resource ledger destroy twice is idempotent success. | No direct ledger destroy test. |
| CARDGAME-L08b | PROVISIONAL | CARDGAME-L08 | Resource query after destroy reports documented invalid/empty result and no old units. | Exact query result unresolved. |
| CARDGAME-L08c | PROVISIONAL | CARDGAME-L08 | Resource mutation after destroy reports documented invalid-state result and does not recreate old units. | Distinct mutation path; exact method/result selection needs source-level confirmation. |
| CARDGAME-L09a | PROVISIONAL | CARDGAME-L09 | Allowance ledger destroy twice is idempotent success. | No direct lifecycle destroy test. |
| CARDGAME-L09b | PROVISIONAL | CARDGAME-L09 | Querying allowance after destroy does not expose prior allowance and returns documented result. | Exact post-destroy query contract unresolved. |
| CARDGAME-L09c | PROVISIONAL | CARDGAME-L09 | Consuming allowance after destroy does not reuse prior allowance and returns documented result. | Distinct mutating path; exact method/result unresolved. |
| CARDGAME-L10a | PROVISIONAL | CARDGAME-L10 | Zone store destroy twice is idempotent success. | No direct lifecycle destroy test. |
| CARDGAME-L10b | PROVISIONAL | CARDGAME-L10 | Zone lookup after destroy returns documented empty/invalid result. | Exact post-destroy result unresolved. |
| CARDGAME-L11a | PROVISIONAL | CARDGAME-L11 | Usage-limit ledger destroy twice is idempotent success. | No direct destroy assertions. |
| CARDGAME-L11b | PROVISIONAL | CARDGAME-L11 | Effect-usage query after destroy reports empty/invalid state and no stale usage. | Exact contract unresolved. |
| CARDGAME-L12a | MISSING | CARDGAME-L12 | Resolution stack destroy twice returns success. | API/test evidence cited; tests cover ordering/capacity but no destroy. |
| CARDGAME-L12b | MISSING | CARDGAME-L12 | Admission after destroy returns documented invalid-state result. | No lifecycle destroy assertion; exact error should be checked against implementation before authoring. |
| CARDGAME-L12c | MISSING | CARDGAME-L12 | Pop/read after destroy returns documented invalid-state result. | Separate operation from admission; exact method/result confirm against implementation. |
| CARDGAME-L13a | MISSING | CARDGAME-L13 | Replay destroy twice returns success. | Tests cover replay operations but no destroy lifecycle assertion. |
| CARDGAME-L13b | MISSING | CARDGAME-L13 | Replay read after destroy returns documented invalid-state result. | Exact method/result source check remains needed. |
| CARDGAME-L13c | MISSING | CARDGAME-L13 | Replay append after destroy returns documented invalid-state result. | Distinct mutator path. |
| CARDGAME-L14a | MISSING | CARDGAME-L14 | Collection engine destroy twice returns success. | Tests cover draws/overflow/slots but no destroy lifecycle assertion. |
| CARDGAME-L14b | MISSING | CARDGAME-L14 | Collection query after destroy returns documented empty/invalid result. | Query result should be verified from implementation. |
| CARDGAME-L17a | PROVISIONAL | CARDGAME-L17 | Host intent snapshot: direct destroy twice and moved-from method calls, asserting contract results. | Source exposes relevant methods; focused test bodies/contract not exhaustively audited. Keep lifecycle and moved-from operation check together only if same state path; otherwise split after source review. |
| CARDGAME-L17b | PROVISIONAL | CARDGAME-L17 | Operation buffer: direct destroy twice and moved-from method calls, asserting contract results. | Same unresolved focused test-body and contract audit. |
| CARDGAME-O06a | PROVISIONAL | CARDGAME-O06 | Effects limit exact cap accepted / cap+1 rejected. | Hard caps list in `card_game.hpp`; representative tests only, API-by-API audit required. |
| CARDGAME-O06b | PROVISIONAL | CARDGAME-O06 | Phases limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06c | PROVISIONAL | CARDGAME-O06 | Card types limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06d | PROVISIONAL | CARDGAME-O06 | Start overrides limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06e | PROVISIONAL | CARDGAME-O06 | Command records limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06f | PROVISIONAL | CARDGAME-O06 | Event records limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06g | PROVISIONAL | CARDGAME-O06 | Operation records limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O06h | PROVISIONAL | CARDGAME-O06 | Intent records limit exact cap accepted / cap+1 rejected. | Same. |
| CARDGAME-O07a | PROVISIONAL | CARDGAME-O07 | Inject allocation failure during command-record serialization; exact error and unchanged output. | Candidate entrypoint from `card_game.hpp`; failure injection and output contract not checked. |
| CARDGAME-O07b | PROVISIONAL | CARDGAME-O07 | Inject allocation failure during command-record deserialization; exact error and unchanged destination. | Same. |
| CARDGAME-O07c | PROVISIONAL | CARDGAME-O07 | Inject allocation failure during replay import; exact error and unchanged replay state. | Same. |
| CARDGAME-O07d | PROVISIONAL | CARDGAME-O07 | Inject allocation failure during deck-code output; exact error and output preservation. | `card_game_deck_code.hpp`; deterministic allocator path not verified. |
| CARDGAME-O08a | PROVISIONAL | CARDGAME-O08 | `restore_snapshot`: empty input exact error and unchanged destination. | Entry point named in source; existing corruption/truncation adjacent only. |
| CARDGAME-O08b | PROVISIONAL | CARDGAME-O08 | `restore_snapshot`: valid payload plus trailing bytes exact error and unchanged destination. | Same. |
| CARDGAME-O08c | PROVISIONAL | CARDGAME-O08 | `deserialize_command_records`: empty input exact error and unchanged destination. | Same contract/body verification needed. |
| CARDGAME-O08d | PROVISIONAL | CARDGAME-O08 | `deserialize_command_records`: valid payload plus trailing bytes exact error and unchanged destination. | Same. |
| CARDGAME-O08e | PROVISIONAL | CARDGAME-O08 | Replay import: empty input exact error and unchanged replay state. | Same. |
| CARDGAME-O08f | PROVISIONAL | CARDGAME-O08 | Replay import: valid payload plus trailing bytes exact error and unchanged replay state. | Same. |
| CARDGAME-O08g | PROVISIONAL | CARDGAME-O08 | Deck-code decode: empty input exact error and unchanged destination. | Same. |
| CARDGAME-O08h | PROVISIONAL | CARDGAME-O08 | Deck-code decode: valid payload plus trailing bytes exact error and unchanged destination. | Same. |

 The eight caps are individual API behaviors; each exact-cap and cap+1 pair should remain in a single registration because together they test that one cap boundary.

## Networking

| Atomic case | Status | Parent ID | Independently runnable behavior / expected assertion | Evidence and unresolved scope |
|---|---|---|---|---|
| NET-01a | MISSING | NET-01 | `ft_socket::initialize` called while already initialized returns documented invalid-state result; original descriptor remains usable. | Header/ledger evidence; no direct duplicate-init test. |
| NET-02a | MISSING | NET-02 | `ft_socket::destroy` twice is safe/idempotent and does not double-close descriptor. | Lifecycle contract and no direct test. |
| NET-04a | MISSING | NET-04 | `event_loop_run(nullptr)` returns `-1` and performs no wait. | Source mapping described in ledger; no direct test. |
| NET-04b | MISSING | NET-04 | `event_loop_run` with a non-null but uninitialized loop returns `-1` and performs no wait. | Distinct null vs invalid object site; no direct test. |
| NET-08a | MISSING | NET-08 | Transport destroy twice succeeds. | `message_transport.hpp`; no repeated-destroy test. |
| NET-08b | MISSING | NET-08 | After clean destroy, reinitialize transport and use the fresh empty transport. | Distinct destroy/reinitialize lifecycle path; no direct test. |
| NET-10a | MISSING | NET-10 | Close same peer twice after remote close; second succeeds and emits no duplicate terminal event. | Implementation returns success in CLOSED state; current test closes once. |
| NET-15a | PROVISIONAL | NET-15 | Selector backend registration failure after OS handle allocation cleans registration and handle. | Source `networking_select.cpp`; deterministic failure coverage and platform availability require audit. |
| NET-15b | PROVISIONAL | NET-15 | Epoll backend registration failure after OS handle allocation cleans registration and handle. | Source `networking_epoll.cpp`; deterministic failure coverage and platform availability require audit. |
| NET-15c | PROVISIONAL | NET-15 | Kqueue backend registration failure after OS handle allocation cleans registration and handle. | Source `networking_kqueue.cpp`; deterministic failure coverage and platform availability require audit. |
| NET-16a | PROVISIONAL | NET-16 | Interrupted native socket send returns the documented translated status and preserves/cleans the descriptor as promised. | Source `networking.cpp`, `networking_send_utils.cpp`; supported interruption behavior and deterministic seam require audit. |
| NET-16b | PROVISIONAL | NET-16 | Interrupted native socket receive returns the documented translated status and preserves/cleans the descriptor as promised. | Same source family; supported behavior and deterministic seam require audit. |
| NET-16c | PROVISIONAL | NET-16 | Concurrent close during native send/receive returns documented status and leaves descriptor ownership coherent. | Same source family; exact race contract and deterministic test seam require audit. |
| NET-17a | MISSING | NET-17 | `ft_http_server::initialize()` twice on initialized object aborts via lifecycle guard. | Secondary addition; `networking_http_server.cpp`; request tests lack duplicate-init assertion. |



## API

| Atomic case | Status | Parent ID | Independently runnable behavior / expected assertion | Evidence and unresolved scope |
|---|---|---|---|---|
| API-01a | MISSING | API-01 | TLS client initialize with invalid port rejects before opening transport; invalid-argument diagnostic. | `tls_client.hpp`; no matching validation test. |
| API-01b | MISSING | API-01 | TLS client initialize with invalid timeout rejects before opening transport; invalid-argument diagnostic. | Separate parameter failure site. |
| API-02a | MISSING | API-02 | `api_tls_client::request` before successful initialization returns not-initialized and causes no socket activity. | No direct test. |
| API-03a | MISSING | API-03 | `api_tls_client::destroy()` twice succeeds and leaves client invalid. | Source contract cited; no direct test. |
| API-04a | MISSING | API-04 | Move initialized TLS client into initialized destination transfers state transactionally and invalidates source. | No direct test; failure site below is separate. |
| API-04b | MISSING | API-04 | Inject move allocation/setup failure; source retains ownership and destination remains in required failure state. | Ledger says transactionality but no direct test; exact deterministic seam needs source confirmation. |
| API-06a | PROVISIONAL | API-06 | Second promise request while first is pending is rejected or serialized; exactly one callback/completion. | Duplicate-request contract and exact body not established. |
| API-13a | PROVISIONAL | API-13 | TLS read failure after successful handshake on reused pooled connection evicts stale socket and records failure. | Source sequence named; exact body not checked. |
| API-13b | PROVISIONAL | API-13 | Retry following reused-connection read failure follows policy exactly once and completes/fails without stale handle. | Distinct retry behavior; policy and sequence need verification. |
| API-14a | MISSING | API-14 | `api_streaming_handler::initialize()` twice aborts via lifecycle guard. | Secondary addition; source `api_streaming_handler.cpp`; existing test covers move/reuse only. |
| API-15a | MISSING | API-15 | `api_retry_policy::initialize()` twice aborts via lifecycle guard. | Secondary addition; source `api_retry_policy.cpp`; existing tests cover copy/move and mutex release, not duplicate init. |



## Corrected totals and open scope

The detailed tables enumerate **83 candidate registrations**: Game 11 (9 missing, 2 provisional), CardGame 46 (10 missing, 36 provisional), Networking 15 (8 missing, 7 provisional), API 11 (8 missing, 3 provisional). Of these, **35 are MISSING and 48 PROVISIONAL**. The six confirmed secondary rows contribute 8 registrations after behavior splitting: GAME-L11 (2), GAME-L12 (1), GAME-L13 (2), NET-17 (1), API-14 (1), API-15 (1). They are already included in the baseline and are not net-new deltas.

Unresolved before any PROVISIONAL row can be promoted or implemented:

- Inspect CardGame post-destroy method contracts to settle exact return values and distinguish query from mutation methods.
- Review operation-buffer and host-intent-snapshot focused bodies and source state guards.
- Compare each CardGame hard-cap API to implementation and existing assertions; the provisional eight cap families may split further if a family maps to more than one public method.
- Verify deterministic allocation-failure injection for serialization/import/deck-code paths and output rollback contracts.
- Verify empty/trailing-byte semantics independently for each named decoder before retaining all eight candidate cases.
- Enumerate native networking selector-registration and send/receive race branches, and confirm the supported platform matrix. NET-15/16 cases remain provisional because branch-specific platform coverage and deterministic race/failure seams have not been verified.
- Verify API TLS invalid-argument checks, move failure seam/rollback contract, pending-promise duplicate request semantics, and exact pooled TLS retry policy against source and test bodies.
- The inherited ledger itself is a lower bound and says substantive class-by-class lifecycle review is incomplete; this artifact makes no completeness claim beyond its stated baseline scope.








## Proposed checklist: missing-tests-atomic-io-codecs.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic missing-test ledger: I/O and codecs

This retained appendix is the earlier grouped proposal snapshot. For the current Encoding status and count, use the canonical [Encoding audit](missing_test_cases/encoding.md) and the accepted module rollup above; the focused audit supersedes its older ENO-O06/O07/O08 rows.

## Scope and counting rule

This is the atomic expansion of the durable grouped baseline in `Libft/Docs/missing_test_case_count.md`, limited to File, Filesystem, ReadLine, URI, Time, Config, Compression, Crypto, Encryption, BMP, Encoding, and Printf. Each row below names one independently runnable `FT_TEST` behavior. Assertions that jointly prove one outcome remain in that test; distinct methods, lifecycle branches, failure sites, or retry outcomes are separate tests. IDs in the Lineage column preserve the source row and duplicate history. The `filesystem_atomic_write` rename-failure behavior is marked `COVERED` based on a direct inspection of the existing cross-wrapper `FT_TEST`; no other case was promoted. `MISSING` and `PROVISIONAL` retain their source meanings.

The requested baseline expands from **53 grouped rows (29 MISSING, 24 PROVISIONAL)** to **94 atomic ledger rows (54 MISSING, 39 PROVISIONAL, and 1 covered existing behavior)**. Of those, 93 remain open (54 MISSING and 39 PROVISIONAL). This is a count of planned registrations, not source registrations or runtime executions. Provisional cases remain outside the confirmed missing count until the named scope/evidence question is resolved.

## Atomic cases

| # | Module | Status | Independently runnable `FT_TEST` behavior | Lineage and evidence boundary |
|---:|---|---|---|---|
| 1 | File | MISSING | `ft_file_copy_to` source read fails after destination creation; assert exact I/O error, both streams closed, and documented partial destination state. | FS-L-02; baseline distinguishes this from the already inspected uninitialized-handle/null-destination and success bodies. |
| 2 | File | MISSING | `ft_file_copy_with_buffer` source read fails mid-copy; assert exact error and no success result. | FS-O-04; mapped to FCP-05/06 in the live intake. |
| 3 | File | MISSING | `ft_file_copy_with_buffer` destination write fails/short-writes mid-copy; assert exact error and no success result. | FS-O-04; mapped to FCP-07–10 in the live intake. |
| 4 | File | PROVISIONAL | `file_read_all` output allocation fails; assert no-memory status and caller buffer unchanged. | FS-O-05; focused CMA-path and cross-prefix body audit unresolved. |
| 5 | Filesystem | MISSING | `filesystem_atomic_write` fails at write after temp creation; old target remains unchanged and temporary file is removed. | FS-L-07; write site. |
| 6 | Filesystem | PROVISIONAL | `file_replace_stream` descriptor close failure after successful write returns the close error and does not commit the temporary file. | FS-L-07; inspected `file_security.cpp`: `cmp_close` failure is propagated before replace. No deterministic file-close failure hook/body is present, so reproducible test seam remains unresolved. Durable sync is not the path for `filesystem_atomic_write` (`FT_FALSE`); `file_replace_safe` has covered file-sync and directory-sync failures in `test_file_replace_safe.cpp`. |
| 7 | Filesystem | COVERED | `filesystem_atomic_write` rename/commit failure preserves the old target and reports failure. | FS-L-07; `test_file_write_all_atomic_preserves_target_when_rename_cannot_be_atomic` calls both `file_write_all_atomic` and `filesystem_atomic_write`, asserts both fail, then verifies old contents remain. Both wrappers use the same `file_replace_stream` rename branch; count once as existing shared-branch evidence, not as two independent missing tests. |
| 8 | Filesystem | MISSING | `filesystem_safe_join_path` result `ft_string` allocation fails; assert null result, exact error, and no partial object leak. | FS-O-08; no allocator failure body found in baseline review. |
| 9 | Filesystem | PROVISIONAL | `filesystem_canonical_path` OS canonicalization fails for missing/inaccessible path; assert null and exact error. | FS-O-09; audit of `test_filesystem_canonical_path.cpp` remains outstanding. |
| 10 | ReadLine | MISSING | `rl_history_load` read fails after load begins; assert prior history preserved and a later load succeeds. | FS-L-10; read failure branch. |
| 11 | ReadLine | MISSING | `rl_history_load` parse fails after partial input; assert prior history preserved/backend reset and a later load succeeds. | FS-L-10; parse failure branch. |
| 12 | ReadLine | MISSING | `rl_history_load` allocation fails during load; assert prior history preserved/backend reset and retry succeeds. | FS-L-10; allocation failure branch. |
| 13 | ReadLine | PROVISIONAL | `rl_readline` EOF after raw mode activation restores terminal settings and releases session state. | FS-L-11; inspect existing session/raw-mode failure injection before treating as a gap. |
| 14 | ReadLine | PROVISIONAL | `rl_readline` input read error after raw mode activation restores terminal settings and releases session state. | FS-L-11; distinct error site; same unresolved existing-body audit. |
| 15 | ReadLine | MISSING | History save receives a hard zero-byte write failure; assert exact error and valid old file contents. | FS-O-13; short-write retry is already covered per baseline. |
| 16 | ReadLine | MISSING | History save receives a system write error after partial output; assert exact error and valid old file contents. | FS-O-13; hard error after progress, distinct from zero-byte failure. |
| 17 | ReadLine | PROVISIONAL | Keybinding table allocation failure preserves the prior callback registration and returns no-memory. | FS-O-14; allocator-failure body not inspected. |
| 18 | URI | MISSING | `uri_parse` allocation fails at the first component allocation; no-memory status, cleared/destroyable result, retry succeeds. | FS-L-13; first allocation depth. |
| 19 | URI | PROVISIONAL | `uri_parse` fails at one later component allocation after earlier fields were acquired; cleanup and retry succeed. | FS-L-13; exact injectable allocation sites are not enumerated, so this aggregate is unresolved and excluded from confirmed missing total until split per independently runnable failure site. |
| 20 | URI | MISSING | `uri_percent_decode_component` rejects a bare/truncated `%` escape without changing output size. | FS-O-17; malformed escape form 1. |
| 21 | URI | MISSING | `uri_percent_decode_component` rejects a `%` followed by one hex digit without changing output size. | FS-O-17; malformed escape form 2. |
| 22 | URI | MISSING | `uri_percent_decode_component` documents and asserts `%00` decoded-byte behavior. | FS-O-17; valid embedded-NUL behavior. |
| 23 | URI | PROVISIONAL | `uri_normalize` output allocation failure returns null with exact URI error. | FS-O-18; normalization-specific failure injection not verified. |
| 24 | Time | MISSING | timer thread-safety mutex allocation fails; exact error, usable object remains non-thread-safe, retry succeeds. | FS-L-16; timer target. |
| 25 | Time | MISSING | FPS thread-safety mutex allocation fails; exact error, usable object remains non-thread-safe, retry succeeds. | FS-L-16; FPS target. |
| 26 | Time | MISSING | `time_format_rfc3339` result allocation fails; assert null and implementation-documented error channel. | FS-O-22; exact error channel requires implementation confirmation. |
| 27 | Time | MISSING | `time_format_duration` result allocation fails; assert null and implementation-documented error channel. | FS-O-22; distinct formatter allocation site. |
| 28 | Time | PROVISIONAL | Trace output write failure returns false and clears session state; later valid session succeeds. | FS-O-23; inspect existing invalid-path/write-failure assertions. |
| 29 | Time | PROVISIONAL | Trace output close failure returns false and clears session state; later valid session succeeds. | FS-O-23; close failure site; existing body audit unresolved. |
| 30 | Config | MISSING | `config_parse` allocation fails while creating first entry; returns null, cleans partial state, retry succeeds. | FS-L-18; first-entry allocation site. |
| 31 | Config | MISSING | `config_parse` allocation fails after a prior entry/string exists; returns null, frees prior fields/mutexes, retry succeeds. | FS-L-18; nested/late rollback site. |
| 32 | Config | PROVISIONAL | `config_entry_prepare_thread_safety` mutex allocation failure returns exact status and leaves teardown safe/retryable. | FS-L-19; mutex injection hooks and full existing body need audit. |
| 33 | Config | MISSING | `config_write_file` write fails after opening destination; exact error and prior-file preservation if contract is atomic. | FS-O-27; live intake CFP-W20/21. |
| 34 | Config | MISSING | `config_write_file` flush fails after write; exact error and prior-file preservation if contract is atomic. | FS-O-27; live intake CFG-O-01 and CFP-W16. |
| 35 | Config | MISSING | `config_write_file` close fails after write; exact error and documented file state. | FS-O-27; live intake CFP-W22/23. |
| 36 | Config | PROVISIONAL | `config_load_file` read fails after one valid entry; no partial config escapes and exact status is reported. | FS-O-28; read-error injection and helper/cross-prefix hooks need audit. |
| 37 | Compression | MISSING | `t_compress_stream_options` exact initialized-state transitions and one representative use-after-destroy accessor guard. | CMP-L03; replaced by CSO-G01–03 U/D plus exact state transitions in the option review. |
| 38 | Compression | PROVISIONAL | `t_compress_stream_options` repeated destroy is idempotent and initialize-after-destroy resets defaults. | CMP-L-04; lifecycle contract confirmation required. |
| 39 | Compression | MISSING | Deflate stream native initialization failure is followed by a successful compression after hook reset. | CMP-O-05; deflate init site. |
| 40 | Compression | MISSING | Deflate read failure is followed by a successful compression after hook reset. | CMP-O-05; read site. |
| 41 | Compression | MISSING | Deflate processing failure is followed by a successful compression after hook reset. | CMP-O-05; process site. |
| 42 | Compression | MISSING | Deflate buffer exhaustion is followed by a successful compression after hook reset. | CMP-O-05; separate from output write failure. |
| 43 | Compression | MISSING | Deflate output write failure is followed by a successful compression after hook reset. | CMP-O-05; existing failure site. |
| 43 | Compression | MISSING | Inflate stream native initialization failure is followed by a successful decompression after hook reset. | CMP-O-06; init site. |
| 44 | Compression | MISSING | Inflate initialization failure is followed by successful decompression after hook reset. | CMP-O-06; existing `test_ft_decompress_stream_reports_inflate_init_failure` site. |
| 45 | Compression | MISSING | Inflate read failure is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_read_failure` site. |
| 46 | Compression | MISSING | Inflate processing failure is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_inflate_failure` site. |
| 47 | Compression | MISSING | Inflate buffer exhaustion is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_buffer_exhaustion` site. |
| 48 | Compression | MISSING | Inflate stream error is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_stream_errors` site. |
| 49 | Compression | MISSING | Inflate output write failure is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_write_failure` site. |
| 50 | Compression | MISSING | Truncated inflate input is followed by successful decompression after hook reset. | CMP-O-06; existing `...reports_truncated_input` site. |
| 51 | Compression | PROVISIONAL | Memory deflate vector allocation failure at each reachable reserve/resize site preserves destination and allows retry. | CMP-O-07; rollback guarantee and sites unresolved. |
| 52 | Compression | PROVISIONAL | Memory inflate vector allocation failure at each reachable reserve/resize site preserves destination and allows retry. | CMP-O-07; distinct direction, same unresolved guarantee/site inventory. |
| 53 | Compression | PROVISIONAL | Memory codec string allocation failure at each reachable reserve/resize site preserves destination and allows retry. | CMP-O-07; string route has separate destination behavior. |
| 54 | Crypto | PROVISIONAL | `crypto_sha256` exact private lifecycle state is 0 on construction, 2 after initialize, 1 after destroy. | CRY-L05; no direct field accessor found; establish supported seam or omit exact-private-state assertion. |
| 55 | Crypto | MISSING | `crypto_sha256` initialize after destroy, then finalize a known digest successfully. | CRY-L06; original lifecycle body ends after destroy. |
| 56 | Crypto | MISSING | Move initialized SHA-256 context; destination finalizes the pending digest and source is destroyed/reusable. | CRY-L07; no matching context move assertion found. |
| 57 | Crypto | MISSING | `crypto_derive_session_keys` rejects an invalid role enum and clears all four outputs. | CRY-O04; exact guard and zeroed-output behavior are verified in the durable Crypto ledger. |
| 58 | Crypto | PROVISIONAL | `crypto_derive_session_keys` rejects each remaining individual input/output alias without modifying outputs. | CRY-O05; enumerate uncovered alias matrix after inspecting existing overlap tests; baseline already covers some overlap cases. |
| 59 | Encryption | MISSING | AEAD context exact lifecycle state 0→2→1 and repeated destroy behavior. | ENC-L03; baseline found no direct exact-state assertion. |
| 60 | Encryption | MISSING | Move initialized AEAD context; destination continues/finalizes, source is destroyed and can reinitialize. | ENC-L04; unrelated `api_tls_client` move tests do not count. |
| 61 | Encryption | PROVISIONAL | AEAD context copy initialization path, including state/result behavior. | ENC-L05; inspect full test source and OpenSSL guards for direct context coverage. |
| 62 | Encryption | PROVISIONAL | AEAD context rvalue initialization and destroy/reset idempotence. | ENC-L05; split from copy path; full source/build-guard audit unresolved. |
| 63 | Encryption | PROVISIONAL | AEAD provider failure during `update` after partial output; assert output/result contract and reset retry. | ENC-O04; precise hook reachability unresolved. |
| 64 | Encryption | PROVISIONAL | AEAD provider failure during `finalize` or `set_tag`; assert output/result contract and reset retry. | ENC-O04; separately injectable failure points should split further once seam is confirmed. |
| 65 | Encryption | PROVISIONAL | RSA key-generation native failure returns documented errno and leaves outputs null/unchanged. | ENC-O05; native failure seam not established. |
| 66 | Encryption | PROVISIONAL | RSA key-generation allocation failure returns documented errno and leaves outputs null/unchanged. | ENC-O05; allocation route distinct, deterministic seam not established. |
| 67 | BMP | MISSING | `bmp_image` exact lifecycle state is 0 fresh, 2 initialized, 1 destroyed. | BMP-L04; existing tests assert predicate only, per baseline evidence. |
| 68 | BMP | MISSING | Move initialized `bmp_image`; assert exact source/destination states and source reuse. | BMP-L05; existing move body checks predicate/pixels only per baseline. |
| 69 | BMP | PROVISIONAL | Failed reinitialize on initialized image has documented old-pixels-or-cleared result. | BMP-L06; behavior contract unresolved. |
| 70 | BMP | MISSING | `initialize_rgb` allocation failure replacing populated image preserves dimensions/pixels and permits retry. | BMP-O06; no allocation-failure FT_TEST found. |
| 71 | BMP | MISSING | `resize_nearest` allocation failure preserves original dimensions/pixels and permits retry. | BMP-O06; distinct operation/failure site. |
| 72 | BMP | PROVISIONAL | `crop` allocation failure preserves source image and reports documented result. | BMP-O07; allocator/file hooks not identified. |
| 73 | BMP | PROVISIONAL | BMP file save open failure reports error and leaves image/output contract intact. | BMP-O07; file failure seam/contract unresolved. |
| 74 | BMP | PROVISIONAL | BMP file save write failure reports error and leaves image/output contract intact. | BMP-O07; distinct write site; atomicity contract unresolved. |
| 75 | BMP | PROVISIONAL | DIB pixel-offset arithmetic overflow is rejected before allocation/partial image. | BMP-O08; exact remaining parser guard permutations need inspection. |
| 76 | BMP | PROVISIONAL | Padded row-stride arithmetic overflow/truncation is rejected before allocation/partial image. | BMP-O08; distinct arithmetic path; exact existing fixture coverage unresolved. |
| 77 | Encoding | MISSING | UTF-8 next-codepoint rejects malformed lead byte without advancing index or changing output codepoint. | ENO-O06; malformed-lead cursor/output atomicity. |
| 78 | Encoding | MISSING | UTF-8 next-codepoint rejects truncated continuation without advancing index or changing output codepoint. | ENO-O06; truncated-sequence cursor/output atomicity. |
| 79 | Encoding | MISSING | Returned-buffer Base32 encoder allocation failure returns null and deterministic output size/error. | ENO-O07; encoder site. |
| 80 | Encoding | MISSING | Returned-buffer Base32 decoder allocation failure returns null and deterministic output size/error. | ENO-O07; decoder site. |
| 81 | Encoding | MISSING | Returned-buffer hex encoder allocation failure returns null and deterministic output size/error. | ENO-O07; encoder site. |
| 82 | Encoding | MISSING | Returned-buffer hex decoder allocation failure returns null and deterministic output size/error. | ENO-O07; decoder site. |
| 83 | Encoding | MISSING | Returned-buffer percent encoder allocation failure returns null and deterministic output size/error. | ENO-O07; encoder site. |
| 84 | Encoding | MISSING | Returned-buffer percent decoder allocation failure returns null and deterministic output size/error. | ENO-O07; decoder site. |
| 85 | Encoding | PROVISIONAL | Public Base64url/hex `*_into` exact-fit and one-short capacities preserve destination/size on failure. | ENO-O08; existing Base64url/hex targeted cases reported, exact body matrix not inspected. |
| 86 | Encoding | PROVISIONAL | Public remaining `*_into` variants exact-fit and one-short capacities preserve destination/size on failure. | ENO-O08; determine public API inventory first; internal variants excluded. |
| 87 | Encoding | PROVISIONAL | Public `*_into` empty-input and size-overflow edges preserve destination/size on failure. | ENO-O08; overflow applicability and public variant list unresolved. |
| 88 | Printf | PROVISIONAL | `pf_enable_thread_safety` mutex allocation failure returns error; retry and formatting succeed. | PRT-L03; deterministic mutex-allocation seam unconfirmed. |
| 89 | Printf | MISSING | Descriptor write fails after a prior emitted span but before `%n`; assert partial count policy and `%n` remains untouched. | PRT-O07; baseline says existing failure only covers failure before `%n`. |
| 90 | Printf | PROVISIONAL | Custom formatter emits output, then late engine allocation fails; assert termination and `%n` count contract. | PRT-O08; overlap with stress/allocation tests not checked. |
| 91 | Printf | PROVISIONAL | Dynamic negative width via `*` follows documented behavior. | PRT-O09; avoid assuming libc compatibility without contract. |
| 92 | Printf | PROVISIONAL | Dynamic negative precision via `*` follows documented behavior. | PRT-O09; separate formatting behavior. |
| 93 | Printf | PROVISIONAL | Dynamic width/precision integer saturation follows documented bounds. | PRT-O09; exact parser boundary still needs inspection. |

## Count notes and unresolved scope

The table has **94 rows**: **54 MISSING**, **39 PROVISIONAL**, and **1 COVERED** existing behavior. Excluding the covered case, the open count is **93** (54 MISSING and 39 PROVISIONAL). No cases are drafted.

Some former grouped rows still have a bounded sweep case where a single deterministic FT_TEST can assert several failure injections; if the test hook exposes each as a separately selectable failure point, split those sweep cases into one registration per site. In particular, unresolved expansion points are URI later-component allocations (FS-L-13), each memory codec allocation site (CMP-O-07), remaining session-key alias pairs (CRY-O05), AEAD finalize versus set-tag/provider sites (ENC-O04), and parser overflow permutations (BMP-O08). URI ID 19 remains PROVISIONAL specifically because its later component-allocation sites have not been enumerated into individual test rows. These are explicit count uncertainties, not hidden coverage claims.

One status changed from the source snapshot: FS-L-07 rename failure moved to COVERED after inspecting `test_file_write_all_atomic_preserves_target_when_rename_cannot_be_atomic`, which directly invokes both public wrappers, asserts each reports failure, and verifies the old target remains unchanged. This exercises the shared `file_replace_stream` rename branch once, not as separate underlying File and Filesystem branches. Row 6 is PROVISIONAL: the implementation propagates descriptor-close errors before replace, but no deterministic file-close failure hook/body was found. The flush scenario was removed because `filesystem_atomic_write` passes `FT_FALSE`; durable file and directory sync failures belong to `file_replace_safe` and are already covered by `test_file_replace_safe_reports_file_sync_failure_before_replace` and `test_file_replace_safe_reports_directory_sync_failure_after_replace`. Remaining provisional rows are IDs 4, 6, 9, 13–14, 17, 19, 23, 28–29, 32, 36, 38, 51–54, 57–58, 61–66, 69, 72–76, 85–88, and 90–93. They remain provisional because the named bodies, seams, or contracts need follow-up. The File/System_utils `ft_file_copy_to` lineage is kept only under File FS-L-02; the known File-watch duplicate FS-L-04/COMP-C02 is outside this scope and remains canonically assigned to Compatebility.



## Proposed checklist: missing-tests-atomic-math-services.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic missing test ledger: Math and services

Scope: Math, Geometry, RNG, CLI, Application, Analytics, Logger, Observability, Sink, and Storage. This is a count-only normalization of durable MISSING/PROVISIONAL rows. Each row below is intended to map to one independently runnable `FT_TEST`; assertions that establish one outcome remain grouped. No source, test, or build files were changed, and no builds/tests were run.

## Counting rule and evidence status

A test case is one method/state/input/failure-site behavior with an observable contract. Split combined rows when they name multiple methods, lifecycle states, endpoints, or failure sites. Expand “for each class/type” once per concrete type. Preserve original IDs as lineage. Repeated concepts with separate lineage remain separate and are explicitly marked as overlaps; do not silently deduplicate them.

`MISSING` means cited test bodies/search evidence did not establish the assertion. `PROVISIONAL` means candidate behavior lacks contract, source-path, cap, deterministic failure seam, or complete body audit. `COVERED` is excluded. `DRAFTED` is not counted as either missing or provisional: endpoint behaviors in the prior Math ledger were explicitly unverified and remain unresolved until body review. Counts are scenario/test-case counts, not source FT_TEST inventory.

## Normalized baseline

### Math — 31 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| MATH-01a | COVERED (superseded by accepted Math owner audit) | `ft_dual_number::destroy()` a second time after initialized destroy succeeds. | `math_owners.md` confirms the existing lifecycle body asserts the second return; post-second state is tracked separately as MATH-DL-22 strengthen-existing. |
| MATH-02a | PROVISIONAL | Initialized `ft_dual_number::move(self)` succeeds and preserves value and derivative. | MATH-02; no self-move assertion located. |
| MATH-03a | COVERED (superseded by accepted Math owner audit) | `ft_cubic_spline::destroy()` a second time succeeds. | `math_owners.md` confirms the existing lifecycle body asserts the second return; post-second state is tracked separately as MATH-CS-21 strengthen-existing. |
| MATH-04a | PROVISIONAL | Populated `ft_cubic_spline::move(self)` succeeds and leaves coefficient storage usable. | MATH-04; no self-move assertion located. |
| MATH-05a | PROVISIONAL | `vector2::destroy()` twice succeeds. | MATH-05; linear algebra per-class lifecycle tests, repeat-destroy audit open. |
| MATH-05b | PROVISIONAL | `vector3::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-05c | PROVISIONAL | `vector4::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-05d | PROVISIONAL | `matrix2::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-05e | PROVISIONAL | `matrix3::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-05f | PROVISIONAL | `matrix4::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-05g | PROVISIONAL | `quaternion::destroy()` twice succeeds. | MATH-05; same evidence. |
| MATH-06a | PROVISIONAL | `vector2::move(self)` in destroyed state has documented result and unchanged state. | MATH-06; destroyed self-move not established. |
| MATH-06b | PROVISIONAL | `vector2::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06; uninitialized self-move not established. |
| MATH-06c | PROVISIONAL | `vector3::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06d | PROVISIONAL | `vector3::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-06e | PROVISIONAL | `vector4::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06f | PROVISIONAL | `vector4::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-06g | PROVISIONAL | `matrix2::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06h | PROVISIONAL | `matrix2::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-06i | PROVISIONAL | `matrix3::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06j | PROVISIONAL | `matrix3::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-06k | PROVISIONAL | `matrix4::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06l | PROVISIONAL | `matrix4::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-06m | PROVISIONAL | `quaternion::move(self)` in destroyed state has documented result and unchanged state. | MATH-06. |
| MATH-06n | PROVISIONAL | `quaternion::move(self)` in uninitialized state has documented result and unchanged state. | MATH-06. |
| MATH-10a | PROVISIONAL | Quadratic solve with `a=0,b=0` returns its specified invalid/no-solution status. | MATH-10; `test_math_polynomial.cpp` exists, exact result not verified. |
| MATH-10b | PROVISIONAL | Same degenerate quadratic call leaves output parameters untouched. | MATH-10; output preservation unverified, distinct observable behavior. |
| MATH-11a | PROVISIONAL | Spline build with duplicate adjacent x values returns documented error/null. | MATH-11; duplicate-x behavior unconfirmed. |
| MATH-11b | PROVISIONAL | Duplicate-x spline failure does not leak or return partially built spline. | MATH-11; failure cleanup not confirmed. |
| MATH-12a | PROVISIONAL | `math_autodiff_gradient` on an empty point vector returns documented result. | MATH-12; no empty-gradient boundary case verified. |
| MATH-12b | PROVISIONAL | Empty-point gradient output has documented length/content. | MATH-12; distinct output behavior, unverified. |

**Math count: 31** (2 MISSING, 29 PROVISIONAL). The six extra rows split status/output, return/cleanup, and result/gradient-output assertions into separate cases.

### Geometry — 15 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| GEOM-01a | MISSING | `aabb::destroy()` twice succeeds and reinitialization works. | GEOM-01; test has one destroy/recovery, no repeat assertion. |
| GEOM-02a | MISSING | `circle::destroy()` twice succeeds and reinitialization works. | GEOM-02; repeat destroy not located. |
| GEOM-03a | MISSING | `sphere::destroy()` twice succeeds and reinitialization works. | GEOM-03; repeat destroy not located. |
| GEOM-04a | PROVISIONAL | Initialized `aabb::move(self)` preserves all bounds and succeeds. | GEOM-04; no self-move assertion located. |
| GEOM-05a | PROVISIONAL | Initialized `circle::move(self)` preserves center/radius and succeeds. | GEOM-05; existing move-under-load assertion needs body audit. |
| GEOM-06a | PROVISIONAL | Initialized `sphere::move(self)` preserves center/radius and succeeds. | GEOM-06; existing move-under-load assertion needs body audit. |
| GEOM-08a | MISSING | Parallel ray/plane query returns false. | GEOM-08; no parallel-ray case named in 3D suite. |
| GEOM-08b | MISSING | Parallel ray/plane query leaves distance output unchanged. | GEOM-08; distinct output guarantee. |
| GEOM-09a | MISSING | Degenerate triangle ray query returns false. | GEOM-09; degeneracy not asserted. |
| GEOM-09b | MISSING | Degenerate triangle query does not publish hit output. | GEOM-09; distinct output behavior. |
| GEOM-10a | PROVISIONAL | Zero-direction ray/AABB query from outside returns specified result. | GEOM-10; exact edge behavior unverified. |
| GEOM-10b | PROVISIONAL | Zero-direction ray/AABB query from inside returns specified result. | GEOM-10. |
| GEOM-13a | PROVISIONAL | Ray/box exact tangency follows documented inclusion rule. | GEOM-13; boundary convention incomplete. |
| GEOM-13b | PROVISIONAL | Sphere/box exact tangency follows documented inclusion rule. | GEOM-13. |
| GEOM-13c | PROVISIONAL | Frustum/box exact tangency follows documented inclusion rule. | GEOM-13. |

**Geometry count: 15** (7 MISSING, 8 PROVISIONAL). The earlier row subtotal of 10 overlooked split assertions; this atomic count supersedes it.

### RNG — 13 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| RNG-01a | MISSING | `rng_stream::destroy()` repeated after initialization succeeds and stays destroyed. | RNG-01, replaced in the live intake by RGS-L03. |
| RNG-02a | PROVISIONAL | `rng_stream::move(self)` succeeds and preserves next seeded sample sequence. | RNG-02; self-move not named. |
| RNG-03a | PROVISIONAL | Copy initialization from destroyed `rng_stream` follows documented status/state. | RNG-03; destroyed-source propagation not found. |
| RNG-03b | PROVISIONAL | Move initialization from destroyed `rng_stream` follows documented status/state. | RNG-03; distinct overload. |
| RNG-04a | PROVISIONAL | Reinitialize stream after destroy succeeds. | RNG-04; post-destroy initialize not located. |
| RNG-04b | PROVISIONAL | Reseed/sample after destroy-reinitialize is deterministic. | RNG-04; distinct stream output assertion. |
| RNG-05a | PROVISIONAL | Binomial `p=0` always yields zero. | RNG-05; endpoint not verified. |
| RNG-05b | PROVISIONAL | Binomial `p=1` always yields `n`. | RNG-05. |
| RNG-06a | PROVISIONAL | Geometric `p=1` returns the documented first-success value. | RNG-06; convention unverified. |
| RNG-07a | PROVISIONAL | `rng_secure_bytes(nullptr,0)` succeeds. | RNG-07; zero-length/null pair unverified. |
| RNG-07b | PROVISIONAL | `rng_secure_bytes(nullptr,positive)` returns invalid argument. | RNG-07. |
| RNG-08a | PROVISIONAL | Integer vector request with null output and zero count has documented result. | RNG-08. |
| RNG-08b | PROVISIONAL | Integer vector request with null output and positive count has documented result without write/crash. | RNG-08. |

**RNG count: 13** (1 MISSING, 12 PROVISIONAL). Earlier row subtotal 9 is superseded by split endpoints/overloads.

### CLI — 17 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| CLI-01a | PROVISIONAL | Valid option then invalid token has documented partial-parse state. | CLI-01; transaction behavior unverified. |
| CLI-02a | PROVISIONAL | Valid option then missing value has documented command/positional state. | CLI-02; partial state unverified. |
| CLI-03a | PROVISIONAL | Valid config entry then malformed entry has documented partial-merge behavior. | CLI-03; rollback/partial apply unverified. |
| CLI-04a | PROVISIONAL | Help buffer size 0 returns documented required-size/error result safely. | CLI-04; exact size ladder unverified. |
| CLI-04b | PROVISIONAL | Help buffer size 1 returns documented result safely. | CLI-04. |
| CLI-04c | PROVISIONAL | Exact-fit help buffer returns documented success/size. | CLI-04. |
| CLI-05a | PROVISIONAL | Completion buffer size 0 returns documented required-size/error result safely. | CLI-05; exact size ladder incomplete. |
| CLI-05b | PROVISIONAL | Completion buffer size 1 returns documented result safely. | CLI-05. |
| CLI-05c | PROVISIONAL | Exact-fit completion buffer returns documented success/size. | CLI-05. |
| CLI-06a | MISSING | `cli_get_double("nan")` follows documented acceptance/result. | CLI-06; exact special value not found. |
| CLI-06b | MISSING | `cli_get_double("inf")` follows documented acceptance/result. | CLI-06. |
| CLI-06c | MISSING | `cli_get_double("-inf")` follows documented acceptance/result. | CLI-06. |
| CLI-06d | MISSING | Double underflow follows documented result. | CLI-06. |
| CLI-06e | MISSING | Double overflow follows documented result. | CLI-06. |
| CLI-07a | MISSING | `--` terminator causes following option-looking token to be captured literally as positional. | CLI-07; no terminator test surfaced. |
| CLI-08a | PROVISIONAL | Positional count exactly at capacity succeeds with exact count. | CLI-08; capacity edge unverified. |
| CLI-08b | PROVISIONAL | One positional beyond capacity returns documented failure and preserves count. | CLI-08. |

**CLI count: 17** (6 MISSING, 11 PROVISIONAL). Earlier row subtotal 8 is superseded by expansion.

### Application — 8 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| APP-L5a | MISSING | Destroy fresh settings object returns success and remains uninitialized. | APP-L5; no direct fresh destroy assertion. |
| APP-L6a | MISSING | Destroy settings object twice is idempotent and keeps empty state. | APP-L6; contract qualifier retained. |
| APP-L7a | PROVISIONAL | Destroy settings then initialize new settings succeeds. | APP-L7/SVC-01; reinitialization guarantee needs confirmation. |
| APP-L7b | PROVISIONAL | Reinitialized settings expose only new configuration. | APP-L7/SVC-01; distinct stale-state assertion. |
| APP-L8a | PROVISIONAL | Repeated auth-service destroy is safe. | APP-L8/SVC-02; exact contract unconfirmed. |
| APP-L8b | PROVISIONAL | Auth service reinitialization authenticates only using new configuration. | APP-L8/SVC-02. |
| APP-O3a | PROVISIONAL | Empty database settings path follows documented acceptance/error behavior. | APP-O3/SVC-03; accepted path unclear. |
| APP-O3b | PROVISIONAL | Capacity-adjacent database settings path follows implementation cap/rollback behavior. | APP-O3/SVC-03; cap not demonstrated. |

**Application count: 8** (2 MISSING, 6 PROVISIONAL). The prior 5 unresolved rows are now split where one row asserted separate state/results.

### Analytics — 9 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| AN-L5a | MISSING | Analytics session destroy twice leaves stable destroyed state. | AN-L5; no repeated-destroy assertion. |
| AN-L6a | MISSING | Successfully destroyed session can be initialized again. | AN-L6; distinct from failed-init retry. |
| AN-L6b | MISSING | Reinitialized session has clean regions/queue and can publish/flush. | AN-L6; no stale-state outcome verified. |
| AN-L7a | PROVISIONAL | Repeated runtime shutdown in stopped state follows documented result. | AN-L7/SVC-05; repeatability uncertain. |
| AN-L7b | PROVISIONAL | Region registration after shutdown follows documented result/state. | AN-L7/SVC-05. |
| AN-O1a | PROVISIONAL | Region/config capacity exactly at implemented cap follows documented success. | AN-O1/SVC-06; cap and current assertions need source audit. |
| AN-O1b | PROVISIONAL | Region/config capacity one above cap follows documented error/rollback. | AN-O1/SVC-06. |
| AN-O2a | PROVISIONAL | Native exporter write failure reports error and supports recovery. | AN-O2/SVC-07; deterministic seam absent. |
| AN-O2b | PROVISIONAL | Native exporter flush failure reports error and supports recovery. | AN-O2/SVC-07. |
| AN-O3a | COVERED | No allocations during recording after initialization. | AN-O3; retained from prior ledger, excluded from unresolved count. |

**Analytics unresolved count: 9** (3 MISSING, 6 PROVISIONAL). Prior other category AN-O3 is covered and not counted.

### Logger — 10 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| LOG-L10a | MISSING | Destroy logger, initialize same instance, and verify fresh usable state. | LOG-L10; no exact sequence located. |
| LOG-L10b | MISSING | After same-instance reinitialize, global registration and sink routing contain no stale reference/registration. | LOG-L10; distinct observable routing behavior. |
| LOG-O3a | PROVISIONAL | File sink write failure after setup preserves unrelated sinks and recovers. | LOG-O3/SVC-10; deterministic seam absent. |
| LOG-O3b | PROVISIONAL | File sink flush failure after setup preserves unrelated sinks and recovers. | LOG-O3/SVC-10. |
| LOG-O4a | PROVISIONAL | Sink registry at implementation-defined exact capacity follows documented result. | LOG-O4/SVC-11; fixed cap not yet confirmed. |
| LOG-O4b | PROVISIONAL | Sink registry one over capacity follows documented failure/state. | LOG-O4/SVC-11; conditional on fixed cap. |
| LOG-L11a | PROVISIONAL | Fresh logger `destroy()` is a safe successful no-op. | Secondary service body audit; new lineage LOG-L11, no direct assertion found. |
| LOG-L11b | PROVISIONAL | Repeated logger `destroy()` after initialized destruction succeeds; thread safety is off. | Secondary service body audit; new lineage LOG-L11. |
| LOG-L12a | PROVISIONAL | Failed configured initialize leaves same logger in documented destroyed state. | Secondary audit candidate; source suggests separate failure transition, exact body assertion absent. |
| LOG-L12b | PROVISIONAL | Same logger can retry successfully after configured initialization failure. | Secondary audit candidate; deterministic failure/state needs verification. |

**Logger unresolved count: 10** (2 MISSING, 8 PROVISIONAL). LOG-L11 and LOG-L12 are additions from the service secondary audit, not present in the base 60-row ledger.

### Observability — 6 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| OBS-L6a | MISSING | Reset active module counters to zero after recording. | OBS-L6; no post-activity reset isolation case. |
| OBS-L6b | MISSING | Resetting one module leaves another module's counters unchanged. | OBS-L6; distinct isolation assertion. |
| OBS-L7a | PROVISIONAL | Replacing trace hook during in-flight emit has documented behavior. | OBS-L7/SVC-13; deterministic synchronization needed. |
| OBS-L7b | PROVISIONAL | Clearing trace hook during in-flight emit has documented behavior. | OBS-L7/SVC-13; same uncertainty. |
| OBS-O2a | PROVISIONAL | Empty optional context strings are accepted/handled per contract. | OBS-O2; borrowed pointer semantics and optional field contract unconfirmed. |
| OBS-O2b | PROVISIONAL | Null optional context strings are handled per contract. | OBS-O2; no capacity semantics. |

**Observability count: 6** (2 MISSING, 4 PROVISIONAL).

### Sink — 3 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| SNK-O3a | PROVISIONAL | Counted message span containing embedded NUL is preserved according to API contract. | SNK-O3/SVC-17; binary-safe promise uncertain. |
| SNK-O4a | PROVISIONAL | Allocation failure during record growth preserves prior records/count. | SNK-O4/SVC-16; failure seam/rollback contract missing. |
| SNK-O4b | PROVISIONAL | Allocation failure during record growth preserves prior message/pointer stability. | SNK-O4/SVC-16; separate observable guarantee. |

**Sink count: 3** (0 MISSING, 3 PROVISIONAL).

### Storage — 14 unresolved cases

| Case | Status | Independently runnable behavior | Lineage/evidence |
|---|---|---|---|
| STO-L5a | MISSING | Destroy fresh `kv_store` succeeds safely. | STO-L5; no direct destroy case. |
| STO-L5b | MISSING | Destroy initialized store then destroy again succeeds. | STO-L5; idempotence not asserted. |
| STO-L5c | MISSING | Store can be initialized after destroy and has clean data/backend state. | STO-L5; same row's separate transition. |
| STO-L6a | MISSING | Copy-initialized store follows documented thread-safety policy. | STO-L6; source safety enabled, destination state unasserted. |
| STO-L6b | MISSING | Move-initialized store follows documented thread-safety policy. | STO-L6; distinct transfer behavior. |
| STO-O3a | PROVISIONAL | Backend open failure followed by valid reinitialize leaves no stale state. | STO-O3/SVC-19; seam and reinit contract unverified. |
| STO-O3b | PROVISIONAL | Backend load failure followed by valid reinitialize leaves no stale state. | STO-O3/SVC-19. |
| STO-O4a | PROVISIONAL | TTL zero boundary follows documented expiration behavior. | STO-O4/SVC-20; exact comparison edges not confirmed. |
| STO-O4b | PROVISIONAL | Negative/sentinel TTL follows documented expiration behavior. | STO-O4/SVC-20. |
| STO-O4c | PROVISIONAL | Minimum-positive TTL follows documented expiration behavior. | STO-O4/SVC-20. |
| STO-O5a | PROVISIONAL | Replication callback failure in multi-operation batch follows commit/delivery contract. | STO-O5/SVC-21; contract unclear. |
| STO-O5b | PROVISIONAL | Replication callback reentrancy in multi-operation batch follows documented behavior. | STO-O5/SVC-21. |
| STO-L7a | MISSING | Standalone `kv_store_entry` destroy/reinitialize verifies post-destroy guard and reuse. | Secondary body audit STO-L7; all four entry bodies lack standalone destroy/reuse. |
| STO-L8a | MISSING | Standalone `kv_store_entry` copy/move initialization verifies source/destination ownership and moved-from reuse. | Secondary body audit STO-L8; no entry copy/move body found. |

**Storage count: 14** (7 MISSING, 7 PROVISIONAL). STO-L7/L8 remain separate lineage; safety teardown and move/copy subassertions stay grouped with these behaviors as secondary audit specified.

## Totals and reconciliation

| Module | MISSING | PROVISIONAL | Unresolved atomic cases |
|---|---:|---:|---:|
| Math | 2 | 29 | 31 |
| Geometry | 7 | 8 | 15 |
| RNG | 1 | 12 | 13 |
| CLI | 6 | 11 | 17 |
| Application | 2 | 6 | 8 |
| Analytics | 3 | 6 | 9 |
| Logger | 2 | 8 | 10 |
| Observability | 2 | 4 | 6 |
| Sink | 0 | 3 | 3 |
| Storage | 7 | 7 | 14 |
| **Total** | **32** | **94** | **126** |

The 126 denominator is a normalized test-case count, not the number of original grouped ledger rows. It includes secondary additions for logger fresh/repeated destroy and configured-init-failure/retry, and the two standalone storage-entry cases. It excludes rows previously marked COVERED and DRAFTED. No claim is made that provisional cases are confirmed omissions.

### Original status rows retained but excluded

- Math `MATH-07`–`MATH-09` and `MATH-13`–`MATH-14`: three lifecycle rows are covered; the two drafted FFT/numeric propagation rows remain unverified and excluded rather than promoted.
- Geometry `GEOM-07`, `GEOM-11`, `GEOM-12`: covered assertions remain excluded.
- RNG `RNG-09` and `RNG-10`: covered assertions remain excluded.
- CLI `CLI-09`–`CLI-11`: covered assertions remain excluded.
- Service modules: all explicit COVERED rows in `missing-tests-count-services.md` remain excluded; preserve their prior evidence and statuses there.

## Lineage, duplicates, and reconciliation notes

- Math/Geometry/RNG/CLI baseline rows and statuses derive from `tmp/libft_perf_review/missing-tests-count-math.md`. Application/Analytics/Logger/Observability/Sink/Storage rows derive from `missing-tests-count-services.md`; secondary Logger and Storage additions derive from `missing-tests-count-detail-services.md`.
- Preserve historic tags SVC-01/02/03/05/06/07/10/11/13/16/17/19/20/21 as ancestry only. They are not additional cases beyond the rows linked above.
- `GEOM-01`–`03`, `RNG-01`, `APP-L6`, `AN-L5`, and `STO-L5` each concern repeat destroy or destroy/reuse and remain distinct by owning type/API. `LOG-L10` (successful destroy/reinitialize) and new LOG-L11 (fresh/repeated no-op destroy) are separate behaviors.
- The service baseline ledger lists APP-L7/L8, AN-L7, AN-O1/O2, LOG-O3/O4, OBS-L7/O2, SNK-O3/O4, and STO-O3/O4/O5 as grouped cases. Their atomic expansions above retain the source ID as parent lineage.
- Potential overlap remains between RNG stream seed/lifecycle behavior, Math destroyed self-move state cases, and generic lifecycle expectations in `Libft/AGENTS.md`; no cross-module rows were deduplicated because the owning API and observable contract differ.

## Unresolved scope

1. Verify provisional candidates against all matching `FT_TEST` bodies and alternate test prefixes, especially Math MATH-05/06, Geometry GEOM-05/06/10/13, RNG distribution/vector/security suites, and CLI buffer/parse helpers. Promotion to MISSING or COVERED requires body-level evidence.
2. Confirm contract before writing tests for provisional semantics: self-move in invalid states, post-destroy reinitialization, parser partial mutation, exact geometric/tangent inclusivity, optional context fields, binary sink messages, replication callbacks, and copy/move safety propagation.
3. Establish deterministic injection for exporter/file failures, sink growth allocation failure, storage backend open/load failure, and logger configured-init failure. Without a seam, retain PROVISIONAL and avoid one test per hypothetical failure point.
4. Discover actual implementation caps before creating capacity-edge cases for Application, Analytics, Logger, or CLI. Do not select arbitrary large values as a proxy for documented capacity.
5. The service evidence docs are prior work artifacts, not freshly re-run tests; report status records what their inspected bodies/assertions establish. This task did not build or execute anything.
6. Lifecycle method guard matrices across every public operation are outside the baseline's declared scenario policy. Add those only after deciding whether representative guards satisfy the suite or each guarded method/state pair needs an independent death test.

## Source records consulted

- `Libft/AGENTS.md` lifecycle/error/thread-safety contract.
- `tmp/libft_perf_review/missing-tests-count-math.md` and `missing-tests-math.md`.
- `tmp/libft_perf_review/missing-tests-count-services.md` and `missing-tests-census-services.md`.
- `tmp/libft_perf_review/missing-tests-count-detail-services.md`.
- `tmp/libft_perf_review/missing-tests-census-foundations.md` for evidence status/counting precedent.






## Proposed checklist: missing-tests-atomic-runtime.md

> Scope status: proposal pending cross-ledger reconciliation. Do not add these report subtotals to the verified intake without tracing each row to its parent, evidence, and overlap status.

# Atomic runtime missing-test ledger

Count-only expansion of grouped MISSING / PROVISIONAL rows for Voxel, Scripting, DUMB, GPGR, Debug, CrossProcess, Command, Parser, and Regex. No source, test, or build files were changed or executed. The baseline is `missing-tests-count-runtime.md`, `missing-tests-count-protocol.md`, and `missing-tests-count-parsing.md`; lineage IDs below point back to those ledgers. Existing test evidence is credited only where the cited FT_TEST body asserts the behavior, not because a method happens to be called as setup.

## Counting rule

One row below means one independently runnable `FT_TEST` for one method/state behavior or one specific failure/boundary site. Several assertions may remain together when they establish one behavior (for example status, preserved source, and retry after the same injected failure). Distinct receiver states, overloads, and failure sites are separate. A grouped parent is retired in favor of its atomic children when importing these counts; do not sum both. `MISSING` means a concrete contract/path exists and no matching body was found. `PROVISIONAL` means an unsettled contract, portability limitation, or absent deterministic seam prevents a defensible expected result. Baseline `COVERED` children stay covered only for the exact stated behavior.

## Atomic ledger

| Atomic FT_TEST case | Status | Expected behavior | Lineage / evidence |
|---|---|---|---|
| `test_voxel_config_destroy_then_reinitialize` | MISSING | A destroyed generation config initializes cleanly and exposes fresh defaults. | VX-L13; existing config lifecycle test lacks this transition. |
| `test_voxel_config_initialize_failure_ends_destroyed` | MISSING | Injected nested setup failure leaves config destroyed and permits retry. | VX-L13; failure site must use established allocation hook. |
| `test_voxel_config_copy_into_uninitialized_destination` | MISSING | Copy succeeds; destination equals source and source remains unchanged. | VX-L13. |
| `test_voxel_config_copy_replaces_initialized_destination` | MISSING | Copy replaces old destination content with source content. | VX-L13. |
| `test_voxel_config_move_into_uninitialized_destination` | MISSING | Move transfers owned nested values and leaves source in documented moved-from state. | VX-L13. |
| `test_voxel_config_move_replaces_initialized_destination` | MISSING | Move releases old destination data and transfers source ownership. | VX-L13. |
| `test_voxel_generation_context_destroy_then_reinitialize` | MISSING | Context can be reused after destroy with the new policy. | VX-L13. |
| `test_voxel_generation_context_failed_initialize_retry` | MISSING | Failed setup leaves destroyed state; valid retry succeeds. | VX-L13. |
| `test_voxel_unregister_then_reregister_same_name` | Replaced by VX-R01 | Unregister frees the name and ID for valid re-registration. | VX-O06. |
| `test_voxel_unregister_invalid_reserved_and_duplicate_ids` | Split into VX-R02–04 | Built-in ID, upper-bound ID, and released slot get separate registrations. | VX-O06. |
| `test_voxel_register_from_root_missing_asset` | Expanded into VX-R05–08 | Distinct root validation, missing directory, and late asset open failure cases. | VX-O07. |
| `test_voxel_register_from_root_read_failure` | HELD | Native read failure after a successful seek still needs a deterministic fixture. | Remaining VX-O07 scope. |
| `test_voxel_register_from_root_allocation_failure` | Replaced by VX-R09 | Select the asset buffer allocation after open and seek. | VX-O07. |
| `test_voxel_place_tree_template_late_write_failure` | Replaced by VX-T08 | Force the second sequential write to fail at the revision ceiling. | VX-O08. |
| `test_voxel_place_tree_template_chunk_edge_origins` | Split into VX-T01–07 | Last valid corner and each one-axis boundary get separate registrations. | VX-O08. |
| `test_scripting_engine_destroy_then_reinitialize_clears_results` | MISSING | Reinit enters usable state with no stale result string/resources. | SC-L06. |
| `test_scripting_engine_destroy_from_uninitialized_state` | MISSING | Destroy is safe and returns its documented no-op status from state 0. | SC-L07. |
| `test_scripting_engine_destroy_from_destroyed_state` | MISSING | Repeated destroy is safe and returns documented status. | SC-L07. |
| `test_scripting_register_native_in_destroyed_state` | PROVISIONAL | Source returns `FT_ERR_NOT_INITIALISED`, but the public lifecycle/API contract does not define this state-specific status/output behavior. Confirm contract before writing an assertion. | SC-L07. |
| `test_scripting_compile_in_destroyed_state` | PROVISIONAL | Source returns `FT_ERR_NOT_INITIALISED`, but the public lifecycle/API contract does not define this state-specific status/output behavior. Confirm contract before writing an assertion. | SC-L07. |
| `test_scripting_execute_program_in_destroyed_state` | PROVISIONAL | Source returns `FT_ERR_NOT_INITIALISED`, but the public lifecycle/API contract does not define this state-specific status/output behavior. Confirm contract before writing an assertion. | SC-L07. |
| `test_scripting_native_callback_error_propagates` | MISSING | Callback's error is returned and no stale value is published. | SC-O06. |
| `test_scripting_native_callback_malformed_output_rejected` | MISSING | Invalid callback-produced value is rejected without corrupting result state. | SC-O06. |
| `test_scripting_invalid_native_id_rejected` | MISSING | Invalid native identifier fails without callback invocation. | SC-O06. |
| `test_scripting_native_argument_count_and_type_rejected` | MISSING | Wrong arity and wrong value type each fail without stale result. | SC-O06. |
| `test_scripting_null_callback_rejected` | MISSING | Null callback is rejected and native registry unchanged. | SC-O07. |
| `test_scripting_null_program_and_output_arguments_rejected` | MISSING | Each null output/program pointer is rejected with caller sentinels preserved. | SC-O07. |
| `test_scripting_source_limit_boundary` | MISSING | Exact maximum source accepted; one byte over rejected with correct diagnostic. | SC-O08. |
| `test_scripting_token_limit_boundary` | MISSING | Exact token cap accepted; cap plus one rejected without program mutation. | SC-O09. |
| `test_scripting_instruction_limit_boundary` | MISSING | Exact instruction cap accepted; cap plus one rejected. | SC-O09. |
| `test_scripting_argument_limit_boundary` | MISSING | Exact argument cap accepted; cap plus one rejected. | SC-O09. |
| `test_scripting_local_limit_boundary` | MISSING | Exact local cap accepted; cap plus one rejected. | SC-O09. |
| `test_scripting_string_data_limit_boundary` | MISSING | Exact string data cap accepted; cap plus one rejected. | SC-O10. |
| `test_scripting_literal_retention_allocation_failure_retry` | PROVISIONAL | Requires deterministic engine allocation hook and specified ownership guarantee. | SC-O10. |
| `test_scripting_bytecode_output_exact_capacity` | MISSING | Exact output capacity succeeds; one-byte-short output leaves output unchanged. | SC-O11. |
| `test_scripting_bytecode_bad_header_version_opcode_and_trailing_data` | MISSING | Each malformed serialized form is rejected transactionally. | SC-O11; split cases at implementation into one case per malformed field/site. |
| `test_scripting_bytecode_max_serialized_size` | MISSING | Maximum accepted serialized program and one-over behavior are explicit. | SC-O11. |
| `test_scripting_native_count_limit_boundary` | MISSING | Maximum native count registers; next registration fails without ID/manifest mutation. | SC-O12. |
| `test_dumb_wav_truncated_riff` | MISSING | Truncated RIFF header is rejected and previous clip remains intact. | DU-O06. |
| `test_dumb_wav_truncated_fmt_chunk` | MISSING | Truncated fmt chunk is rejected and previous clip remains intact. | DU-O06. |
| `test_dumb_wav_truncated_data_chunk` | MISSING | Truncated data chunk is rejected and previous clip remains intact. | DU-O06. |
| `test_dumb_wav_inconsistent_riff_size` | MISSING | Inconsistent declared size is rejected. | DU-O06. |
| `test_dumb_wav_odd_chunk_padding` | MISSING | Odd-sized chunk with required padding parses correctly; absent padding rejects. | DU-O06. |
| `test_dumb_wav_unsupported_format` | MISSING | Unsupported encoding is rejected without replacing clip. | DU-O07. |
| `test_dumb_wav_channel_rate_bit_depth_boundaries` | MISSING | Supported endpoints accepted; adjacent unsupported values rejected. | DU-O07. |
| `test_dumb_wav_size_overflow_and_maximum` | MISSING | Arithmetic overflow rejected; exact max valid input accepted. | DU-O07. |
| `test_dumb_write_file_roundtrip` | MISSING | Binary and empty payload round-trip exactly. | DU-O08. |
| `test_dumb_write_file_open_failure` | MISSING | Open failure returns documented error and errno. | DU-O08. |
| `test_dumb_write_file_write_failure` | MISSING | Write failure returns documented error and errno. | DU-O08. |
| `test_dumb_write_file_close_failure` | PROVISIONAL | Native close failure lacks a deterministic portable seam. | DU-O08. |
| `test_dumb_sound_device_invalid_spec` | MISSING | Invalid spec rejected with device remaining closed. | DU-O09. |
| `test_dumb_sound_device_backend_open_failure` | PROVISIONAL | Requires a deterministic backend failure seam across supported platforms. | DU-O09. |
| `test_dumb_sound_device_controls_before_open` | MISSING | Pre-open controls return documented errors and preserve state. | DU-O09. |
| `test_dumb_render_window_invalid_descriptor` | MISSING | Invalid dimensions/title/flags rejected before resource creation. | DU-O10. |
| `test_dumb_render_window_partial_native_create_failure_retry` | PROVISIONAL | Native partial-create rollback needs a stable backend seam. | DU-O10. |
| `test_gpgr_window_destroy_then_reinitialize` | TRACKED | See GPW-15 for real Windows destroy and reinitialize. | GP-L08 replaced by GPW-15. |
| `test_gpgr_window_move_replaces_initialized_destination` | TRACKED | See GPW-20 for initialized destination replacement. | GP-L09 replaced by GPW-20. |
| `test_gpgr_shader_missing_uniform_location` | COVERED | `test_gpgr_shader_use_and_uniform_forward_to_gl` directly asserts `shader.uniform("u_missing") == -1`. This exact child is covered; GP-O05 remains unresolved for its other named behaviors. | GP-O05. |
| `test_gpgr_shader_empty_sources` | PROVISIONAL | Existing fake compile-failure tests already force each stage to fail with the same cleanup outcomes. Production rejects null pointers but delegates nonnull strings; no distinct empty-text contract or forwarding assertion was established. | GP-O05. |
| `test_gpgr_shader_log_query_failure` | PROVISIONAL | `glGetShaderInfoLog` and `glGetProgramInfoLog` have `void` signatures, so a failed query has no return status for `ft_gpu_shader::initialize` to map. Clarify contract/seam before specifying an outcome. | GP-O05. |
| `test_gpgr_window_native_create_failure_retry` | PROVISIONAL | Backend-neutral deterministic native creation failure seam not found. | GP-O06, GP-O08. |
| `test_debug_crash_trace_enable_disable_transitions` | MISSING | Enable/disable and getter state remain correct across repeated toggles. | DB-O04. |
| `test_debug_symbolize_null_and_minimum_buffers` | MISSING | Null/zero/one-byte buffers follow documented error and NUL rules. | DB-O05. |
| `test_debug_symbolize_independent_truncation` | MISSING | Symbol and location buffers truncate independently and remain terminated. | DB-O06. |
| `test_debug_symbolize_unknown_address` | MISSING | Unknown address returns documented result without invalid output. | DB-O06. |
| `test_debug_trace_message_null_and_empty` | PROVISIONAL | Public contract for null/empty trace message not established. | DB-O07. |
| `test_debug_concurrent_enable_disable` | PROVISIONAL | Concurrency guarantee for toggle and trace calls not established. | DB-O07. |
| `test_cross_process_receive_descriptor_partial_frame` | MISSING | Partial fixed descriptor then peer close returns truncated-I/O error and leaves destination unchanged. | CP-06. |
| `test_cross_process_send_descriptor_closed_socket` | MISSING | Closed/invalid socket maps native error and leaves input message unchanged. | CP-07. |
| `test_command_stack_initialize_null_stack` | MISSING | Null stack is rejected. | CMD-01. |
| `test_command_stack_initialize_null_redo_storage` | MISSING | Nonzero redo capacity with null storage is rejected and arrays unchanged. | CMD-03. |
| `test_command_stack_clear_null_stack` | MISSING | Null clear is a safe no-op. | CMD-04. |
| `test_command_stack_null_query_results` | MISSING | Each count/can/peek null query returns its documented empty value. | CMD-05; separate only if methods have different contracts. |
| `test_command_stack_undo_zero_redo_capacity` | PROVISIONAL | Expected history after undo with no redo storage requires contract decision. | CMD-10. |
| `test_parser_dom_node_default_initialize_and_guard` | MISSING | Empty node initializes; representative pre-init guarded operation rejects. | PAR-75. |
| `test_parser_dom_document_lifecycle` | MISSING | Default init, destroy twice, reinit cleanly, and destructor cleanup. | PAR-76; split each distinct transition into separate FT_TEST when implementing. |
| `test_parser_validation_report_lifecycle` | MISSING | Initialize/destroy/reuse clears report errors; post-destroy diagnostic access works. | PAR-77. |
| `test_parser_schema_lifecycle` | MISSING | Initialize/destroy/reuse releases and clears rules. | PAR-78. |
| `test_parser_backend_destroy_from_uninitialized_state` | MISSING | Each source/sink backend destroy in state 0 is safe. | PAR-79. |
| `test_parser_backend_repeated_destroy` | MISSING | Each source/sink backend destroy in state 1 is safe. | PAR-79. |
| `test_parser_backend_destroy_while_thread_safe` | MISSING | Destruction disables safety and removes mutex before owned data cleanup. | PAR-81. |
| `test_parser_dom_allocation_failure_sites` | MISSING | Each node/index/schema/report allocation failure leaves coherent state and retry succeeds. | PAR-88; split per distinct injection site. |
| `test_parser_backend_short_zero_and_midstream_io` | MISSING | Each backend read/write short, zero-progress, and midstream failure reports error and preserves documented output. | PAR-89; split per distinct operation/failure site. |
| `test_parser_size_depth_and_path_escape_boundaries` | MISSING | Each count/depth cap and malformed escape cut point rejects at exact boundary. | PAR-90; split per distinct limit/escape position. |
| `test_parser_lock_setup_failure_rollback` | PROVISIONAL | Hook availability/expected rollback for every class remains unverified. | PAR-91. |
| `test_regex_compile_allocation_failure_retry` | MISSING | Deterministic compile/cache insertion failure is reported; valid retry succeeds with no stale diagnostic. | PAR-98. |
| `test_regex_supported_lookaround_and_anchor_semantics` | MISSING | Explicitly codifies supported and unsupported lookaround/anchor behavior. | PAR-100. |
| `test_regex_cache_lifecycle_and_cleanup` | PROVISIONAL | Cache ownership, eviction, and shutdown contract remain unconfirmed. | PAR-92. |
| `test_regex_concurrent_cached_calls` | PROVISIONAL | Shared-cache synchronization guarantee remains unconfirmed. | PAR-93. |
| `test_regex_pattern_input_and_cache_boundaries` | PROVISIONAL | Exact limits/cache capacity contract not confirmed. | PAR-99. |

## Atomic totals

| Module | Confirmed missing FT_TEST cases | Provisional cases excluded | Prior grouped missing rows |
|---|---:|---:|---:|
| Voxel | 15 | 0 | 4 |
| Scripting | 22 | 1 | 9 |
| DUMB | 14 | 3 | 6 |
| GPGR | 5 | 1 | 4 |
| Debug | 4 | 2 | 4 |
| CrossProcess | 2 | 0 | 2 |
| Command | 4 | 1 | 4 |
| Parser | 10 | 1 | 6 |
| Regex | 2 | 3 | 2 |
| **Total** | **78** | **12** | **41** |

The 78 confirmed gaps replace, rather than add to, their 41 grouped MISSING parents. Counts are conservative where the grouped parent names multiple operation sites but the underlying methods/tests were not re-enumerated in this pass; notes mark cases that must split further once precise methods or fault-injection points are confirmed. Therefore treat 78 as the countable expansion of distinct test behaviors from this expansion, not as permission to collapse separately enumerated child methods into one eventual FT_TEST.

## Unresolved scope and promotion audit

- Voxel config failure injection and nested owning-type coverage need the current allocation hooks checked before test authoring. `VX-O09` exact serialized config-field sweep and `VX-O10` borrowed views remain PROVISIONAL and outside this atomic ledger because the former requires field-by-field evidence and the latter depends on caller synchronization contract.
- Scripting callback reentrancy/transient string ownership (`SC-O13`) remains PROVISIONAL; callback output and failure cases are split only where normal callback contracts give a deterministic assertion. Literal retention allocation failure remains PROVISIONAL until deterministic injection is shown.
- DUMB close/native audio/window failure rows remain PROVISIONAL without cross-platform failure seams. Existing lifecycle tests cover normal transitions; no promotions to COVERED were made here.
- GPGR native creation failure remains PROVISIONAL because no backend-neutral failure hook was found. Shader uniform/source/log rows are MISSING due to absent directly asserting bodies, not because the methods are assumed to fail.
- Debug trace-message null/empty and concurrent toggling remain PROVISIONAL pending public contract. Native symbolizer fallback failure (`DB-O08`) also remains PROVISIONAL from the baseline.
- Parser move/copy rows (`PAR-82`) remain PROVISIONAL pending type-by-type declarations and ownership rules. Parser lock setup remains PROVISIONAL. Existing node and backend lifecycle rows PAR-73/74/80 remain COVERED only for the exact transitions cited.
- Regex cache cleanup/concurrency/limits remain PROVISIONAL because the public API does not establish lifecycle or synchronization guarantees. No promotion was made without implementation and test-body evidence.
- Baseline PROVISIONAL rows not expanded into atomic behaviors in this document remain unresolved and are not included in the 78/12 totals. In particular these include VX-O09/O10, SC-O13, DB-O08, Parser PAR-82, and all prior peripheral platform/contract questions.

No existing PROVISIONAL row was promoted based only on a matching symbol or presumed implementation behavior. The retained MISSING classifications are backed by the named baseline evidence and specific behavior above; where deterministic setup or expected outcome is not established, the row is explicitly provisional.




