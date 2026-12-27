# Existing FT_TEST modification reconciliation

**Purpose.** Count existing registrations whose bodies or fixtures need a change, separately from proposed new registrations. The unit is the registered `FT_TEST` identity, not a row, assertion, helper, setup routine, or correction task. A body listed by multiple ledgers is counted once. A fixture repair is counted only if it changes an existing registered body; source-only evidence, helper additions, compile-only checks, and new registration proposals are excluded.

**Status: partial, identity-backed lower bound.** The rows below name concrete existing `FT_TEST` identities and deduplicate repeated ledger mentions within this scope. Module totals with unnamed candidates and cross-module aliases remain unresolved; do not use the census-wide 344 strengthener tasks or 240 fixture/evidence repairs as registration totals.

## Reconciled registrations

| Module | Distinct existing registrations | Evidence / canonical lineage | Resolution |
|---|---:|---|---|
| Basic | 36 | [Basic memory body audit](basic_memory_body_audit.md), [Basic numeric boundary bodies](basic_numeric_boundary_bodies.md), [Basic string boundary bodies](basic_string_boundary_bodies.md), [Basic UTF-8 boundary bodies](basic_utf8_boundary_bodies.md), [Basic remaining](basic_remaining.md), [Basic numeric parse audit](basic_numeric_parse_audit.md), [Basic secure strings](basic_secure_string_copy_append.md), [Basic text boundaries](basic_text_boundaries.md), [Basic header support](basic_header_support.md) | Enumerated below; aliases and shared-target assertions deduplicated. |
| Errno | 6 | [Errno public contracts](errno_public_contracts.md), [Errno fixture and registry follow-up](errno_fixture_and_registry_followup.md), [native Windows follow-up](errno_native_windows.md) | Six named body corrections. ERR-O-03a is an alias on a proposed missing registration, not a change to an existing registration. |
| API | 11 | [API lifecycle](api_lifecycle.md), [promise/async follow-up](api_promise_async_followup.md), [signing follow-up](api_request_signing_followup.md), [plain request](api_plain_request_followup.md), [retry/streaming](api_retry_streaming_followup.md), [TLS follow-up](api_tls_broader_followup.md), [TLS owner failures](api_tls_owner_failures.md) | Ten broader correction targets plus the named OpenSSL diagnostics compile-fixture repair. |
| Application | 7 | [Application settings](application_settings_followup.md), [auth resources](application_auth_resource_followup.md), [session follow-up](application_session_followup.md), [credential follow-up](application_credential_followup.md) | Seven named unique bodies. |
| BMP | 4 | [BMP original ledger](bmp.md) | Five correction rows collapse to four bodies because BMP-E23/E24 share one registration. |
| Compression | 15 | [Compression original ledger](compression.md) | Fifteen exact named existing bodies; rows CMP-MS01–13, CMP-LS01 and CMP-AS01. |
| Command | 3 | [Command operations](command_operations_followup.md) and [Command baseline](command.md) | CMD-C02/C03 correct existing undo/redo failure bodies; CMD-C04 corrects the named execute/full body. |
| Crypto | 5 | [Crypto module review](crypto_module_review.md), [SHA-256 follow-up](crypto_sha256_lifecycle_followup.md), [session follow-up](crypto_session_followup.md), [cipher audit](crypto_cipher_followup.md) | Five named distinct bodies: two SHA-256 status-to-abort corrections, one low-order X25519 output correction, and two session/key-update output corrections. |
| Encryption | 4 | [File/key follow-up](encryption_file_and_key_followup.md), [RSA follow-up](encryption_rsa_followup.md) | EFK-21 plus RSA-F03/04/05; all four identities named and distinct. |
| CSV | Refer to [Q–Z identity reconciliation](review_existing_modifications_qz.md) | CSV ledger | CSV is owned by that linked reconciliation; do not add its four named rows twice. CSVL-06 remains unresolved there. |
| Parser | Refer to [Q–Z identity reconciliation](review_existing_modifications_qz.md) | Parser ledgers | Parser is owned by that linked reconciliation; do not add its two named rows twice. |
| DUMB | 10 | [DUMB module review](dumb_module_review.md), [audio lifecycle](dumb_audio_lifecycle_followup.md), [playback](dumb_playback_followup.md), [WAV](dumb_wav_followup.md) | Six destroyed-source assertion repairs plus named playback, WAV, and copy-allocation body changes. |
| Logger | 4 | [Logger module review](logger_module_review.md), [base ledger](logger.md), [formatting](logger_formatting_followup.md), [file follow-up](logger_file_followup.md), [syslog/contention](logger_syslog_contention_followup.md) | The named prior LOG-L09 correction plus three named broader corrections. |
| File and Filesystem | 8 | [Atomic replacement](file_atomic_replace.md), [path helpers](file_stdio_path_helpers.md), [Filesystem API](filesystem_api_coverage.md), [File residuals](file_wrapper_residuals.md) | Five non-optional atomic replacement body targets plus one combined filesystem path wrapper, one file move wrapper, and one filesystem walk target. FAR-02/03 optional shrink suggestions are excluded. |
| GetNextLine | 10 | [Existing allocation evidence](get_next_line_existing_allocation_evidence.md), [cache follow-up](get_next_line_cache_followup.md), [thread-safety failure](get_next_line_thread_safety_failure.md) | Seven allocation evidence bodies, one `ft_strjoin_gnl` ownership body, and two process-wide lock override cleanup bodies; no helper is counted as a registration. |
| Advanced | unresolved | [Advanced allocation helpers](advanced_allocation_helpers.md), [numeric conversion](advanced_numeric_followup.md), [join and range](advanced_join_range_followup.md), [transforms](advanced_transform_followup.md), [module review](advanced_module_review.md), [UTF-8/grapheme audit](advanced_utf8_grapheme.md), [core inventory](advanced_core.md) | Named target mappings are incomplete and task totals conflict across ledgers; no module subtotal claimed. |
| Buffer | 7 named targets; additional exact allocation-fixture target identities unresolved | [Buffer module review](buffer_module_review.md), [lifecycle follow-up](buffer_lifecycle_followup.md), [serialization follow-up](buffer_serialization_followup.md), [Buffer checklist](buffer.md) | Seven registration names appear in body-correction instructions; six more existing-ID fixture refinements do not map the IDs to names in the summary table, so excluded pending lookup. |
| CMA | 5 | [CMA public inventory](allocators.md), [transition and dispatch review](cma_transition_and_dispatch.md), [backend state audit](cma_backend_state_audit.md) | Five distinct exact bodies: three strengtheners and two checked-free evidence corrections. |

