# URI regression results

All **93 planned additions** have independent tests. These cover 18 lifecycle or ownership cases and 75 ordinary cases. The original 50, 28 parse and normalization cases, seven codec cases, seven query cases and one diagnostic case are listed below. UDI-01 supersedes URI-R18 and is counted once.

## Verification

The initial Windows parse and normalization run passed **43/45**. UPN-19 exposed a leading slash added to a relative path after removing a dot. UPN-20 exposed a duplicate root slash. The [normalizer](../../Modules/URI/uri_normalize.cpp) now consumes the separator after a leading relative dot and retains the root only once. The expanded run passed **81/81**, then **104/104** with ownership and allocation cases. The final **104/104** includes all 11 earlier URI tests. The production normalizer passed syntax checking without test overrides. Logs in build/regression_20261219 include uri_fields.log, uri_codec.log, uri_allocations.log and uri_final.log.

The [allocation probe](../../Test/Test/test_uri_allocations.hpp) observes request sizes before the controller accepts or denies each call. The [14 checkpoints](uri_allocation_checkpoints.md) use the specified single-call failures. Tests inspect live slots before teardown and retry successfully under the active controller. URI-O05 also exercises a separate size cap that blocks the result before the backend.

## Existing registrations

These changes do not increase the registration count.

- [Missing-key diagnostic](../../Test/Test/test_uri_query_has_key.cpp) covers URI-R15 by checking FT_ERR_NOT_FOUND immediately after the failed lookup.
- [Key lookup and value allocation](../../Test/Test/test_uri_query_has_key.cpp) proves zero requests during key lookup and a single denied six-byte value allocation followed by a successful retry.
- [Path storage reuse](../../Test/Test/test_uri_normalize.cpp) verifies the 12-byte path request, five-byte output request, surviving output identity and final release.

The [review](uri_module_review.md) still identifies open contracts for already populated parse outputs, grammar, empty keys or ports and diagnostics on invalid has-key spans.

## Case index

