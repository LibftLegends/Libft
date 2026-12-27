# Additional named existing registration changes

These correction targets supplement the existing-registration ledgers. Reconcile source file and test name before summing. The linked module notes describe the fixture or assertion to change; code and tests were untouched in this stage.

| Registration | Source | Review |
|---|---|---|
| `test_ft_deque_allocation_failure_sets_error` | [test_template_deque.cpp](../../Test/Test/test_template_deque.cpp#L75) | [Case review](template_deque.md) |
| `test_map_move_transfers_thread_safety` | [test_template_map_thread_safety.cpp](../../Test/Test/test_template_map_thread_safety.cpp#L68) | [Case review](template_map_followup.md) |
| `test_ft_map_copy_reports_entry_failure_and_keeps_destination` | [test_template_map_lookup_growth.cpp](../../Test/Test/test_template_map_lookup_growth.cpp#L245) | [Case review](template_map_followup.md) |
| `test_pool_failed_growth_and_acquire_leave_free_slot_available` | [test_template_pool_resize.cpp](../../Test/Test/test_template_pool_resize.cpp#L48) | [Case review](template_pool.md) |
| `test_ft_set_resets_errno_after_successful_insert` | [test_template.cpp](../../Test/Test/test_template.cpp#L447) | [Case review](template_set.md) |
| `test_ft_stack_resets_errno_after_successful_push` | [test_template.cpp](../../Test/Test/test_template.cpp#L461) | [Case review](template_stack.md) |
| `test_template_pair_make_pair_with_rvalue` | [test_template_pair.cpp](../../Test/Test/test_template_pair.cpp#L56) | [Case review](template_utility_headers.md) |
| `test_ft_vector_preserves_element_copy_errors_after_unlock` | [test_template_allocator_failures.cpp](../../Test/Test/test_template_allocator_failures.cpp#L51) | [Case review](template_vector_followup.md) |
| `test_math_dual_number_quotient_handles_extreme_derivative_scales` | [test_math_dual_number_lifecycle.cpp](../../Test/Test/test_math_dual_number_lifecycle.cpp#L78) | [Case review](math_dual_proxy_followup.md) |
| `test_math_dual_number_initialize_destroy_cycle` | [test_math_dual_number_lifecycle.cpp](../../Test/Test/test_math_dual_number_lifecycle.cpp#L18) | [Case review](math_owners.md) |
| `test_math_cubic_spline_initialize_destroy_cycle` | [test_math_cubic_spline_lifecycle.cpp](../../Test/Test/test_math_cubic_spline_lifecycle.cpp#L14) | [Case review](math_owners.md) |
| `test_matrix3_destroy_uninitialised_succeeds` | [test_math_linear_algebra_lifecycle_additional.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_additional.cpp#L192) | [Case review](math_owners.md) |
| `test_vector2_destroy_twice_succeeds` | [test_math_linear_algebra_lifecycle_additional.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_additional.cpp#L186) | [Case review](math_owners.md) |
| `test_quaternion_self_move_uninitialised_aborts` | [test_math_linear_algebra_lifecycle_additional.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_additional.cpp#L198) | [Case review](math_owners.md) |
| `test_vector2_initialize_copy_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L217) | [Case review](math_owners.md) |
| `test_vector4_initialize_copy_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L229) | [Case review](math_owners.md) |
| `test_matrix3_initialize_copy_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L241) | [Case review](math_owners.md) |
| `test_quaternion_initialize_copy_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L253) | [Case review](math_owners.md) |
| `test_vector3_initialize_move_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L223) | [Case review](math_owners.md) |
| `test_matrix2_initialize_move_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L235) | [Case review](math_owners.md) |
| `test_matrix4_initialize_move_from_destroyed_source_succeeds` | [test_math_linear_algebra_lifecycle_state_matrix.cpp](../../Test/Test/test_math_linear_algebra_lifecycle_state_matrix.cpp#L247) | [Case review](math_owners.md) |
| `test_matrix4_copy_and_move_lock_failure_keep_source` | [test_math_linear_algebra.cpp](../../Test/Test/test_math_linear_algebra.cpp#L268) | [Case review](math_linear_owner_failure_followup.md) |
| `test_time_high_resolution_diff_seconds_tracks_elapsed_time` | [test_time_high_resolution.cpp](../../Test/Test/test_time_high_resolution.cpp#L42) | [Case review](time_clock_boundary_followup.md) |
| `test_time_active_clock_restart_and_independent_clocks` | [test_time_active_clock.cpp](../../Test/Test/test_time_active_clock.cpp#L52) | [Case review](time_clock_boundary_followup.md) |
| `test_time_info_lock_cycle_resets_errno` | [test_time_thread_safety.cpp](../../Test/Test/test_time_thread_safety.cpp#L99) | [Case review](time_synchronization_followup.md) |
| `test_time_fps_destroy_is_idempotent_and_allows_reinitialization` | [test_time_fps.cpp](../../Test/Test/test_time_fps.cpp#L107) | [Case review](time_timer_fps_lifecycle.md) |
| `test_time_timer_copy_move_failure_preserves_source_mutex` | [test_time_fps_timer.cpp](../../Test/Test/test_time_fps_timer.cpp#L52) | [Case review](time_owners.md) |
| `test_storage_kv_store_failed_move_keeps_source_usable` | [test_storage_kv_store_lifecycle.cpp](../../Test/Test/test_storage_kv_store_lifecycle.cpp#L60) | [Case review](storage.md) |
| `test_kv_store_wrong_key_fails_to_decrypt` | [test_storage_kv_store.cpp](../../Test/Test/test_storage_kv_store.cpp#L155) | [Case review](storage.md) |
| `test_storage_kv_store_structural_batch_failure_preserves_original_entries` | [test_storage_kv_store_batch.cpp](../../Test/Test/test_storage_kv_store_batch.cpp#L280) | [Case review](storage_transaction_followup.md) |
| `test_storage_kv_store_update_batch_commits_only_after_all_values_are_staged` | [test_storage_kv_store_batch.cpp](../../Test/Test/test_storage_kv_store_batch.cpp#L311) | [Case review](storage_transaction_followup.md) |
| `test_storage_kv_store_background_stop_wakes_waiting_worker` | [test_storage_kv_store_background_compaction.cpp](../../Test/Test/test_storage_kv_store_background_compaction.cpp#L10) | [Case review](storage_worker_followup.md) |
| `test_storage_kv_store_mapped_flush_preserves_snapshot_on_sync_failure` | [test_storage_kv_store_formats.cpp](../../Test/Test/test_storage_kv_store_formats.cpp#L106) | [Case review](compat_mapped_storage_io.md) |
| `test_thread_pool_move_constructor_preserves_execution` | [test_thread_pool.cpp](../../Test/Test/test_thread_pool.cpp#L147) | [Case review](thread_pool_lifecycle.md) |
| `test_threading_pool_can_retry_after_worker_storage_allocation_fails` | [test_thread_pool.cpp](../../Test/Test/test_thread_pool.cpp#L211) | [Case review](threading_pool_operations_followup.md) |
| `test_task_scheduler_queue_failure_releases_mutex` | [test_task_scheduler.cpp](../../Test/Test/test_task_scheduler.cpp#L218) | [Case review](threading_scheduler_submission_failures.md) |
| `test_voxel_generation_config_lifecycle_and_mutator_methods` | [test_voxel_generator.cpp](../../Test/Test/test_voxel_generator.cpp#L2097) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |
| `test_voxel_context_signatures_match_direct_hashes_for_each_policy` | [test_voxel_generator.cpp](../../Test/Test/test_voxel_generator.cpp#L2297) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |
| `test_voxel_generation_context_freezes_world_policy` | [test_voxel_generator.cpp](../../Test/Test/test_voxel_generator.cpp#L2357) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |
| `test_voxel_script_execute_rejects_invalid_arguments` | [test_terrain_script_execute.cpp](../../Test/Test/test_terrain_script_execute.cpp#L57) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |
| `test_voxel_script_execute_uses_custom_runtime_when_selected` | [test_terrain_script_execute.cpp](../../Test/Test/test_terrain_script_execute.cpp#L95) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |
| `test_voxel_runtime_block_registration_loads_assets` | [test_terrain_runtime_blocks.cpp](../../Test/Test/test_terrain_runtime_blocks.cpp#L14) | [Corrected](voxel_implementation_batch.md) / [Case review](voxel_generation_broader_followup.md) |

**Verified identities:** 42.