**Verified named subtotal owned by this document: 135 distinct existing registrations** (Basic 36 + Errno 6 + API 11 + Application 7 + BMP 4 + Compression 15 + Command 3 + Crypto 5 + Encryption 4 + DUMB 10 + Logger 4 + File/Filesystem 8 + GetNextLine 10 + Buffer 7 + CMA 5). CSV and Parser are linked to the Q–Z reconciliation and are not included in this local subtotal. This remains a lower bound, not a global checkpoint. Advanced and the remaining modules are not included. The Buffer/CMA values count only named production FT_TEST targets; unresolved fixture-target names are excluded. Pending cross-module deduplication may revise the union where one registration is cited by a different owning-module ledger.

### Basic identities (36)

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_basic_memmove_s_basic` | Basic memory body audit: corrected overlap contract assertion |
| `test_basic_memmove_s_destination_too_small` | Basic memory body audit: use valid source span to isolate capacity rejection |
| `test_basic_memcpy_s_overlap_detected` | Basic memory body audit: preserve sentinel before right-overlapping destination |
| `test_basic_constant_time_equal_reports_equal_buffers` | Basic memory body audit: use distinct arrays to prevent pooled-literal pointer-identity false pass |
| `test_basic_validate_int_range` | Basic numeric boundary bodies |
| `test_basic_validate_int_invalid` | Basic numeric boundary bodies |
| `test_basic_validate_int_nullptr` | Basic numeric boundary bodies |
| `test_basic_validate_int_leading_whitespace_fails` | Basic numeric boundary bodies |
| `test_basic_validate_int_trailing_whitespace_fails` | Basic numeric boundary bodies |
| `test_basic_validate_int_rejects_empty_string` | Basic numeric boundary bodies |
| `test_basic_validate_int_allows_plus_signed_limits` | Basic numeric boundary bodies |
| `test_basic_strtol_invalid` | Basic numeric boundary bodies |
| `test_basic_strcpy_s_basic` | Basic string boundary bodies |
| `test_strncpy_s_copies_within_bounds` | Basic string boundary bodies |
| `test_basic_strlcat_null_arguments_errno` | Basic string boundary bodies |
| `test_basic_utf8_next_multibyte` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_next_four_byte_sequence` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_next_invalid_sequence_sets_errno` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_count_null_pointer_sets_errno` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_count_invalid_sets_errno` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_next_rejects_surrogate` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_next_detects_truncated_sequence` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_next_null_pointer_guard` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_encode_rejects_surrogate` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_validate` | Basic UTF-8 boundary bodies |
| `test_basic_utf8_encode_reports_small_buffer` | BR-15; intentionally excluded from the ten UTF-8 corrections because it is already tracked once by BR-15 |
| `test_basic_size_add_checked` | BR-18: overflow result sentinel |
| `test_basic_size_multiply_checked` | BR-20: overflow result sentinel |
| `test_basic_align_up_checked` | BR-22 and BR-23 share this registration (invalid-alignment and overflow sentinels) |
| `test_basic_parse_uint32` | BTXT-16 canonical; same target referenced by numeric-parse alias, counted once |
| `test_basic_parse_uint32_preserves_output_on_failure` | Basic numeric parse audit |
| `test_basic_parse_int64` | Basic numeric parse audit |
| `test_basic_parse_int64_preserves_output_on_failure` | Basic numeric parse audit |
| `test_basic_strcpy_s_null_argument` | Basic secure string copy/append audit |
| `test_basic_strtok_thread_local_state` | BTE-S01 deterministic interleaving correction |
| `test_printf_stress_mixed_numeric_formats` | BHS-08/BHS-09; two assertions in one registration, counted once |

