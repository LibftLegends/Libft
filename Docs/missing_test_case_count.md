# Libft individual test case count

## 2D platformer library, 2026-12-31

The complete unfiltered suites passed **28,616/28,616** on Windows
and **29,203/29,203** on Ubuntu under WSL. The 144 new registered
cases also passed together on Windows and under Ubuntu ASan and UBSan.

| Batch | Registered tests | Total |
| --- | --- | ---: |
| Rendering | Camera2D 9, Parallax 6, Tilemap 12, Sprite 15, AnimationController 10 | 52 |
| Gameplay | TileCollision 15, Platformer 11, Combat2D 9, Projectile 10, Feedback 4 | 49 |
| Content and world | AssetPipeline 19, Level 16, Checkpoint 8 | 43 |

The [integration and reference checks](engine_implementation_progress.md#2d-platformer-features)
and [frame timings](code_first_game_engine_performance.md#headless-platformer-2026-12-31)
are separate from registered totals. The unfiltered builds preceded
local variable renames and whitespace cleanup. Windows compiler output
was identical at -O0 and -O3 for the renamed sources. The focused checks
were repeated after the renames.

## Projected shadows, 2026-12-31

The complete unfiltered suites passed **28,472/28,472** on Windows and
**29,059/29,059** on Ubuntu under WSL. The 30 new registered tests cover
10 Render3D depth cases, 19 shadow projection cases and one GPU lighting
configuration case. The [independent graphics checks](gpu_canvas_validation.md#projected-shadow-checks)
run separately and are excluded from these totals.

## GPU resource and pass contracts, 2026-12-31

The complete suites passed **28,442/28,442** on Windows and
**29,029/29,029** on Ubuntu under WSL. The 76 additions cover 8 shader
diagnostics, 23 texture cases, 7 canvas window cases, 5 material cases,
3 GPU resolve cases, 14 lighting cases and 16 CPU render-target cases.
Separate hidden device, UDP loopback, project CLI and performance checks
are excluded from the totals.

## Device adapters and GPU canvas, 2026-12-31

The full Windows run passed **28,366/28,366** and Ubuntu under WSL
passed **28,953/28,953** after the GLX resize correction. These runs
include the older suites. The 140 new registered cases are 23 Keyboard,
25 Mouse, 28 Controller, 29 Touch and 35 GPGR canvas lifecycle checks.
The [standalone visual tester](../Test/Visual/README.md) and
[hidden GPU probe](gpu_canvas_validation.md) run separately and contribute
zero cases to these totals.

## Engine design map checkpoint, 2026-12-31

The unfiltered suites through `d1d6c011` passed **28,226/28,226** on Windows
and **28,813/28,813** on Ubuntu under WSL. Both include legacy regressions.
The 542 additions since `9bed0707` comprise 254 Graphics, 28 Voxel, 165
Multiplayer, 79 Development, 9 Steering and 7 Perception cases. Separate
consumer, catalogue and scaffold checks are excluded.

See the [engine tracker](engine_implementation_progress.md) for focused results.

## AI completion checkpoint, 2026-12-31

The unfiltered runs through `9bed0707` passed **27,684/27,684** on Windows
and **28,271/28,271** on Ubuntu under WSL. Both include legacy regressions.
The 400 additional tests per platform comprise 205 BehaviourTree, 126
Pathfinding, 3 Navigation, 31 Decision and 35 StateMachine tests.
Subsequent graphics additions and separate public consumer programs are
excluded from these totals.

## Engine and AI integration run, 2026-12-31

At `ca576b86`, Windows passed **27,284/27,284** and Ubuntu under WSL
passed **27,871/27,871**. Both runs included the full legacy suite.
The increase of 420 over `be244ab2` comprises 129 AI tests and 291
additional Engine tests. Independent reference programs are excluded.

The [regression audit](engine_regression_audit.md) records the focused
runs, including 769 tests per platform across the nine Engine selectors.
It records measured gaps for the nine Engine selectors and new additions.
The [implementation tracker](engine_implementation_progress.md) lists
the new architecture work separately.

| Feature | Added | Focused total per platform |
| --- | ---: | ---: |
| Engine/Core | 12 | 105 |
| Engine/Entity | 39 | 47 |
| Engine/Event | 42 | 68 |
| Engine/Simulation | 15 | 172 |
| Engine/Transform | 62 | 125 |
| Engine/Input | 16 | 66 |
| Engine/Prefab | 8 | 28 |
| Engine/Resource | 46 | 96 |
| Engine/Scene | 51 | 62 |
| AI/Navigation | 43 | 43 |
| AI/Steering | 45 | 45 |
| AI/Perception | 41 | 41 |

## Physics simulation regression run, 2026-12-30

Windows passed **26,864/26,864** and Ubuntu under WSL passed
**27,451/27,451**. Both unfiltered runs included all legacy tests.

The four features add **156** unique registrations over `e20798f1`,
bringing the physics group to **252**. Each new group passed a focused
Linux AddressSanitizer and UndefinedBehaviorSanitizer run. The records use
caller-owned storage. Tests cover reuse, capacity failures, rollback,
invalid input, and operation under a nonzero CMA allocation limit.

| Feature | Prefix | Added | Independent comparison |
| --- | --- | ---: | --- |
| [SpatialPartition](../Modules/Physics/SpatialPartition/README.md) | `test_physics_spatial_partition_` | 44 | [128 rebuilds, box, sphere and pair queries](../Test/Reference/test_physics_partition.cpp) |
| [Constraint](../Modules/Physics/Constraint/README.md) | `test_physics_constraint_` | 38 | [4,096 distance and momentum checks](../Test/Reference/test_physics_constraints.cpp) |
| [World](../Modules/Physics/World/README.md) | `test_physics_world_` | 41 | [4,096 moving-pair impacts](../Test/Reference/test_physics_world.cpp) |
| [Trigger](../Modules/Physics/Trigger/README.md) | `test_physics_trigger_` | 33 | [4,096 ticks and 1,105 transitions](../Test/Reference/test_physics_triggers.cpp) |

The independent programs passed against selected Windows and Ubuntu archives.
They are outside the registered count. Two distinct bounce cases initially
shared a name in the Windows full build. The separate Windows physics run
passed **252/252** with distinct names after the wall case was renamed.

## UI and physics regression run, 2026-12-30

Windows passed **26,708/26,708** and Ubuntu under WSL passed
**27,295/27,295**. Both unfiltered runs exited successfully.

The six features add **211** unique `FT_TEST` registrations over `c84a28dd`.
Each group passed a focused Linux AddressSanitizer and UndefinedBehaviorSanitizer
run. The full runs include the existing tests on each platform.

| Feature | Prefix | Added |
| --- | --- | ---: |
| [Widget](../Modules/UI/Widget/README.md) | `test_ui_widget_` | 49 |
| [Theme](../Modules/UI/Theme/README.md) | `test_ui_theme_` | 19 |
| [Menu](../Modules/UI/Menu/README.md) | `test_ui_menu_` | 29 |
| [Accessibility](../Modules/UI/Accessibility/README.md) | `test_ui_accessibility_` | 27 |
| [Raycast](../Modules/Physics/Raycast/README.md) | `test_physics_raycast_` | 40 |
| [RigidBody](../Modules/Physics/RigidBody/README.md) | `test_physics_rigid_body_` | 47 |

The separate [Vault menu test](../Test/Reference/test_beacon_vault_menu.cpp)
checks navigation, saved state, restart, load, quit, alternate controls,
focus pixels and text scaling in a relocated kit. The
[physics reference](../Test/Reference/test_physics_queries.cpp) compares 124
directions with integer samples, 10,000 steps with an analytic bounce path,
and checks obstacle reuse after destruction and reinitialization. Both
passed on Windows and Ubuntu. These checks are outside the registered count.

## Audio engine regression run, 2026-12-30

At `b1c657dd` the unfiltered Windows suite passed **26,497/26,497** and
Ubuntu under WSL passed **27,084/27,084**. Both exited successfully.
Each total includes its platform's legacy tests. The platforms share
registrations, so adding the totals would count many tests twice.

The audio inventory grew from 88 registrations at `485f2314` to **398**.
All 88 previous names remain. The table counts unique `FT_TEST` names
by prefix in `Test/Test/test_audio_*.cpp`.

| Feature | Prefix | Added | Total |
| --- | --- | ---: | ---: |
| [Mixer](../Modules/Audio/Mixer/README.md) | `test_audio_mixer_` | 40 | 71 |
| [Device](../Modules/Audio/Device/README.md) | `test_audio_device_` | 20 | 38 |
| [Sound](../Modules/Audio/Sound/README.md) | `test_audio_sound_` | 53 | 92 |
| [Spatial](../Modules/Audio/Spatial/README.md) | `test_audio_spatial_` | 52 | 52 |
| [Effects](../Modules/Audio/Effects/README.md) | `test_audio_effects_` | 49 | 49 |
| [Music](../Modules/Audio/Music/README.md) | `test_audio_music_` | 62 | 62 |
| [WavStream](../Modules/Audio/WavStream/README.md) | `test_audio_wav_stream_` | 34 | 34 |
| **Total** | | **310** | **398** |

The focused Linux sanitizer run passed **399/399** with address, leak and
undefined-behavior checks. It included the 398 audio registrations and
one CMA fault-injection registration. The [relocated audio kit](../Examples/audio_scene/README.md)
has eight separate integration checks. These and the standalone sample
comparisons are outside the registered totals. The original per-case
audit below remains a separate record.

## Previous runs and audit

**Windows regression run, 2026-12-27**  The unfiltered runner passed **25,390/25,390** registered tests and exited with code 0. This includes the legacy tests and all 164 CMA registrations. CMA also passed 164/164 under Ubuntu WSL. The Windows configuration lacked OpenSSL headers, so the four conditional OpenSSL test files were outside this run. The audit counts below track individual case review separately from platform execution.

**Written, awaiting verification**  [Game resistance](missing_test_cases/game_resistance_drafts.md) (4 drafted), [Encryption file and key](missing_test_cases/encryption_file_and_key_drafts.md) (18 drafted), [Encryption hmac stream](missing_test_cases/encryption_hmac_stream_drafts.md) (32 drafted), [Encryption digest provider](missing_test_cases/encryption_digest_provider_drafts.md) (14 drafted), [Encryption dispatch](missing_test_cases/encryption_dispatch_drafts.md) (22 drafted), [Encryption aead operations](missing_test_cases/encryption_aead_operations_drafts.md) (34 drafted), [Encryption aead provider](missing_test_cases/encryption_aead_provider_drafts.md) (23 drafted), [Encryption aead lifecycle](missing_test_cases/encryption_aead_lifecycle_drafts.md) (72 drafted), [Encryption rsa](missing_test_cases/encryption_rsa_drafts.md) (5 drafted), [Encryption hash](missing_test_cases/encryption_hash_drafts.md) (30 drafted), [Crypto backend](missing_test_cases/crypto_backend_drafts.md) (52 drafted), [Crypto cipher](missing_test_cases/crypto_cipher_drafts.md) (27 drafted), [Crypto session](missing_test_cases/crypto_session_drafts.md) (30 drafted), [Crypto primitives](missing_test_cases/crypto_primitives_drafts.md) (15 drafted), [Crypto sha256](missing_test_cases/crypto_sha256_drafts.md) (29 drafted), [Template vector](missing_test_cases/template_vector_drafts.md) (44 drafted), [Template container serialization](missing_test_cases/template_container_serialization_drafts.md) (44 drafted), [Template unique ptr](missing_test_cases/template_unique_ptr_drafts.md) (62 drafted), [Template sharedptr followup](missing_test_cases/template_sharedptr_followup_drafts.md) (46 drafted), [Template graph](missing_test_cases/template_graph_drafts.md) (48 drafted), [Template matrix](missing_test_cases/template_matrix_drafts.md) (56 drafted), [Template event emitter](missing_test_cases/template_event_emitter_drafts.md) (42 drafted), [Template pool](missing_test_cases/template_pool_drafts.md) (43 drafted), [Template string view](missing_test_cases/template_string_view_drafts.md) (56 drafted), [Template variant](missing_test_cases/template_variant_drafts.md) (40 drafted), [Template tuple](missing_test_cases/template_tuple_drafts.md) (38 drafted), [Template optional](missing_test_cases/template_optional_drafts.md) (39 drafted), [Template trie](missing_test_cases/template_trie_drafts.md) (33 drafted), [Template set](missing_test_cases/template_set_drafts.md) (40 drafted), [Template iterator](missing_test_cases/template_iterator_drafts.md) (31 drafted), [Template map followup](missing_test_cases/template_map_followup_drafts.md) (37 drafted), [Template unordered map iterators and proxy](missing_test_cases/template_unordered_nested_drafts.md) (37 drafted), [Template unordered map owner](missing_test_cases/template_unordered_owner_drafts.md) (54 drafted), [Template future void](missing_test_cases/template_future_void_drafts.md) (30 drafted), [Template future value](missing_test_cases/template_future_value_drafts.md) (28 drafted), [Template promise void](missing_test_cases/template_promise_void_drafts.md) (19 drafted), [Template promise value](missing_test_cases/template_promise_value_drafts.md) (24 drafted), [Template priority queue](missing_test_cases/template_priority_queue_drafts.md) (51 drafted), [Template circular buffer](missing_test_cases/template_circular_buffer_drafts.md) (42 drafted), [Template deque](missing_test_cases/template_deque_drafts.md) (50 drafted), [Template stack](missing_test_cases/template_stack_drafts.md) (39 drafted), [Template queue](missing_test_cases/template_queue_drafts.md) (46 drafted), [Template utility headers](missing_test_cases/template_utility_headers_drafts.md) (33 drafted), [Template result](missing_test_cases/template_result_drafts.md) (28 drafted), [Template function](missing_test_cases/template_function_drafts.md) (25 drafted), [Threading scheduler timers](missing_test_cases/threading_scheduler_timers_drafts.md) (19 drafted), [Threading scheduler submission](missing_test_cases/threading_scheduler_submission_drafts.md) (24 drafted), [Threading scheduler operations](missing_test_cases/threading_scheduler_operations_drafts.md) (9 drafted), [Threading scheduler lifecycle](missing_test_cases/threading_scheduler_lifecycle_drafts.md) (16 drafted), [Threading scheduled handle transfers](missing_test_cases/threading_handle_transfer_drafts.md) (27 drafted), [Threading scheduled state and handle lifecycle](missing_test_cases/threading_scheduled_owners_drafts.md) (66 drafted), [Threading scheduled record arguments](missing_test_cases/threading_scheduler_records_drafts.md) (16 drafted), [Threading thread start and transfer](missing_test_cases/threading_thread_transfer_drafts.md) (39 drafted), [Threading thread lifecycle](missing_test_cases/threading_thread_lifecycle_drafts.md) (36 drafted), [Threading RAII acquisitions and rollback](missing_test_cases/threading_raii_acquire_drafts.md) (21 drafted), [Threading RAII guard lifecycle](missing_test_cases/threading_raii_lifecycle_drafts.md) (34 drafted), [Threading guard arguments and release](missing_test_cases/threading_guard_release_drafts.md) (25 drafted), [Threading unique lock ownership](missing_test_cases/threading_unique_locks_drafts.md) (39 drafted), [Threading pool worker handoffs](missing_test_cases/threading_pool_workers_drafts.md) (10 drafted), [Threading pool resource failures](missing_test_cases/threading_pool_failures_drafts.md) (12 drafted), [Threading pool lifecycle and moves](missing_test_cases/threading_pool_lifecycle_drafts.md) (21 drafted), [Threading blocking queue parked consumers](missing_test_cases/threading_blocking_waiters_drafts.md) (5 drafted), [Threading blocking queue failure recovery](missing_test_cases/threading_blocking_faults_drafts.md) (16 drafted), [Threading blocking queue lifecycle and dispatch](missing_test_cases/threading_blocking_lifecycle_drafts.md) (32 drafted), [Threading waiter handoff and barrier](missing_test_cases/threading_handoff_drafts.md) (34 drafted), [Threading queue allocation and transfer](missing_test_cases/threading_queue_transfer_drafts.md) (13 drafted), [Threading concurrency lifecycle](missing_test_cases/threading_concurrency_lifecycle_drafts.md) (42 drafted), [Threading asynchronous cancellation](missing_test_cases/threading_async_cancellation_drafts.md) (16 drafted), [Threading cancellation owners](missing_test_cases/threading_cancellation_owners_drafts.md) (30 drafted), [Threading trace registry](missing_test_cases/threading_trace_registry_drafts.md) (21 drafted), [SCMA direct proxies](missing_test_cases/scma_direct_proxies_drafts.md) (4 drafted), [SCMA runtime](missing_test_cases/scma_runtime_drafts.md) (15 drafted), [CPP_class file owners](missing_test_cases/cpp_class_file_owners_drafts.md) (32 drafted), [CPP_class stream mutexes](missing_test_cases/cpp_class_stream_mutexes_drafts.md) (8 drafted), [CPP_class string transfers](missing_test_cases/cpp_class_string_transfers_drafts.md) (25 drafted), [CPP_class data buffer diagnostics](missing_test_cases/cpp_class_data_diagnostics_drafts.md) (15 drafted), [CPP_class data records and proxies](missing_test_cases/cpp_class_data_records_drafts.md) (19 drafted), [CPP_class data buffer lifecycle and locks](missing_test_cases/cpp_class_data_lifecycle_drafts.md) (26 drafted), [CPP_class data buffer ownership](missing_test_cases/cpp_class_data_ownership_drafts.md) (22 drafted), [CPP_class file stream copy](missing_test_cases/cpp_class_stream_copy_drafts.md) (16 drafted), [CPP_class file output streams](missing_test_cases/cpp_class_output_streams_drafts.md) (24 drafted), [CPP_class file operations](missing_test_cases/cpp_class_file_operations_drafts.md) (22 drafted), [CPP_class file lifecycle](missing_test_cases/cpp_class_file_lifecycle_drafts.md) (16 drafted), [CPP_class string input streams](missing_test_cases/cpp_class_string_input_drafts.md) (23 drafted), [CPP_class descriptor input streams](missing_test_cases/cpp_class_fd_input_drafts.md) (13 drafted), [CPP_class base input streams](missing_test_cases/cpp_class_input_streams_drafts.md) (20 drafted), [CPP_class string buffers](missing_test_cases/cpp_class_string_buffers_drafts.md) (33 drafted), [CPP_class number owners and queries](missing_test_cases/cpp_class_number_owners_drafts.md) (43 drafted), [CPP_class number formatting and serialization](missing_test_cases/cpp_class_number_formatting_drafts.md) (6 drafted), [CPP_class number arithmetic](missing_test_cases/cpp_class_number_arithmetic_drafts.md) (32 drafted), [CPP_class number arithmetic locks](missing_test_cases/cpp_class_number_arithmetic_locks_drafts.md) (21 drafted), [CPP_class number proxies](missing_test_cases/cpp_class_number_proxies_drafts.md) (21 drafted), [CPP_class bitset](missing_test_cases/cpp_class_bitset_followup_drafts.md) (37 drafted), [CPP_class string proxies](missing_test_cases/cpp_class_string_proxies_drafts.md) (24 drafted), [CPP_class string ownership](missing_test_cases/cpp_class_string_ownership_drafts.md) (27 drafted), [CPP_class string mutation results](missing_test_cases/cpp_class_string_mutation_results_drafts.md) (26 drafted), [CPP_class string boundaries](missing_test_cases/cpp_class_string_boundaries_drafts.md) (9 drafted), [CPP_class string accessors](missing_test_cases/cpp_class_string_accessors_drafts.md) (56 drafted), [Networking TLS wrappers](missing_test_cases/networking_tls_wrappers_drafts.md) (17 drafted), [Networking web recovery](missing_test_cases/networking_web_recovery_drafts.md) (7 drafted), [Networking web owner lifecycle](missing_test_cases/networking_web_owner_lifecycle_drafts.md) (21 drafted), [Networking simulator](missing_test_cases/networking_simulator_drafts.md) (10 drafted), [Networking DNS](missing_test_cases/networking_dns_drafts.md) (11 drafted), [Networking event loop](missing_test_cases/networking_event_loop_drafts.md) (17 drafted), [Networking NAT provider errors](missing_test_cases/networking_nat_provider_errors_drafts.md) (7 drafted), [Networking NAT lifecycle](missing_test_cases/networking_nat_owners_drafts.md) (28 drafted), [Networking NAT and relay receivers](missing_test_cases/networking_nat_receivers_drafts.md) (38 drafted), [Networking QUIC session ownership](missing_test_cases/networking_quic_drafts.md) (37 drafted), [Networking HTTP/2 facade and streams](missing_test_cases/networking_h2_facade_drafts.md) (33 drafted), [Networking transport cleanup and transfer](missing_test_cases/networking_transport_ownership_drafts.md) (42 drafted), [Networking transport duplicate initialization](missing_test_cases/networking_transport_duplicate_drafts.md) (6 drafted), [Networking transport public boundaries](missing_test_cases/networking_transport_public_drafts.md) (21 drafted), [Networking session lifecycle guards](missing_test_cases/networking_session_guards_drafts.md) (42 drafted), [Networking transport and adapter receivers](missing_test_cases/networking_transport_receivers_drafts.md) (62 drafted), [Networking socket ownership](missing_test_cases/networking_socket_contracts_drafts.md) (43 drafted), [Networking socket state boundaries](missing_test_cases/networking_socket_state_drafts.md) (39 drafted), [Networking HTTP/2 owner lifecycle](missing_test_cases/networking_h2_lifecycle_drafts.md) (103 drafted), [Networking HTTP/2 operation guards](missing_test_cases/networking_h2_ops_drafts.md) (98 drafted), [Networking HTTP and WebSocket lifecycle guards](missing_test_cases/networking_web_guards_drafts.md) (40 drafted), [Networking HTTP and WebSocket transfers](missing_test_cases/networking_web_transfers_drafts.md) (72 drafted), [Networking replication outcomes](missing_test_cases/networking_rep_outcomes_drafts.md) (26 drafted), [Networking replication arguments](missing_test_cases/networking_rep_arguments_drafts.md) (36 drafted), [Networking replication owners](missing_test_cases/networking_rep_owners_drafts.md) (18 drafted), [Networking replication receivers](missing_test_cases/networking_rep_receivers_drafts.md) (54 drafted), [Math dual number and spline owners](missing_test_cases/math_owner_transfers_drafts.md) (45 drafted), [Math big number wrappers](missing_test_cases/math_big_wrappers_drafts.md) (62 drafted), [Math linear algebra mutex management](missing_test_cases/math_linear_mutex_drafts.md) (21 drafted), [Math polynomial and spline guards](missing_test_cases/math_polynomial_guards_drafts.md) (24 drafted), [Math transform and interval boundaries](missing_test_cases/math_transforms_drafts.md) (14 drafted), [Math spline ownership](missing_test_cases/math_spline_drafts.md) (45 drafted), [Math FFT and convolution](missing_test_cases/math_spectral_drafts.md) (41 drafted), [Math roll allocation](missing_test_cases/math_roll_allocation_drafts.md) (17 drafted), [Math roll expressions and helpers](missing_test_cases/math_roll_boundaries_drafts.md) (27 drafted), [Math integer classification](missing_test_cases/math_integer_drafts.md) (1 drafted), [Math statistics](missing_test_cases/math_statistics_drafts.md) (13 drafted), [Math automatic differentiation failures](missing_test_cases/math_ad_faults_drafts.md) (23 drafted), [Math automatic differentiation results](missing_test_cases/math_ad_results_drafts.md) (16 drafted), [Math automatic differentiation guards](missing_test_cases/math_ad_guards_drafts.md) (40 drafted), [Math dual number proxy](missing_test_cases/math_proxy_drafts.md) (18 drafted), [Math owner locks](missing_test_cases/math_transfer_drafts.md) (19 drafted), [Math single locks and transforms](missing_test_cases/math_unary_drafts.md) (30 drafted), [Math binary lock errors](missing_test_cases/math_binary_drafts.md) (45 drafted), [Geometry lock tracker](missing_test_cases/geometry_tracker_drafts.md) (2 drafted), [CLI completion](missing_test_cases/cli_completion_drafts.md) (3 drafted), [API TLS copy](missing_test_cases/api_copy_drafts.md) (1 drafted), [API signing contracts](missing_test_cases/api_signing_drafts.md) (24 drafted), [API retry loopback](missing_test_cases/api_retry_drafts.md) (4 drafted), [API streaming and metrics](missing_test_cases/api_metrics_drafts.md) (31 drafted), [API promise and async](missing_test_cases/api_async_drafts.md) (42 drafted), [API TLS owner failures](missing_test_cases/api_owner_failures_drafts.md) (11 drafted), [API core owners](missing_test_cases/api_core_drafts.md) (45 drafted), [API TLS wrappers](missing_test_cases/api_tls_wrappers_drafts.md) (28 drafted), [API TLS owner boundaries](missing_test_cases/api_tls_owner_drafts.md) (38 drafted), [API plain requests](missing_test_cases/api_plain_drafts.md) (13 drafted), [API pool allocation failures](missing_test_cases/api_pool_allocations_drafts.md) (2 drafted), [API pool transfers](missing_test_cases/api_pool_transfers_drafts.md) (18 drafted), [API pool guards](missing_test_cases/api_pool_guards_drafts.md) (23 drafted), [API request arguments](missing_test_cases/api_arguments_drafts.md) (82 drafted), [API receiver guards](missing_test_cases/api_receiver_drafts.md) (42 drafted), [Application login and signal transactions](missing_test_cases/application_transactions_drafts.md) (20 drafted), [Application scratch cleanup](missing_test_cases/application_scratch_drafts.md) (3 drafted), [Application session and audit queries](missing_test_cases/application_queries_drafts.md) (15 drafted), [Application accounts and approvals](missing_test_cases/application_accounts_drafts.md) (21 drafted), [Application service resource boundaries](missing_test_cases/application_service_resources_drafts.md) (21 drafted), [Application service transitions](missing_test_cases/application_service_transitions_drafts.md) (32 drafted), [Application service receiver guards](missing_test_cases/application_service_guards_drafts.md) (66 drafted), [Application settings transitions](missing_test_cases/application_settings_transitions_drafts.md) (57 drafted), [Application settings receiver guards](missing_test_cases/application_settings_guards_drafts.md) (34 drafted), [PThread lock tracking](missing_test_cases/pthread_tracking_drafts.md) (22 drafted), [PThread native rwlock boundaries](missing_test_cases/pthread_native_drafts.md) (17 drafted), [PThread rwlock and buffer outcomes](missing_test_cases/pthread_buffers_drafts.md) (44 drafted), [PThread synchronization outcomes](missing_test_cases/pthread_synchronization_drafts.md) (12 drafted), [PThread condition variable boundaries](missing_test_cases/pthread_condition_drafts.md) (24 drafted), [PThread cancel forwarding](missing_test_cases/pthread_cancel_drafts.md) (2 drafted), [PThread thread start](missing_test_cases/pthread_start_drafts.md) (5 drafted), [PThread join and detach](missing_test_cases/pthread_joins_drafts.md) (13 drafted), [PThread async submission](missing_test_cases/pthread_async_drafts.md) (3 drafted), [PThread workspace lifetime](missing_test_cases/pthread_workspace_drafts.md) (9 drafted), [PThread mutex utilities](missing_test_cases/pthread_mutex_drafts.md) (7 drafted), [PThread atomic and current thread utilities](missing_test_cases/pthread_utilities_drafts.md) (13 drafted), [Storage disk failures](missing_test_cases/storage_disk_drafts.md) (5 drafted), [Storage worker transitions](missing_test_cases/storage_workers_drafts.md) (14 drafted), [Storage mutex setup](missing_test_cases/storage_mutex_drafts.md) (9 drafted), [Storage transaction staging](missing_test_cases/storage_staging_drafts.md) (4 drafted), [Storage transfer faults](missing_test_cases/storage_transfer_faults_drafts.md) (6 drafted), [Storage replication and counter transactions](missing_test_cases/storage_listeners_drafts.md) (15 drafted), [Storage persistence boundaries](missing_test_cases/storage_persistence_drafts.md) (8 drafted), [Storage snapshot boundaries](missing_test_cases/storage_snapshots_drafts.md) (10 drafted), [Storage local operations](missing_test_cases/storage_local_drafts.md) (16 drafted), [Storage transaction inputs](missing_test_cases/storage_transaction_inputs_drafts.md) (14 drafted), [Storage store transitions](missing_test_cases/storage_store_transitions_drafts.md) (15 drafted), [Storage entry transitions](missing_test_cases/storage_entry_transitions_drafts.md) (26 drafted), [Storage records and entry arguments](missing_test_cases/storage_records_drafts.md) (8 drafted), [Storage argument states](missing_test_cases/storage_arguments_drafts.md) (38 drafted), [Parser argument guards](missing_test_cases/parser_argument_drafts.md) (43 drafted), [Parser allocation and partial writes](missing_test_cases/parser_allocation_drafts.md) (21 drafted), [Parser owner states](missing_test_cases/parser_owner_drafts.md) (45 drafted), [Parser I/O and assignment](missing_test_cases/parser_io_drafts.md) (25 drafted), [Parser HTTP backends](missing_test_cases/parser_http_drafts.md) (40 drafted), [Parser local backends](missing_test_cases/parser_local_drafts.md) (53 drafted), [Parser schemas and reports](missing_test_cases/parser_schema_drafts.md) (73 drafted), [Parser DOM operations](missing_test_cases/parser_dom_drafts.md) (44 drafted), [Logger workers](missing_test_cases/logger_worker_drafts.md) (9 drafted), [Logger files](missing_test_cases/logger_file_drafts.md) (24 drafted), [Logger remote sinks](missing_test_cases/logger_remote_drafts.md) (12 drafted), [Logger dispatch](missing_test_cases/logger_dispatch_drafts.md) (16 drafted), [Logger contention](missing_test_cases/logger_contention_drafts.md) (6 drafted), [Logger formatting](missing_test_cases/logger_format_drafts.md) (24 drafted), [Logger lifetime failures](missing_test_cases/logger_lifetime_drafts.md) (8 drafted), [Logger instance locks](missing_test_cases/logger_instance_drafts.md) (33 drafted), [Logger record mutexes](missing_test_cases/logger_mutex_drafts.md) (40 drafted), [Logger transitions](missing_test_cases/logger_transition_drafts.md) (24 drafted), [Logger arguments](missing_test_cases/logger_argument_drafts.md) (36 drafted), [DUMB playback](missing_test_cases/dumb_playback_drafts.md) (27 drafted), [DUMB rendering](missing_test_cases/dumb_render_drafts.md) (42 drafted), [DUMB console, controls and files](missing_test_cases/dumb_io_drafts.md) (27 drafted), [DUMB audio and WAV](missing_test_cases/dumb_audio_drafts.md) (77 drafted), [JSON bridge and serialization](missing_test_cases/json_bridge_drafts.md) (16 drafted), [JSON tree helpers and free I/O](missing_test_cases/json_tree_drafts.md) (32 drafted), [JSON document lifecycle](missing_test_cases/json_document_drafts.md) (44 drafted), [JSON document locks and I/O](missing_test_cases/json_document_io_drafts.md) (39 drafted), [JSON streaming](missing_test_cases/json_stream_drafts.md) (28 drafted), [JSON schema and migrations](missing_test_cases/json_schema_drafts.md) (24 drafted), [RNG engine and wrappers](missing_test_cases/rng_provider_drafts.md) (16 drafted), [RNG core](missing_test_cases/rng_core_drafts.md) (23 drafted), [RNG deck and loot](missing_test_cases/rng_owner_drafts.md) (134 drafted), [RNG stream lifecycle](missing_test_cases/rng_stream_drafts.md) (28 drafted), [RNG samplers](missing_test_cases/rng_sampler_drafts.md) (68 drafted), [RNG distributions and split seeds](missing_test_cases/rng_numeric_drafts.md) (42 drafted), [HTML documents](missing_test_cases/html_document_drafts.md) (96 drafted)

**Verified batches**  [Compatebility macOS rendering](missing_test_cases/compat_render_drafts.md) (8 verified), [HTML trees and writers](missing_test_cases/html_tree_batch.md) (74 verified and two existing tests strengthened), [ReadLine complete index](missing_test_cases/readline_final_batch.md) (41 further cases, 214 verified overall), [ReadLine state and registry](missing_test_cases/readline_state_batch.md) (102 verified and one existing test strengthened), [ReadLine scripted input](missing_test_cases/readline_script_batch.md) (45 verified and four fixture repairs), [ReadLine Unicode helpers](missing_test_cases/readline_unicode_batch.md) (26 verified), [GetNextLine file wrappers](missing_test_cases/get_next_line_wrapper_batch.md) (18 verified), [GetNextLine read failures](missing_test_cases/get_next_line_read_batch.md) (7 verified), [GetNextLine cache](missing_test_cases/get_next_line_cache_batch.md) (13 verified plus two support cases), [GetNextLine files](missing_test_cases/get_next_line_file_batch.md) (29 verified), [GetNextLine streams](missing_test_cases/get_next_line_stream_batch.md) (29 verified), [Time parser](missing_test_cases/time_parser_batch.md) (25 verified), [Time owners](missing_test_cases/time_owner_batch.md) (66 verified), [Time display](missing_test_cases/time_display_batch.md) (13 verified), [Timer, FPS and wall clock](missing_test_cases/time_pacing_batch.md) (27 verified), [Clock and timezone](missing_test_cases/time_clock_batch.md) (29 verified), [Time calendar](missing_test_cases/time_calendar_batch.md) (18 verified), [Time trace](missing_test_cases/time_trace_batch.md) (13 verified), [GPGR windows](missing_test_cases/gpgr_window_batch.md) (39 verified), [GPGR shaders and loader](missing_test_cases/gpgr_shader_batch.md) (8 verified), [Scripting](missing_test_cases/scripting_batch.md) (151 verified), [Observability](missing_test_cases/observability_batch.md) (87 verified), [Native entropy](missing_test_cases/compat_entropy_batch.md) (18 verified), [Socket adapters](missing_test_cases/compat_socket_batch.md) (20 verified), [CrossProcess and compatibility wrappers](missing_test_cases/cross_process_batch.md) (48 verified), [Software windows](missing_test_cases/compat_render_batch.md) (20 verified, eight open for macOS), [Sound devices](missing_test_cases/compat_sound_batch.md) (20 verified, ten pending macOS), [Native input controls](missing_test_cases/compat_controls_batch.md) (22 verified, four pending macOS), [Stack traces and syslog](missing_test_cases/compat_diagnostics_batch.md) (37 verified, three pending macOS), [Thread waits and wakes](missing_test_cases/compat_wait_batch.md) (23 verified, 16 pending native runs), [Terminal I/O](missing_test_cases/compat_terminal_batch.md) (30 verified), [Time and service](missing_test_cases/compat_time_service_batch.md) (36 verified), [Mapped storage and system queries](missing_test_cases/compat_mapped_query_batch.md) (44 verified and five awaiting macOS), [Environment variable helpers](missing_test_cases/compat_environment_batch.md) (six planned and one additional), [File I/O and memory protection](missing_test_cases/compat_io_batch.md) (31 planned, three additional and one duplicate reconciled), [Canonical paths and translation](missing_test_cases/compat_paths_batch.md) (19 planned and three additional), [Directory and temporary paths](missing_test_cases/compat_directory_batch.md) (29 verified and one pending native execution), [File metadata and mutations](missing_test_cases/compat_file_ops_batch.md) (38 planned and three additional), [Native watcher](missing_test_cases/compat_file_watch_batch.md) (16 verified and four simulation-only), [File resolution](missing_test_cases/file_resolution_batch.md) (6 and one duplicate reconciled), [Watcher workers](missing_test_cases/file_watch_worker_batch.md) (11), [File watcher and copy](missing_test_cases/file_watch_copy_batch.md) (64), [File public API](missing_test_cases/file_public_implementation_batch.md) (40 including two POSIX-only), [File](missing_test_cases/file_implementation_batch.md) (44 planned and three splits), [Filesystem](missing_test_cases/filesystem_implementation_batch.md) (79), [Regex](missing_test_cases/regex_implementation_batch.md) (71 new and one standalone), [System_utils regressions](missing_test_cases/system_utils_implementation_batch.md) (128 plus eight locale cases listed separately), [Advanced and System_utils locale](missing_test_cases/advanced_case_index.md) (82 and eight), [Analytics](missing_test_cases/analytics_implementation_batch.md) (173 planned and one additional), [Buffer](missing_test_cases/buffer_implementation_batch.md) (219 planned and two additional), [Command](missing_test_cases/command_implementation_batch.md) (28 planned and three corrections), [Compression](missing_test_cases/compression_implementation_batch.md) (124 and 17 corrections), [Config](missing_test_cases/config_implementation_batch.md) (119 and two coverage repairs), [Debug](missing_test_cases/debug_implementation_batch.md) (24), [Encoding](missing_test_cases/encoding_implementation_batch.md) (105 and five corrections), [Printf](missing_test_cases/printf_implementation_batch.md) (69 planned, one additional and one correction), [Sink](missing_test_cases/sink_implementation_batch.md) (13), [URI](missing_test_cases/uri_implementation_batch.md) (93 and three earlier tests strengthened), [Voxel](missing_test_cases/voxel_implementation_batch.md) (710 planned and eight corrections).

**Game and CardGame progress**  The [CardGame tracker](missing_test_cases/cardgame_module_review.md) records all 990 planned cases and seven corrections complete. The [1,000-test batch](missing_test_cases/game_cardgame_1000_implementation_batch.md) covers 598 Game cases, two remaining CardGame tests and 400 additional gameplay tests. The [second batch](missing_test_cases/game_cardgame_second_1000_implementation_batch.md) adds 57 planned Game cases, 143 graph tests and 800 additional CardGame tests. [Game](missing_test_cases/game_module_review.md) now has 1,421 of 1,425 planned cases implemented after the [spatial and inventory batch](missing_test_cases/game_spatial_inventory_regression_batch.md). The original totals below describe audit scope.

**Original grouped review snapshot — 2026-12-05 (pre-atomic expansion).** This report counts independently assertable lifecycle or other behavior scenarios recorded in the 11 module ledgers. It is not a count of all possible tests, registered test functions, assertions, or test executions. The main rollup covers all 53 `Libft/Modules` directories; lifecycle class census coverage remains incomplete.

## Count method and status meanings

A row is one independently assertable method/state/input/failure scenario. `COVERED` requires an inspected existing test body asserting that behavior. `MISSING` means a contract-backed scenario has no equivalent assertion in the reviewed test bodies. `DRAFTED` means an actual new `FT_TEST` body is present in the worktree but has not been run. `PROVISIONAL` means an expected contract, seam, scope, or evidence match still needs verification. These labels describe this original grouped review only; `COVERED` does not mean a whole API is covered, and `MISSING` is not a claim of a defect.

## Atomic census tracking

The separately tracked atomic expansion and reconciliation status is in [missing_test_atomic_census.md](missing_test_atomic_census.md). It keeps the original grouped 239/140 missing counts separate and imports no candidate subtotal until parent replacement, evidence, and overlap checks are complete.

The [missing-test scope completion matrix](missing_test_scope_matrix.md) tracks declaration inventory, body-level evidence, and remaining scope for every `Libft/Modules` directory.

## Test authoring and atomic expansion

Organize implementation work in module/class batches, but give each independently runnable behavior its own `FT_TEST`: split by distinct behavior, lifecycle operation/state transition, or failure site. Multiple assertions may stay together when they verify the same behavior. The current 750-scenario report is an original grouped snapshot, not an atomic registration count; its 239 overall MISSING and 140 lifecycle MISSING totals are pre-expansion counts and must be recomputed as grouped rows are split. Do not combine independent new scenarios into one test body as a batching strategy.

## Original grouped snapshot totals

| Scope | Lifecycle scenarios | Other scenarios | Total |
|---|---:|---:|---:|
| Original 11-ledger baseline | 378 | 365 | 743 |
| Confirmed lifecycle additions from secondary passes | 8 | 0 | 8 |
| Raw ledger rows after additions | 386 | 365 | 751 |
| Known duplicate removed: File / Compatebility file-watch lifecycle | -1 | 0 | -1 |
| **Distinct scenarios in original grouped snapshot** | **385** | **365** | **750** |

| Status in original grouped snapshot, after the corrections described below | Scenarios |
|---|---:|
| COVERED | 360 |
| MISSING | 239 |
| DRAFTED (present, unrun) | 22 |
| PROVISIONAL | 129 |
| **Total** | **750** |

| Scenario category | COVERED | MISSING | DRAFTED | PROVISIONAL | Total |
|---|---:|---:|---:|---:|---:|
| Lifecycle baseline after known duplicate removal | 171 | 132 | 20 | 54 | 377 |
| Confirmed lifecycle additions | 0 | 8 | 0 | 0 | 8 |
| **Lifecycle original grouped total** | **171** | **140** | **20** | **54** | **385** |
| Other behavior (no current additions) | 189 | 99 | 2 | 75 | 365 |
| **Overall original grouped total** | **360** | **239** | **22** | **129** | **750** |

These historical scenario rows count independently assertable behaviors, not runnable test functions. The drafted Buffer lifecycle example currently checks initialize, destroy, repeated destroy, and reuse in one registration, while invalid-call abort expectations are in a separate body; this illustrates why the original row count differs from the registration count, not a pattern for future test writing. The Buffer repeated-initialize row remains PROVISIONAL because its post-abort state assertion is not valid for the native Windows abort helper. The 22 drafted scenarios map to 19 existing, unrun `FT_TEST` registrations in this snapshot.

The eight additional MISSING lifecycle scenarios are separately traceable: Game 3 (`GAME-L11`–`GAME-L13`); Networking 1 (`ft_http_server` duplicate initialize); API 2 (`api_streaming_handler` and `api_retry_policy` duplicate initialize); Storage 2 (`kv_store_entry` destroy/reuse and copy/move state). These additions came from secondary body/declaration reviews and are not included in the original 743-row raw ledger baseline.

## Evidence, status corrections, and limits

The module ledgers below contain case IDs, method/state, expected assertion, and test/source evidence. Their row details are included in the appendices. I normalized the rollup where the ledgers overstated certainty: Math `MATH-13/14` are PROVISIONAL because no new test body exists; CLI `CLI-06/07` are PROVISIONAL because absence was based on name search; six CardGame lifecycle rows with unspecified post-destroy results (`CARDGAME-L05`, `L07`–`L11`) are PROVISIONAL; DataBuffer self-source (`CPP-L23`) is PROVISIONAL because self-move is covered but self-copy remains unchecked; `ft_bitset` lifecycle/bounds (`CPP-L31`) is COVERED by the inspected body evidence; `CPP-L12` is PROVISIONAL pending a deterministic nested rollback seam, `CPP-L14` is MISSING after stream state review, and `TPL-L17`/`TPL-O10` are COVERED by pointer failure/retry bodies; the foundations follow-up adds two Errno boundary scenarios. Protocol rows NET-04, NET-08, NET-10, API-03, CMD-04, and CMD-05 moved from PROVISIONAL to MISSING after implementation-contract review; parsing PAR-10 also moved from PROVISIONAL to MISSING after body review. Resource cases CMA-G02 (narrowed to aligned allocation), SU-G01, SU-G02, and TH-G02 moved from PROVISIONAL to MISSING after evidence review. Services moved 11 provisional rows to missing and STO-L6 from missing to provisional. Foundations now includes the method-level Basic/Errno revisions (73 cases total). Confirmed secondary findings and reported net additions are lower bounds until remaining classes and contracts receive method-level review.

One same-scenario overlap is removed from the total: `FS-L-04` and `COMP-C02` both describe the same file-watch allocation retry/stop/restart lifecycle, canonically assigned to Compatebility. Other broad and cross-prefix ledgers may still contain untraced overlap; the count is a bounded working total. In particular, do not add registrations or heuristic class-census mentions to scenario totals.

The lifecycle census is heuristic: **100 of 388 class-name candidates are literal name mentions** in count ledgers. A name mention does not prove lifecycle coverage; the remaining census is not a verified list of missing tests. Substantive class-by-class lifecycle review remains incomplete, so the final backlog can grow.

## Lexical FT_TEST registrations

A source scan found **7,939 lexical `FT_TEST` invocations** under `Libft/Test/**/*.cpp`: 7,937 under `Libft/Test/Test` and 2 at `Libft/Test` root. These have **7,892 distinct names**; 45 names have duplicate source definitions, accounting for 47 extra invocations. This is a lexical source count, not the native Windows runtime registration count; conditional compilation, source selection, and platform determine what is linked. The scenario ledger count is a separate unit.

## 53-module original grouped rollup

`Baseline L/O` are lifecycle and other scenario rows from the 11 ledgers before the secondary additions. `Added L/O` are confirmed secondary cases. The File row excludes its duplicate file-watch scenario, which is retained under Compatebility.

| Module | Baseline lifecycle | Baseline other | Baseline total | Added lifecycle | Added other | Bounded total |
|---|---:|---:|---:|---:|---:|---:|
| Advanced | 0 | 13 | 13 | 0 | 0 | 13 |
| Analytics | 7 | 3 | 10 | 0 | 0 | 10 |
| API | 7 | 6 | 13 | 2 | 0 | 15 |
| Application | 8 | 3 | 11 | 0 | 0 | 11 |
| Basic | 0 | 11 | 11 | 0 | 0 | 11 |
| BMP | 6 | 8 | 14 | 0 | 0 | 14 |
| Buffer | 12 | 8 | 20 | 0 | 0 | 20 |
| CardGame | 17 | 8 | 25 | 0 | 0 | 25 |
| CLI | 0 | 11 | 11 | 0 | 0 | 11 |
| CMA | 0 | 4 | 4 | 0 | 0 | 4 |
| Command | 5 | 6 | 11 | 0 | 0 | 11 |
| Compatebility | 4 | 2 | 6 | 0 | 0 | 6 |
| Compression | 4 | 7 | 11 | 0 | 0 | 11 |
| Config | 3 | 5 | 8 | 0 | 0 | 8 |
| CPP_class | 37 | 11 | 48 | 0 | 0 | 48 |
| CrossProcess | 7 | 7 | 14 | 0 | 0 | 14 |
| Crypto | 7 | 4 | 11 | 0 | 0 | 11 |
| CSV | 9 | 8 | 17 | 0 | 0 | 17 |
| Debug | 0 | 8 | 8 | 0 | 0 | 8 |
| DUMB | 12 | 13 | 25 | 0 | 0 | 25 |
| Encoding | 0 | 8 | 8 | 0 | 0 | 8 |
| Encryption | 5 | 5 | 10 | 0 | 0 | 10 |
| Errno | 0 | 7 | 7 | 0 | 0 | 7 |
| File | 3 | 5 | 8 | 0 | 0 | 8 |
| Filesystem | 3 | 4 | 7 | 0 | 0 | 7 |
| Game | 10 | 5 | 15 | 3 | 0 | 18 |
| Geometry | 7 | 6 | 13 | 0 | 0 | 13 |
| GetNextLine | 14 | 8 | 22 | 0 | 0 | 22 |
| GPGR | 9 | 9 | 18 | 0 | 0 | 18 |
| HTML | 8 | 5 | 13 | 0 | 0 | 13 |
| JSon | 10 | 9 | 19 | 0 | 0 | 19 |
| Logger | 10 | 4 | 14 | 0 | 0 | 14 |
| Math | 9 | 5 | 14 | 0 | 0 | 14 |
| Networking | 10 | 6 | 16 | 1 | 0 | 17 |
| Observability | 7 | 2 | 9 | 0 | 0 | 9 |
| Parser | 10 | 9 | 19 | 0 | 0 | 19 |
| PThread | 3 | 1 | 4 | 0 | 0 | 4 |
| Printf | 3 | 9 | 12 | 0 | 0 | 12 |
| ReadLine | 4 | 5 | 9 | 0 | 0 | 9 |
| Regex | 2 | 7 | 9 | 0 | 0 | 9 |
| RNG | 4 | 6 | 10 | 0 | 0 | 10 |
| SCMA | 6 | 3 | 9 | 0 | 0 | 9 |
| Scripting | 7 | 13 | 20 | 0 | 0 | 20 |
| Sink | 1 | 4 | 5 | 0 | 0 | 5 |
| Storage | 6 | 5 | 11 | 2 | 0 | 13 |
| System_utils | 3 | 2 | 5 | 0 | 0 | 5 |
| Template | 35 | 28 | 63 | 0 | 0 | 63 |
| Threading | 5 | 4 | 9 | 0 | 0 | 9 |
| Time | 3 | 5 | 8 | 0 | 0 | 8 |
| URI | 2 | 4 | 6 | 0 | 0 | 6 |
| Voxel | 13 | 10 | 23 | 0 | 0 | 23 |
| XML | 10 | 8 | 18 | 0 | 0 | 18 |
| YAML | 10 | 8 | 18 | 0 | 0 | 18 |
| **Total** | **377** | **365** | **742** | **8** | **0** | **750** |

*The 743-row raw source-ledger baseline includes the File watch row; the module rollup assigns that scenario to Compatebility and removes it from File, hence the 742 baseline module sum above.*

## Detailed scenario evidence

The bullets below are normalized from the module ledgers. Cross-reference-only `TPL-L36` is omitted because it points to `CPP-L30`; duplicate file-watch `FS-L-04` is omitted because `COMP-C02` is its canonical Compatebility entry. Status corrections listed above are applied to these copies. Each bullet preserves the author’s case ID and evidence/expected-result notes.

### Codec
#### Crypto
##### Lifecycle
- **CRY-L01 — COVERED.** `crypto_sha256.update/final`, fresh object; `test_crypto_sha256.cpp::test_crypto_sha256_lifecycle_and_invalid_calls` / Fresh uninitialized context rejects update/final with `FT_ERR_NOT_INITIALISED`.
- **CRY-L02 — COVERED.** `crypto_sha256.initialize/update/final`; same test / initialize succeeds; null nonempty update rejects, zero-length null update succeeds, final succeeds.
- **CRY-L03 — COVERED.** `crypto_sha256.final/test_state_is_wiped`; same test / final wipes internal state and second final/update reject as not initialized.
- **CRY-L04 — COVERED.** `crypto_sha256.destroy`; same test / destroy after final succeeds.
- **CRY-L05 — PROVISIONAL.** `crypto_sha256._initialised_state` construction/initialize/destroy; private field in `crypto_primitives.hpp`; no direct test accessor observed / Assert state transitions `0 -> 2 -> 1` and that destroy clears/wipes state; existing test asserts behavioral guards/wipe but not exact lifecycle state values; exact state visibility or a supported test seam needs confirmation.
- **CRY-L06 — MISSING.** `crypto_sha256.initialize` after destroy; `test_crypto_sha256.cpp` lifecycle test / Destroy then initialize succeeds and a known digest can be finalized; current lifecycle test ends after destroy.
- **CRY-L07 — MISSING.** `crypto_sha256.move`; `crypto_primitives.hpp` / Moving an initialized context transfers a usable digest state; source becomes destroyed and can be reinitialized/destroyed. No matching move assertion found under `test_crypto*.cpp`.
##### Other
- **CRY-O01 — COVERED.** `crypto_sha256.update`/padding lengths; `test_crypto_boundaries.cpp::test_crypto_sha256_length_boundaries_and_lifecycle` / One-shot and incremental digests agree over 1, 55, 56, 63, 64, 65, 127, 128, 129 byte inputs; post-final use rejects.
- **CRY-O02 — COVERED.** `crypto_derive_session_keys`; `test_crypto_session.cpp::test_crypto_session_binds_length_delimited_fields_peer_and_role` / Length-delimited transcript, peer key, and client/server role each bind the send key.
- **CRY-O03 — COVERED.** Session key derivation overlap; `test_crypto_session.cpp::test_crypto_session_rejects_overlapping_buffers_without_mutation` (also inspect `test_crypto_boundaries.cpp`) / Rejected overlapping buffers leave sentinels unchanged.
- **CRY-O04 — PROVISIONAL.** `crypto_derive_session_keys` invalid enum role and each individual output/input alias; `crypto_session.hpp` / Reject invalid role / every remaining alias before changing any output. Existing session tests cover role distinction and some overlap cases; inspect exact alias matrix and enum validation before adding.

#### Encryption
##### Lifecycle
- **ENC-L01 — COVERED.** `encryption_aead_context.initialize` and operation state; `test_encryption_aead_copy_move.cpp::test_encryption_aead_validates_lengths_and_recovers_from_invalid_arguments` / Context initializes, accepts encryption configuration, operations succeed after invalid-argument failures.
- **ENC-L02 — COVERED.** AEAD context transition after finalize; same test / Reinitialize encrypt configuration after finalize and finalize again succeeds.
- **ENC-L03 — MISSING.** `encryption_aead_context._initialised_state` fresh/init/destroy; `encryption_aead_context.hpp` / Assert exact `0 -> 2 -> 1` transitions and repeated destroy behavior; tests inspected did not assert this class's lifecycle state directly.
- **ENC-L04 — MISSING.** `encryption_aead_context.move`; `encryption_aead_context.hpp` / Move initialized context, assert destination can continue/finalize, source is destroyed and can reinitialize. No context move FT_TEST found; `test_encryption_aead.cpp` move assertions apply to `api_tls_client`, not AEAD context.
- **ENC-L05 — PROVISIONAL.** `encryption_aead_context.initialize(copy/rvalue)`, `destroy/reset`; `encryption_aead_context.hpp` / Verify reset/destroy idempotence and copy/rvalue initialization state. Check `test_encryption_aead.cpp` full source and OpenSSL build guards for any direct context coverage before adding.
##### Other
- **ENC-O01 — COVERED.** One-shot AEAD encrypt/decrypt and bad tag; `test_encryption_aead_copy_move.cpp::test_encryption_aead_default_iv_known_answer_and_bad_tag_cleanup` / Known ciphertext/tag match; bad-tag decrypt returns false and clears only plaintext span, preserving guard bytes.
- **ENC-O02 — COVERED.** `update_aad/update/finalize`, oversized lengths and invalid pointers; `test_encryption_aead_copy_move.cpp::test_encryption_aead_validates_lengths_and_recovers_from_invalid_arguments` / Oversize length and null output reject, output length stays zero on rejection, subsequent valid update/finalize/decrypt succeeds.
- **ENC-O03 — COVERED.** Independent thread-safe contexts and toggles; `test_encryption_aead_copy_move.cpp::test_encryption_aead_thread_safe_contexts_have_independent_mutexes`, `...thread_safety_toggle_round_trip` / Second context operation progresses while first mutex is held; enable/disable/re-enable retains valid operation.
- **ENC-O04 — PROVISIONAL.** AEAD provider/native failure after partial update; `Encryption_aead_context::{update,finalize,set_tag}` / Inject provider failure after partial output; assert failure result, output-length/output clearing per contract, then reset/reinitialize succeeds. Verify available hook reaches this precise provider failure first.
- **ENC-O05 — PROVISIONAL.** RSA key-generation native/allocation failures; `Encryption_rsa.cpp`, `test_encryption_rsa.cpp` / Deterministic injected generation failure returns documented errno and leaves output keys null/unchanged. Existing RSA cases cover null output, modular inverse failure, errno success, limits and round-trip; native seam was not established.

#### Compression
##### Lifecycle
- **CMP-L01 — COVERED.** `t_compress_stream_options.initialize/enable/disable/destroy`; `test_compression_stream.cpp::test_compress_stream_options_thread_safety_transitions_are_safe` / initialize, safety enable, concurrent enable/disable/access and destroy all succeed.
- **CMP-L02 — COVERED.** `t_compress_stream_options.disable/enable/destroy`; `...test_compress_stream_options_disable_thread_safety_releases_mutex` / Mutex pointer is allocated, nulled on disable, recreated on enable, then destroy succeeds.
- **CMP-L03 — MISSING.** `t_compress_stream_options._initialised` state transitions; `compression.hpp`, `test_compression_stream.cpp` / Assert initial/uninitialized, initialized, destroyed states and use-after-destroy guard for one accessor. Current tests validate method results and mutex, not exact state field/guards.
- **CMP-L04 — PROVISIONAL.** `t_compress_stream_options.destroy` repeated and initialize-after-destroy; `compression.hpp` / Confirm lifecycle contract and assert idempotent destroy/reinitialize defaults if supported. Existing bodies only destroy once.
##### Other
- **CMP-O01 — COVERED.** Memory compression/decompression size bounds; `test_compression.cpp::test_compress_rejects_oversize_input`, `test_decompress_rejects_oversize_payload` / Oversized input rejected with expected errno.
- **CMP-O02 — COVERED.** `ft_decompress` allocation failure; `test_compression_memory.cpp::test_ft_decompress_vector_to_string_reports_allocator_failure` / Allocator failure reported and destination string retained.
- **CMP-O03 — COVERED.** Deflate stream native init/read/process/write/exhaustion failures; `test_compression_stream.cpp::test_ft_compress_stream_reports_*` cases / Injected failures report expected errno/status; distinct init, read, deflate, buffer exhaustion, write sites are present.
- **CMP-O04 — COVERED.** Inflate stream native init/read/process/truncation/trailing/write failures; `test_compression_stream.cpp::test_ft_decompress_stream_reports_*` cases / Injected/invalid streams fail with expected status; truncated/trailing data rejected.
- **CMP-O05 — MISSING.** Deflate failure cleanup then valid retry; `Compression_stream.cpp`, hooks in `compression_stream_test_hooks.hpp` / After injected deflate/native failure, reset hook and call valid compression; success proves no stale stream/global hook state. Failure tests inspected assert error but not a following valid call per each failure class.
- **CMP-O06 — MISSING.** Inflate failure cleanup then valid retry; same files / After injected inflate/native failure, a valid stream call succeeds and outputs expected bytes.
- **CMP-O07 — PROVISIONAL.** Vector/string memory codec allocation-failure sweep and destination rollback; `test_compression_memory.cpp` / Sweep allocation limits through each reserve/resize point and assert unchanged destination plus retry success. Only decompression-to-string allocator failure was observed; transactional guarantee and reachable fail points need confirmation.

#### Encoding
##### Other
- **ENO-O01 — COVERED.** Base64url caller-buffer encode/decode capacity; `test_encoding.cpp::test_encoding_base64url_caller_buffer_checks_capacity` / One-short buffer rejects without changing encoded/decoded bytes; exact fit succeeds; failed decode output size is zero; guard byte is preserved.
- **ENO-O02 — COVERED.** Hex caller-buffer capacity under allocator cap; `test_encoding.cpp::test_encoding_hex_caller_buffer_checks_capacity` / Short buffer rejects and leaves output untouched; exact fit succeeds even with CMA cap, proving no hidden allocation.
- **ENO-O03 — COVERED.** Base32 tails/case/padding and invalid tail bits; `test_encoding_base32.cpp::test_encoding_base32_roundtrip_full_groups_and_each_tail`, `...lowercase_unpadded_and_invalid_tail_bits` / Full groups and all short tails round-trip; invalid unused bits reject.
- **ENO-O04 — COVERED.** UTF-8 validation span/error contract; `test_encoding.cpp::test_encoding_utf8_validate_keeps_span_and_error_contract` / Span semantics and error state remain as asserted for valid/invalid input.
- **ENO-O05 — COVERED.** UTF-8 codepoint iteration; `test_encoding.cpp::test_encoding_utf8_next_codepoint_iterates` / Valid multibyte string yields expected codepoints and advances index.
- **ENO-O06 — MISSING.** `encoding_utf8_next_codepoint` malformed lead/truncated continuation/no advancement; `encoding.hpp`, `test_encoding.cpp` / Invalid sequence returns error without advancing index or changing codepoint output; existing tests cover valid iteration and validator failures, not this cursor/output atomicity.
- **ENO-O07 — MISSING.** Allocating Base32/hex/percent encoder/decoder CMA failure and `output_size` reset; `encoding.hpp`, `encoding.cpp` / Deterministic allocation failure returns null, sets documented error and leaves output size deterministic; existing encoding tests include valid/invalid data and caller-buffer allocator control, but no returned-buffer allocation failure found.
- **ENO-O08 — PROVISIONAL.** Base64url/hex exact-fit, one-short, empty/size-overflow matrix; `encoding_internal.hpp`, `encoding.cpp`, `test_encoding.cpp` / Verify all public `*_into` variants leave destination unchanged and size zero on failure for each capacity edge. Base64url and hex have targeted coverage; other buffer variants may be internal and not public.

#### BMP
##### Lifecycle
- **BMP-L01 — COVERED.** `bmp_image.move` from initialized source; `test_bmp.cpp::test_bmp_move_transfers_decoded_pixels` / Move succeeds, source `is_initialised()` is false and destination retains dimensions/pixels.
- **BMP-L02 — COVERED.** `bmp_image.move` with retained mutex then source destroy; `test_bmp.cpp::test_bmp_move_source_can_release_its_retained_mutex` / Move succeeds and source destroy clears retained mutex.
- **BMP-L03 — COVERED.** `bmp_image.destroy` then `resize_nearest`; `test_bmp.cpp::test_bmp_empty_resize_and_extreme_brightness` / Empty initialized object is destroyed; subsequent positive resize returns invalid argument.
- **BMP-L04 — MISSING.** `_initialised_state` default/init/destroy exact transition; `bmp.hpp`, `test_bmp.cpp` / Assert shared lifecycle states `0 -> 2 -> 1`; current tests assert observable `is_initialised`, not exact numeric state.
- **BMP-L05 — MISSING.** `bmp_image.move` source/destination state/reinitialize matrix; `bmp.hpp` / Assert exact source/destination state after move and source reinitialize/use; current move test checks source predicate and destination pixels only.
- **BMP-L06 — PROVISIONAL.** failed reinitialize of already initialized image; `bmp_image.initialize` / Determine whether prior pixels remain or object is cleared on malformed second load, then assert documented result. Existing malformed input tests use fresh objects.
##### Other
- **BMP-O01 — COVERED.** `initialize` malformed/truncated/oversized input; `test_bmp.cpp::test_bmp_rejects_truncated_and_oversized_inputs` / Truncation and caller max-size rejection are reported.
- **BMP-O02 — COVERED.** `initialize` dimension arithmetic; `test_bmp.cpp::test_bmp_rejects_dimension_overflow` / Dimension overflow rejected.
- **BMP-O03 — COVERED.** pixel coordinate/output pointer bounds; `test_bmp.cpp::test_bmp_rejects_invalid_pixel_coordinates_and_outputs` / Null output and x/y bounds rejected; valid pixel state unaffected by reads.
- **BMP-O04 — COVERED.** encoding size/pixel buffer bounds; `test_bmp.cpp::test_bmp_rejects_encode_buffer_errors`, `...encode_clears_padding_and_keeps_the_buffer_tail` / Invalid bit depth, undersized/null outputs rejected; successful encoding zeros row padding and preserves caller tail.
- **BMP-O05 — COVERED.** crop/resize content and bounds; `test_bmp.cpp::test_bmp_crops_and_resizes_pixels`, `...resize_matches_integer_reference_for_nonintegral_ratios` / Correct pixels and dimension results; out-of-range crop/zero resize reject.
- **BMP-O06 — MISSING.** allocation failure in `initialize_rgb`/`resize_nearest` rollback; `bmp.hpp`, `test_bmp.cpp` / Under CMA limit, failed replacement preserves original dimensions/pixels and is retryable. No image allocation failure FT_TEST found.
- **BMP-O07 — PROVISIONAL.** allocation failure in `crop`/file `save` open/write failure; `bmp.cpp`, `test_bmp.cpp` / Assert original image/output file handling only after confirming file hooks and atomicity contract; no test seam identified.
- **BMP-O08 — PROVISIONAL.** DIB pixel-offset plus padded row-stride overflow permutations; `bmp.cpp`, current malformed fixtures in `test_bmp.cpp` / Reject overflow/truncated edge fixtures without allocation or partial image. Existing malformed/dimension tests are substantial; inspect parser guards against exact remaining arithmetic cases before drafting.

#### Printf
##### Lifecycle
- **PRT-L01 — COVERED.** `pf_enable_thread_safety`; `test_printf_additional_coverage.cpp::test_pf_enable_thread_safety_idempotent` / Repeated enable succeeds.
- **PRT-L02 — COVERED.** `pf_disable_thread_safety`; `...test_pf_disable_thread_safety_without_enable_is_safe` / Disable before enable succeeds safely.
- **PRT-L03 — PROVISIONAL.** `pf_enable_thread_safety` allocation failure / retry; `printf.cpp`, `printf.hpp` / If mutex allocation has a deterministic hook, assert failure return and later successful enable/format; no failure seam established.
##### Other
- **PRT-O01 — COVERED.** `pf_snprintf` exact fit/truncation/zero size; `test_printf_snprintf.cpp` and `test_printf_additional_coverage.cpp` / Correct length, null termination, zero-size behavior, and untouched zero-size buffer.
- **PRT-O02 — COVERED.** `pf_vsnprintf` positional/native length formats and invalid specs; `test_printf_snprintf.cpp::test_pf_vsnprintf_preserves_literal_spans_and_positional_arguments`, `...uses_native_types_for_length_modifiers`, `...rejects_invalid_native_specifiers_before_output` / Output matches expected; invalid format rejects before output.
- **PRT-O03 — COVERED.** tmpfile/flush/tell native failures; `test_printf_snprintf.cpp::test_pf_snprintf_tmpfile_failure`, `...fflush_failure`, `...ftell_failure` / Failure reported; throwing tell hook clears output.
- **PRT-O04 — COVERED.** descriptor invalid/short write and `%n`; `test_printf_fprintf.cpp::test_pf_printf_fd_combines_spans_and_retries_short_writes`, `...failure_before_percent_n_leaves_count_untouched` / Short writes retried; failure before `%n` leaves count untouched.
- **PRT-O05 — COVERED.** custom specifier register/duplicate/null-handler/failure; `test_printf_additional_coverage.cpp` corresponding four tests / Valid handler formats, duplicates/null handler reject, handler error propagates.
- **PRT-O06 — COVERED.** allocation-limited snprintf/fprintf/fd formatting; `test_printf_stress_allocation.cpp` limit 1–6, no-leak, retry, repeated failure cases / Failure does not leak or stale state; reset permits success.
- **PRT-O07 — MISSING.** descriptor write failure after at least one emitted span before `%n`; `test_printf_fprintf.cpp` existing failure test only covers failure before `%n` / Fail after partial output; assert return/error, exact partial count policy, and whether later `%n` is untouched.
- **PRT-O08 — PROVISIONAL.** allocation failure after custom formatter emitted output; custom specifier plus `pf_snprintf` / Verify buffer termination and `%n` count after late handler/engine allocation failure. Existing stress cases cover regular/custom formatting and general allocation limits; check overlapping failure point before adding.
- **PRT-O09 — PROVISIONAL.** dynamic negative width/precision and saturation; `printf_snprintf.cpp`, parser implementation / Assert documented negative `*` and integer saturation rules without assuming libc behavior. Current tests cover unrepresentable width and missing positions, not all dynamic edge values.

### C++ and Template
#### CPP_class
##### Lifecycle
- **CPP-L01 — COVERED.** `ft_string::initialize()` from UNINITIALISED; default value/capacity invariants / `test_cpp_class_string_constructors_and_operators.cpp`
- **CPP-L02 — MISSING.** `initialize(const char*)`: null/empty/ordinary input; input failure leaves DESTROYED / `test_cpp_class_string_allocation_failure_paths.cpp`; empty/basic covered; failure destination-state assertion not explicit:
- **CPP-L03 — PROVISIONAL.** `initialize(count,char)`: zero, one, maximum representable count / overflow / `class_string.hpp`; (confirm accepted maximum and no earlier direct test)
- **CPP-L04 — COVERED.** `initialize(const ft_string&)`: source initialized, destination uninitialized / `test_cpp_class_string_assignment.cpp`
- **CPP-L05 — MISSING.** copy initialize: self-source no-op / `class_string.hpp:ft_string::initialize(const ft_string&)`
- **CPP-L06 — MISSING.** copy initialize: DESTROYED source propagates DESTROYED destination / `class_string.hpp`
- **CPP-L07 — MISSING.** copy initialize: already initialized destination is destroyed/replaced; cleanup errors honored / `class_string.hpp`
- **CPP-L08 — COVERED.** `initialize(ft_string&&)`: initialized source to uninitialized destination / `test_cpp_class_string_assignment.cpp`
- **CPP-L09 — MISSING.** move initialize: self-source no-op; source state/value afterward / `class_string.hpp`
- **CPP-L10 — COVERED.** `destroy()` from UNINITIALISED and DESTROYED; repeat destroy succeeds / `test_cpp_class_string_lifecycle_abort.cpp`
- **CPP-L11 — COVERED.** initialized `destroy()` then `initialize()` reuses object and resets members / `test_cpp_class_string_lifecycle_abort.cpp`
- **CPP-L12 — PROVISIONAL.** `ft_stringbuf::initialize(const ft_string&)`: initialized source; failed nested string setup rollback / `test_cpp_class_stringbuf_copy_move.cpp`; ordinary path ; nested failure state
- **CPP-L13 — MISSING.** `ft_stringbuf::move`: self, destroyed source, and initialized destination replacement / `test_cpp_class_stringbuf_copy_move.cpp`; ordinary copy/move ; these state branches
- **CPP-L14 — MISSING.** `ft_istream::initialize/destroy/move`: uninitialized/destroyed source and self move / `test_cpp_class_istream_copy_move.cpp`, `test_cpp_class_istream_thread_safety.cpp`
- **CPP-L15 — PROVISIONAL.** `ft_istringstream::initialize(string)`: invalid/empty input, failed subobject setup, retry after destroy / `test_cpp_class_istringstream_lifecycle.cpp`; existing named lifecycle tests; for ordinary path; rollback candidate
- **CPP-L16 — COVERED.** `ft_ofstream::initialize/destroy`: repeated init abort, destroy, reinitialize / `test_cpp_class_ofstream_lifecycle.cpp`; ordinary lifecycle
- **CPP-L16a — DRAFTED.** `ft_ofstream::move`: initialized self source is success/no-op and value/state remain valid / `test_cpp_class_ofstream_lifecycle.cpp:test_ft_ofstream_move_initialised_self_is_no_op`
- **CPP-L16b — DRAFTED.** `ft_ofstream::move`: DESTROYED source replaces initialized destination / `test_cpp_class_ofstream_lifecycle.cpp:test_ft_ofstream_move_destroyed_source_replaces_initialised_destination`
- **CPP-L16c — DRAFTED.** `ft_ofstream::move`: DESTROYED source into fresh destination / `test_cpp_class_ofstream_lifecycle.cpp:test_ft_ofstream_move_destroyed_source_to_fresh_destination`
- **CPP-L17 — COVERED.** `ft_file::initialize/open/close/destroy`: closed no-op, failed reopen preserves open file, reinit / `test_cpp_class_file_lifecycle.cpp`
- **CPP-L18 — COVERED.** `ft_file` copy/move into initialized/uninitialized/destroyed destination; self move; destroyed source / `test_cpp_class_file_copy_move.cpp`; explicitly tests these transitions
- **CPP-L19 — MISSING.** `ft_file_stream::initialize/destroy/move`: failed source/destination setup rollback / `class_file_stream.hpp`
- **CPP-L20 — COVERED.** `ft_fd_istream`: destroy uninitialized/destroyed is no-op; ordinary read/destroy/reinitialize lifecycle / `test_cpp_class_fd_istream_lifecycle.cpp`
- **CPP-L20a — DRAFTED.** `ft_fd_istream::move`: initialized self source is success/no-op / `test_cpp_class_fd_istream_lifecycle.cpp:test_cpp_class_fd_istream_move_initialised_self_is_no_op`
- **CPP-L20b — DRAFTED.** `ft_fd_istream::move`: DESTROYED source replaces initialized destination / `test_cpp_class_fd_istream_lifecycle.cpp:test_cpp_class_fd_istream_move_destroyed_source_replaces_initialised_destination`
- **CPP-L20c — DRAFTED.** `ft_fd_istream::initialize`: second initialize on initialized object aborts / `test_cpp_class_fd_istream_lifecycle.cpp:test_cpp_class_fd_istream_initialize_twice_aborts`
- **CPP-L21 — COVERED.** `ft_fd_istream` move from DESTROYED source into fresh and initialized destination / `test_cpp_class_fd_istream_lifecycle.cpp`
- **CPP-L22 — COVERED.** `ft_fd_istream` descriptor lock/read failure preserves source and retry succeeds / same file
- **CPP-L23 — PROVISIONAL.** `DataBuffer::initialize/copy/move`: uninitialized source abort; destroyed source propagation; self source / `test_cpp_class_data_buffer_lifecycle.cpp`, `test_cpp_class_lifecycle_methods.cpp`; destroyed-source and abort covered; self-source
- **CPP-L24 — MISSING.** `DataBuffer` copy/move failure at each owned subobject stage leaves destination DESTROYED/source preserved / `class_data_buffer.hpp:DataBuffer::initialize/move`; failure tests target records/read/serialization, not lifecycle setup
- **CPP-L25 — COVERED.** `DataBuffer::destroy()` on uninitialized/destroyed and initialized heap-backed buffer; reinitialize / `test_cpp_class_data_buffer_record_failures.cpp`, `test_cpp_class_data_buffer_lifecycle.cpp`
- **CPP-L26 — COVERED.** `ft_big_number::initialize()`, destroy twice, initialized/destroyed error queries and uninitialized guard / `test_big_number_errno.cpp`
- **CPP-L27 — COVERED.** `ft_big_number::initialize(copy)` failure releases destination storage, source intact, retry works / `test_big_number_errno.cpp`
- **CPP-L28 — MISSING.** `ft_big_number::initialize(copy/move)` self-source and DESTROYED source propagation; initialized destination replacement / `class_big_number.hpp`
- **CPP-L29 — COVERED.** `ft_big_number::move()` failure preserves source for retry; locks/mutex replacement/teardown / `test_big_number_mutex.cpp`
- **CPP-L30 — COVERED.** `ft_bitset::initialize/destroy`: zero, exact block, maximum size, lifecycle guards / `test_template_bitset.cpp`, `test_template_bitset_thread_safety_contract.cpp` directly cover CPP bitset
- **CPP-L31 — COVERED.** `ft_bitset` allocation failure rollback/retry and invalid index immediately beyond max / `bitset.hpp:ft_bitset::initialize/operator[]`; (allocation reachability to verify)
##### Other
- **CPP-O01 — MISSING.** `ft_string::append/assign` with source aliasing own storage, allocation failure preserves original / allocation tests cover growth failure generally; exact aliased-source failure absent
- **CPP-O02 — MISSING.** `ft_string` size addition/terminator overflow boundary / `cpp_class_string_methods.cpp`
- **CPP-O03 — COVERED.** string operator index at `length-1`, `length`, and beyond (each distinct edge) / `test_cpp_class_string_operator_edges.cpp`; named operator edge coverage
- **CPP-O04 — COVERED.** `ft_file` seek/copy buffer boundaries and native error retry / `test_cpp_class_file_lifecycle.cpp`
- **CPP-O05 — PROVISIONAL.** stream mutex allocation/lock/unlock failure path per owner (`istream`, `ofstream`, `stringbuf`, fd stream) / string-specific mutex tests and generic stream mutex exist; per-class remaining paths unclear
- **CPP-O06 — COVERED.** big-number decimal assign checks invalid byte in each batch, atomic append/borrowed suffix, allocation retry / `test_big_number_basics.cpp`
- **CPP-O07 — COVERED.** big-number decimal formatting/conversion result and digit allocation failures; conversion retry / `test_big_number_hex.cpp`, `test_big_number_basics.cpp`
- **CPP-O08 — COVERED.** big-number arithmetic carry/borrow, sign, divide-by-zero, allocation retries and domain-before-allocation / `test_big_number_arithmetic.cpp`
- **CPP-O09 — COVERED.** big-number relation lock failures for first/second operands, retry; busy teardown retry / `test_big_number_mutex.cpp`
- **CPP-O10 — COVERED.** `DataBuffer` read allocation failure preserves cursor/output; serialization failure preserves records; invalid integer does not consume / `test_cpp_class_data_buffer_record_failures.cpp`
- **CPP-O11 — PROVISIONAL.** `ft_nullptr` conversion/assignment to each pointer category yields null / exempt stand-in; no clear dedicated `FT_TEST`

#### Template
##### Lifecycle
- **TPL-L01 — COVERED.** `ft_vector::initialize/destroy`: default/uninitialized destroy, repeated destroy, reinitialize / `test_template_vector.cpp`, `test_template_vector_error_queries.cpp`
- **TPL-L02 — MISSING.** `ft_vector::move`: self, DESTROYED source, initialized destination replacement / `test_template_vector.cpp` move test only; three state branches not individually established
- **TPL-L03 — COVERED.** `ft_vector::initialize(copy)` failure at element k -> DESTROYED destination and unchanged source / allocator failures include copy/move errors; direct state/result coverage present
- **TPL-L04 — PROVISIONAL.** `ft_deque::initialize/destroy`: uninitialized guard, destroy twice, reinit / `test_template_deque.cpp`, `test_template_deque_move_errors.cpp`
- **TPL-L05 — MISSING.** `ft_deque::move`: self, destroyed source, initialized destination; failed element move preserves source / `test_template_deque_move.cpp`, `test_template_deque_move_errors.cpp`; ordinary/error coverage exists; state edges
- **TPL-L06 — PROVISIONAL.** `ft_map::initialize/destroy`: uninitialized operation guards, destroy twice/reinit / `test_template_map_lookup_growth.cpp`, `test_template_map_thread_safety.cpp`
- **TPL-L07 — MISSING.** `ft_map::move`: self/destroyed source/initialized destination replacement and failure source preservation / no dedicated `test_template_map_move`
- **TPL-L08 — COVERED.** `ft_unordered_map` initialize/destroy/reinitialize, uninitialized guard; failed init/copy/move leaves DESTROYED / `test_template_unordered_map_uninitialized_abort.cpp`, `test_template_unordered_map_allocation_failure_paths.cpp`
- **TPL-L09 — MISSING.** unordered-map move self and destroyed-source propagation / `test_template_unordered_map_copy_move.cpp`; not explicit
- **TPL-L10 — MISSING.** `ft_set` initialize/destroy/reinitialize and move self/destroyed source / `test_template_set_move.cpp`, `test_template_set_insert_remove.cpp`; state edges
- **TPL-L11 — MISSING.** `ft_stack` init/destroy/reinit and move self/destroyed source/replace destination / `test_template_stack_move.cpp`; state edges
- **TPL-L12 — COVERED.** `ft_queue` init/destroy twice/reinit and uninitialized-method guards / `test_template_queue_lifecycle_abort.cpp`
- **TPL-L13 — MISSING.** `ft_queue::move`: self/destroyed source/initialized destination and failed transfer source preservation / `test_template_queue_move.cpp`, `test_template_queue_lifecycle_abort.cpp`; state edges
- **TPL-L14 — MISSING.** `ft_priority_queue` init/destroy/reinit and move state matrix / `test_template_priority_queue.cpp`, `test_template_priority_queue_move.cpp`; state edges
- **TPL-L15 — MISSING.** `ft_circular_buffer` init/destroy/reinit and move self/destroyed source / `test_template_circular_buffer.cpp`, `test_template_circular_buffer_move.cpp`; state edges
- **TPL-L16 — PROVISIONAL.** `ft_sharedptr` empty/null/owned init, destroy twice, copy/move and source/destination state / `test_template_shared_ptr_copy_move.cpp`; copy/move broad coverage; null/destroy transitions not fully evidenced
- **TPL-L17 — COVERED.** sharedptr allocation/control block failure rollback and retry; source refcount invariant / `test_template_shared_ptr_copy_move.cpp` asserts raw adoption allocation failure preserves caller ownership and allows retry, plus shared array allocation/constructor rollback and source/reference invariants; `test_template_unique_ptr_move.cpp` contains the templated shared-array rollback case; method census verified these bodies
- **TPL-L18 — MISSING.** `ft_uniqueptr` empty/owned reset/destroy and move self/state edges / `test_template_unique_ptr_move.cpp`; state edges
- **TPL-L19 — MISSING.** `ft_optional` empty/value init, destroy, reset/reinit, failed contained copy rollback / `test_template_optional.cpp`, `test_template_optional_variant.cpp`; failure/state edges
- **TPL-L20 — MISSING.** `ft_variant` each alternative, destroyed/empty state, failed contained construction, copy/move destination states / `test_template_variant_move.cpp`, `test_template_optional_variant.cpp`; per-alternative failure/state edges
- **TPL-L21 — MISSING.** `ft_tuple` init/destroy/reinit, contained-element failure rollback, move state / `test_template_tuple.cpp`; failure/state edges
- **TPL-L22 — MISSING.** `Pool<T>` init/destroy/reinit; outstanding `Object` handle after pool teardown / `test_template_pool_move.cpp`, `test_template_pool_resize.cpp`; outstanding handle scenario absent
- **TPL-L23 — MISSING.** `Pool<T>::Object` move assignment: empty/self/stale handle transitions / `test_template_pool_move.cpp`
- **TPL-L24 — COVERED.** `ft_future<T>` init/destroy/reinit, copy/move state and pending/ready/error lifecycle / `test_template_future_lifecycle.cpp`, `test_template_future_copy_move.cpp`; ordinary and lifecycle paths covered
- **TPL-L25 — PROVISIONAL.** `ft_future<void>` matching init/destroy/copy/move failure/state cases separately from primary template / `future.hpp` specialization; test target type mapping uncertain
- **TPL-L26 — PROVISIONAL.** `ft_promise<T>` init/destroy/reinit, set once/twice, broken promise and failure state / `test_template_promise_thread_safety.cpp`, `test_template_future_lifecycle.cpp`; lifecycle branch mapping uncertain
- **TPL-L27 — MISSING.** `ft_promise<void>` equivalent specialization-specific state cases / `promise.hpp` specialization; no dedicated lifecycle test named
- **TPL-L28 — MISSING.** `ft_event_emitter` init/destroy/reinit, listener registration failure and remove/emit after destroy / `test_template_event_emitter.cpp`; state/failure edges
- **TPL-L29 — MISSING.** `ft_graph` init/destroy/reinit/move and failed vertex/edge operation rollback / `test_template_graph_move.cpp`, `test_template_graph_error_contract.cpp`; ordinary/move/error covered; state edges
- **TPL-L30 — MISSING.** `ft_matrix` zero-dimension init/destroy, move and failed element-copy rollback / `test_template_matrix_move.cpp`, arithmetic; lifecycle failure edge
- **TPL-L31 — PROVISIONAL.** `ft_iterator`/`Iterator`: default initialize, destroy twice, copy/move reinitialize, end dereference / `test_template_iterator_copy_move.cpp`, `test_template_unordered_map_iterator_thread_safety.cpp`; unordered iterators directly covered, standalone mapping uncertain
- **TPL-L32 — MISSING.** `ft_string_view` init/destroy/move of non-owning pointer+size; null+zero and null+nonzero / `string_view.hpp`; no direct test file identified
- **TPL-L33 — MISSING.** `ft_result`: success/error init, destroy/reinitialize, contained value copy/move failure / `test_template_result.cpp`; lifecycle state/failure cases
- **TPL-L34 — MISSING.** `ft_trie` lifecycle/move-deleted contract, empty destroy/reinit and node allocation rollback / `test_template_trie_copy_move_deleted.cpp`; failure/state cases
- **TPL-L35 — PROVISIONAL.** `ft_function` callable construction/copy/move failure and empty invocation behavior (no lifecycle/toggles per exemption) / `test_template_function_basic.cpp`, `test_template_function_copy_move.cpp`; callable failure branch not clear
##### Other
- **TPL-O01 — MISSING.** vector allocation: initial allocation, growth, copy element k; aliasing and old storage unchanged on failed growth / `test_template_allocator_failures.cpp`, `test_template_vector.cpp`, `test_template_vector_replace.cpp`; broad coverage; exact copy index sweep remains
- **TPL-O02 — PROVISIONAL.** vector capacity boundaries 0/inline−1/inline/inline+1 and max arithmetic overflow / inline capacity/heap boundary tested; max overflow not evidenced
- **TPL-O03 — MISSING.** deque initial/growth/resize/copy allocation failure and element lifetime / no focused allocator test
- **TPL-O04 — MISSING.** circular-buffer full/empty, wrap at capacity and capacity+1, allocation/copy failure preservation / basic/wrap tests exist; allocator failure branch absent
- **TPL-O05 — MISSING.** map initial table, resize threshold, key/value copy failure and duplicate/missing lookup / `test_template_map_lookup_growth.cpp`; resize failure from allocator test; key/value copy failure
- **TPL-O06 — COVERED.** unordered-map initial allocation, late resize, proxy failure, cleanup, size overflow / `test_template_unordered_map_allocation_failure_paths.cpp`, erase tests
- **TPL-O07 — MISSING.** set allocation at initial insert/growth and key copy failure preserves contents / `test_template_set_insert_remove.cpp`; allocator failure
- **TPL-O08 — MISSING.** stack/queue/priority_queue underlying growth allocation failure and element constructor failure / no complete type-specific allocation injection
- **TPL-O09 — MISSING.** pool slab allocation, resize at each element construction index, free-list integrity and live count / `test_template_pool_resize.cpp`; allocation fault injection absent
- **TPL-O10 — COVERED.** sharedptr object/control-block allocation fail, array-vs-scalar deleter, aliasing lifetime/refcount / inspected shared-pointer bodies assert allocation failure, cleanup, source/owner-count preservation, and successful retry in `test_template_shared_ptr_copy_move.cpp` and `test_template_unique_ptr_move.cpp`
- **TPL-O11 — MISSING.** uniqueptr null deref error, reset/deleter and allocation failure cleanup / move/thread tests; allocator and reset branches not established
- **TPL-O12 — MISSING.** string_view subview offset+length overflow, empty range and one-past-end / no direct test file found
- **TPL-O13 — PROVISIONAL.** iterator begin=end, last and one-past-end dereference, reverse boundary / unordered-map iterators cover end errors; standalone iterator case mapping uncertain
- **TPL-O14 — COVERED.** algorithm zero/one length and invalid range boundaries / `test_template_algorithm.cpp`
- **TPL-O15 — MISSING.** graph empty/missing vertex, duplicate edge, traversal allocation/rollback and max node arithmetic / graph traversal/error tests; traversal allocation injection absent
- **TPL-O16 — MISSING.** matrix `rows*cols` overflow, 0x0, boundary index, allocation failure / arithmetic tests cover operations; overflow/allocation not evidenced
- **TPL-O17 — MISSING.** optional empty/value access and value construction failure / optional tests; allocation/type failure edge absent
- **TPL-O18 — MISSING.** variant index per alternative and invalid index plus alternative construction failure / variant tests cover move/thread; per-alternative failure matrix not evidenced
- **TPL-O19 — MISSING.** tuple type/index access for each field and contained element construction failure / tuple tests basic/thread; failure/arity boundaries absent
- **TPL-O20 — MISSING.** result success/error access, moved-from and contained-value failure / `test_template_result.cpp`; move/error boundary
- **TPL-O21 — MISSING.** trie empty/missing-prefix lookup, node growth allocation failure and removal compaction / no operation test identified
- **TPL-O22 — PROVISIONAL.** event emitter listener allocation failure, callback error isolation, cancellation/reentrancy / event/cancellation tests exist; listener failure and reentrancy not directly evidenced
- **TPL-O23 — MISSING.** future/promise repeat get/set, cancellation race, broken promise and callback allocation failure / lifecycle/callback/thread tests; exact allocation path not established
- **TPL-O24 — COVERED.** pair construction/accessors, copy/move assignment and self-assignment of key/value / `test_template_pair*`
- **TPL-O25 — PROVISIONAL.** map/unordered-map/set load threshold−1/at/+1 and duplicate/missing key after failed resize / map lookup and unordered erase/resize tests; set threshold branch unclear
- **TPL-O26 — PROVISIONAL.** serialization container empty/max/unsupported element and partial output cleanup / `test_template_container_serialization.cpp`; max/partial write paths uncertain
- **TPL-O27 — DRAFTED.** `ft_sharedptr` copy assignment: injected lock failure preserves both values and owner counts / `test_template_shared_ptr_pair_operations.cpp:test_template_shared_ptr_copy_assignment_lock_failure_preserves_values_and_counts`
- **TPL-O28 — DRAFTED.** `ft_sharedptr` swap: injected lock failure preserves both values and owner counts / `test_template_shared_ptr_pair_operations.cpp:test_template_shared_ptr_swap_lock_failure_preserves_values_and_counts`

### File families
#### File
##### Lifecycle
- **FS-L-01 — COVERED.** `file_opendir` / `file_closedir`; `test_file_directory.cpp` / CMA allocation failure opening directory returns null and preserves allocation error; successful close releases stream. / `test_file_cmp_dir_open_allocation_failure`, `test_file_cmp_dir_open_os_error`, `test_file_readdir_string_stays_at_end_after_consuming_entries`, `test_file_cmp_dir_independent_entry_buffers`; actual FT_TEST cases.
- **FS-L-02 — MISSING.** `ft_file_copy_to` / destination lifecycle; `test_file_utils.cpp` / Force source read failure after destination creation; return exact I/O error and close both streams, with documented partial destination state. / Inspected `test_ft_file_copy_to_propagates_errors`: it checks an uninitialized `ft_file` (`FT_ERR_INVALID_HANDLE`) and null destination (`FT_ERR_INVALID_ARGUMENT`), not a source read failure after destination creation. `test_ft_file_copy_to_streams_payload` only verifies success. Keep for the distinct midstream state; exact error should match the read hook/implementation.
- **FS-L-03 — COVERED.** `ft_file_write_all_atomic` temporary target lifecycle / Failed open/replacement/callback allocation cleans temporary artifact; target is preserved when replace cannot be atomic. / `test_file_write_all_atomic.cpp`: `...cleans_up_temp_file_after_open_failure`, `...cleans_up_after_failed_replacement`, `...stream_cleans_up_after_callback_allocation_failure`, `...preserves_target_when_rename_cannot_be_atomic`.
##### Other
- **FS-O-01 — COVERED.** `ft_fgets` / closed descriptor / Actual stream read fails; returns null and sets error. / `test_file_fgets_stream_error_sets_errno` in `test_file_io.cpp`.
- **FS-O-02 — COVERED.** `ft_fclose` / closed descriptor / Actual close fails; returns EOF and records errno. / `test_file_fclose_failure_sets_errno` in `test_file_io.cpp`.
- **FS-O-03 — COVERED.** `ft_file_write_all_atomic` / `fsync` / File sync failure occurs before replacement; directory sync failure occurs after replacement and reported state is checked. / `test_file_replace_safe_reports_file_sync_failure_before_replace` and `...directory_sync_failure_after_replace` in `test_file_replace_safe.cpp`.
- **FS-O-04 — MISSING.** `ft_file_copy_with_buffer` / source read or destination write / Force short/failed syscall during copy; return exact error and do not report success for partial payload. / `test_file_utils.cpp` covers small chunks, null paths, same-file, stalled `ft_file_write` retry, but no confirmed copy syscall injection. `test_system_utils_file_copy_errors.cpp` is a cross-prefix candidate and was not fully audited.
- **FS-O-05 — PROVISIONAL.** `file_read_all` / CMA output allocation / Deny output allocation; expected no-memory result and caller buffer unchanged. / `test_file_read_all_replaces_content_only_after_success` covers preservation, but exact allocator path may be in another-prefix test; `cma_set_alloc_limit` presence not confirmed in focused body.

#### Filesystem
##### Lifecycle
- **FS-L-05 — COVERED.** `filesystem_atomic_write` / temporary file / Missing parent causes open failure; target is not spuriously created. / `test_filesystem_atomic_write_reports_open_failure_for_missing_parent` in `test_filesystem.cpp`.
- **FS-L-06 — COVERED.** `filesystem_walk_recursive` / traversal / Missing root returns error; callback error is propagated; null callback rejected. / `test_filesystem_walk_recursive_reports_open_failure_for_missing_root`, `...propagates_callback_error`, `...rejects_null_callback`.
- **FS-L-07 — MISSING.** `filesystem_atomic_write` / temp create, write, flush, rename cleanup / Inject failure after temp creation at write/flush/rename; exact error returned and temporary file removed while old target remains unchanged where replacement has not committed. / `test_filesystem.cpp` covers success, concurrency, empty data, null data, missing-parent open failure; no later-stage syscall injection evident in these cases. `test_file_write_all_atomic.cpp` exercises a related File API, not this public Filesystem entry point.
##### Other
- **FS-O-06 — COVERED.** `filesystem_temp_path` / output alias / Prefix aliases output string; generated path retains prefix and extension. / `test_filesystem_temp_path_supports_prefix_aliased_to_output` in `test_filesystem_temp.cpp`.
- **FS-O-07 — COVERED.** `filesystem_walk_recursive` / callback return / Non-success callback status propagates unchanged. / `test_filesystem_walk_recursive_propagates_callback_error`.
- **FS-O-08 — MISSING.** `filesystem_safe_join_path` / heap `ft_string` construction / Force CMA failure initializing result; return null, report correct error, and do not leak partial `ft_string`. / Safe-join tests cover traversal/root constraints and valid joins, not allocation failure in inspected bodies.
- **FS-O-09 — PROVISIONAL.** `filesystem_canonical_path` / OS canonicalization failure / Missing/inaccessible path failure should return null and preserve exact error. / `test_filesystem_canonical_path_returns_absolute_existing_path` only proves success by name; additional path tests may cover invalid input. Audit `test_filesystem_canonical_path.cpp` before calling this absent.

#### ReadLine
##### Lifecycle
- **FS-L-08 — COVERED.** `rl_initialize_state` / initial allocation / Null state rejected; CMA failure reported; successful init has valid empty state. / Three explicit cases `test_readline_initialize_state_null_pointer`, `...allocation_failure`, `...success` in `test_readline.cpp`.
- **FS-L-09 — COVERED.** completion session / candidate cleanup / Failed completion callback releases candidates; cancelled completion release verified after session. / `test_readline_session_releases_candidates_on_failed_completion_callback`, `test_readline_session_returns_edited_line_and_releases_cancelled_completion`.
- **FS-L-10 — MISSING.** `rl_history_load` / configured file backend teardown / Force read/parse/allocation failure during load; preserve prior history and reset loading/backend state so next load succeeds. / Existing `test_readline_history_load.cpp` checks plain/JSON load does not autosave; `test_readline_history_save.cpp` includes reconfigure recovery, but no confirmed load-failure recovery case.
- **FS-L-11 — PROVISIONAL.** `rl_readline` / terminal raw-mode lifecycle / Input EOF/read error after raw mode enabled must restore terminal settings and release state. / `test_readline_raw_mode.cpp` covers repeated enable preservation; session tests cover editing/cancel paths. Need inspect `test_readline_session.cpp` and `test_readline_raw_mode.cpp` to determine if terminal failure injection already exists.
##### Other
- **FS-O-10 — COVERED.** `rl_handle_printable_char` / buffer resize / CMA resize failure preserves buffer pointer, bytes, size and cursor. / `test_readline_printable_char_preserves_buffer_on_resize_failure` in `test_readline.cpp`.
- **FS-O-11 — COVERED.** `rl_state_set_cursor` / invalid bound / `INT_MAX` returns `FT_ERR_OUT_OF_RANGE`; valid cursor succeeds. / `test_readline_state_insert_and_delete_text` in `test_readline.cpp`.
- **FS-O-12 — COVERED.** completion / long prefix and resize / Long prefix rejected; resize failure preserves cursor for retry. / `test_readline_tab_completion_rejects_long_prefix`, `...resize_failure_preserves_cursor_for_retry` in `test_readline_completion.cpp`.
- **FS-O-13 — MISSING.** history save / short or failed system write / Force zero/error write (not merely short writes); exact error returned and history file remains valid/old contents preserved. / `test_readline_plain_history_save_preserves_bytes_with_short_writes` proves short-write retry; it does not prove hard write failure. No hard-failure case confirmed.
- **FS-O-14 — PROVISIONAL.** keybinding registration / allocator failure / Force binding-table allocation failure; return no-memory and preserve prior callback registration. / `test_readline_keybindings.cpp` covers updates/removal and dispatch, but allocator-failure body was not inspected.

#### URI
##### Lifecycle
- **FS-L-12 — COVERED.** `uri_components_reset/destroy` after parse / Successful absolute and relative parse outputs are destroyed; absent components are null. / `test_uri_parse_absolute_uri`, `test_uri_parse_relative_reference` in `test_uri_parse.cpp`.
- **FS-L-13 — MISSING.** `uri_parse` / partial component allocation unwind / CMA failure at each component allocation depth returns exact no-memory status, clears partial fields to destroyable state, and subsequent parse succeeds. / Viewed `test_uri_parse.cpp` has two success cases only; no allocator-limit use observed. Cross-prefix URL tests not audited; URI test namespace appears isolated.
##### Other
- **FS-O-15 — COVERED.** `uri_query_has_key` / invalid spans and duplicates / Null span and prefix mismatches rejected; encoded keys and first duplicate value rules asserted. / `test_uri_query_has_key_rejects_invalid_null_spans_and_prefixes`, `...matches_encoded_keys_and_duplicate_first_value`.
- **FS-O-16 — COVERED.** normalize / storage reuse / Dot-segment normalization and storage reuse checked. / `test_uri_normalize_lowercases_and_removes_dot_segments`, `...reuses_path_storage`.
- **FS-O-17 — MISSING.** `uri_percent_decode_component` / malformed escape and output size / Invalid/truncated `%` sequences return the documented failure and leave `output_size` unchanged; valid `%00` behavior is explicit. / `test_uri_percent_decode_component_decodes_escaped_bytes` covers success only in observed FT_TEST body.
- **FS-O-18 — PROVISIONAL.** `uri_normalize` / allocation error reporting / Force output allocation failure; null result and URI error accessor report exact no-memory code. / `test_uri_normalize.cpp` success cases inspected by names; other URI helper allocation tests not exhaustively audited.

#### Time
##### Lifecycle
- **FS-L-14 — COVERED.** `ft_timer` / lifecycle transitions / Destroy idempotent/reinitialize; illegal uninitialized/destroyed operations abort; destroyed source copy/move legal. / `test_time_timer.cpp`: `test_time_timer_destroy_is_idempotent_and_reinitializable`, `...uninitialised_lifecycle_operations_abort`, `...destroyed_lifecycle_operations_abort`, `...copy_and_move_from_destroyed_source_are_legal`.
- **FS-L-15 — COVERED.** `ft_fps` / init/destroy/move/copy / Destroy idempotence, move replacing initialized destination, copy init, and invalid state aborts asserted. / `test_time_fps.cpp` lifecycle cases including `...destroy_is_idempotent...`, `...move_replaces_initialized_destination`, `...initialize_copy_replaces_initialized_destination`, `...initialize_twice_aborts`.
- **FS-L-16 — MISSING.** timer/FPS thread-safety enabling / mutex allocation failure / Force mutex allocation failure when enabling safety; exact error returned and object stays usable with thread safety disabled; retry succeeds. / `test_time_thread_safety.cpp` covers successful mutex enable/lock cycles; `test_time_fps_timer.cpp` covers copy/move failure preserving source mutex. No enable allocation-failure scenario confirmed.
##### Other
- **FS-O-19 — COVERED.** ISO/RFC parser / bounded fields / Truncated/trailing timestamps rejected without changing outputs; UTC conversion failure preserves outputs. / `test_time_parse_timestamp_requires_complete_bounded_fields`, `...preserves_outputs_on_utc_conversion_failure` in `test_time_parse.cpp`.
- **FS-O-20 — COVERED.** calendar arithmetic / integer bounds / Add/floor/ceiling clamps and min/max rounding behavior asserted. / `test_time_relative.cpp` includes `...add_days_clamps_at_bounds`, `...rounding_to_minutes_handles_minimum_and_maximum`; `test_time_monotonic_point.cpp` tests overflow clamps.
- **FS-O-21 — COVERED.** `time_strftime` / invalid output spans / Null buffer, zero size, null format and successful errno reset asserted. / `test_time_strftime.cpp` cases.
- **FS-O-22 — MISSING.** allocating formatters / CMA failure / Deny allocation from `time_format_rfc3339` (or `time_format_duration`); null result and documented error channel, with no partial output. / Header exposes heap-returning formatters; matching formatter tests cover content/round trips, but no allocation-limit case confirmed in matching time tests. Exact error channel needs implementation check before assertion.
- **FS-O-23 — PROVISIONAL.** trace session / file write failure / Force trace output write/close failure; return false and clear session state so a later valid session succeeds. / `test_time_trace.cpp` covers writing events and unbalanced events; check bodies for invalid-path/write-failure coverage before final absence assertion.

#### Config
##### Lifecycle
- **FS-L-17 — COVERED.** `config_data_create` / module mutex lifecycle / Created data initializes thread-safety state; prepare can reinitialize mutex. / `test_config_data_create_initializes_thread_safety`, `test_config_data_prepare_thread_safety_reinitializes_mutex` in `test_config.cpp`.
- **FS-L-18 — MISSING.** `config_parse` / partially built config cleanup / Force CMA failure after one entry/string allocation; return null, free prior entry strings/mutexes, and subsequent parse succeeds. / One allocation case is `config_merge` optional index only (`test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated`); no parser allocation failure visible in reviewed `test_config.cpp`.
- **FS-L-19 — PROVISIONAL.** `config_entry_prepare_thread_safety` / mutex allocation failure / Fail mutex allocation, return exact status and leave entry teardown safe/retryable. / Existing test `test_config_entry_prepare_thread_safety_initializes_mutex` covers success; full setup body and `pt_mutex` injection hooks need checking.
##### Other
- **FS-O-24 — COVERED.** `config_parse` / physical line bound / Long physical line remains one entry and line-boundary lengths preserve one entry. / `test_config_parse_long_physical_line_is_one_entry`, `test_config_parse_line_boundaries_preserve_one_entry`.
- **FS-O-25 — COVERED.** `config_write_file` / representability failure / Unrepresentable entry rejected and existing file contents unchanged. / `test_config_write_ini_rejects_unrepresentable_entry` explicitly checks prior bytes.
- **FS-O-26 — COVERED.** `config_merge` / optional index allocator failure / Merge proceeds when optional index allocation is denied. / `test_config_merge_can_proceed_when_its_optional_index_cannot_be_allocated`; exact `cma_set_alloc_limit` use present in body.
- **FS-O-27 — MISSING.** `config_write_file` / OS write/flush/close failure / Force write or flush error after destination open; return exact error and preserve prior file if atomic contract applies. / Reviewed `test_config.cpp` covers round trips, serialization order and invalid entry; no hard write/flush failure injection confirmed. `test_file_write_all_atomic.cpp` covers File API behavior, not Config writer integration.
- **FS-O-28 — PROVISIONAL.** `config_load_file` / read error after partial parse / Inject input read error after valid entry; no partially initialized config escapes and errno/status is exact. / `test_config_parse` happy/malformed-line cases inspected; no direct read error injection confirmed, but helper/cross-prefix hooks need audit.

### Foundations
#### Basic
##### Other
- **FND-01a — COVERED.** `ft_memmove_s`: null destination, positive byte count returns invalid pointer/error and does not write through it. / `Test/Test/test_basic_memcpy_s.cpp` has `test_basic_memmove_s_null_destination_rejects_copy`.
- **FND-01b — COVERED.** `ft_memmove_s`: null source, positive byte count returns error and clears declared destination per contract. / `test_basic_memmove_s_null_source_zeroes_destination`.
- **FND-01c — COVERED.** `ft_memmove_s`: exact fit succeeds; undersized destination fails and clears destination safely. / `test_basic_memmove_s_exact_fit_succeeds`, `..._destination_too_small`, `..._small_buffer_zeroes_entire_destination_size`.
- **FND-01d — COVERED.** `ft_strcat_s`: null source clears destination / returns error. / `Test/Test/test_basic_strcpy_s.cpp` contains `test_basic_strcat_s_null_source_zeroes_destination`.
- **FND-01e — COVERED.** `ft_strcat_s`: null destination with positive capacity/append length returns `FT_ERR_INVALID_POINTER`. / `basic_strcat_s.cpp` checks `!destination` and returns `FT_ERR_INVALID_POINTER`; `test_basic_strcpy_s.cpp` `test_basic_strcat_s_null_argument` asserts that exact return.
- **FND-01f — MISSING.** `ft_strcat_s`: destination lacks a NUL in `destination_size`; returns `FT_ERR_INVALID_ARGUMENT` and zeroes only the declared destination range. / `basic_strcat_s.cpp` bounds `ft_strnlen` by capacity and detects `source_length == remaining_size`; no test seeds an unterminated destination for `ft_strcat_s` (nearby too-small-source test is different).
- **FND-01g — COVERED.** `ft_strncat_s`: empty source with maximum append length 0 succeeds without changing destination. / `test_basic_string_bounds.cpp` `test_strncat_s_empty_source_succeeds` asserts success and unchanged `"abc"`.
- **FND-01h — COVERED.** `ft_strncat_s`: exact-fit requested append preserves terminator and guard bytes. / `Test/Test/test_basic_string_bounds.cpp` `test_basic_strncat_s_full_length_limit_keeps_exact_fit`.
- **FND-02a — MISSING.** `ft_utf8_to_utf16`: CMA allocation failure returns null and leaves output length according to contract. / `Test/Test/test_basic_wstrlen.cpp` has `test_basic_adv_utf16_to_utf8_allocation_failure` in the reverse direction, but no matching `utf8_to_utf16` allocation-failure case found.
- **FND-02b — MISSING.** `ft_utf8_to_utf32`: CMA allocation failure returns null and leaves output length according to contract. / `test_basic_wstrlen.cpp` has UTF32-to-UTF8 allocation failure only; no matching `utf8_to_utf32` allocation-failure body found.
- **FND-02c — COVERED.** Successful and invalid-input conversion round trips for UTF8↔UTF16 and UTF8↔UTF32. / `test_basic_wstrlen.cpp` has `test_basic_utf8_to_utf16_round_trip`, `..._utf32_round_trip`, invalid sequence tests, null+zero/nonzero tests.

#### Errno
##### Other
- **FND-03a — COVERED.** `ft_strerror`: documented registry entries, dense-code gaps, sparse codes and filesystem failures map to expected strings. / `test_errno_registry.cpp`: `test_ft_strerror_covers_documented_codes`, `test_errno_lookup_handles_dense_edges_gaps_and_sparse_codes`, `test_errno_lookup_describes_file_system_failures`.
- **FND-03b — COVERED.** `ft_strerror(INT32_MIN)`: returns `"Unrecognized error code"`. / `errno_strerror.cpp` uses the compatibility system strerror then the fixed fallback; `test_errno_registry.cpp` `test_errno_lookup_handles_dense_edges_gaps_and_sparse_codes` asserts this exact result.
- **FND-03f — MISSING.** `ft_strerror(INT32_MAX)`: returns the documented unknown/system fallback. / Same implementation fallback path; no `INT32_MAX` assertion found in the registry tests.
- **FND-03c — COVERED.** `ft_perror`: long prefix and terminal newline; stderr write failure returns/maps failure. / `test_errno.cpp`: `test_errno_perror_preserves_long_prefix_and_final_newline`, `test_errno_perror_reports_write_failure_on_read_only_stderr`.
- **FND-03d — MISSING.** `ft_perror`: empty custom prefix with a non-success error emits `": " + strerror + newline`. / `errno_perror.cpp` uses the non-null prefix fragments `{error_msg, ": ", ft_strerror(error_code), "\n"}`; `test_errno.cpp` covers null and non-empty prefixes, not empty.
- **FND-03g — MISSING.** `ft_perror`: embedded newline in a non-empty prefix is preserved literally before the error suffix. / Same fragment implementation preserves the supplied prefix verbatim; existing `test_errno.cpp` checks ordinary and long prefixes, but no embedded-newline prefix assertion.
- **FND-03e — COVERED.** errno state is thread-local and reset/preserved after success/failure in representative APIs. / `test_ft_errno_is_thread_local`, `test_ft_errno_strlen_resets_after_failure`, `test_ft_strerror_sets_success_errno`, memcpy tracking and null-message `perror` tests in `test_errno.cpp`.

#### Advanced
##### Other
- **FND-04a — COVERED.** `ft_utf8_transform`: exact-fit output succeeds; one-byte-short output returns `FT_ERR_OUT_OF_RANGE` without partial output corruption. / `test_basic_utf8.cpp` `test_basic_utf8_transform_mixed_bytes_and_explicit_null` checks success and short output error.
- **FND-04b — PROVISIONAL.** `ft_utf8_transform`: malformed/truncated UTF8 and null hook/pointers return expected error without advancing external state. / Existing `test_basic_utf8.cpp` covers hook error, truncated sequence in `ft_utf8_next`, null guard; malformed transform and null hook case equivalence unclear.
- **FND-04c — MISSING.** `ft_utf8_next_grapheme`: index at end returns end/no-grapheme result; index past end is rejected and outputs stay stable. / `test_basic_utf8.cpp` has combining-mark duplication but no located focused next-grapheme end/past-end tests.
- **FND-04d — COVERED.** `ft_utf8_duplicate_grapheme`: combining mark is duplicated and index advances. / `test_basic_utf8.cpp` `test_basic_utf8_grapheme_duplicate_combining_mark`.
- **FND-04e — MISSING.** `ft_utf8_duplicate_grapheme`: allocation failure returns error/null and index remains contractually stable. / No allocation-failure case found.
- **FND-05a — COVERED.** `adv_split`: pointer-table allocation failure leaves no partial result. / `test_advanced_strings.cpp` `test_adv_split_allocation_failure`; body is a dedicated failure case.
- **FND-05b — COVERED.** `adv_split`: later token allocation fails after prior token allocated; all prior token allocations released. / `test_adv_split_late_allocation_failure_releases_all_memory`.
- **FND-05c — MISSING.** `adv_strjoin_multiple`: allocation failure at returned-buffer allocation yields null; reset CMA limit and successful retry. / No matching `FT_TEST` found in module-focused Advanced tests.
- **FND-05d — COVERED.** `adv_strjoin_vector`: joined and empty-vector semantics. / `test_advanced_join_format.cpp` has `test_adv_strjoin_vector_joins_with_separator`, `..._handles_empty_vector`.
- **FND-05e — COVERED.** `adv_format_string`: normal format, null format and CMA failure at result allocation. / `test_advanced_join_format.cpp` covers all three.
- **FND-05f — PROVISIONAL.** `adv_locale_casefold`: successful case conversion and invalid locale/input error paths. / `test_advanced_strings.cpp` `test_adv_to_string_and_locale_casefold` provides success; no dedicated invalid-locale/input case located for Advanced casefold.
- **FND-05g — COVERED.** `adv_strtrim` / `adv_substr`: empty set, empty result, clamped range, zero requested length. / `test_advanced_strings.cpp` has separate tests for each enumerated behavior.
- **FND-05h — COVERED.** `adv_utf16_to_utf8` and `adv_utf32_to_utf8`: invalid surrogate/codepoint, null pointer with zero/nonzero length, initial allocation and late growth failure cleanup. / `test_basic_wstrlen.cpp` has the corresponding tests for both directions; UTF16 late-growth cleanup also covered.

#### Buffer
##### Lifecycle
- **FND-06a — DRAFTED.** Default state is uninitialized; `initialize()` yields empty initialized, variable-capacity buffer. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes`; post-stop implementation is unverified.
- **FND-06b — PROVISIONAL.** `initialize` twice while initialized aborts. / Intended by `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations`, but parent audit reports the repeated-init target is wrong; do not count as implemented coverage yet.
- **FND-06c — DRAFTED.** `destroy` twice succeeds and `get_error` remains valid after destroy. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes`; post-stop implementation is unverified.
- **FND-06d — DRAFTED.** `initialize()` after destroy resets bytes, size/capacity/read cursor/fixed-capacity fields. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_destroy_is_idempotent_and_reinitializes`; post-stop implementation is unverified.
- **FND-06e — DRAFTED.** `append` while uninitialized and while destroyed aborts. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations`; post-stop implementation is unverified.
- **FND-06f — DRAFTED.** `initialize(const&)` into initialized destination replaces destination; preserves source state/read position/capacity. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_copy_replaces_destination_and_preserves_source`; post-stop implementation is unverified.
- **FND-06g — DRAFTED.** `initialize(const&)` from destroyed source destroys/clears destination; destination can reinitialize. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_copy_from_destroyed_source_destroys_destination`; post-stop implementation is unverified.
- **FND-06h — DRAFTED.** `move(other)` transfers data, capacity, cursor, fixed flag and mutex ownership; source becomes uninitialized; destination may be already initialized. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_move_transfers_ownership_and_resets_source`; post-stop implementation is unverified.
- **FND-06i — DRAFTED.** `move(other)` from destroyed source clears initialized destination; destination can reinitialize. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_move_from_destroyed_source_destroys_destination`; post-stop implementation is unverified.
- **FND-06j — DRAFTED.** `initialize(rvalue)` transfers source storage and uninitializes source. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_move_initialization_overload_transfers_source`; post-stop implementation is unverified.
- **FND-06k — DRAFTED.** Self-copy initialize leaves source content intact. / Present in newly drafted `test_buffer_byte_buffer_lifecycle_copy_replaces_destination_and_preserves_source`; post-stop implementation is unverified.
- **FND-06l — PROVISIONAL.** `move` from uninitialized source and self-move have specified result/state behavior. / No corresponding buffer lifecycle assertion located. pending implementation contract.
##### Other
- **FND-07a — COVERED.** `initialize_from_reader`: callback failure rolls back and permits retry. / `test_buffer_initialize_from_reader_rolls_back_and_retries`.
- **FND-07b — MISSING.** `reserve` forced growth allocation fails; old bytes/capacity remain intact; CMA reset and retry succeeds. / Existing buffer test body list has no reserve failure test; exact checkpoint is forced reallocation in `reserve_internal`.
- **FND-07c — MISSING.** `append` forced growth allocation fails; size/data/cursor unchanged; reset limit and retry succeeds. / No matching failure case found in `test_buffer_byte_buffer.cpp`.
- **FND-07d — MISSING.** `append_buffer` growth failure leaves destination unchanged and source unchanged. / Existing append tests cover normal and self-append, not allocation failure.
- **FND-07e — MISSING.** `shrink_to_fit` allocation failure preserves old allocation/data and can be retried. / Existing test covers successful shrink only.
- **FND-08a — MISSING.** Fixed-width typed read when fewer than width bytes remain returns error without advancing cursor or changing output. / Endian roundtrip covers success; no truncated-read assertion found.
- **FND-08b — MISSING.** `read_varuint64` truncated continuation and >10-byte/overflow encoding fail without cursor/output mutation. / Varint roundtrip covers success only.
- **FND-08c — PROVISIONAL.** `append_varint64`/`read_varint64` round-trip `INT64_MIN` and `INT64_MAX`. / Roundtrip test names generic; boundary assertion not confirmed in inspected test inventory.

#### GetNextLine
##### Lifecycle
- **FND-09a — COVERED.** `initialize` then `destroy` then `initialize` succeeds. / `test_gnl_stream_initialize_destroy_reinitialize_success`.
- **FND-09b — COVERED.** `initialize` twice aborts. / `test_gnl_stream_initialize_twice_aborts`.
- **FND-09c — COVERED.** `destroy` twice is idempotent and succeeds. / `test_gnl_stream_destroy_twice_succeeds` verifies no abort; uninitialized destroy also explicitly succeeds in uninitialized-abort file.
- **FND-09d — COVERED.** `read` on destroyed stream aborts. / `test_gnl_stream_read_on_destroyed_aborts`.
- **FND-09e — COVERED.** `init_from_fd` on uninitialized stream aborts. / `test_gnl_stream_uninitialised_init_from_fd_aborts`.
- **FND-09f — COVERED.** `init_from_file` on uninitialized stream aborts. / `test_gnl_stream_uninitialised_init_from_file_aborts`.
- **FND-09g — COVERED.** `init_from_callback` on uninitialized stream aborts. / `test_gnl_stream_uninitialised_init_from_callback_aborts`.
- **FND-09h — COVERED.** `reset` on uninitialized stream aborts. / `test_gnl_stream_uninitialised_reset_aborts`.
- **FND-09i — COVERED.** `read` on uninitialized stream aborts. / `test_gnl_stream_uninitialised_read_aborts`.
- **FND-09j — COVERED.** Reinitialize after destroy, set callback, read callback bytes successfully. / `test_gnl_stream_reinitialize_after_destroy_with_callback`.
- **FND-09k — MISSING.** `move` initialized stream between source/destination states transfers callback/fd/file ownership and resets source. / No GNL move test found by repository search.
- **FND-09l — MISSING.** `move` from uninitialized/destroyed source and self-move have documented behavior without double-close. / No GNL move-state tests found.
- **FND-09m — PROVISIONAL.** `init_from_fd/file/callback` on initialized stream/reconfigure active source replaces prior source and closes only owned file. / Existing `test_gnl_stream_reconfiguring_an_owned_file_releases_it` covers owned FILE replacement; fd/callback replacement and non-owned file preservation not confirmed. FILE-owned case ; other variants .
- **FND-09n — PROVISIONAL.** `reset` on destroyed stream and after each source kind follows lifecycle contract. / No corresponding per-state reset assertion found; uninitialized reset abort covered.
##### Other
- **FND-10a — MISSING.** Callback returns 0 (EOF) and caller sees EOF/no further bytes. / Existing stream tests include callback success; no explicit zero callback return body confirmed except helper returning zero in uninitialized-abort test.
- **FND-10b — PROVISIONAL.** Callback returns negative error before/after partial data; expected line/error state and cleanup. / No matching focused callback-error test identified; `test_get_next_line_stream_mutex.cpp` checks callback failure unlock only.
- **FND-10c — MISSING.** `read` retries `EINTR` on fd and succeeds on subsequent read. / No syscall interruption injection/test identified.
- **FND-10d — MISSING.** fd/file read error after partial line returns documented error and safely handles buffered partial bytes. / Existing test covers closed fd before valid read; post-partial failure not found.
- **FND-10e — MISSING.** Two descriptors interleaved maintain independent line leftovers. / Existing tests cover per-fd behavior but no explicit interleaving case found.
- **FND-10f — PROVISIONAL.** Callback claims more bytes than `max_size`; behavior defined as reject/clamp without buffer overrun. / Contract/implementation semantics unclear; until source inspection.
- **FND-10g — COVERED.** Allocation failures at initial result, leftover, map growth, late growth and later-call cleanup. / `test_get_next_line.cpp` explicitly covers initial (`limit 4`), leftover, map, late (`16`), growth (`40`), second-call (`24`), multi-success cleanup scenarios.
- **FND-10h — PROVISIONAL.** `enable_thread_safety` mutex allocation fails; object remains usable and retry enable/disable succeeds. / Lock-failure tests inject lock errors, not allocation failure; no `cma_set_alloc_limit` coverage found for stream mutex allocation. pending mutex allocator path.

### Game
#### Game
##### Lifecycle
- **GAME-L01 — COVERED.** `game_inventory::destroy()` on default/uninitialized object returns `FT_ERR_SUCCESS`; destructor does not abort. / `test_game_uninitialized_destroy_behavior.cpp::test_game_inventory_destroy_uninitialised_returns_invalid_state` checks success despite its legacy test name, then safe destructor.
- **GAME-L02 — COVERED.** `game_inventory::initialize()` twice on initialized object aborts. / `test_game_inventory_lifecycle_additional.cpp::test_game_inventory_initialize_twice_aborts` uses SIGABRT helper.
- **GAME-L03 — COVERED.** `game_inventory::destroy()` twice after successful initialize returns success both times. / `test_game_inventory_lifecycle_additional.cpp::test_game_inventory_destroy_twice_is_safe`; also `test_game_inventory_lifecycle.cpp::test_game_inventory_thread_safe_lifecycle`.
- **GAME-L04 — COVERED.** `destroy()` then `initialize(capacity, weight_limit)` returns success and the object can be used again. / Cross-prefix evidence: `test_game_additional_components.cpp::test_inventory_weight_limit_blocks_heavy_stack` destroys and reinitializes the same inventory, checks `get_error()==FT_ERR_SUCCESS`, then exercises `add_item`.
- **GAME-L05 — IMPLEMENTED.** Destroyed `game_inventory::get_capacity()` aborts (SIGABRT). [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_get_capacity_destroyed`.
- **GAME-L06 — IMPLEMENTED.** Destroyed const `game_inventory::get_items()` aborts. [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_get_items_const_destroyed`.
- **GAME-L07 — IMPLEMENTED.** Destroyed `game_inventory::add_item(item)` aborts before mutation. [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_add_item_destroyed`.
- **GAME-L08 — IMPLEMENTED.** Destroyed `game_inventory::resize(capacity)` aborts. [Fixture and guard setup](missing_test_cases/game_inventory_fixture_review.md) in `test_game_inventory_guard_resize_destroyed`.
- **GAME-L09 — COVERED.** `game_world` initialize → destroy → reinitialize succeeds; double destroy and self move are safe. / `test_game_world_lifecycle_additional_batch.cpp::test_game_world_reinitialize_after_destroy`, `test_game_world_destroy_twice_is_safe`, and `test_game_world_self_move_is_safe`; `test_game_world_lifecycle.cpp` covers basic setup.
- **GAME-L10 — COVERED.** `game_server` destroyed state: `run_once()`/`start()` abort; `get_error()`/`get_error_str()` remain callable; reinitialize and repeated cleanup work. / `test_game_server_destroyed_state_additional.cpp` and `test_game_server_destroyed_state_residual.cpp` contain these individual FT_TEST bodies. This rebuts the earlier broad server candidate; no specific server lifecycle gap is promoted.
##### Other
- **GAME-O01 — COVERED.** Copy inventory with slot allocation failure returns `FT_ERR_NO_MEMORY` and retry succeeds. / `test_game_inventory_transaction.cpp::test_game_inventory_copy_reports_slot_allocation_failure_and_can_retry`.
- **GAME-O02 — COVERED.** Quantity removal plan/allocation failure preserves inventory and cached retry behavior. / `test_game_inventory_transaction.cpp::test_game_inventory_quantity_remove_plan_failure_is_atomic_and_cached` and `...failure_does_not_partially_debit`.
- **GAME-O03 — COVERED.** Full destination transfer and destination weight-limit rejection roll back both inventories. / `test_game_inventory_transaction.cpp::test_game_inventory_transfer_full_destination_rolls_back_both` and `...weight_limit_rolls_back_both`.
- **GAME-O04 — COVERED.** Transfer with stale revisions returns `FT_ERR_INVALID_STATE`; bad arguments and missing slots have defined results. / `test_game_inventory_transaction.cpp::test_game_inventory_transfer_rejects_stale_revisions` and `...transfer_argument_and_missing_slot_semantics`.
- **GAME-O05 — PROVISIONAL.** Audit `game_inventory::restore_snapshot(snapshot)` exact `items.size()==capacity` and `capacity+1` boundaries, with output/state preservation and exact errno. / Declaration/implementation: `game_inventory.hpp::restore_snapshot`, `game_inventory.cpp::restore_snapshot`. Snapshot tests exist under `test_game_crafting_query_snapshot.cpp` and character snapshot suites, but I did not verify both exact boundary values for inventory restore itself.

#### CardGame

The [CardGame tracker](missing_test_cases/cardgame_module_review.md) supersedes the original status labels below. The five earlier lifecycle cases and all six follow-up checklists are complete. Historical provisional groups O06 through O08 remain outside the accepted count.

**Original grouped evidence**

##### Lifecycle
- **CARDGAME-L01 — COVERED.** `card_game_engine::initialize(rules)` → destroy → initialize with a changed configuration succeeds and uses the new configuration. / `test_card_game_engine.cpp::test_card_game_engine_reinitialized_match_allows_new_configuration`.
- **CARDGAME-L02 — COVERED.** Engine move preserves initialized state and source becomes non-owning/destroyed after transfer. / `test_card_game_engine.cpp::test_card_game_engine_move_preserves_live_state_and_zone_growth` checks destination live data after `move`; the source is inspected for moved-from state.
- **CARDGAME-L03 — COVERED.** Initialization allocation failures return exact failure, clean partial state, and allow retry; each injected allocation point is exercised. / `test_card_game_engine.cpp::test_card_game_engine_retries_after_each_initialization_allocation_failure`.
- **CARDGAME-L04 — MISSING.** `card_game_engine::destroy()` on default/uninitialized engine returns `FT_ERR_SUCCESS`, leaves it uninitialized, and a second destroy also returns success. / Source `card_game_core.cpp::destroy` returns success without release when not initialized. Search of all 209 `test_card_game_*.cpp` cases found destroy-on-uninitialized assertions absent; the existing destroy calls follow initialization.
- **CARDGAME-L05 — PROVISIONAL.** After initialized engine is destroyed, representative query `get_turn(...)` returns `FT_ERR_INVALID_ARGUMENT` and leaves output parameters unchanged. / Public API in `card_game.hpp::get_turn`; focused CardGame tests call it on initialized engines, but there is no destroyed-state query FT_TEST. Confirm expected code against the method implementation before implementation.
- **CARDGAME-L06 — PROVISIONAL.** `card_game_ordered_zone`: initialize → destroy twice returns success; `clear()` after destroy returns `FT_ERR_NOT_INITIALISED`. / API in `card_game_ordered_zone.hpp`; source `card_game_ordered_zone.cpp::clear` returns `FT_ERR_NOT_INITIALISED` when state is not initialized. Direct tests in `test_card_game_ordered_zone.cpp` exercise order/capacity/shuffle/wrap but no `destroy()` or destroyed-state call.
- **CARDGAME-L07 — PROVISIONAL.** `card_game_choice_ledger`: destroy twice is idempotent; `pending_count` after destroy returns its documented empty/error result and cannot expose stale entries. / API in `card_game_choices.hpp`; `test_card_game_choices.cpp` covers pending choices, resolution, snapshots, expiry, serialization, but has no direct lifecycle `destroy()` test. Query result contract needs implementation confirmation.
- **CARDGAME-L08 — PROVISIONAL.** `card_game_resource_ledger`: initialize → destroy twice returns success; resource query/mutation after destroy returns documented invalid-state result without retaining units. / API in `card_game_resources.hpp`; `test_card_game_resources.cpp` has broad payment/locking/snapshot coverage but no direct ledger destroy lifecycle case. Exact query error needs implementation confirmation.
- **CARDGAME-L09 — PROVISIONAL.** `card_game_allowance_ledger`: destroy twice returns success; querying/consuming after destroy does not reuse prior allowances. / API in `card_game_resources.hpp`; `test_card_game_resources.cpp` tests allowance predicate/order/compaction but no lifecycle destroy case. Exact post-destroy return remains implementation-dependent.
- **CARDGAME-L10 — PROVISIONAL.** `card_game_zone_store`: initialize → destroy twice returns success; zone lookup after destroy returns documented empty/invalid-state result. / API in `card_game_zone_store.hpp`; `test_card_game_zone_store.cpp` covers configured zones, type/capacity, atomic moves, snapshot ordering, without direct `destroy()` lifecycle test.
- **CARDGAME-L11 — PROVISIONAL.** `card_game_usage_limit_ledger`: destroy twice returns success; effect-usage query after destroy reports empty/invalid state and no stale usage. / API in `card_game_usage_limits.hpp`; `test_card_game_usage_limits.cpp` covers windows, duplicate registration, snapshot restore, ordering/equality, without direct destroy lifecycle assertions.
- **CARDGAME-L12 — MISSING.** `card_game_resolution_stack`: destroy twice returns success; admission/pop after destroy returns the documented invalid-state result. / API in `card_game_resolution_stack.hpp`; `test_card_game_resolution_stack.cpp` covers admission/capacity/order but no lifecycle destroy assertion.
- **CARDGAME-L13 — MISSING.** `card_game_replay`: initialize → destroy twice returns success; replay read/append after destroy reports the documented invalid-state result. / API in `card_game_replay.hpp`; `test_card_game_replay.cpp` exercises replay round trips, projection, import, authoritative commands, but no direct destroy lifecycle case.
- **CARDGAME-L14 — MISSING.** `card_game_collection_engine`: initialize → destroy twice returns success; collection query after destroy reports documented empty/invalid-state result. / API `card_game_collection.hpp`; `test_card_game_collection.cpp` covers weighted draws, quantity overflow, slots and duplicate policy, but no direct destroy lifecycle case.
- **CARDGAME-L15 — COVERED.** `card_game_format`: destroy then reinitialize succeeds; invalid registrations/allocation failures preserve usable state. / `test_card_game_format.cpp` has direct initialize/destroy/reinitialize and failure/retry cases.
- **CARDGAME-L16 — COVERED.** `card_game_script_bridge`: engine lifecycle checked; bridge callbacks are unregistered at destroy. / `test_card_game_script_bridge.cpp::test_card_game_script_bridge_checks_engine_lifecycle` and `...unregisters_callbacks_on_destroy`.
- **CARDGAME-L17 — PROVISIONAL.** `card_game_host_intent_snapshot` and `card_game_operation_buffer`: direct destroy twice / moved-from method calls and lifecycle results. / Methods are exposed in `card_game.hpp` around lines 423–428 and 530–532. Existing tests exercise snapshot transfer/move and operation growth, but this pass did not establish direct lifecycle contracts or exhaustively check their focused test bodies.
##### Other
- **CARDGAME-O01 — COVERED.** Decoder rejects truncated count fields before allocating. / `test_card_game_snapshot_transaction.cpp::test_card_game_decoder_rejects_truncated_counts_before_allocation`.
- **CARDGAME-O02 — COVERED.** Corrupt snapshot fails transactionally; preexisting engine state remains unchanged. / `test_card_game_snapshot_transaction.cpp::test_card_game_engine_byte_snapshot_round_trip_and_rejects_corruption` and `...snapshot_failure_preserves_destination`.
- **CARDGAME-O03 — COVERED.** Deck code round-trips canonically, rejects checksum corruption/truncation, and accepts a 500-card payload. / `test_card_game_deck_code.cpp::test_card_game_deck_code_round_trips_canonically`, `...rejects_checksum_and_truncation`, and `...supports_five_hundred_cards`.
- **CARDGAME-O04 — COVERED.** Operation buffer grows past its initial capacity and rejects invalid intent before growth. / `test_card_game_engine.cpp::test_card_game_operation_buffer_grows_past_original_capacity` and `...rejects_invalid_intent_before_growth`.
- **CARDGAME-O05 — COVERED.** Engine snapshot growth allocation failure leaves state intact. / `test_card_game_engine.cpp::test_card_game_engine_snapshot_growth_failure_preserves_state`.
- **CARDGAME-O06 — PROVISIONAL.** For each independent configured hard cap in `card_game.hpp` (effects, phases, card types, start overrides, command/event/operation/intent records), assert exact-cap accepted and cap+1 rejected with expected errno. / Existing tests prove representative capacity cases (`test_card_game_engine.cpp::test_card_game_engine_registers_full_set_sized_definition_pool`, `...enforces_configured_board_limit`, `...operation_buffer_grows_past_original_capacity`). Need per-API comparison before splitting into individual missing IDs.
- **CARDGAME-O07 — PROVISIONAL.** Inject native allocation failure while serializing/deserializing command records, replay import, and deck-code output; assert exact failure and output/state preservation. / APIs in `card_game.hpp` command-record declarations and `card_game_deck_code.hpp`; suite has initialization and snapshot allocation injection but this pass did not inspect all allocator hooks/case bodies for these APIs.
- **CARDGAME-O08 — PROVISIONAL.** For each serialized entry point, test empty input and a valid payload with trailing bytes; assert exact error and unchanged destination. / `restore_snapshot`, `deserialize_command_records`, replay import and deck-code decode. Existing tests cover corruption/truncation, so only boundary forms missing from the specific decoder bodies should become cases.

### Math and utility
#### Math
##### Lifecycle
- **MATH-01 — MISSING.** `ft_dual_number::destroy()` twice from initialized then destroyed → both return success and state stays destroyed / `test_math_dual_number_lifecycle.cpp` initialize/destroy cycle asserts one destroy; no repeated destroy case named/body located.
- **MATH-02 — PROVISIONAL.** `ft_dual_number::move(x)` self-move while initialized → success and both value/derivative remain unchanged / lifecycle tests exercise non-self move and move lock failure; no self-move assertion located.
- **MATH-03 — MISSING.** `ft_cubic_spline::destroy()` twice → success/idempotent destroyed state / `test_math_cubic_spline_lifecycle.cpp` initialize/destroy cycle only asserts one destroy.
- **MATH-04 — PROVISIONAL.** `ft_cubic_spline::move(x)` self-move with populated coefficient vectors → success and coefficient storage remains usable / tests cover moving populated storage and guarded failure; no self-move assertion located.
- **MATH-05 — PROVISIONAL.** Each lifecycle linear algebra type (`vector2/3/4`, `matrix2/3/4`, `quaternion`): `destroy()` twice → success / `test_math_linear_algebra_lifecycle_per_class.cpp` covers destroy then reinitialize; state matrix tests runtime abort after destroy, not repeated destroy. Audit complete test tree for repeated-destroy assertions.
- **MATH-06 — PROVISIONAL.** Each lifecycle linear algebra type: `move(self)` while destroyed/uninitialized → documented result and state unchanged / `test_math_linear_algebra_lifecycle_self_move.cpp` covers initialized self-move only; state matrix covers destroyed runtime abort and cross-state init, not uninitialized self-move.
- **MATH-07 — COVERED.** `initialize(copy/move)` into destroyed destinations, for 7 linear algebra classes → success and valid initialized destination / `test_math_linear_algebra_lifecycle_destroyed_destination.cpp` has 14 explicit tests (copy and move for each class).
- **MATH-08 — COVERED.** `initialize(copy/move)` from destroyed sources for representative types → success/default state / `test_math_linear_algebra_lifecycle_state_matrix.cpp` has 7 explicit representative tests.
- **MATH-09 — COVERED.** Copy initialization from uninitialized source for all 7 linear algebra classes → abort / `test_math_linear_algebra_lifecycle_per_class.cpp` has 7 explicit tests.
##### Other
- **MATH-10 — PROVISIONAL.** `math_polynomial_solve_quadratic(a,b,c,...)` with `a=0,b=0` → explicit invalid/no-solution error and output parameters remain untouched / `test_math_polynomial.cpp` exists; exact output-preservation assertion not verified.
- **MATH-11 — PROVISIONAL.** `ft_cubic_spline_build` with duplicate adjacent x values → defined error/null and no leaked/partially returned spline / spline lifecycle suite covers successful build/move/failure guard; duplicate-x validation result not confirmed.
- **MATH-12 — PROVISIONAL.** `math_autodiff_gradient` with empty point vector → defined result/gradient length without crash / API is declared in `ft_dual_number.hpp`; lifecycle tests focus scalar dual values, no gradient boundary case verified.
- **MATH-13 — PROVISIONAL.** FFT input length zero and one → documented status/output behavior / `test_math_fft.cpp` exists; endpoint assertions not checked in this pass.
- **MATH-14 — PROVISIONAL.** Polynomial/dual/spline NaN and infinity propagation → exact documented status/value / Numerical scalar suite has extensive NaN/Inf tests, but these APIs' assertions were not inspected individually.

#### Geometry
##### Lifecycle
- **GEOM-01 — MISSING.** `aabb::destroy()` twice → both return success; subsequent reinitialize works / `test_geometry_aabb.cpp` has init/set/get/destroy and allocation recovery coverage; no repeated-destroy assertion located.
- **GEOM-02 — MISSING.** `circle::destroy()` twice → both return success; subsequent reinitialize works / `test_geometry_circle.cpp` has multiple lifecycle/recovery cycles; repeated destroy not seen in test-name inventory or inspected sections.
- **GEOM-03 — MISSING.** `sphere::destroy()` twice → both return success; subsequent reinitialize works / `test_geometry_sphere.cpp` lifecycle cycles/recovery; repeated destroy not seen in inspected assertions.
- **GEOM-04 — PROVISIONAL.** `aabb::move(self)` while initialized → success and all four bounds unchanged / circle/sphere have explicit self/move stress candidates? inspect move tests; no aabb self-move name located.
- **GEOM-05 — PROVISIONAL.** `circle::move(self)` while initialized → success and center/radius unchanged / `test_geometry_circle.cpp` includes bidirectional move under load; self-move assertion not verified.
- **GEOM-06 — PROVISIONAL.** `sphere::move(self)` while initialized → success and center/radius unchanged / `test_geometry_sphere.cpp` includes bidirectional move under load; self-move assertion not verified.
- **GEOM-07 — COVERED.** Each geometry object's thread-safety mutex allocation failure, then recovery/value preservation / circle/sphere tests contain many allocation-limit fail/recover assertions; aabb has allocation failure/recovery cases.
##### Other
- **GEOM-08 — MISSING.** `geometry_ray_intersect_plane` parallel ray → false and distance output unchanged / `test_geometry_3d.cpp` covers ordinary intersection; no parallel-ray case in its named tests.
- **GEOM-09 — MISSING.** `geometry_ray_intersect_triangle` degenerate triangle → false and hit output not published / `test_geometry_3d.cpp` covers ray triangle and reverse winding; degeneracy not named/asserted.
- **GEOM-10 — PROVISIONAL.** `geometry_ray_intersect_aabb3` zero direction from outside/inside → defined false/hit result / ordinary ray/AABB is covered; edge case needs assertion audit.
- **GEOM-11 — COVERED.** Swept sphere starting in overlap and time limit clamping → hit/time behavior / `test_geometry_3d.cpp`: `test_geometry_swept_sphere_intersect_aabb3_initial_overlap`, `test_geometry_sweep_honors_the_time_limit`.
- **GEOM-12 — COVERED.** Sphere snapshot/native lock failure in frustum and ray queries → no hit is published / `test_geometry_3d.cpp`: `test_geometry_frustum_propagates_snapshot_failure`, `test_geometry_ray_snapshot_failure_does_not_publish_a_hit`, `test_geometry_sphere_queries_detect_snapshot_failure`.
- **GEOM-13 — PROVISIONAL.** 3D boundary tangency for ray/box, sphere/box, frustum/box → exact inclusion convention / Basic overlaps tested; all exact boundary contacts across these predicates not verified.

#### RNG
##### Lifecycle
- **RNG-01 — MISSING.** `rng_stream::destroy()` twice → both return success and remains safely destroyed / `test_rng_stream.cpp` covers copy/move/reseed/failures; no lifecycle idempotency test located.
- **RNG-02 — PROVISIONAL.** `rng_stream::move(self)` → success and next seeded sample sequence unchanged / move/copy coverage exists in `test_rng_stream.cpp`; self-move not named.
- **RNG-03 — PROVISIONAL.** `rng_stream::initialize(copy/move)` when source is destroyed → defined success/default-seeded state or documented failure / current stream suite verifies copying a live source; destroyed source behavior not found.
- **RNG-04 — PROVISIONAL.** `rng_stream::initialize()` after destroy, then reseed/sample → success and deterministic stream / reseed cases exist; post-destroy reinitialization sequence not located.
##### Other
- **RNG-05 — PROVISIONAL.** `ft_random_binomial(n, p)` at `p=0` and `p=1` → always 0 and n, respectively / distribution coverage file exists; exact endpoints not verified.
- **RNG-06 — PROVISIONAL.** `ft_random_geometric(p)` at `p=1` → exact first-success result per documented convention / distribution coverage exists; endpoint convention not verified.
- **RNG-07 — PROVISIONAL.** `rng_secure_bytes(nullptr, 0)` and `rng_secure_bytes(nullptr, positive)` → zero-length success, positive-length invalid argument / secure-byte/wrapper suites exist; pair not verified.
- **RNG-08 — PROVISIONAL.** `ft_random_int_vector(min,max,out,0)` and null output with positive count → exact result without writes/crash / vectorized suite exists; null/zero count pairing not verified.
- **RNG-09 — COVERED.** Invalid gamma-family parameters rejected before sampler consumes engine state / `test_rng_stream.cpp` has `test_rng_gamma_family_rejects_invalid_parameters_before_sampling` and engine comparison.
- **RNG-10 — COVERED.** Large Poisson rates remain consistent across seeded engines; invalid rate does not consume engine / `test_rng_stream.cpp` has named tests for both.

#### HTML
##### Lifecycle
- **HTML-01 — PROVISIONAL.** `html_document::destroy()` twice → success and destroyed state remains queryable per contract / `test_html_document_thread_safety.cpp` uses destroy in cleanup; repeated call not confirmed.
- **HTML-02 — MISSING.** `html_document::get_error()` while uninitialized → `su_abort()` / `html_document` declares the `_last_error` helpers; `_last_error` contract in `Libft/AGENTS.md` requires abort on uninitialized state. No abort test located in HTML test filenames.
- **HTML-03 — MISSING.** `html_document::get_error_str()` while uninitialized → `su_abort()` / Same contract/API evidence as HTML-02.
- **HTML-04 — MISSING.** `html_document::get_error()` after destroy → returns retained diagnostic without abort / Required by `Libft/AGENTS.md`; no after-destroy diagnostic test located.
- **HTML-05 — MISSING.** `html_document::get_error_str()` after destroy → returns retained diagnostic without abort / Required by `Libft/AGENTS.md`; no after-destroy diagnostic test located.
- **HTML-06 — PROVISIONAL.** `html_document::move(self)` with populated tree → success and root/tree remains intact / document tests cover moving into destination/releasing prior tree; self-move not confirmed.
- **HTML-07 — COVERED.** `enable_thread_safety()` allocation failure → error and object remains usable/recoverable / `test_html_document_thread_safety.cpp`: `test_html_document_enable_thread_safety_allocation_failure`.
- **HTML-08 — COVERED.** Deep copy preserves nested tree and sibling links; move replaces/reclaims old destination tree / `test_html_document_thread_safety.cpp` has explicit copy and move tests.
##### Other
- **HTML-09 — PROVISIONAL.** `html_create_node` allocation failure at tag allocation and text allocation depths → null and no partial allocation leak / `test_html.cpp` tests writer allocation failure, not constructor allocation depths; inspect allocator hooks to establish depths.
- **HTML-10 — PROVISIONAL.** `html_create_attr` allocation failure at key and value depths → null/no leak / No explicit attribute-construction failure case found by test-name inventory.
- **HTML-11 — COVERED.** `html_write_to_string` allocation failure returns null; success clears errno / `test_html.cpp` includes named allocation-failure and success-clears-errno tests.
- **HTML-12 — COVERED.** File writer retries short writes and reports stalled write failure / `test_html.cpp`: `test_html_file_writer_matches_string_and_retries_short_writes`.
- **HTML-13 — PROVISIONAL.** `html_find_by_selector` invalid/empty selector → documented null behavior without mutation / selector tests present in `test_html.cpp`; exact invalid-selector cases not inspected.

#### CLI
##### Other
- **CLI-01 — PROVISIONAL.** `cli_parse` sees valid option then invalid token → assert whether prior option values/presence are rolled back or retained per contract / `test_cli.cpp` exercises parse successes and failures, but rollback semantics not verified.
- **CLI-02 — PROVISIONAL.** `cli_parse` missing value after earlier valid option → exact command/positional state after error / missing-value validation exists, multi-token partial-state assertion not verified.
- **CLI-03 — PROVISIONAL.** `cli_merge_config_text` valid entry followed by malformed entry → exact partial-apply/rollback semantics / `test_cli_config.cpp` covers valid nested config and exact keys; malformed-after-valid transaction semantics not verified.
- **CLI-04 — PROVISIONAL.** `cli_format_help` buffer sizes 0, 1, exact-fit → required-size/error and no out-of-bounds write / help tests exist; exact size ladder not verified.
- **CLI-05 — PROVISIONAL.** `cli_generate_completion_script` buffer sizes 0, 1, exact-fit → required-size/error and no out-of-bounds write / completion tests cover nested paths/bounds, but exact capacity edge behavior not fully checked.
- **CLI-06 — PROVISIONAL.** `cli_get_double` values `nan`, `inf`, `-inf`, underflow and overflow → documented accepted/rejected result / `test_cli_get_double.cpp` exists; no exact boundary coverage identified from test names.
- **CLI-07 — PROVISIONAL.** `cli_parse` `--` terminator followed by option-looking positional → positional captured literally / No terminator test surfaced in CLI test-name search.
- **CLI-08 — PROVISIONAL.** Positional count exactly capacity then one beyond → exact success/error and count preservation / CLI tree/parse tests cover positionals; exact capacity boundary not verified.
- **CLI-09 — COVERED.** Signed/unsigned integer min/max accepted; one-past limits and whitespace invalid / `test_cli.cpp`: `test_cli_parse_integer_boundaries_rejects_overflow`.
- **CLI-10 — COVERED.** Inline long option exact-key match, repeated `=` remains in value, abbreviated key rejected / `test_cli.cpp`: `test_cli_parse_inline_long_option_requires_exact_match`.
- **CLI-11 — COVERED.** Completion nested paths generated and bounded / `test_cli_completion.cpp`: both named tests.

### Parsing
#### JSon
##### Lifecycle
- **PAR-01 — MISSING.** `json_document.initialize()` from state 0 / success yields usable empty document; pre-init access reports lifecycle error
- **PAR-02 — MISSING.** `json_document.destroy()` from state 0 / no-op success; repeated destroy remains success
- **PAR-03 — MISSING.** initialized document `destroy()` / releases tree/mutex, becomes destroyed; access guards; error access remains valid
- **PAR-04 — MISSING.** `initialize()` after destroy / reinitializes clean empty object
- **PAR-05 — MISSING.** `destroy()` while thread safety enabled / disables safety first and cleans up even if disable reports error
- **PAR-06 — MISSING.** `initialize(const json_document&)` / copy into uninitialized/destroyed destination; source intact, equal tree
- **PAR-07 — COVERED.** `initialize(const json_document&)` allocation failure / `test_json_document_copies_text_directly_and_preserves_destination_on_failure` asserts existing destination unchanged and retry/copy succeeds; this does not assert state 1 from failed initialization
- **PAR-08 — MISSING.** `move(json_document&)` / rvalue initialize / transfer ownership; verify source permitted moved-from state and destination content; retry/reuse source
- **PAR-09 — MISSING.** destructor from uninitialized/destroyed/initialized / silent cleanup, no double free; documented destructor reset behavior
- **PAR-10 — MISSING.** JSON stream reader/writer init/destroy / inspect C APIs’ state fields/contract before applying class lifecycle-state rules; test idempotence and reuse if supported
##### Other
- **PAR-11 — COVERED.** JSON token grammar / `test_json_reader.cpp` separately covers null input, missing quote/colon/closing delimiter/fraction digits/exponent digits; each malformed input returns expected errno
- **PAR-12 — COVERED.** decoded strings / escaped-string decoding and rejection of raw controls; allocation-failure recovery asserted
- **PAR-13 — COVERED.** spans and sources / long span file/string parity; missing-file errno; stream reader small buffer, one-byte numeric token, callback error/over-report, allocator cap
- **PAR-14 — COVERED.** stream writer / partial writes, callback over-report, reset/reuse after failed document; serializer output preservation on allocation failure
- **PAR-15 — COVERED.** pointers and updates / JSON pointer valid/missing/escape/empty-segment cases; update failure preserves old values/big-number state
- **PAR-16 — COVERED.** schema evolution / migration version route/order and registry allocation retry (`test_json_schema_evolution.cpp`)
- **PAR-17 — MISSING.** nested parse allocation sweep / fail each allocation during nested object/array growth and assert no leak, stable error, retry
- **PAR-18 — MISSING.** numeric/string boundaries / raw embedded NUL, unicode escape truncation at each byte, maximum numeric magnitude and just-overflow
- **PAR-19 — MISSING.** call-level malformed truncation matrix / test each JSON production cut at every byte boundary, beyond the existing selected malformed examples

#### XML
##### Lifecycle
- **PAR-20 — COVERED.** initialize + uninitialized guard / `test_xml_document_initialize_and_thread_guard` verifies use guard and enable/disable behavior
- **PAR-21 — COVERED.** initialize after destroy / `test_xml_document_initialize_after_destroy_succeeds` verifies clean reuse
- **PAR-22 — MISSING.** destroy from state 0 and state 1 / both no-op success; repeated destroy is safe
- **PAR-23 — MISSING.** initialized destroy / returns success, releases resources, subsequent access is rejected and error access valid
- **PAR-24 — MISSING.** destroy while safety enabled / automatic disable is first cleanup and no mutex survives
- **PAR-25 — COVERED.** copy initialization failure / `test_xml_document_copy_failure_destroys_destination_and_allows_retry` checks destroyed destination and retry
- **PAR-26 — COVERED.** move into initialized destination / `test_xml_document_move_into_initialized_destination_preserves_source_thread_safety` checks replacement and source safety state
- **PAR-27 — COVERED.** copy ownership / `test_xml_document_copy_preserves_attributes_and_namespace_ownership` checks attributes/namespaces
- **PAR-28 — MISSING.** destructor across all states / silent cleanup and no double-release
- **PAR-29 — PROVISIONAL.** xml_node lifecycle / establish whether node is an independently initialized lifecycle object or document-owned node before adding state assertions
##### Other
- **PAR-30 — COVERED.** malformed load / `test_xml_document_load_from_string_invalid_inputs` asserts failures; `test_xml_document_loads_long_file_spans_and_rejects_invalid_input` checks long spans
- **PAR-31 — COVERED.** allocation failure / load, writer buffer growth, and child allocation failure tests; atomic output/destination preservation verified
- **PAR-32 — COVERED.** serialization / string/file output round trip; short/zero progress failure paths covered
- **PAR-33 — COVERED.** locking / root locking and null node rejection covered
- **PAR-34 — MISSING.** parse cut points / truncate tag, attribute quote, entity, namespace declaration, and mixed content at each byte boundary
- **PAR-35 — MISSING.** allocation sweep / inject failure across all node/attribute/namespace allocations, then assert retry and no leaked partial tree
- **PAR-36 — MISSING.** depth/count ceilings / establish and exercise maximum XML nesting/node count and one beyond
- **PAR-37 — MISSING.** binary/control boundaries / embedded NUL and invalid XML control bytes with exact error and unchanged destination

#### YAML
##### Lifecycle
- **PAR-38 — MISSING.** default → initialize / valid empty value; pre-init operation fails in expected state
- **PAR-39 — MISSING.** destroy from uninitialized/already destroyed / no-op success and idempotence
- **PAR-40 — MISSING.** destroy initialized tree / releases nested members; post-destroy guard/error access conforms
- **PAR-41 — MISSING.** initialize after destroy / clean reusable empty value
- **PAR-42 — COVERED.** copy initialization success / `test_yaml_value_copy_and_move_keep_nested_ownership_and_key_order` verifies copied nested ownership/order
- **PAR-43 — COVERED.** move initialization success / same body verifies move ownership/order
- **PAR-44 — COVERED.** copy initialization failure / `test_yaml_value_copy_failure_cleans_destination_and_keeps_source` verifies cleanup/source retention
- **PAR-45 — MISSING.** destroy with thread safety enabled / disables first, frees mutex and members
- **PAR-46 — COVERED.** thread safety guard / `test_yaml_value_thread_safety_guard` exercises guarded use, but not safety toggling across destroy/reinitialize
- **PAR-47 — MISSING.** destructor in each state / cleanup silent and repeat-safe
##### Other
- **PAR-48 — COVERED.** reader malformed/EOF / malformed structure and premature EOF return errors
- **PAR-49 — COVERED.** reader allocation rollback / allocation and scalar setter failure; map growth rollback preserves ordering
- **PAR-50 — COVERED.** file and chunks / read error and nonempty multi-chunk file tests
- **PAR-51 — COVERED.** values/DOM / embedded-NUL counted slices, trim no-allocation, scalar preserve-on-failure, duplicate order, failed DOM output preservation
- **PAR-52 — COVERED.** writer / round-trip, write failure, preserves order and prior output on failure
- **PAR-53 — MISSING.** parser allocation sweep / fail each nested map/list/span allocation; assert no partial tree and retry
- **PAR-54 — PROVISIONAL.** boundary grammar / EOF at every indentation/token boundary, escaped scalar cut points, deeply nested limit and just over limit
- **PAR-55 — MISSING.** destructor and empty-aggregate distinction / prove empty document, empty scalar, empty list, and empty map have distinct expected semantics after reuse

#### CSV
##### Lifecycle
- **PAR-56 — MISSING.** default initialize / usable empty document after success; guards before init
- **PAR-57 — MISSING.** destroy from uninitialized/destroyed / no-op success and repeated-destroy safety
- **PAR-58 — MISSING.** initialized destroy / rows/header index released and use rejected afterward
- **PAR-59 — MISSING.** initialize after destroy / empty clean document; no prior rows or header index
- **PAR-60 — MISSING.** `initialize(content)` parse failure / failed destination is destroyed; retry succeeds
- **PAR-61 — MISSING.** `initialize(source)` / `initialize_from_file` failure / backend/read failure leaves destroyed destination and no stale rows
- **PAR-62 — MISSING.** copy/move initialize + `move` / source/target states, row/header ownership, initialized destination replacement
- **PAR-63 — MISSING.** thread safety and destructor / if public thread safety exists, toggle/destroy assertions; destructor from each state
- **PAR-64 — PROVISIONAL.** safety API applicability / inspect remaining `csv.hpp` declarations; visible methods do not establish whether concurrency safety is an exposed contract
##### Other
- **PAR-65 — COVERED.** quoting/delimiters / `test_csv_split_line_handles_quotes_and_empty_fields`, unclosed quote, escaping, structural delimiter rejection
- **PAR-66 — COVERED.** rows and line endings / round-trip, embedded newline, CRLF, trailing/consecutive empty fields
- **PAR-67 — COVERED.** input sources/errors / file/backend reads/writes, empty input/file, missing file, malformed and unclosed quotes
- **PAR-68 — COVERED.** typed/header access / custom/tab delimiters, uint64 negative/overflow, header lookup/typed access/iteration, empty-document header
- **PAR-69 — COVERED.** shared scanner boundaries / `test_csv_shared_field_scanner_preserves_line_and_document_boundaries` checks line/document boundaries
- **PAR-70 — MISSING.** allocation-failure rollback / failures at field/row/header-index append retain aligned prior data and allow retry
- **PAR-71 — PROVISIONAL.** chunk boundaries / split CRLF, doubled quote, quoted delimiter/newline at each stream chunk edge
- **PAR-72 — MISSING.** uint64 upper boundary / assert zero, UINT64_MAX accepted and UINT64_MAX+1 rejected; existing test only establishes negative/overflow generally

#### Parser
##### Lifecycle
- **PAR-73 — COVERED.** `ft_dom_node.destroy()` then initialize / `test_dom_node_destroy_releases_storage_and_allows_reinitialization` confirms storage release and reuse
- **PAR-74 — COVERED.** backend base virtual lifecycle / `test_parser_document_backends_share_lifecycle_and_lock_through_base_references` confirms base dispatch, safety and reuse
- **PAR-75 — MISSING.** DOM node initialize from state 0 and use guard / successful empty node, pre-init guard and error access in destroyed state
- **PAR-76 — MISSING.** `ft_dom_document` lifecycle / default, initialize/destroy twice, reinitialize and destructor
- **PAR-77 — MISSING.** validation report lifecycle / initialize/destroy/reuse, errors cleared, post-destroy diagnostics valid
- **PAR-78 — MISSING.** schema lifecycle / initialize/destroy/reuse and rule cleanup
- **PAR-79 — MISSING.** each backend destroy idempotence / file/memory/http sources and sinks: state 0/1 no-op, initialized cleanup
- **PAR-80 — COVERED.** backend destroy and reinit / backend test body destroys base refs then reinitializes source/sink and verifies reset fields
- **PAR-81 — MISSING.** safety-enabled destroy for each lifecycle class / automatically disables safety and removes mutex before owned data cleanup
- **PAR-82 — PROVISIONAL.** DOM/report/schema move/copy lifecycle / inspect each declared class and ownership contract before deciding expected source state; some types may disallow move
##### Other
- **PAR-83 — COVERED.** node and schema allocation failure / attribute growth rollback; schema diagnostic allocation failure and reusable report
- **PAR-84 — COVERED.** path/schema validation / nested find, missing segment, no-allocation find, required/type mismatch
- **PAR-85 — COVERED.** conversion bridges / JSON/XML/YAML round-trip, invalid root, failed conversion preserves destination
- **PAR-86 — COVERED.** file/memory backends / binary adoption/storage rollback, read/write source errors and empty payload
- **PAR-87 — COVERED.** HTTP backend / endpoint rollback, binary transport, endpoint shared-copy bounded storage and allocation failure
- **PAR-88 — MISSING.** exhaustive failpoint sweep / each node/index/schema/report/backend allocation; source/output preservation and retry
- **PAR-89 — MISSING.** partial I/O / short, zero-progress and mid-buffer error at every backend read/write boundary
- **PAR-90 — MISSING.** maximum sizes and path escapes / count/depth boundaries and malformed escape cut points beyond tested missing segments
- **PAR-91 — PROVISIONAL.** lock/setup failure injection / establish test hook support and lock error contract for each type; existing tests test lock behavior but not injected setup failure

#### Regex
##### Lifecycle
- **PAR-92 — PROVISIONAL.** cache lifecycle/cleanup / establish cache lifetime, eviction and shutdown cleanup; lifecycle rules apply only if module class owns external resources
- **PAR-93 — PROVISIONAL.** concurrent cached calls / determine cache synchronization contract; if shared mutable cache, concurrent equal/different patterns yield correct independent results
##### Other
- **PAR-94 — COVERED.** counts / `test_regex_count_matches.cpp` asserts non-overlap count and no-match result
- **PAR-95 — COVERED.** invalid inputs / null pattern/text/output and invalid syntax return errors; output sentinel unchanged where asserted
- **PAR-96 — COVERED.** empty and zero-width / empty input, empty pattern, alternation zero-width, anchors produce exact counts
- **PAR-97 — COVERED.** cache/captures/replacement / same-content reuse, capture spans/unmatched group, replacement and match/search semantics
- **PAR-98 — MISSING.** allocation/compile retry / injected compile/cache insertion failure then valid retry and deterministic diagnostics
- **PAR-99 — PROVISIONAL.** pattern/input boundaries / very long pattern/text, count near max, multibyte bytes, cache capacity/eviction
- **PAR-100 — MISSING.** semantics regression / explicitly test supported/unsupported lookaround and anchor behavior rather than infer from current selected patterns

### Protocol
#### Networking
##### Lifecycle
- **NET-01 — MISSING.** `ft_socket::initialize`; already initialized / `Modules/Networking/socket_class.hpp` / Return documented invalid-state result; original owned descriptor remains usable. No direct FT_TEST found for duplicate initialization.
- **NET-02 — MISSING.** `ft_socket::destroy`; destroy twice / same / Second destroy is safe/idempotent per lifecycle contract; descriptor is not double-closed. No direct test found.
- **NET-03 — COVERED.** `socket_handle::move`; destination close fails / `Test/Test/test_networking_socket_handle_lifecycle.cpp:test_networking_socket_handle_move_keeps_source_when_destination_close_fails` / Move reports failure and source retains ownership. Inspected body.
- **NET-04 — MISSING.** `event_loop_run`; null/uninitialized loop / `Modules/Networking/networking.hpp` / `event_loop_wait_impl` rejects a null loop with `FT_ERR_INVALID_ARGUMENT`; `event_loop_run` maps any wait failure to `-1`. Add null and initialized-but-uninitialized loop cases asserting `-1` and no wait. No direct FT_TEST found.
- **NET-05 — COVERED.** event loop destroy while waiter is blocked / `Test/Test/test_networking_event_loop.cpp:test_networking_event_loop_destroy_wakes_waiter` / Waiter wakes and teardown completes. Inspected named body presence; retain as covered.
- **NET-06 — COVERED.** `networking_message_transport::initialize`; reinitialize with live peer IDs / `Test/Test/test_networking_message_transport.cpp:test_networking_message_transport_reinitialize_preserves_ids_and_rejects_stale_handles` / IDs persist and old handles reject.
- **NET-07 — COVERED.** transport `move`; old handles used after move / same file, `test_networking_message_transport_move_invalidates_old_handles` / Handles from moved-from object are rejected.
- **NET-08 — MISSING.** `networking_message_transport::destroy`; destroy twice then initialize again / `Modules/Networking/message_transport.hpp` / `destroy()` handles uninitialized/destroyed state by disabling thread safety and returning that status; after a clean destroy it is expected to succeed again. Assert repeated destroy, then reinitialize and use an empty transport. No direct repeated-destroy FT_TEST found.
- **NET-09 — COVERED.** close with reliable data queued / `Test/Test/test_networking_message_transport.cpp:test_networking_message_transport_graceful_close_drains_reliable_data` / Queued reliable data drains before final close.
- **NET-10 — MISSING.** close same peer twice after remote close event / `Modules/Networking/message_transport.hpp` / `close_connection` returns success immediately for `CLOSED`, before emitting another event. Assert duplicate local close yields success and exactly one terminal event. `test_networking_message_transport_close_frame_and_peer_events` covers one close only.
##### Other
- **NET-11 — COVERED.** reliable message fragmentation round-trip / `Test/Test/test_networking_message_transport.cpp:test_networking_message_reliable_fragmented_roundtrip` / Reassembled payload matches input.
- **NET-12 — COVERED.** reassembly allocation failure / same file, `test_networking_message_reassembly_failure_does_not_publish_partial_data` / No partial publication; retry can complete.
- **NET-13 — COVERED.** named datagram send/event enqueue failure hooks / same file, `test_networking_message_transport_send_and_event_failure_hooks` / Injected native-adapter boundary errors propagate and state remains coherent.
- **NET-14 — COVERED.** event-loop registration allocation failure / `Test/Test/test_networking_event_loop.cpp:test_networking_event_loop_add_socket_reports_allocation_failure` / Error returned without invalid registration.
- **NET-15 — PROVISIONAL.** native selector/epoll/kqueue registration failure after OS handle allocation / `networking_select.cpp`, `networking_epoll.cpp`, `networking_kqueue.cpp` / Error surfaced and OS registration/handle cleaned up; platform-specific body and CI matrix need separate audit.
- **NET-16 — PROVISIONAL.** native socket send/receive interruption/close race / `networking.cpp`, `networking_send_utils.cpp` / Return translates native status and preserves/cleans descriptor as API promises. Existing thread-safety and invalid-IP tests are adjacent; exhaustive native branches not checked.

#### API
##### Lifecycle
- **API-01 — MISSING.** `api_tls_client::initialize(host,port,timeout)` with invalid port/timeout / `Modules/API/tls_client.hpp` / Reject before opening transport; diagnostics identify invalid argument. No matching lifecycle validation test found.
- **API-02 — MISSING.** `api_tls_client::request` before successful initialize / same / Reject with not-initialized result and no socket activity. No direct test found.
- **API-03 — MISSING.** `api_tls_client::destroy` twice / same / `api_tls_client::destroy` returns success immediately in uninitialized or destroyed state. Assert repeated destroy returns success and leaves client invalid. No direct FT_TEST found.
- **API-04 — MISSING.** `api_tls_client::move` from initialized source into initialized destination / same / Destination cleanup/transfer is transactional; source becomes invalid only after successful transfer. No direct test found.
- **API-05 — COVERED.** `api_streaming_handler::move` transfers callback and mutex / `Test/Test/test_api_http_plain.cpp:test_api_streaming_handler_move_transfers_callback_and_mutex` / Target receives callback/mutex and source no longer owns them. Inspected body.
- **API-06 — PROVISIONAL.** `api_promise::request` called twice while first request pending / `Modules/API/promise.hpp` / Explicitly reject or serialize duplicate request; only one callback/completion. Contract and exact FT_TEST body not established.
- **API-07 — COVERED.** promise response ownership when result is never published / `Test/Test/test_api_promise.cpp:test_api_promise_releases_unpublished_response` / Unpublished response is released.
##### Other
- **API-08 — COVERED.** malformed chunk delimiter before streaming callback / `Test/Test/test_api_http_plain.cpp:test_api_http_stream_chunked_validates_delimiter_before_callback` / Callback is not invoked for invalid framing.
- **API-09 — COVERED.** transport hook snapshot queried on one thread while replacement occurs elsewhere / same file, `test_api_transport_hook_snapshot_survives_other_thread_replacement` / Snapshot remains valid for current request.
- **API-10 — COVERED.** connection-pool key allocation failure then retry / `Test/Test/test_api_connection_pool.cpp:test_api_connection_pool_formats_port_and_checks_key_allocation` / Failure propagates; later valid attempt succeeds.
- **API-11 — COVERED.** native connect failure diagnostics / `Test/Test/test_api_request.cpp:test_api_request_connect_failure_sets_errno` / Connect failure recorded in errno/diagnostics.
- **API-12 — COVERED.** native send failure diagnostics / same file, `test_api_request_send_failure_sets_errno` / Send failure recorded.
- **API-13 — PROVISIONAL.** native TLS read failure after successful handshake while pool connection is reused / `Modules/API/api_request_tls.cpp`, `api_connection_pool.cpp` / Failed socket evicted, one retry according to policy, no stale pooled handle. Existing TLS diagnostics/pool coverage is adjacent but exact sequence not checked.

#### CrossProcess
##### Lifecycle
- **CP-01 — COVERED.** `cp_receive_memory`; invalid descriptor with prefilled result / `Test/Test/test_cross_process_receive.cpp:test_cross_process_receive_invalid_descriptor_preserves_result` / Error returned, result payload/name preserved, consumed false.
- **CP-02 — COVERED.** receive mapping open fails because mapping is missing / same file, `test_cross_process_receive_memory_missing_mapping` / I/O error and no published partial result.
- **CP-03 — COVERED.** receive cleanup/unlock fails after payload bytes are consumed / same file, `test_cross_process_receive_memory_cleanup_failure_reports_consumed` / consumed true accurately reports clearing; cleanup error remains observable.
- **CP-04 — COVERED.** receive mutex wait times out / same file, `test_cross_process_receive_memory_mutex_timeout` / Timeout returned; output remains unconsumed.
- **CP-05 — COVERED.** Windows exact buffer receive and retry / `Test/Test/test_cross_process_memory_windows.cpp:test_cross_process_memory_windows_exact_buffer_and_retry` / Exact payload boundary and retry semantics asserted on Windows.
- **CP-06 — MISSING.** `cp_receive_descriptor`; peer sends only a partial fixed-size descriptor then closes / `Test/Test/test_cross_process_validation.cpp` nearby wire tests / Return truncated-I/O error and leave destination message unchanged. No FT_TEST body for partial frame found.
- **CP-07 — MISSING.** `cp_send_descriptor`; invalid/closed socket / `Modules/CrossProcess/CrossProcess_send_descriptor.cpp` / Return native-I/O mapped error without changing caller message. No direct FT_TEST found.
##### Other
- **CP-08 — COVERED.** wire descriptor round-trip / `Test/Test/test_cross_process_validation.cpp:test_cross_process_descriptor_wire_round_trip` / Encoded bytes decode to same fields.
- **CP-09 — COVERED.** malformed descriptor decode / same file, `test_cross_process_descriptor_wire_decode_is_transactional` / Invalid wire rejected without partially mutating output.
- **CP-10 — COVERED.** write payload exceeds mapping capacity / `Test/Test/test_cross_process_write.cpp:test_cross_process_write_memory_length_error` / Out-of-range and mapped bytes/error slot unchanged.
- **CP-11 — COVERED.** write null payload with nonzero length / same file, `test_cross_process_write_memory_null_payload` / Invalid argument.
- **CP-12 — COVERED.** malformed payload address below/outside base / same file, `test_cross_process_write_memory_invalid_payload_offset`; validation duplicate also in `test_cross_process_validation.cpp` / Invalid argument; bytes unchanged.
- **CP-13 — COVERED.** robust mutex owner death during write / `Test/Test/test_cross_process_write.cpp:test_cross_process_write_memory_recovers_owner_death` / Recovery result is handled without committing unsafe state.
- **CP-14 — COVERED.** descriptor socket disconnect during receive / `Test/Test/test_cross_process_receive.cpp:test_cross_process_receive_memory_descriptor_disconnect` / Return error without publishing result.

#### Command
##### Lifecycle
- **CMD-01 — MISSING.** `command_stack_initialize`; null stack / `Modules/Command/command_stack.cpp` / Invalid pointer. Existing file covers invalid storage but not null stack specifically.
- **CMD-02 — COVERED.** initialize with nonzero undo capacity and null undo storage / `Test/Test/test_command.cpp:test_command_stack_initialize_rejects_null_storage_with_capacity` / Invalid pointer.
- **CMD-03 — MISSING.** initialize with nonzero redo capacity and null redo storage / same method / Invalid pointer; caller-provided arrays unchanged. Existing test checks only undo-null side.
- **CMD-04 — MISSING.** `command_stack_clear` called with null stack / `Modules/Command/command_stack.cpp` / Implementation returns without mutation for a null pointer. Assert call completes; no direct FT_TEST found.
- **CMD-05 — MISSING.** count/can/peek queries called with null stack / same / Implementation returns zero/false/null for null stack across the exposed query methods. Assert each result; no direct FT_TEST found.
##### Other
- **CMD-06 — COVERED.** execute callback returns error / `Test/Test/test_command.cpp:test_command_stack_execute_failure_is_not_recorded` / Error propagated and action absent from undo stack.
- **CMD-07 — COVERED.** undo callback returns error / same file, `test_command_stack_undo_failure_restores_undo_entry` / Error propagated and entry restored.
- **CMD-08 — COVERED.** redo execute callback returns error / same file, `test_command_stack_redo_failure_restores_redo_entry` / Error propagated and entry restored to redo.
- **CMD-09 — COVERED.** execute with no undo capacity / same file, `test_command_stack_execute_reports_full_when_no_undo_capacity` / Callback behavior and full result are asserted; no stack mutation.
- **CMD-10 — PROVISIONAL.** undo succeeds but redo storage has zero capacity / `Modules/Command/command_stack.cpp:command_stack_undo` / Clarify contract: action has already been undone but cannot be moved to redo. Assert returned full/error and a coherent, documented history. This corner has no direct FT_TEST and the contract may require a design decision.
- **CMD-11 — COVERED.** execute missing callbacks / `Test/Test/test_command.cpp:test_command_stack_execute_rejects_missing_callbacks` / Invalid argument and no action recorded.

### Resources
#### CMA
##### Other
- **CMA-C01 — COVERED.** CMA backend hooks / Other / Install test backend; allocate/free through hooks and verify ownership callbacks / `test_cma_backend.cpp` (`test_cma_backend_hooks`)
- **CMA-C02 — COVERED.** `cma_realloc` / Other / Inject realloc failure; original pointer and contents remain valid / `test_cma_alloc.cpp` (`test_cma_realloc_failure_preserves_original_buffer`)
- **CMA-G01 — PROVISIONAL.** `cma_set_backend` / Other / Reject/rollback failed backend transition; old backend continues owning outstanding allocation; later valid switch works / `CMA.hpp`, `cma_backend.cpp`; adjacent backend and transition-timeout tests do not assert failed replacement rollback together with a live allocation. No authoritative transactional transition contract or exact failure seam was confirmed.
- **CMA-G02 — MISSING.** `cma_aligned_alloc`, `cma_realloc` / Other / Fail the exact aligned-allocation/realloc backend call; assert null/error, unchanged stats/old realloc pointer, accepted alignment and size boundaries / `test_cma_failure_injection.hpp/.cpp` exposes fail-next/fail-on-call controls. Existing tests do not establish this full API-level boundary matrix.

#### SCMA
##### Lifecycle
- **SCMA-C01 — COVERED.** `scma_initialize` / Lifecycle / Initial heap allocation failure leaves runtime offline and retry succeeds / `test_scma_allocation_failure.cpp` (`test_scma_initial_heap_allocation_failure_allows_retry`)
##### Other
- **SCMA-C02 — COVERED.** `scma_resize` / Other / Heap growth allocation failure preserves old size and bytes; retry succeeds / `test_scma_allocation_failure.cpp` (`test_scma_resize_heap_allocation_failure_preserves_size_and_contents`)
- **SCMA-C03 — COVERED.** block table growth / Other / Both growth attempts fail; no handle/size/capacity state changes; previous handle remains readable; retry allocates / `test_scma_allocation_failure.cpp` (`test_scma_block_table_growth_checks_both_failed_attempts`)
- **SCMA-C04 — COVERED.** `scma_compact` / Other / Compaction order allocation failure falls back; live handles and bytes remain valid / `test_scma_compaction_failure.cpp` (`test_scma_compaction_order_allocation_failure_falls_back`)
##### Lifecycle
- **SCMA-G01 — PROVISIONAL.** `scma_shutdown`, `scma_initialize` / Lifecycle / Call shutdown before initialization and repeatedly; assert runtime remains offline, then initialize/use/shutdown successfully / `test_scma_lifecycle.cpp` covers initialize cycle and runtime checks but does not make pre-init/repeated shutdown an explicit assertion. `scma_shutdown` in `scma_state.cpp`.
- **SCMA-G02 — MISSING.** `scma_initialize` with thread safety enabled / Lifecycle / Force mutex lock failure after setup; assert runtime is offline, heap/metadata are released, then clear failure and retry successfully / `test_scma_mutex_failure.cpp` (`test_scma_initialize_mutex_lock_failure`) currently checks the error and invokes shared cleanup, but does not assert offline state/resource rollback/retry. Existing lock override is a deterministic hook.
- **SCMA-D01 — DRAFTED alias, not additive.** Canonical case SACC-L07 in [`missing_test_cases/scma_accessor.md`](missing_test_cases/scma_accessor.md): `initialize(handle)` from inactive handle rolls partial initialization back to destroyed state. `test_scma_accessor_initialize_with_inactive_handle_leaves_destroyed_state` is registered/body inspected, unrun.
- **SCMA-D02 — DRAFTED alias, not additive.** Canonical case SACC-L16 in [`missing_test_cases/scma_accessor.md`](missing_test_cases/scma_accessor.md): move from destroyed source into initialized destination propagates destroyed state. `test_scma_accessor_move_from_destroyed_source_propagates_destroyed_state` is registered/body inspected, unrun.
- **SCMA-D03 — DRAFTED alias, not additive.** Canonical case SACC-L18 in [`missing_test_cases/scma_accessor.md`](missing_test_cases/scma_accessor.md): move from uninitialized source triggers lifecycle abort. `test_scma_accessor_move_from_uninitialised_source_aborts` is registered/body inspected, unrun.

#### Compatebility
##### Other
- **COMP-C01 — COVERED.** `cmp_file_copy` preflight paths / Other / Invalid/missing/permission source or destination errors map correctly and success clears error / `test_compatebility_file_ops.cpp` has explicit file-copy error and success cases.
##### Lifecycle
- **COMP-C02 — COVERED.** file watch lifecycle / Lifecycle / Allocation retry, inactive stop, stop-from-callback, restart and event delivery / `test_file_watch.cpp` cases explicitly cover these paths; watch implementation is under `Compatebility_file_watch.cpp`.
- **COMP-C03 — COVERED.** service shim / Lifecycle / Daemonize/pid-file and signal install/reject/dispatch/restore behavior / `test_system_utils_service.cpp`; this is System_utils-facing coverage through the compatibility service shim.
##### Other
- **COMP-G01 — PROVISIONAL.** `cmp_file_copy`, `cmp_read`, `cmp_write`, `cmp_close` / Other / Fail after destination opens; assert descriptors close, source remains intact, and destination follows documented partial-file policy / `Compatebility_file_ops.cpp`; current tests mostly cover preflight/native errors. Deterministic short-write/close seam availability remains unverified.
##### Lifecycle
- **COMP-G02 — PROVISIONAL.** native file watch setup/read / Lifecycle / Force Windows/POSIX native handle creation failure and event-read failure; assert handles/callback worker release and retry succeeds / `test_file_watch.cpp` covers lifecycle/allocation retry, not verified platform syscall failure injection.
- **COMP-G03 — PROVISIONAL.** service setup rollback / Lifecycle / Fail a native Windows/POSIX setup step after pid-file/signal resource acquisition; assert prior resource restoration and status mapping / `test_system_utils_service.cpp` covers successful signal restoration and reject paths; partial native setup rollback seam/coverage unresolved.

#### System_utils
##### Lifecycle
- **SU-C01 — COVERED.** `su_fopen` / Lifecycle / Allocation or mutex setup failure after open closes native descriptor and retry succeeds / `test_system_utils_file_stream.cpp` includes allocation and mutex initialization failure cases.
- **SU-C02 — COVERED.** environment snapshot restore / Lifecycle / Native restore failure is recoverable and a later restore succeeds / `test_system_utils_env_sandbox.cpp` (`test_su_environment_sandbox_restore_can_retry_after_native_failure`)
##### Other
- **SU-C03 — COVERED.** resource tracer registry / Other / Ordered tracer snapshot executes under allocation limit; duplicate/missing/null registration boundaries reported / `test_system_utils_resource_tracer.cpp` and `test_system_utils_additional_coverage_2.cpp` named cases.
##### Lifecycle
- **SU-G01 — MISSING.** stream `fwrite`/flush/`fclose` / Lifecycle / Inject write/flush/close failure after open; close attempted once, state resets, retry succeeds / `System_utils_file_stream.cpp`/`file_io.cpp`; tests cover short writes/retries and open cleanup. Late close/flush injection not established.
##### Other
- **SU-G02 — MISSING.** tracer registration / Other / Fail registry insertion; count/state unchanged, unregister remains safe, later registration succeeds / `System_utils_resource_tracer.cpp`; current tests cover duplicate/missing/ordered snapshot, but std-container insertion failure seam is unresolved.

#### PThread
##### Lifecycle
- **PT-C01 — COVERED.** `pt_mutex`, `pt_recursive_mutex` / Lifecycle / Native allocation failure leaves invalid/destroyed state, safe cleanup, initialize retry works / `test_pthread_mutex_allocation_failure.cpp` (`*_native_allocation_failure_allows_retry`)
- **PT-C02 — COVERED.** mutex lifecycle / Lifecycle / Initialize/destroy/reinitialize, idempotent destroy and destroyed/uninitialized guards / `test_pthread_mutex_lifecycle.cpp`, `test_pthread_recursive_mutex_lifecycle.cpp` contain explicit lifecycle/abort cases.
- **PT-C03 — COVERED.** `pt_condition_variable` / Lifecycle / Native condition initialization failure can retry; wait ownership/state guards hold / `test_pthread_condition_variable_thread_safety.cpp` (`test_pt_condition_variable_can_retry_after_native_condition_init_failure`)
##### Other
- **PT-G01 — PROVISIONAL.** `pt_thread_create` / Other / Native create failure resets output handle, routine does not run, error mapping is exact, subsequent create/join succeeds / `pthread_thread_create.cpp`; `test_pthread_thread.cpp` covers invalid args, join/detach errors and timed-join retry. A deterministic native-create failure seam is not confirmed.

#### Threading
##### Lifecycle
- **TH-C01 — COVERED.** `ft_thread_pool::initialize` / Lifecycle / Worker storage allocation failure leaves pool retryable; retry and submitted task succeed / `test_thread_pool.cpp` (`test_threading_pool_can_retry_after_worker_storage_allocation_fails`)
##### Other
- **TH-C02 — COVERED.** `ft_task_scheduler` queue submission / Other / Queue allocation failure releases scheduler lock; subsequent task submits and runs / `test_task_scheduler.cpp` (`test_task_scheduler_queue_failure_releases_mutex`)
- **TH-C03 — COVERED.** `ft_barrier::arrive_and_wait` / Other / Required participants pass one barrier generation / `test_pthread_barrier.cpp` (`test_pthread_barrier_releases_all_participants`)
- **TH-C04 — COVERED.** `ft_barrier::initialize`, cancellation wait / Other / Zero participants rejected; pre-cancelled waiter returns terminated / `test_pthread_barrier.cpp` (`test_pthread_barrier_rejects_zero_and_observes_cancel`)
##### Lifecycle
- **TH-C05 — DRAFTED.** `ft_barrier::destroy` / Lifecycle / Destroy twice, operation reports not-initialized, reinitialize and complete another generation / `test_pthread_barrier.cpp` (`test_pthread_barrier_destroy_is_idempotent_and_reusable`) is present in the worktree and inspected, but unrun
##### Other
- **TH-C06 — COVERED.** `ft_task_scheduler` delayed/periodic cancellation / Other / Cancel accepted delayed and periodic tasks; assert neither callable executes and scheduler destroys cleanly / `test_pthread_task_scheduler_cancel.cpp` (`test_task_scheduler_cancel_after_handle`, `test_task_scheduler_cancel_periodic_handle`) bodies inspected; both assert zero executions after cancellation.
##### Lifecycle
- **TH-G01 — PROVISIONAL.** `ft_barrier::destroy` while waiter blocks / Lifecycle / Start one waiter short of threshold; destroy; assert waiter wakes with `FT_ERR_TERMINATED`, destroy/reinitialize and complete a fresh generation / `threading_concurrency.cpp` increments generation and notifies on destroy. Existing barrier cases do not assert destroy waking an already blocked waiter.
- **TH-G02 — MISSING.** `ft_task_scheduler` accepted delayed task cancellation / Lifecycle / Cancel a far-future accepted task; assert capture released exactly once, task does not run, terminal handle/future state, destroy/reinitialize / `test_pthread_task_scheduler_cancel.cpp` already asserts accepted delayed and periodic tasks do not execute after cancellation. Only exact-once capture cleanup/terminal future behavior remains unverified; this residual is provisional.
- **TH-G03 — PROVISIONAL.** `ft_thread_pool::initialize` worker creation rollback / Lifecycle / Fail native worker creation after worker 1 starts; assert started worker joined, no task executes post-failure, retry starts and runs once / `threading_thread_pool.cpp` contains rollback. `test_thread_pool.cpp` covers worker-storage allocation retry, not native worker-create failure; injection seam unverified.

### Runtime
#### Voxel
##### Lifecycle
- **VX-L01 — COVERED.** chunk initialize twice (state 2 -> abort) / `Test/Test/test_game_voxel_chunk_lifecycle_additional_batch.cpp`, `test_game_voxel_chunk_initialize_twice_aborts` / SIGABRT
- **VX-L02 — COVERED.** chunk initialize from state 0 / same file, `...initialize_succeeds_clean` / success, clean initialized data
- **VX-L03 — COVERED.** chunk destroy twice (2 -> 1 -> 1) / same file, `...destroy_twice_is_safe` / both success
- **VX-L04 — COVERED.** chunk initialize after destroy (1 -> 2) / same file, `...reinitialize_after_destroy` / success
- **VX-L05 — COVERED.** chunk self move / same file, `...self_move_is_safe` / success/no state loss
- **VX-L06 — COVERED.** chunk accessors in state 0 abort vs explicitly safe dirty/serialize calls / `test_game_voxel_chunk_lifecycle_uninitialised.cpp` (11 tests) / abort or documented safe return
- **VX-L07 — COVERED.** chunk accessors in state 1 abort; error queries/destructor remain safe / `test_game_voxel_chunk_destroyed_state.cpp` / abort for guarded calls; error and destructor safe
- **VX-L08 — COVERED.** chunk reinitialize after destroy, cleanup/destructor repeat, post-reinit writes / `test_game_voxel_chunk_destroyed_state_residual.cpp` / success, clean/idempotent state
- **VX-L09 — COVERED.** chunk copy initialization from initialized source / `test_game_voxel_chunk_initialize_copy.cpp` / destination values copied; source preserved
- **VX-L10 — COVERED.** region initialize twice, init clean, destroy twice, reinitialize, self move / `test_game_voxel_region_lifecycle_additional_batch.cpp` / abort on double init; other transitions return success
- **VX-L11 — COVERED.** region move source validation, destination replacement, self move, source reuse / `test_game_voxel_region_lifecycle_transitions_batch.cpp` / source must be initialized; move transfers coordinates/owned chunks; source can reinit
- **VX-L12 — COVERED.** region uninitialized and destroyed access guards/safe queries/destructor / `test_game_voxel_region_lifecycle_uninitialised.cpp`, `...destroyed_state_additional.cpp`, `...destroyed_state_residual.cpp` / guarded calls abort; safe queries/error/destructor behave by contract
- **VX-L13 — MISSING.** generation config/context nested lifecycle failure and destination replacement matrix / `Test/Test/test_voxel_generator.cpp`: `test_voxel_generation_config_lifecycle_and_mutator_methods`, `test_voxel_nested_config_classes_have_lifecycle_contracts`; `Modules/Voxel/voxel_generation.hpp` / independently assert state 0/1/2, failed initialize ends state 1, destroy/reinitialize, move/copy source and initialized destination behavior for each owning type
##### Other
- **VX-O01 — COVERED.** runtime block ID/name uniqueness and complete registration publication / `test_voxel_block_registry.cpp`: `...ids_are_disjoint`, `...names_round_trip_to_current_ids`, `...publishes_only_complete_unique_blocks` / no partial registry visibility; unique IDs/names
- **VX-O02 — COVERED.** duplicate and built-in name rejection preserves ID allocation / same file: `...cannot_shadow_builtins`, `...duplicate_runtime_names_do_not_consume_ids` / error; next valid ID remains expected
- **VX-O03 — COVERED.** invalid namespace/name format rejection / same file: `...names_require_stable_namespace_format` / invalid names fail
- **VX-O04 — COVERED.** persisted runtime name remap and missing-name failure / same file: `...persistence_remaps_runtime_block_names`, `...rejects_missing_runtime_block_name` / valid remap succeeds; missing name rejected
- **VX-O05 — COVERED.** unregister registration-failure cleanup / complete publication indirect coverage / `test_voxel_block_registry.cpp`, inspect `test_voxel_runtime_block_registration_publishes_only_complete_unique_blocks` and unregister cleanup assertions / registry remains unchanged on failed publication
- **VX-O06 — MISSING.** `voxel_unregister_block` then re-register same metadata/name; invalid/reserved/double unregister / `Modules/Voxel/voxel_api.hpp`; searched `test_voxel_block_registry.cpp` / precise return codes and ID/name/asset reuse/non-mutation
- **VX-O07 — MISSING.** `voxel_register_block_from_root`: absent root/asset, native read error, allocation failure / API declaration in `voxel_api.hpp`; implementation `voxel_block_registry.cpp`; no matching FT_TEST found / no registry publication or consumed ID; exact error
- **VX-O08 — MISSING.** `voxel_place_tree_template` late failed write and origins at chunk edges / API explicitly says earlier blocks can remain after failed write (`voxel_api.hpp`); generator suite has structure preflight and water atomic cases, not this exact API / assert documented partial-write state at exact boundary
- **VX-O09 — PROVISIONAL.** exact encoded config/JSON boundary sweep, including oversized field and short buffer / `test_voxel_generator.cpp` has short-buffer, cursor, unsigned boundary and file failure cases; exact per-field coverage not yet enumerated / enumerate fields and existing assertions before deciding whether any exact boundary is missing
- **VX-O10 — PROVISIONAL.** borrowed runtime block name/asset view concurrent with unregister / `voxel_api.hpp` says callers must synchronize; no current simultaneous unregister/view body found / only add if API promises a supported synchronization mechanism; define valid lifetime first

#### Scripting
##### Lifecycle
- **SC-L01 — COVERED.** bridge initialized move transfers language/operation limit / `Test/Test/test_game_scripting_bridge_lifecycle_transitions_batch.cpp`, `test_game_script_bridge_move_copies_initialized_language_and_limit` / destination fields match source
- **SC-L02 — COVERED.** bridge move over initialized destination / same file, `...move_replaces_initialized_destination` / success; prior destination cleaned/replaced
- **SC-L03 — COVERED.** bridge move from uninitialized source aborts; self move preserves config / same file, `...move_from_uninitialised_source_aborts`, `...move_self_preserves_configuration` / source guard abort; self move no-op
- **SC-L04 — COVERED.** bridge source reinitialize, callback collection cleanup/rebind, thread-safety handling and repeat cleanup / same file, `...source_can_be_reinitialized`, `...clears_source_callback_collection`, `...disables_destination_thread_safety`, `...rebinds_active_callbacks...`, `...cleanup_is_idempotent` / ownership/state transferred; source reusable; cleanup idempotent
- **SC-L05 — COVERED.** engine init/use/destroy flow and move preserving literal/native borrowed result semantics / `test_scripting_engine.cpp`, `test_scripting_engine_owns_literal_results_from_immediate_execution`, `...keeps_native_owned_string_results_borrowed` / operation succeeds; borrowed lifetimes match API
- **SC-L06 — MISSING.** engine destroy then reinitialize; explicitly assert engine result string/resource state cleared / engine tests initialize/destroy in multiple test bodies but no dedicated reinitialize transition identified / state 1 after destroy, success to state 2, clean result storage
- **SC-L07 — MISSING.** engine `register_native`, `compile`, `execute_program` in destroyed state and destroy from states 0/1 / `test_scripting_native_manifest.cpp` only checks destroyed `get_native_manifest_hash`; no general lifecycle matrix found / documented error/success, no output/native mutation
##### Other
- **SC-O01 — COVERED.** manifest hash deterministic/pointer-independent and tracks names/order / `test_scripting_native_manifest.cpp`, first two manifest tests / stable hash, changed order/name changes hash
- **SC-O02 — COVERED.** native names exact max length, overlength rejection, duplicate rejection and lookup across move / same file, `test_scripting_native_lookup_preserves_names_and_ids_across_move` / max name accepted; oversized returns out-of-range without ID change; duplicate rejected
- **SC-O03 — COVERED.** hash invalid lifecycle/output pointer leaves output unchanged / same file, `...hash_rejects_invalid_lifecycle_and_output` / not-initialized/invalid-arg; sentinel preserved
- **SC-O04 — COVERED.** bytecode roundtrip is transactional and full-width instruction fields retained / `test_scripting_engine.cpp`, `...serializes_and_loads_bytecode_transactionally`, `...serializes_full_width_instruction_fields` / output/program unchanged on invalid input; fields roundtrip
- **SC-O05 — COVERED.** operation bound, malformed execution, deep stack, comparisons/while / `test_scripting_engine.cpp`, `...reports_bounded_and_malformed_execution`, `...across_inline_stack_limit`, `...comparisons_match...`, `...bounded_while_expression` / deterministic result or bounded/malformed error
- **SC-O06 — MISSING.** native callback returns error; callback output malformed; invalid native ID/arg count/type / current native callback test only asserts typed successful invocation / exact propagated error, no stale result
- **SC-O07 — MISSING.** null callback, output pointer, source/program pointer checks for register/execute/compile/serialize APIs / declarations in `scripting.hpp`; no complete named invalid-argument matrix located / invalid argument, outputs preserved
- **SC-O08 — MISSING.** exact source-byte limit and one byte over / `FT_SCRIPTING_MAX_SOURCE_BYTES` in `scripting.hpp`; no boundary pair found / max accepted; over rejected with diagnostic offset/length
- **SC-O09 — MISSING.** exact token/instruction, argument/local limits and one over / constants in `scripting.hpp`; existing bounded tests are not each exact pair / max accepted; one-over fails without program/result mutation
- **SC-O10 — MISSING.** exact string-data limit and one over, immediate literal-retention growth failure / string ownership success tests exist; no allocation failure injection identified / documented error and lifetime; engine usable after failure
- **SC-O11 — MISSING.** bytecode exact capacity/one byte short, malformed header/opcode/version/trailing data and max serialized size / existing transactional tests cover some corrupt/truncated input only / exact error; output size/program unchanged on failure
- **SC-O12 — MISSING.** native count boundary: exactly `FT_SCRIPTING_MAX_NATIVES` and one over / constant `FT_SCRIPTING_MAX_NATIVES` in `scripting.hpp`; no count-boundary body found / max registrations succeed with consecutive IDs; next fails without mutation
- **SC-O13 — PROVISIONAL.** callback returns a string whose data is transient/invalid or mutates engine reentrantly / callback result ownership and reentrancy contract unclear / confirm allowed callback behavior before specifying expected lifetime/error

#### DUMB
##### Lifecycle
- **DU-L01 — COVERED.** sound device init/destroy/reinit / `Test/Test/test_dumb_lifecycle.cpp`, `test_dumb_sound_device_initialize_destroy_reinitialize_success` / each call success
- **DU-L02 — COVERED.** sound device initialized self move/copy-init/move-init / same file, `...move_self_initialised_is_noop`, `...initialize_copy_self_initialised_is_noop`, `...initialize_move_self_initialised_is_noop` / no-op success
- **DU-L03 — COVERED.** sound device move to state 0/state 1 destination / same file, `...move_uninitialised_destination_succeeds`, `...move_destroyed_destination_succeeds` / destination becomes usable
- **DU-L04 — COVERED.** sound device initialized destination replacement transfers mutex; lock failure / same file, `...initialize_move_transfers_mutex`, `...move_lock_failure_preserves_source` / ownership transfers on success; source preserved/destination state 1 on error
- **DU-L05 — COVERED.** sound device double init abort; double destroy / same file, `...initialize_twice_aborts`, `...destroy_twice_returns_invalid_state` (body asserts success) / abort; destroy is idempotent success
- **DU-L06 — COVERED.** sound clip init/destroy/reinit, self operations, destination states 0/1 / same file, corresponding `test_dumb_sound_clip_*` transition cases / success and no-op as contract requires
- **DU-L07 — COVERED.** sound clip double init/destroy, destroyed source rejected, move/copy source precondition / same file, `...initialize_twice_aborts`, `...destroy_twice_returns_invalid_state`, destroyed-source cases / source-state misuse aborts; destroy succeeds
- **DU-L08 — COVERED.** render window init/destroy/reinit, self ops, destination states 0/1 / same file, corresponding `test_dumb_render_window_*` cases / success; self no-op
- **DU-L09 — COVERED.** render double init/destroy and destroyed source rejection / same file, `...initialize_twice_aborts`, `...destroy_twice_returns_invalid_state`, destroyed-source cases / abort on double init; destroy success; invalid source guarded
- **DU-L10 — COVERED.** sound clip copy allocation failure preserves source / `Test/Test/test_dumb_sound_clip_move.cpp`, `test_dumb_sound_clip_copy_allocation_failure_preserves_source` / error; source samples retained
- **DU-L11 — COVERED.** sound device uninitialized access abort / `test_dumb_sound_device_uninitialized_abort.cpp` / SIGABRT for use before init
- **DU-L12 — COVERED.** sound clip/render uninitialized access abort / `test_dumb_sound_clip_uninitialized_abort.cpp`, `test_dumb_render_uninitialized_abort.cpp` / SIGABRT for guarded access
##### Other
- **DU-O01 — COVERED.** valid WAV decode and common malformed input rejection / `Test/Test/test_dumb_sound_clip_load_wav.cpp`, inspect `FT_TEST` bodies / PCM bytes/spec correct; invalid files return error
- **DU-O02 — COVERED.** WAV allocation-failure sweep preserves old clip / `test_dumb_sound_clip_allocation_failure.cpp` / every injected allocation error preserves prior clip
- **DU-O03 — COVERED.** binary and empty file read behavior / `test_dumb_io_file.cpp`, `test_dumb_io_read_file_preserves_binary_and_empty_files` / exact bytes and null/zero empty result
- **DU-O04 — COVERED.** CPU shader invocation/user data/depth behavior and framebuffer bounds / `test_dumb_render_shader.cpp`, named callback/clear/pixel tests / callback visits expected pixels; bounds respected
- **DU-O05 — COVERED.** callback replaces framebuffer or throws; lock released / same file, `...stops_when_callback_replaces_framebuffer`, `...exception_releases_window_lock` / stop safely; lock released
- **DU-O06 — MISSING.** WAV RIFF/fmt/data truncation, inconsistent sizes, odd chunk padding / WAV test suite; README defines PCM WAVE support / malformed structure rejected, prior clip preserved
- **DU-O07 — MISSING.** unsupported WAV format, channels/rates/bit depth, arithmetic overflow and exact max size / WAV parser declarations/implementation; no complete exact boundary set found / exact boundary accepted/rejected with previous clip preserved
- **DU-O08 — MISSING.** `ft_write_file` roundtrip plus open/write/close native error cases / `dumb_io.hpp`; current named file test writes only to set up read / error returned and no invalid output contract
- **DU-O09 — MISSING.** sound device open invalid spec/backend native failure, controls before open / `sound_device.hpp`, `dumb_sound.cpp`; platform playback tests cover limited platform behavior / error and device state preserved; control methods return documented errors
- **DU-O10 — MISSING.** render descriptor invalid dims/title/flags and partial native/window allocation failure with retry / `render_window.hpp`, `dumb_render.cpp`; lifecycle suite uses ordinary initialization / failure leaves destroyed state/no leaked buffers; retry succeeds
- **DU-O11 — COVERED.** control polling pressed edge, held, and released transitions / `Test/Test/test_dumb_controls_mouse_delta.cpp`, `test_dumb_controls_pressed_tracks_down_transitions` body explicitly checks down, pressed edge, held-not-pressed, release / `was_pressed` true only on down transition; `is_down` follows current state
- **DU-O13 — MISSING.** invalid `ft_dumb_control` values passed to `ft_dumb_control_is_down` / `was_pressed` / `Modules/DUMB/controls.hpp`; `Modules/DUMB/dumb_controls.cpp` explicitly returns `FT_FALSE` for values outside `[FT_DUMB_CONTROL_UP, FT_DUMB_CONTROL_COUNT)`; test helper uses invalid values internally, but public queries are not directly asserted / both public queries return false without out-of-bounds access
- **DU-O12 — PROVISIONAL.** audio callback concurrency/stop-before-clip-reload guarantee / README says stop before reloading/destroying active clip; deterministic backend seam unclear / define platform-independent test backend and synchronization semantics first

#### GPGR
##### Lifecycle
- **GP-L01 — COVERED.** shader default state; uninitialized/destroyed guarded use abort / `Test/Test/test_gpgr_shader.cpp`, `test_gpgr_shader_default_state`, `...uninitialised_access_aborts`, `...destroyed_access_aborts` / initial ready false; guarded calls abort
- **GP-L02 — COVERED.** shader initialization success/failure cleanup and retry / same file, `...initializes_and_reports_ready`, compile/create/link failure and `...retries_after_failed_initialization` / failed init leaves no live resource and retry succeeds
- **GP-L03 — COVERED.** shader destroy idempotent and initialize after destroy / same file, `...destroy_is_idempotent`, `...reinitializes_after_destroy` / success; state ready reset then restored
- **GP-L04 — COVERED.** shader move transfers/replaces, destroyed source, self move / same file, `...move_transfers_program_and_state`, `...move_replaces_destination`, destroyed-source tests, `...self_move_is_noop` / program ownership/state transfer, source/dest states correct
- **GP-L05 — COVERED.** window destroy before init/repeated destroy, factory allocation and separate objects / `Test/Test/test_gpgr_window.cpp`, `...factory_create_and_destroy`, `...destroy_is_safe_before_initialization`, `...factory_creates_independent_windows` / success and distinct handles
- **GP-L06 — COVERED.** window guarded getters/cursor in uninitialized state / same file, `...uninitialised_*_aborts`; platform destroyed cursor test / SIGABRT where contract requires
- **GP-L07 — COVERED.** window self move, invalid uninitialized source, move from destroyed source / same file, `...move_self_is_noop`, `...move_uninitialised_source_aborts`, `...move_destroyed_source` / self/destroyed source safe; uninitialized source abort
- **GP-L08 — MISSING.** initialized native window destroy then initialize again, state and native handle recovery / ordinary platform smoke conditionally initializes; no deterministic destroy/recreate lifecycle test found / destroy returns success/state reset; recreate works
- **GP-L09 — MISSING.** move over an initialized live window destination and assert both native resources/ownership / current window move tests use uninitialized or destroyed source/destination paths / old destination cleaned; source reset; destination owns exactly source handle
##### Other
- **GP-O01 — COVERED.** loader requires current context; partial loads clear and retry / `Test/Test/test_gpgr_loader.cpp`, four loader test bodies / error on absent context/failure; function pointers cleared; retry succeeds
- **GP-O02 — COVERED.** shader vertex/fragment compile, program creation and link failures / `test_gpgr_shader.cpp`, failure tests / partial GL objects deleted; `ready()` false
- **GP-O03 — COVERED.** shader use/uniform calls forwarded to GL mock / same file, `test_gpgr_shader_use_and_uniform_forward_to_gl` / GL receives program/uniform query
- **GP-O04 — COVERED.** platform smoke/move/cursor visibility and settings behavior when enabled / `test_gpgr_platform.cpp` / platform-dependent success, guarded invalid calls abort
- **GP-O05 — MISSING.** uniform lookup absent (`-1`), empty shader strings and log-query failure / `ft_gpu_shader.hpp`, `gpgr_shader.cpp`; mock suite lacks these named scenarios / absent uniform passes through; cleanup/no stale state
- **GP-O06 — MISSING.** native window/context creation failure, invalid dimensions/title and retry / platform implementation; no deterministic mocked native create failure identified / no leaked context/window; retry success
- **GP-O07 — COVERED.** shader destructor releases a live program / `test_gpgr_shader.cpp`, `test_gpgr_shader_destructor_releases_program` / mock delete called
- **GP-O08 — PROVISIONAL.** window failure assertions across every platform backend / win/linux/mac implementations and conditional platform tests / add only with backend-neutral injected seam; otherwise unsupported CI scope
- **GP-O09 — COVERED.** shader source guard ordering after failed lifecycle operations / `test_gpgr_shader_lifecycle_source_guards_abort` / source-level guard methods abort as expected

#### Debug
##### Other
- **DB-O01 — COVERED.** symbolization returns symbol and location / `Test/Test/test_debug_symbolization.cpp`, `test_debug_symbolize_address_reports_symbol_and_location` / success and useful strings
- **DB-O02 — COVERED.** reuse results with smaller buffers and concurrent cached/DLL frames / same file, `...reuses_results_with_smaller_buffers`, `...handles_cached_and_dll_frames_concurrently` / bounded valid NUL-terminated results; no concurrency corruption
- **DB-O03 — COVERED.** stack trace output ordering across batches / same file, `test_debug_stack_trace_print_preserves_order_across_batches` / frames remain ordered across buffers
- **DB-O04 — MISSING.** `dbg_enable_crash_stack_traces`, disable, getter repeated state transitions / `Debug/debug.hpp`, `debug.cpp`; no FT_TEST named for toggles / getter tracks enable/disable, repeated operations stable
- **DB-O05 — MISSING.** `dbg_symbolize_address` null address/buffers, zero and one-byte capacities / symbolization suite has nonzero smaller buffers only / error code and NUL termination/output-preservation contract
- **DB-O06 — MISSING.** independent symbol/location truncation and unknown address / same suite; no explicit boundary/unknown-address test found / each buffer bounded independently; unknown address returns documented error
- **DB-O07 — MISSING.** trace message null/empty input and concurrent enable/disable / free APIs in `debug.hpp`; scope and stable behavior not covered by current tests / safe documented behavior; only if supported contract exists
- **DB-O08 — PROVISIONAL.** native symbolizer fallback failure / unknown module / `debug.cpp`; platform text varies / require stable seam; assert error class, not platform string

### Services
#### Application
##### Lifecycle
- **APP-L1 — COVERED.** settings initialized source → move destination; self-move / settings lifecycle test: source becomes uninitialized; destination preserves path/key; self-move succeeds; source reinitializes empty
- **APP-L2 — COVERED.** auth initialized → self-move / ownership test: succeeds and service remains initialized
- **APP-L3 — COVERED.** auth move under injected allocation failure, then success / ownership test: failed move retains initialized source and empty destination; retry transfers and clears source
- **APP-L4 — COVERED.** auth explicit destroy from initialized state / ownership test remove-user case calls destroy and asserts success
- **APP-L5 — MISSING.** settings destroy on fresh object / expect documented success and uninitialized state
- **APP-L6 — MISSING.** settings destroy twice / expect idempotent success and stable empty state if contract guarantees it
- **APP-L7 — MISSING.** settings destroy then initialize with new settings / expect new configuration only; prior SVC-01; exact lifecycle guarantee not confirmed in cited contract
- **APP-L8 — MISSING.** auth repeated destroy and reinitialize / determine contract first; candidate clean state and authentication only on new config; prior SVC-02
##### Other
- **APP-O1 — COVERED.** settings set_database_location allocation failure / lifecycle test asserts NO_MEMORY and both previous paths unchanged
- **APP-O2 — COVERED.** auth path traversal and absolute path rejected / test_application_auth_service_path_safety.cpp checks unsafe paths
- **APP-O3 — PROVISIONAL.** empty/capacity-adjacent settings paths / exact accepted paths or rollback/error at a demonstrated implementation cap; prior SVC-03

#### Analytics
##### Lifecycle
- **AN-L1 — COVERED.** failed session initialize then retry / allocation-failure case expects NO_MEMORY, then same session initializes and destroys successfully
- **AN-L2 — COVERED.** runtime shutdown while scope active / shutdown-wait test verifies admission closes, active scope drains, shutdown succeeds
- **AN-L3 — COVERED.** new runtime scope after shutdown gate closes / runtime-gate test asserts admission is rejected
- **AN-L4 — COVERED.** duplicate runtime region registration / duplicate-registration test expects rejection and clean shutdown
- **AN-L5 — MISSING.** session destroy twice / expect stable destroyed state if lifecycle contract promises idempotence
- **AN-L6 — MISSING.** successful session destroy then reinitialize / verify clean regions/queue and successful publish/flush; differs from failed-init retry
- **AN-L7 — MISSING.** repeated runtime shutdown and register after shutdown / explicit stopped→stopped and later registration cycle; prior SVC-05; repeatability contract unconfirmed
##### Other
- **AN-O1 — MISSING.** region/config capacity at cap and cap+1 / capacity/world test exists; inspect assertions and actual caps before proposing edges; prior SVC-06
- **AN-O2 — PROVISIONAL.** native exporter file write/flush failure and recovery / error query/flush report native error, then destroy/reinitialize; find deterministic seam; prior SVC-07
- **AN-O3 — COVERED.** no allocations during recording after init / test_analytics_recording_does_not_allocate_after_initialization asserts recording works under CMA allocation prohibition

#### Logger
##### Lifecycle
- **LOG-L1 — COVERED.** default construction enables thread safety / test_ft_logger_constructor_enables_thread_safety asserts enabled
- **LOG-L2 — COVERED.** repeat thread-safety preparation / test_ft_logger_prepare_thread_safety_idempotent asserts success/stable safe state
- **LOG-L3 — COVERED.** global logger moved to new instance / test_logger_global_registration_survives_move routes global calls and destroys moved instance
- **LOG-L4 — COVERED.** copy/move preserve shared sinks / test_logger_copy_and_move_preserve_shared_sinks checks sink survival through teardown
- **LOG-L5 — COVERED.** async worker stop then restart / test_logger_worker_can_request_stop_and_be_restarted checks later delivery
- **LOG-L6 — COVERED.** producer active during async shutdown / test_logger_routes_in_flight_producer_to_sink_after_shutdown checks delivery
- **LOG-L7 — COVERED.** context guard copies and release / context tests check shared-group fields and release ownership
- **LOG-L8 — COVERED.** context guard move and reinitialize / move/reinitialize test checks independent fields
- **LOG-L9 — COVERED.** guard destroyed off origin thread / outlives origin / cross-thread tests check origin fields retire
- **LOG-L10 — MISSING.** ft_logger destroy then initialize same instance / expect fresh usable instance without stale global pointer or sink registration; no exact sequence found
##### Other
- **LOG-O1 — COVERED.** invalid configuration on active logger / test_logger_failed_configuration_preserves_existing_runtime checks old runtime remains usable
- **LOG-O2 — COVERED.** native file fstat/rename error / file tests assert errno and reopen/recovery; earlier broad SVC-10 is already partly covered
- **LOG-O3 — MISSING.** file write/flush failure after setup / preserve unrelated sinks and recover; deterministic failure seam not found; prior SVC-10 narrowed
- **LOG-O4 — PROVISIONAL.** sink registry exact capacity boundary / only pursue if implementation defines a fixed cap; prior SVC-11

#### Observability
##### Lifecycle
- **OBS-L1 — COVERED.** reset FILE counters before recording / file counters test resets then asserts operation/byte counts
- **OBS-L2 — COVERED.** reset NETWORKING counters before recording / networking socket counter test checks exact operation/success/failure counts
- **OBS-L3 — COVERED.** reset PARSER counters before recording / parser source test checks exact operations and bytes
- **OBS-L4 — COVERED.** install trace hook, emit, clear / file counters test observes events and calls clear; no post-clear assertion
- **OBS-L5 — COVERED.** error context populated then cleared / error context test asserts cleared code and null fields
- **OBS-L6 — MISSING.** reset after activity and prove module isolation / selected module zero; other module unchanged; public API documents independent per-module reset; no matching post-activity/isolation case found
- **OBS-L7 — MISSING.** replace/clear hook during in-flight emit / header documents replacement does not wait; needs deterministic synchronization; prior SVC-13
##### Other
- **OBS-O1 — COVERED.** null context/module/operation / error-context invalid-arguments test expects INVALID_ARGUMENT
- **OBS-O2 — MISSING.** empty optional context strings / set/clear test for empty pointers/strings; no capacity semantics visible because fields borrow pointers; optional-field contract unconfirmed

#### Sink
##### Lifecycle
- **SNK-L1 — COVERED.** clear empty; repeat clear; record; clear again / test_sink_clear_is_idempotent_and_reusable asserts zero counts, reusable index zero, and out-of-range after final clear. Earlier SVC-15 is covered.
##### Other
- **SNK-O1 — COVERED.** null message and invalid output pointers/index / sink tests expect INVALID_ARGUMENT or OUT_OF_RANGE
- **SNK-O2 — COVERED.** counted copy, caller mutation, growth pointer stability, huge length / counted-message test asserts copied prefix/stable pointer and OUT_OF_RANGE for FT_SYSTEM_SIZE_MAX
- **SNK-O3 — MISSING.** embedded NUL in counted span / only if API promises binary-safe message despite C-string result; prior SVC-17 narrowed
- **SNK-O4 — PROVISIONAL.** allocation failure during record growth / preserve prior count/messages/pointers if contract guarantees rollback; no failure seam found; prior SVC-16

#### Storage
##### Lifecycle
- **STO-L1 — COVERED.** copy live store including backend and unflushed values / lifecycle copy test checks backend, value and mutation isolation
- **STO-L2 — COVERED.** move into initialized destination / lifecycle move test checks old destination data removed, transferred value/backend, flush
- **STO-L3 — COVERED.** moved-from store reinitialize / same move test reinitializes source and verifies its value
- **STO-L4 — COVERED.** failed move preserves source / failed-move test injects allocation failure and checks source value/destination usability
- **STO-L5 — MISSING.** fresh/repeated destroy then reinitialize / no explicit lifecycle test assertion found; expect clean reusable store if contract supports it
- **STO-L6 — PROVISIONAL.** thread-safety policy on copy/move / copy fixture enables source safety but does not assert copied/moved-to is_thread_safe state
##### Other
- **STO-O1 — COVERED.** native persistence failure snapshot safety / JSON writer, mapped sync, rename and SQLite insert failure tests preserve prior snapshot
- **STO-O2 — COVERED.** backend parse failure preserves old location / snapshot test explicitly verifies backend switch parse-error rollback
- **STO-O3 — MISSING.** backend open/load failure followed by valid reinitialize / assert no stale location/backend/entries; failure seam and reinit contract unverified; prior SVC-19
- **STO-O4 — MISSING.** TTL zero, negative sentinel and minimum-positive edge / existing tests cover persistence, wide TTL and pruning; exact comparison edges not confirmed; prior SVC-20
- **STO-O5 — MISSING.** replication callback failure/reentrancy in multi-op batch / commit and subsequent delivery contract unclear; prior SVC-21

## Confirmed secondary additions

These eight independently confirmed lifecycle scenarios are included in the original grouped total but are outside the 11-ledger baseline.

| Module | ID | Scenario and expected assertion | Implementation/test evidence | Status |
|---|---|---|---|---|
| Game | GAME-L11 | Destroy/repeated destroy; post-destroy `append`/`get_since` status and empty scalar queries; reinitialize history. | [Individual cases](missing_test_atomic_census.md#game-world-delta-lifecycle-atomic-reconciliation) | IMPLEMENTED |
| Game | GAME-L12 | Destroy/repeated destroy; post-destroy `subscribe` returns `FT_ERR_NOT_INITIALISED`, size is zero; reinitialize interest set. | [Individual cases](missing_test_atomic_census.md#game-world-delta-lifecycle-atomic-reconciliation) | IMPLEMENTED |
| Game | GAME-L13 | Destroy/repeated destroy; post-destroy `apply_request`/`subscribe` return `FT_ERR_NOT_INITIALISED`; reinitialize channel. | [Individual cases](missing_test_atomic_census.md#game-world-delta-lifecycle-atomic-reconciliation) | IMPLEMENTED |
| Networking | NET-17 | `ft_http_server::initialize()` twice on an initialized object triggers the lifecycle abort guard. | `networking_http_server.cpp`; `test_networking_http_server_requests.cpp` lacks duplicate-init assertion. | MISSING |
| API | API-14 | `api_streaming_handler::initialize()` twice triggers the lifecycle abort guard. | `api_streaming_handler.cpp`; cross-prefix `test_api_http_plain.cpp` covers move/reuse, not duplicate init. | MISSING |
| API | API-15 | `api_retry_policy::initialize()` twice triggers the lifecycle abort guard. | `api_retry_policy.cpp`; `test_api_retry_circuit.cpp` covers copy/move and mutex release, not duplicate init. | MISSING |
| Storage | STO-L7 | Destroy an initialized `kv_store_entry`, check post-destroy guard/error state, then initialize and reuse it. | `kv_store.hpp`; all four `test_kv_store_entry_*` bodies use entries but none tests destroy/reuse. | MISSING |
| Storage | STO-L8 | Copy/move initialize a `kv_store_entry`; check source/destination ownership/state and moved-from reuse. | `kv_store.hpp`; `test_kv_store_entry_*` bodies lack copy/move initialization and standalone move assertions. | MISSING |

## Secondary audit status and scope

Additional source/body reviews were kept outside the 750-scenario merged total until their units and overlap are reconciled. The current evidence queue includes broad Game method/core and behavior families, socket/network IO, Template container families, Buffer/SCMA lifecycle method splits, two PThread diagnostics/buffer cases, and a Logger destroy case. Some may subdivide or supersede baseline grouped rows; do not add their raw counts directly. The count remains a lower bound and can grow as class contracts are audited.

In the lifecycle census, 100 of 388 heuristic class names appear literally in count-ledger text. This only records name mentions, not behavior coverage; the substantive remainder is unverified.


