# Existing FT_TEST body-change targets: Q–Z and CPP

This census counts distinct registered `FT_TEST` identities, not ledger rows or requested assertions. A target is included only when a source ledger identifies an existing registration and states a concrete body change. Repeated rows for the same body are deduplicated. New registrations, ambiguous “existing body” summaries, and evidence-only callbacks are excluded. This is a scoped evidence census, not a claim that unnamed module-summary totals have been fully reconciled.

## Confirmed, individually named registrations

### BMP — 4 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_bmp_move_transfers_decoded_pixels` | Assert source destroyed/empty and destination initialized after move. | [bmp.md](bmp.md#L38) |
| 2 | `test_bmp_empty_resize_and_extreme_brightness` | Assert exact fields after initialize and destroy. | [bmp.md](bmp.md#L39) |
| 3 | `test_bmp_rejects_encode_buffer_errors` | Assert output-size sentinel and complete buffer preservation on short capacity. | [bmp.md](bmp.md#L107) |
| 4 | `test_bmp_rejects_invalid_pixel_coordinates_and_outputs` | Assert unchanged pixels for both x==width and y==height failures. These are two assertion gaps in one registration. | [bmp.md](bmp.md#L123) |

### CSV — 5 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_csv_document_rejects_unclosed_quote` | Assert default empty document fields after no-argument initialize; after malformed initialize assert destroyed state and retry/guard postconditions. | [csv_document.md](csv_document.md#L17) [csv_document.md](csv_document.md#L36) |
| 2 | `test_csv_document_rejects_malformed_quotes` | Same initialization and failed-initialize postconditions as above. | [csv_document.md](csv_document.md#L17) [csv_document.md](csv_document.md#L36) |
| 3 | `test_csv_document_rejects_missing_file` | Assert state-0 result and appropriate pre-initialization guard/state evidence. | [csv_document.md](csv_document.md#L40) |
| 4 | `test_csv_rejects_structural_delimiters` | Assert old row/field data and initialized state remain intact after invalid delimiter initialization. | [csv_document.md](csv_document.md#L43) |
| 5 | `test_csv_document_handles_custom_delimiter` | Assert destruction resets the populated document's row, header and delimiter state. Use the existing semicolon-delimited fixture; any independent post-destroy operation probe retains its own case. | [CSVL-06](csv_document.md#L22) |

### Encoding — 5 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_encoding_hex_decode_rejects_invalid_input` | [Corrected](encoding_implementation_batch.md) / Seed nonzero decoded-size output and observe the one allocation plus cleanup. | [encoding_hex_percent_followup.md](encoding_hex_percent_followup.md#L23) |
| 2 | `test_encoding_percent_decode_rejects_short_escape` | [Corrected](encoding_implementation_batch.md) / Seed nonzero decoded-size output and assert rollback after result allocation. | [encoding_hex_percent_followup.md](encoding_hex_percent_followup.md#L23) |
| 3 | `test_encoding_hex_caller_buffer_checks_capacity` | [Corrected](encoding_implementation_batch.md) / Prove calls perform zero CMA allocation attempts. | [encoding_hex_percent_followup.md](encoding_hex_percent_followup.md#L23) |
| 4 | `test_encoding_base32_decode_rejects_invalid_character` | [Corrected](encoding_implementation_batch.md) / Seed output size and capture result-buffer allocation/cleanup after partial decode. | [encoding_base32_followup.md](encoding_base32_followup.md#L49) |
| 5 | `test_encoding_base64url_caller_buffer_checks_capacity` | [Corrected](encoding_implementation_batch.md) / After URL-alphabet rejection assert exact return/TLS error, zero decoded size, and unchanged output bytes. | [encoding_remaining.md](encoding_remaining.md#L49) |

### Geometry — 3 individually identified registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_aabb_initialize_from_destroyed_source_aborts` | Correct the expected successful destroyed-source propagation; assert return and destination destroyed state, and rename the misleading test. | [geometry_primitive_atomic_cases.md](geometry_primitive_atomic_cases.md#L73) |
| 2 | `test_circle_initialize_from_destroyed_source_succeeds` | Assert return and destination destroyed state for copy/rvalue initialization branches. | [geometry_primitive_atomic_cases.md](geometry_primitive_atomic_cases.md#L73) |
| 3 | `test_sphere_initialize_from_destroyed_source_succeeds` | Same lifecycle postconditions for copy/rvalue branches. | [geometry_primitive_atomic_cases.md](geometry_primitive_atomic_cases.md#L73) |

The module review reports six corrections. Three more exact bodies are identified for splitting batched snapshot failures:

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 4 | `test_geometry_ray_snapshot_failure_does_not_publish_a_hit` | Split the coupled plane/AABB outcomes into isolated per-input failure observations. | [geometry_query_snapshot_followup.md](geometry_query_snapshot_followup.md#L15) |
| 5 | `test_geometry_sphere_queries_detect_snapshot_failure` | Split the batched overlap/sweep failures into independent outcomes. | [geometry_query_snapshot_followup.md](geometry_query_snapshot_followup.md#L27) |
| 6 | `test_geometry_frustum_propagates_snapshot_failure` | Split the batched contains-point/frustum-AABB failure observations by plane/input. | [geometry_query_snapshot_followup.md](geometry_query_snapshot_followup.md#L35) |

Geometry confirmed total: **6 distinct registrations**.

### JSON — 2 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_json_validate_schema_missing_field` | Before cleanup, assert exact `FT_ERR_NOT_FOUND` in field, schema, and group result state. | [json_schema_broader_followup.md](json_schema_broader_followup.md#L17) |
| 2 | `test_json_stream_writer_batches_plain_spans_and_retries_partial_writes` | On each fixed-cap short-write callback, verify exact unaccepted suffix and remaining length. | [json_stream_broader_followup.md](json_stream_broader_followup.md#L35) |

JSON confirmed total: **2 distinct registrations**.

### Parser — 2 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_dom_schema_reports_missing_required_nodes` | After destroy, assert document root/state, report diagnostic-vector/state, and schema rule-vector/state cleanup. PR-L03/L04/L05 are three assertion targets in one body. | [parser_module.md](parser_module.md#L43) |
| 2 | `test_dom_schema_propagates_diagnostic_allocation_failure` | Read `report.get_error()` immediately after failed validation and before `valid()`/`errors()` reset diagnostic state; expect success. | [parser_followup.md](parser_followup.md#L41) |

Parser confirmed total: **2 distinct registrations**.

### Regex — 2 registrations

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_regex_count_matches_reports_invalid_arguments_and_patterns` | Assert count sentinel unchanged for null text and malformed syntax; REG-O08/O10 share this body. | [regex.md](regex.md#L24) |
| 2 | `test_regex_reuses_pattern_by_content_and_preserves_capture_semantics` | Seed all slots before the existing nonzero insufficient-capacity call and verify exact preservation. Verify the matched and unmatched indices after the separate successful call. | [REG-BS01](regex_behavior_broader_followup.md#L40) |
| 2 | Exact-capacity capture registration (identity not stated in ledger) | Seed/check all capture slots on insufficient nonzero capacity and assert unmatched-group start field. | [regex_behavior_broader_followup.md](regex_behavior_broader_followup.md#L40) |

The second Regex item is an actionable correction but is not included in the exact-identity subtotal because the ledger omits the `FT_TEST` name.

### CPP_class — named subset, further targets unresolved

| # | Registered identity | Exact body change | Evidence |
|---:|---|---|---|
| 1 | `test_big_number_busy_teardown_leaves_digits_and_mutex_for_retry` | Assert digit storage/members released and tracked allocations returned after destroy retry. | [cpp_big_number.md](cpp_big_number.md#L28) |
| 2 | `test_big_number_errno_resets_construction_and_assignment` | Assert moved assignment value and consumed source. | [cpp_big_number.md](cpp_big_number.md#L60) |
| 3 | `test_big_number_append_invalid_digit` | Assert diagnostic and unchanged value after invalid append. | [cpp_big_number.md](cpp_big_number.md#L86) |
| 4 | `test_big_number_errno_resets_mutators` | Assert `reduce_to` exact string/size/NUL/sign and canonical clear result. Two ledger rows, one identity. | [cpp_big_number.md](cpp_big_number.md#L91) |
| 5 | `test_big_number_decimal_format_preserves_sign_zero_and_allocation_errors` | Correct the decimal output-buffer failure checkpoint assertions. | [cpp_big_number_formatting_followup.md](cpp_big_number_formatting_followup.md#L20) |
| 6 | `test_ft_bitset_error_queries_follow_lifecycle_contract` | Move callback-local bitsets outside Windows signal-jump recovery. | [cpp_bitset_remaining.md](cpp_bitset_remaining.md#L52) |
| 7 | `test_data_buffer_move_self_is_noop_success` | Exercise nonempty payload and nonzero cursor in self-move postconditions. | [cpp_data_buffer.md](cpp_data_buffer.md#L50) |
| 8 | `test_cpp_class_fd_istream_move_uninitialised_self_aborts` | Repair callback object lifetime/setup around abort recovery. | [cpp_fd_istream_lifecycle.md](cpp_fd_istream_lifecycle.md#L30) |
| 9 | `test_ft_stringbuf_read_null_buffer_sets_error` | Assert exact diagnostic and cursor preservation. | [cpp_stringbuf_io.md](cpp_stringbuf_io.md#L19) |
| 10 | `test_ft_stringbuf_str_returns_remaining` | Prove `get_string` does not advance cursor. | [cpp_stringbuf_io.md](cpp_stringbuf_io.md#L21) |
| 11 | `test_cpp_class_stringbuf_inactive_operation_guards` | Move setup and owned objects outside abort recovery; isolate owner guard. | [cpp_stringbuf_io.md](cpp_stringbuf_io.md#L26) |
| 12 | `test_cpp_class_string_initialize_copy_move_paths` | Assert moved-from string remains initialized and empty. | [cpp_string_lifecycle.md](cpp_string_lifecycle.md#L49) |
| 13 | `test_cpp_class_string_copy_and_move_assignment` | Assert moved-from string remains initialized and empty. | [cpp_string_lifecycle.md](cpp_string_lifecycle.md#L109) |
| 14 | `test_cpp_class_string_failure_paths_keep_object_usable` | Capture `get_error()` immediately after null append, before successful retry overwrites it. | [cpp_string_mutation_followup.md](cpp_string_mutation_followup.md#L36) |
| 15 | `test_big_number_division_reuses_multiples_for_signed_wide_operands` | Record rejected allocation independently for division and modulus calls. | [cpp_big_number_arithmetic_followup.md](cpp_big_number_arithmetic_followup.md#L62) |
| 16 | `test_big_number_wide_divisor_table_can_retry_after_allocation_failure` | Observe successful reserve requests and temporary-buffer cleanup around table failure. | [cpp_big_number_arithmetic_followup.md](cpp_big_number_arithmetic_followup.md#L63) |
| 17 | `test_big_number_mod_pow_large_exponent_and_allocation_retry` | Assert exact failed allocation stage and retry original exponent with independent expected result. | [cpp_big_number_arithmetic_followup.md](cpp_big_number_arithmetic_followup.md#L64) |
| 18 | `test_big_number_reports_second_operand_lock_error_and_retries` | Enable both mutexes and target second acquisition while asserting first-lock release. | [cpp_big_number_arithmetic_followup.md](cpp_big_number_arithmetic_followup.md#L65) |
| 19 | `test_ft_string_copy_ctor_from_uninitialised_source_aborts` | Replace zeroed byte-storage source with a real default-constructed `ft_string`; keep it alive across child abort assertion. | [cpp_string_ownership_followup.md](cpp_string_ownership_followup.md#L48) |
| 20 | `test_ft_string_move_ctor_from_uninitialised_source_aborts` | Same fixture repair for move construction. | [cpp_string_ownership_followup.md](cpp_string_ownership_followup.md#L48) |
| 21 | `test_ft_string_copy_assign_from_uninitialised_source_aborts` | Same fixture repair for copy assignment. | [cpp_string_ownership_followup.md](cpp_string_ownership_followup.md#L48) |
| 22 | `test_ft_string_move_assign_from_uninitialised_source_aborts` | Same fixture repair for move assignment. | [cpp_string_ownership_followup.md](cpp_string_ownership_followup.md#L48) |
| 23 | `test_cpp_class_istringstream_initialize_allocation_failure_can_be_retried` | Capture each reallocation callback delta and verify zero live tags immediately after each allocation failure. | [cpp_istringstream_followup.md](cpp_istringstream_followup.md#L34) |
| 24 | `test_ft_ofstream_destroy_disables_thread_safety_and_allows_restart` | Assert nested `_file` state at destroy before reinitialize changes it. | [cpp_ofstream_followup.md](cpp_ofstream_followup.md#L47) |

The four raw-storage callbacks attached to `test_big_number_data_access_aborts_when_uninitialised` are one evidence/fixture registration, not four test targets or real-receiver behavior cases; it remains excluded from the behavioral target subtotal.

### Compatibility — exact names identifiable from row-level ledger evidence

| Registration | Exact body change | Evidence |
|---|---|---|
| `test_su_putenv_forced_failure_overwrites_errno` | Clear the global forced-result hook before assertions can exit. | [compat_environment_shims.md](compat_environment_shims.md#L34) |
| `test_cmp_open_failure_sets_errno` | Assert exact native error channel on native open failure. | [compat_file_io.md](compat_file_io.md#L13) |
| `test_su_open_null_path_returns_negative` | Assert native error channel for null path. | [compat_file_io.md](compat_file_io.md#L34) |
| `test_su_open_with_flags_null_path_returns_negative` | Assert native error channel for null path with flags. | [compat_file_io.md](compat_file_io.md#L35) |
| `test_su_open_with_mode_null_path_returns_negative` | Assert native error channel for null path with mode. | [compat_file_io.md](compat_file_io.md#L36) |
| `test_cmp_file_read_does_not_acquire_project_mutex` | Add equivalent direct-success bytes/count assertion on POSIX. | [compat_file_io.md](compat_file_io.md#L43) |
| `test_cmp_write_does_not_acquire_project_mutex` | Add equivalent direct-success bytes/count assertion on POSIX. | [compat_file_io.md](compat_file_io.md#L48) |
| `test_filesystem_temp_path_uses_prefix_and_extension` | Assert selected temp directory independently of suffix. | [compat_path_canonicalization.md](compat_path_canonicalization.md#L45) |

The compatibility review summaries contain additional correction counts without exact identity mappings. The table above is a minimum, identity-backed list, not a complete module total. `su_*` wrapper bodies may be counted under System_utils by the owning-module rollup; deduplicate by identity across those ledgers.

## Exact count disposition

Named actionable targets established here: BMP 4, CSV 4, Encoding 5, Geometry 6, JSON 2, Parser 2, Regex 1 named plus 1 unnamed, CPP_class 24, Compatibility 8. Debug has no existing-body correction candidate identified in its scoped ledgers. The exact complete total for Q–Z/CPP is **not settled**: Compatibility has additional correction summaries without complete one-to-one registration names; the second Regex target is also unnamed. Do not treat module summary counts as additive until those are mapped and deduplicated.

No production code, test code, tests, builds, or global rollups were changed.