BR-18/20/22/23 are four correction items across three registrations. Numeric parse lists four targets, but `test_basic_parse_uint32` aliases BTXT-16; therefore it contributes only three additional registrations. The exact target list sums to 36. B-MEM-03b.1 changes the proposed input for its existing ID but is not a request to modify a currently adequate registration; it is not included in this modification count.

### Errno identities (6 named)

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_ft_strerror_sets_success_errno` | Errno fixture and registry follow-up: compare project text, avoid CRT-localized expectation |
| `test_ft_perror_null_message_resets_errno` | Errno fixture and registry follow-up: exact complete record and safe post-restore assertions |
| `test_ft_perror_prefixes_custom_message_resets_errno` | Errno fixture and registry follow-up: exact complete prefixed record |
| `test_errno_perror_preserves_long_prefix_and_final_newline` | Errno fixture and registry follow-up: capture/restore cleanup assertions |
| `test_ft_errno_is_thread_local` | Errno fixture and registry follow-up: replace/rename misleading string-length test; current body proves no error TLS behavior |
| `test_ft_strerror_covers_documented_codes` | Errno public contracts: assert the registered exact message for each existing table entry |
`ERR-O-03a` is an alias assertion on accepted proposed missing registration ERR-O-01, not an existing-body modification. It is explicitly excluded from the modification count. The child-runner helper needed for new ft_exit cases is test support, not an existing production `FT_TEST` target.

### API identities (11)

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_api_promise_publishes_text_and_json` | Promise/async: explicitly initialize the inherited response before readiness checks |
| `test_api_promise_tls_provider_behavior` | Promise/async: explicitly initialize inherited response in provider branches |
| `test_api_promise_releases_unpublished_response` | Promise/async: explicitly initialize inherited response before failure fixture |
| `test_api_request_hmac_signature_basic` | Signing: initialize output string explicitly |
| `test_api_request_oauth1_header_hmac_sha256` | Signing: initialize output string explicitly |
| `test_api_signing_oauth_retains_signature_and_validates_parameter_array` | Signing: initialize OAuth fixture as part of output guard |
| `test_api_streaming_handler_move_transfers_callback_and_mutex` | API-34: assert cleared callbacks/user data and DESTROYED after destroy |
| `test_api_request_set_resolve_error_handles_system_errno` | API-PL-12: replace vacuous `EAI_SYSTEM` branch assertions with exact result checks |
| `test_api_request_metrics_disabled_path_skips_allocations` | API-RS-C01: assert no sample while exporter disabled |
| `test_api_request_tls_missing_host_sets_errno` | API-TLS-W01: assert status preservation and no hook call |
| `test_api_tls_client_populates_handshake_diagnostics` | API TLS owner failures: replace the invalid three-argument constructor call with current default-construction/configured-initialize path. This compile-fixture repair is included because it changes an existing registered body. |