| Case | Registration |
| --- | --- |
| UDI-01 | [`test_uri_worker_error_is_thread_local`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UPN-01 | [`test_uri_parse_bare_scheme`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-02 | [`test_uri_parse_bare_authority`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-03 | [`test_uri_parse_scheme_punctuation`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-04 | [`test_uri_parse_colon_absolute_path`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-05 | [`test_uri_parse_colon_relative_path`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-06 | [`test_uri_parse_bounded_prefix`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-07 | [`test_uri_parse_scheme_relative`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-08 | [`test_uri_parse_query_only`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-09 | [`test_uri_parse_fragment_only`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-10 | [`test_uri_parse_empty_null_span`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-11 | [`test_uri_parse_empty_live_span`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-12 | [`test_uri_parse_user_without_port`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-13 | [`test_uri_parse_empty_query`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-14 | [`test_uri_parse_empty_fragment`](../../Test/Test/test_uri_parse_fields.cpp) |
| UPN-15 | [`test_uri_normalize_case_boundaries`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-16 | [`test_uri_normalize_relative_host`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-17 | [`test_uri_normalize_reserved_escape`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-18 | [`test_uri_normalize_middle_dot`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-19 | [`test_uri_normalize_leading_dot`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-20 | [`test_uri_normalize_root_dot`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-21 | [`test_uri_normalize_empty_segments`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-22 | [`test_uri_normalize_tail_escapes`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| UPN-L01 | [`test_uri_second_destroy_no_work`](../../Test/Test/test_uri_ownership.cpp) |
| UPN-L02 | [`test_uri_reparse_after_destroy`](../../Test/Test/test_uri_ownership.cpp) |
| UPN-L03 | [`test_uri_destroy_relative_path_only`](../../Test/Test/test_uri_ownership.cpp) |
| UPN-L04 | [`test_uri_null_components_reset`](../../Test/Test/test_uri_ownership.cpp) |
| UPN-L05 | [`test_uri_null_components_destroy`](../../Test/Test/test_uri_ownership.cpp) |
| UPN-L06 | [`test_uri_allocation_bare_host`](../../Test/Test/test_uri_ownership.cpp) |
| UQF-01 | [`test_uri_get_escaped_key`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-02 | [`test_uri_get_literal_plus`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-03 | [`test_uri_get_additional_equals`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-04 | [`test_uri_get_empty_null_query`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-05 | [`test_uri_has_skip_empty_pair`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-06 | [`test_uri_has_second_escape_invalid`](../../Test/Test/test_uri_query_boundaries.cpp) |
| UQF-07 | [`test_uri_get_case_sensitive`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-CF01 | [`test_uri_decode_empty_without_size`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF02 | [`test_uri_encode_binary`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF03 | [`test_uri_encode_null_empty`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF04 | [`test_uri_encode_live_empty`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF05 | [`test_uri_decode_null_empty`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF06 | [`test_uri_decode_escape_without_size`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-CF07 | [`test_uri_decode_literal_binary`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-L01 | [`test_uri_reset_non_owned_fields`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L02 | [`test_uri_destroy_complete_fields`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L03 | [`test_uri_allocation_scheme`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L04 | [`test_uri_allocation_user`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L05 | [`test_uri_allocation_host`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L06 | [`test_uri_allocation_port`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L07 | [`test_uri_allocation_path`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L08 | [`test_uri_allocation_query`](../../Test/Test/test_uri_ownership.cpp) |
| URI-L09 | [`test_uri_allocation_fragment`](../../Test/Test/test_uri_ownership.cpp) |
| URI-O01 | [`test_uri_parse_null_output`](../../Test/Test/test_uri_parse_fields.cpp) |
| URI-O02 | [`test_uri_parse_null_nonempty`](../../Test/Test/test_uri_parse_fields.cpp) |
| URI-O03 | [`test_uri_parse_oversized_span`](../../Test/Test/test_uri_parse_fields.cpp) |
| URI-O04 | [`test_uri_unmatched_bracket_releases_user`](../../Test/Test/test_uri_ownership.cpp) |
| URI-O05 | [`test_uri_normalize_assembly_failure`](../../Test/Test/test_uri_allocation_retry.cpp) |
| URI-O06 | [`test_uri_encode_keep_slash`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O07 | [`test_uri_encode_invalid_null`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O08 | [`test_uri_encode_multiplication_limit`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O09 | [`test_uri_encode_allocation_retry`](../../Test/Test/test_uri_allocation_retry.cpp) |
| URI-O10 | [`test_uri_decode_trailing_percent`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O11 | [`test_uri_decode_short_escape`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O12 | [`test_uri_decode_high_nibble`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O13 | [`test_uri_decode_low_nibble`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O14 | [`test_uri_decode_escaped_zero`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O15 | [`test_uri_decode_invalid_null`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O16 | [`test_uri_decode_oversized`](../../Test/Test/test_uri_codec_boundaries.cpp) |
| URI-O17 | [`test_uri_decode_allocation_retry`](../../Test/Test/test_uri_allocation_retry.cpp) |
| URI-O18 | [`test_uri_get_null_query`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-O19 | [`test_uri_get_null_key`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-O20 | [`test_uri_get_oversize_query`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-O21 | [`test_uri_get_oversize_key`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-O22 | [`test_uri_get_malformed_match`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-O23 | [`test_uri_error_description`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R01 | [`test_uri_parse_bracketed_host`](../../Test/Test/test_uri_parse_fields.cpp) |
| URI-R02 | [`test_uri_parse_bracketed_port`](../../Test/Test/test_uri_parse_fields.cpp) |
| URI-R03 | [`test_uri_bracket_suffix_releases_host`](../../Test/Test/test_uri_ownership.cpp) |
| URI-R04 | [`test_uri_allocation_bracket_host`](../../Test/Test/test_uri_ownership.cpp) |
| URI-R05 | [`test_uri_allocation_bracket_port`](../../Test/Test/test_uri_ownership.cpp) |
| URI-R06 | [`test_uri_normalize_null_nonempty`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R07 | [`test_uri_normalize_empty_null`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R08 | [`test_uri_normalize_empty_live`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R09 | [`test_uri_normalize_empty_query`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R10 | [`test_uri_normalize_empty_fragment`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R11 | [`test_uri_normalize_oversized`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R12 | [`test_uri_has_null_empty`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R13 | [`test_uri_has_oversized_query`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R14 | [`test_uri_has_oversized_key`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R16 | [`test_uri_get_explicit_empty_value`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R17 | [`test_uri_get_empty_live_query`](../../Test/Test/test_uri_query_boundaries.cpp) |
| URI-R20 | [`test_uri_normalize_unmatched_bracket`](../../Test/Test/test_uri_normalize_boundaries.cpp) |
| URI-R21 | [`test_uri_normalize_parse_failure`](../../Test/Test/test_uri_allocation_retry.cpp) |