The OpenSSL owner ledger's named compile-fixture repair is counted separately from the ten broader correction tasks because it is a distinct existing registration. It is not evidence-only work.

### Application identities (7)

| Registered body | Canonical correction ID / ledger |
|---|---|
| `test_application_settings_location_preserves_both_paths_when_allocation_fails` | ASF-48 exact staged allocation evidence |
| `test_application_auth_service_uses_validated_path_and_preserves_self_move` | APP-AR22 exact nested allocation and DESTROYED destination state |
| `test_application_auth_service_creates_session_and_audit_in_one_transaction` | APP-TX11 split failure/success assertions and exact clock observation |
| `test_application_auth_service_failed_login_counters_commit_together` | APP-TX37 counters/audit assertions and split independent scenarios |
| `test_application_auth_service_session_timeout_expires_and_list_updates` | APP-TX38 output sentinels and exact fake-clock boundary |
| `test_application_auth_service_signal_hash_uses_caller_storage` | APP-CRED-C01 digest wipe observation and error sentinel |
| `test_application_auth_service_credential_record_uses_one_exact_allocation` | APP-CRED-C02 scratch-wipe observations; APP-CRED02/03 are tracked under this single body |

### BMP identities (4)

| Registered body | Canonical correction IDs |
|---|---|
| `test_bmp_move_transfers_decoded_pixels` | BMP-L12 |
| `test_bmp_empty_resize_and_extreme_brightness` | BMP-L13 |
| `test_bmp_rejects_encode_buffer_errors` | BMP-E07 |
| `test_bmp_rejects_invalid_pixel_coordinates_and_outputs` | BMP-E23/E24 share this one registration |

### Compression identities (15)

| Registered body | Canonical correction ID |
|---|---|
| `test_compress_stream_options_disable_thread_safety_releases_mutex` | CMP-LS01 [Corrected](compression_implementation_batch.md) |
| `test_ft_compress_stream_reports_deflate_init_failure` | CMP-MS01 [Corrected](compression_implementation_batch.md) |
| `test_ft_compress_stream_reports_read_failure` | CMP-MS02 [Corrected](compression_implementation_batch.md) |
| `test_ft_compress_stream_reports_deflate_failure` | CMP-MS03 [Corrected](compression_implementation_batch.md) |
| `test_ft_compress_stream_reports_buffer_exhaustion` | CMP-MS04 [Corrected](compression_implementation_batch.md) |
| `test_ft_compress_stream_reports_write_failure` | CMP-MS05 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_inflate_init_failure` | CMP-MS06 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_read_failure` | CMP-MS07 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_inflate_failure` | CMP-MS08 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_buffer_exhaustion` | CMP-MS09 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_stream_errors` | CMP-MS10 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_write_failure` | CMP-MS11 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_rejects_trailing_bytes` | CMP-MS12 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_stream_reports_truncated_input` | CMP-MS13 [Corrected](compression_implementation_batch.md) |
| `test_ft_decompress_vector_to_string_reports_allocator_failure` | CMP-AS01 [Corrected](compression_implementation_batch.md) |

### Command identities (3)

| Registered body | Canonical correction ID |
|---|---|
| `test_command_stack_undo_failure_restores_undo_entry` | [Corrected](command_implementation_batch.md) / CMD-C02: preserve model and exact action/context on undo callback failure |
| `test_command_stack_redo_failure_restores_redo_entry` | [Corrected](command_implementation_batch.md) / CMD-C03: preserve model and exact action/context on redo callback failure |
| `test_command_stack_execute_reports_full_when_no_undo_capacity` | [Corrected](command_implementation_batch.md) / CMD-C04: require preflight failure without callback/history mutation |

### Crypto identities (5)

| Registered body | Canonical correction IDs / evidence |
|---|---|
| `test_crypto_sha256_lifecycle_and_invalid_calls` | SHA-256 lifecycle follow-up: replace inactive-call status expectations with required lifecycle-abort expectations |
| `test_crypto_sha256_length_boundaries_and_lifecycle` | SHA-256 lifecycle follow-up: move the post-final inactive check to the required abort case |
| `test_crypto_x25519_low_order_inputs_are_rejected` | Crypto module review: seed output and assert erasure on rejected low-order peer |
| `test_crypto_session_transcript_and_failure_are_isolated` | CS-F03: assert both IV outputs clear with keys on invalid peer |
| `test_crypto_session_key_update_epochs_are_distinct` | CS-F05: assert output key/IV are cleared on null-key failure |

### Encryption identities (4)

| Registered body | Canonical correction ID / evidence |
|---|---|
| `test_be_save_game_write_failure_sets_errno` | EFK-21: use a real private file and assert one close plus temporary buffer release after hard write failure |
| `test_rsa_generate_key_pair_null_output_sets_errno` | RSA-F03: seed both writable outputs and assert they remain unchanged for null public output |
| `test_rsa_key_size_boundaries_and_large_key_round_trip` | RSA-F04: seed outputs and assert preservation at both invalid size boundaries |
| `test_rsa_generate_key_pair_mod_inverse_failure_sets_errno` | RSA-F05: seed outputs and assert preservation after injected inverse failure |

### DUMB identities (10)

| Registered body | Canonical correction ID / evidence |
|---|---|
| `test_dumb_sound_clip_initialize_copy_from_destroyed_source_succeeds` | DU-LS01: replace weak signal-helper success expectation with checked lifecycle/post-state assertions |
| `test_dumb_sound_clip_initialize_move_from_destroyed_source_succeeds` | DU-LS02: same destroyed-source fixture correction |
| `test_dumb_sound_device_initialize_copy_from_destroyed_source_succeeds` | DU-LS03: same destroyed-source fixture correction |
| `test_dumb_sound_device_initialize_move_from_destroyed_source_succeeds` | DU-LS04: same destroyed-source fixture correction |
| `test_dumb_render_window_initialize_copy_from_destroyed_source_succeeds` | DU-LS05: same destroyed-source fixture correction |
| `test_dumb_render_window_initialize_move_from_destroyed_source_succeeds` | DU-LS06: same destroyed-source fixture correction |
| `test_dumb_sound_clip_load_wav_reports_failure_when_allocation_is_constrained` | DU-W13: valid small native fixture, exact denied sample request and retry |
| `test_dumb_sound_clip_load_wav_rejects_truncated_or_unsupported_reloads` | DU-W34: split the existing combined rejection scenarios and assert preservation immediately |
| `test_dumb_sound_clip_copy_allocation_failure_preserves_source` | DUMB-AL-F11: observe and confirm release of successful spec allocation before retry |
| `test_dumb_win32_audio_refills_from_completion_event_and_reuses_capacity` | DU-P12: initialize receiver and assert fixture thread/handle release |

### Logger identities (4)

| Registered body | Canonical correction ID / evidence |
|---|---|
| `test_logger_failed_configuration_preserves_existing_runtime` | LOG-L09: assert failed logger state and successful same-instance retry while preserving prior runtime |
| `test_logger_preserves_redactions_when_updating_the_snapshot_fails` | LOG-FMT-S01 exact allocator request for failed earlier-rule pattern copy |
| `test_logger_rotate_fstat_failure_sets_errno` | LOG-FILE-S01 native test-owned path and deterministic metadata-failure result/state assertions |
| `test_logger_syslog_unsupported_platform_preserves_registry` | LOGS-S01 retry unsupported open and assert no stale registry addition |

### File and Filesystem identities (8 counted; 2 optional targets excluded)

| Registered body | Canonical correction ID / evidence |
|---|---|
| `test_file_write_all_atomic_replaces_content` | FAR-02 shorter replacement payload suggestion excluded as optional; not in the count |
| `test_file_replace_safe_writes_and_replaces_content` | FAR-03 shorter replacement payload suggestion excluded as optional; not in the count |
| `test_file_write_all_atomic_cleans_up_temp_file_after_open_failure` | FAR-10 exact missing-parent status |
| `test_filesystem_atomic_write_reports_open_failure_for_missing_parent` | FAR-11 exact missing-parent status |
| `test_file_replace_safe_reports_file_sync_failure_before_replace` | FAR-17 assert temporary sibling removed |
| `test_file_write_all_atomic_cleans_up_after_failed_replacement` | FAR-22 prove cleanup through public wrapper paths |
| `test_file_replace_safe_reports_directory_sync_failure_after_replace` | FAR-27 assert post-commit directory state/no sibling temporary file |
| `test_filesystem_path_wrappers` | FPH-11/12/14 exact normalize/join/stem outputs in one existing body |
| `test_file_move_cross_device_fallback` | FWR-S01 success result and source/destination postconditions |
| `test_filesystem_walk_recursive_visits_children` | FSAPI-S01 exact result set, count and directory flags |

The table names ten bodies; FAR-02/03 are optional shrink suggestions and are excluded. The five non-optional atomic corrections plus the path-wrapper, move-wrapper and walk-body corrections yield eight counted identities.

### Buffer identities (7 named; six exact-ID fixture refinements unresolved)

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_buffer_byte_buffer_self_append_keeps_source_after_growth` | [Corrected](buffer_implementation_batch.md) / Buffer module review; split and force relocation |
| `test_buffer_byte_buffer_self_prepend_preserves_cursor_and_failure` | [Corrected](buffer_implementation_batch.md) / Buffer module review; split fixed-cap rejection from growable success |
| `test_buffer_byte_buffer_shrink_to_fit_reduces_capacity` | [Corrected](buffer_implementation_batch.md) / Buffer module review; preserve nonzero cursor and payload |
| `test_buffer_byte_buffer_lifecycle_guards_invalid_state_operations` | [Corrected](buffer_implementation_batch.md) / FND-06b existing-body lifecycle fixture repair |
| `test_buffer_byte_buffer_sized_append_commits_only_complete_writes` | [Corrected](buffer_implementation_batch.md) / Buffer serialization follow-up; assert state after writer failure/short write |
| `test_game_world_delta_snapshot_append_preserves_prefix_and_cursor` | [Corrected](buffer_implementation_batch.md) / Buffer serialization follow-up; prove cap denies helper growth before writer |
| `test_voxel_generation_config_loads_legacy_ore_records` | [Corrected](buffer_implementation_batch.md) / Buffer checklist clear case; assert retained capacity and fixed-capacity state |

The Buffer module review also specifies exact allocation refinements for FND-07b.1, FND-07c.1, FND-07d.1, FND-07e.1, BUF-OP-13 and BUF-OP-30. These are existing-ID body changes, but that table does not supply their exact `FT_TEST` names. They are six additional distinct modification candidates, not included in the seven named subtotal until their registration identities are traced. The two compile-time checks and test-only relocation/lock selectors are excluded.

### CMA identities (5)

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_cma_arena_resize_reuses_size_class_and_preserves_bytes` | CMA-13 shrink-prefix assertion |
| `test_cma_failure_controller_targets_predictable_events` | CMA-16 injected realloc payload preservation |
| `test_cma_backend_hooks` | CMA-47 successful backend realloc payload preservation; duplicate mentions counted once |
| `test_cma_core_checked_free_offset` | Transition review: exact error plus retained ownership/bytes |
| `test_cma_core_checked_free_invalid` | Transition review: exact error and unchanged allocator accounting |

### Advanced: partial target evidence; subtotal unresolved

| Registered body | Canonical correction IDs / ledgers |
|---|---|
| `test_adv_calloc_allocation_failure` | ADV-AL-S03 |
| `test_adv_calloc_zeroes_memory` | ADV-AL-S01 |
| `test_adv_calloc_rejects_invalid_sizes` | ADV-AL-S02 asks for split registrations, so the existing body is not itself a one-to-one future target |
| `test_adv_strdup_allocation_failure` | ADV-AL-S04 |
| `test_adv_strndup_allocation_failure` | ADV-AL-S05 |
| `test_adv_memdup_allocation_failure` | ADV-AL-S06 |
| `test_basic_span_dup_reports_allocation_failure` | ADV-AL-S07 |
| `test_adv_strjoin_allocation_failure` | AJR existing-body correction |
| `test_adv_split_allocation_failure` | AJR existing-body correction |
| `test_adv_strtrim_trims_from_both_sides` | AJR existing-body correction |
| `test_adv_to_string_allocation_failure` | Advanced module review |
| `test_adv_itoa_allocation_failure` | Advanced module review |
| `test_adv_itoa_base_allocation_failure` | Advanced module review |
| `test_adv_atoi_allocation_failure` | AN existing-body correction |
| `test_adv_split_late_allocation_failure_releases_all_memory` | FND-05b correction and new rollback scenario are one source-body target; count one modification target, one new registration remains separate |
| `test_adv_text_transform_allocation_failure` | ATF failure-fixture correction |
| `test_basic_adv_utf16_to_utf8_late_growth_failure_releases_memory` | ATF failure-fixture correction |

The [advanced UTF-8/grapheme audit](advanced_utf8_grapheme.md) also labels ADV-UTF-01/04a as strengthening existing coverage, but does not identify a unique registered body for each task. ADV-AL-S02 asks for split registrations (new authoring), not modification of an existing body. The module-level matrix says 18 correction tasks while the atomic census enumerates subledger totals; unresolved identity mapping prevents a defensible Advanced subtotal. Do not use a task count as a registration count.

## Additional A–P target notes

The following exact A–P bodies are included in the subtotal above. Named targets are the unit; multiple correction IDs on one body remain one registration.

| Module | Registered body | Correction IDs / evidence |
|---|---|---|
| API | `test_api_promise_publishes_text_and_json` | Promise/async: inherited initialization |
| API | `test_api_promise_tls_provider_behavior` | Promise/async: inherited initialization |
| API | `test_api_promise_releases_unpublished_response` | Promise/async: inherited initialization |
| API | `test_api_request_hmac_signature_basic` | Signing output fixture initialization |
| API | `test_api_request_oauth1_header_hmac_sha256` | Signing output fixture initialization |
| API | `test_api_signing_oauth_retains_signature_and_validates_parameter_array` | Signing output guard fixture |
| API | `test_api_streaming_handler_move_transfers_callback_and_mutex` | API-34 destroy postcondition |
| API | `test_api_request_set_resolve_error_handles_system_errno` | API-PL-12 exact resolver result assertions |
| API | `test_api_request_metrics_disabled_path_skips_allocations` | API-RS-C01 no-sample assertion |
| API | `test_api_request_tls_missing_host_sets_errno` | API-TLS-W01 status/hook assertions |
| API | `test_api_tls_client_populates_handshake_diagnostics` | Repair stale constructor in OpenSSL-enabled registration |
| Application | `test_application_settings_location_preserves_both_paths_when_allocation_fails` | ASF-48 exact staged failure evidence |
| Application | `test_application_auth_service_uses_validated_path_and_preserves_self_move` | APP-AR22 exact nested allocation/destination state |
| Application | `test_application_auth_service_creates_session_and_audit_in_one_transaction` | APP-TX11 exact clock and split outcomes |
| Application | `test_application_auth_service_failed_login_counters_commit_together` | APP-TX37 counter/audit postconditions |
| Application | `test_application_auth_service_session_timeout_expires_and_list_updates` | APP-TX38 output sentinels and time boundary |
| Application | `test_application_auth_service_signal_hash_uses_caller_storage` | APP-CRED-C01 wipe and error-output assertions |
| Application | `test_application_auth_service_credential_record_uses_one_exact_allocation` | APP-CRED-C02; APP-CRED02/03 share this target |
| BMP | `test_bmp_move_transfers_decoded_pixels` | BMP-L12 moved-from postcondition |
| BMP | `test_bmp_empty_resize_and_extreme_brightness` | BMP-L13 initialization/destroy state assertions |
| BMP | `test_bmp_rejects_encode_buffer_errors` | BMP-E07 output-size and byte preservation |
| BMP | `test_bmp_rejects_invalid_pixel_coordinates_and_outputs` | BMP-E23/E24 share one body |
| Compression | `test_compress_stream_options_disable_thread_safety_releases_mutex` | CMP-LS01 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_compress_stream_reports_deflate_init_failure` | CMP-MS01 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_compress_stream_reports_read_failure` | CMP-MS02 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_compress_stream_reports_deflate_failure` | CMP-MS03 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_compress_stream_reports_buffer_exhaustion` | CMP-MS04 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_compress_stream_reports_write_failure` | CMP-MS05 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_inflate_init_failure` | CMP-MS06 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_read_failure` | CMP-MS07 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_inflate_failure` | CMP-MS08 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_buffer_exhaustion` | CMP-MS09 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_stream_errors` | CMP-MS10 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_write_failure` | CMP-MS11 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_rejects_trailing_bytes` | CMP-MS12 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_stream_reports_truncated_input` | CMP-MS13 [Corrected](compression_implementation_batch.md) |
| Compression | `test_ft_decompress_vector_to_string_reports_allocator_failure` | CMP-AS01 [Corrected](compression_implementation_batch.md) |
| Command | `test_command_stack_undo_failure_restores_undo_entry` | CMD-C02 |
| Command | `test_command_stack_redo_failure_restores_redo_entry` | CMD-C03 |
| Command | `test_command_stack_execute_reports_full_when_no_undo_capacity` | CMD-C04 |

**Module scope status.** The table above includes named targets for CPP_class (24), Compatibility (8 minimum), Encoding (5), Geometry (6), and JSON (2); File/Filesystem and GetNextLine are reconciled by registration identity. Debug has no existing-body target identified. CSV and Parser are delegated to the linked Q–Z report. CLI, Config, CrossProcess, GPGR, HTML, Math, Networking, Observability, PThread, and Printf remain unresolved at the identity level. Existing raw-storage/evidence index totals are not copied as modifications; only named body-level changes qualify.

## Pending identity reconciliation

The following module scopes still lack an identity-complete reconciliation; summary task counts are not added to the verified named subtotal:

Advanced, CLI, Config, CrossProcess, GPGR, HTML, Math, Networking, Observability, PThread, Printf, and any remaining unnamed summary-only candidates in Compatibility/Regex/Buffer/CMA. Game, CardGame, Compression, Crypto, Encryption, DUMB, Scripting, Command, Logger, File/Filesystem, GetNextLine, SCMA, System_utils, Template, Time, URI, XML, YAML, BMP, Parser, Sink, Storage, Threading, Voxel, CSV, JSON, Geometry, RNG, ReadLine, Encoding, Debug, and CPP_class have named targets recorded in this report or the linked Q–Z report; this does not assert their module totals are complete where the text says “minimum” or unresolved.

The next review pass should resolve the remaining scopes by mapping each actionable body change to its exact registration. In particular, keep the 23 Game inventory fixture repairs, 20 Math replay repairs, and raw-storage evidence repairs separate unless the specific existing registered body is identified; setup helpers and newly proposed fixture functions do not contribute a modified-registration count.
