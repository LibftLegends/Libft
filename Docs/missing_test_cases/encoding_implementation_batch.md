# Encoding regression results

All **105 planned cases** have unique registrations in the Windows runner. The [earlier lifecycle batch](lifecycle_implementation_batch_2000.md) supplied 36. This batch added 69. The 21 existing tests bring the focused total to 126.

The [checked percent size calculation](../../Modules/Encoding/encoding.cpp) includes the terminator after scanning the input. EHP-10 and EHP-11 exercise its overflow boundary without constructing oversized buffers. EN-X01 remains source-only. The implementation passed the production syntax check without test hooks.

The [allocation probe](../../Test/Test/test_encoding_allocation_probe.hpp) records the requested bytes and checks outstanding slots before teardown. The [hex and percent tests](../../Test/Test/test_encoding.cpp) seed nonzero output sizes and verify release of the two-byte and five-byte buffers on rejection. The hex capacity check requires zero allocation attempts. The Base64URL check verifies the error, reset size and untouched destination. The [Base32 rejection test](../../Test/Test/test_encoding_base32.cpp) checks release of the 11-byte result and size reset after a valid first block. These five corrections add no registrations.

The full Windows suite including legacy tests passed **17,521/17,521** (encoding_all_complete.log). The Base32 rollback assertion was strengthened after that build. The rebuilt Encoding selection passed **126/126** (encoding_final.log). Both logs are under build/regression_20261219.

## Case index

| Plan | Registration | Batch |
| --- | --- | --- |
| [EBF-M01](encoding_base64_followup.md) | [`test_encoding_base64_ebf_m01_base64_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) | Earlier |
| [EBF-M02](encoding_base64_followup.md) | [`test_encoding_base64_ebf_m02_base64_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) | Earlier |
| [EBF-M03](encoding_base64_followup.md) | [`test_encoding_base64_ebf_m03_base64url_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) | Earlier |
| [EBF-M04](encoding_base64_followup.md) | [`test_encoding_base64url_into_exact_width`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EBF-M05](encoding_base64_followup.md) | [`test_encoding_url_decode_into_exact_tail`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EBF-M06](encoding_base64_followup.md) | [`test_encoding_base64_ebf_m06_base64url_encode`](../../Test/Test/test_encoding_base64_boundaries.cpp) | Earlier |
| [EBT-01](encoding_base32_followup.md) | [`test_encoding_base32_ebt_01_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EBT-02](encoding_base32_followup.md) | [`test_encoding_base32_ebt_02_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EBT-03](encoding_base32_followup.md) | [`test_encoding_base32_ebt_03_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EHP-01](encoding_hex_percent_followup.md) | [`test_encoding_hex_percent_ehp_01_hex_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) | Earlier |
| [EHP-02](encoding_hex_percent_followup.md) | [`test_encoding_hex_into_exact_width`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EHP-03](encoding_hex_percent_followup.md) | [`test_encoding_hex_percent_ehp_03_hex_decode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) | Earlier |
| [EHP-04](encoding_hex_percent_followup.md) | [`test_encoding_hex_late_invalid`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EHP-05](encoding_hex_percent_followup.md) | [`test_encoding_hex_percent_ehp_05_percent_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) | Earlier |
| [EHP-06](encoding_hex_percent_followup.md) | [`test_encoding_hex_percent_ehp_06_percent_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) | Earlier |
| [EHP-07](encoding_hex_percent_followup.md) | [`test_encoding_hex_percent_ehp_07_percent_decode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) | Earlier |
| [EHP-08](encoding_hex_percent_followup.md) | [`test_encoding_percent_late_low`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EHP-09](encoding_hex_percent_followup.md) | [`test_encoding_percent_late_short`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EHP-10](encoding_hex_percent_followup.md) | [`test_encoding_percent_allocation_exact_limit`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EHP-11](encoding_hex_percent_followup.md) | [`test_encoding_percent_allocation_overflow`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M01a](encoding.md) | [`test_encoding_base64_encode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M01b](encoding.md) | [`test_encoding_base64url_encode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M02a](encoding.md) | [`test_encoding_base64_encode_size_overflow`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M02b](encoding.md) | [`test_encoding_base64url_encode_size_overflow`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M03a](encoding.md) | [`test_encoding_base64_encode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M03b](encoding.md) | [`test_encoding_base64url_encode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M04](encoding.md) | [`test_encoding_base64url_into_null_destination`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M05](encoding.md) | [`test_encoding_base64url_into_invalid_span`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M06](encoding.md) | [`test_encoding_base64url_into_overflow`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M07a](encoding.md) | [`test_encoding_base64_decode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M07b](encoding.md) | [`test_encoding_base64url_decode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M08a](encoding.md) | [`test_encoding_base64_decode_reject_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M08b](encoding.md) | [`test_encoding_base64url_decode_reject_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M09](encoding.md) | [`test_encoding_base64_invalid_ascii`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M10a](encoding.md) | [`test_encoding_base64_decode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M10b](encoding.md) | [`test_encoding_base64url_decode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M11](encoding.md) | [`test_encoding_url_decode_into_null_size`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M12](encoding.md) | [`test_encoding_url_decode_into_null_destination`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M13](encoding.md) | [`test_encoding_url_decode_into_excess_padding`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M14](encoding.md) | [`test_encoding_base32_en_m14_null_nonempty`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M15](encoding.md) | [`test_encoding_base32_en_m15_size_overflow`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M16](encoding.md) | [`test_encoding_base32_en_m16_encode_allocation_failure`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M17](encoding.md) | [`test_encoding_base32_en_m17_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M18](encoding.md) | [`test_encoding_base32_en_m18_decode_allocation_failure`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M19](encoding.md) | [`test_encoding_base32_en_m19_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M20](encoding.md) | [`test_encoding_base32_en_m20_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M21](encoding.md) | [`test_encoding_base32_en_m21_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M22](encoding.md) | [`test_encoding_base32_en_m22_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M23](encoding.md) | [`test_encoding_base32_en_m23_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M24](encoding.md) | [`test_encoding_base32_en_m24_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M25](encoding.md) | [`test_encoding_base32_en_m25_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [EN-M26](encoding.md) | [`test_encoding_hex_encode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M27](encoding.md) | [`test_encoding_hex_encode_size_overflow`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M28](encoding.md) | [`test_encoding_hex_encode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M29](encoding.md) | [`test_encoding_hex_into_invalid_span`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M30](encoding.md) | [`test_encoding_hex_into_null_destination`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M31](encoding.md) | [`test_encoding_hex_into_overflow`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [EN-M32](encoding.md) | [`test_encoding_hex_decode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M33](encoding.md) | [`test_encoding_hex_decode_reject_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M34](encoding.md) | [`test_encoding_hex_decode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M35](encoding.md) | [`test_encoding_percent_encode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M36](encoding.md) | [`test_encoding_percent_encode_size_overflow`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M37](encoding.md) | [`test_encoding_percent_encode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M38](encoding.md) | [`test_encoding_percent_decode_reject_null_span`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M39](encoding.md) | [`test_encoding_percent_decode_reject_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M40](encoding.md) | [`test_encoding_percent_decode_denied_retry`](../../Test/Test/test_encoding_allocation_retries.cpp) | Encoding |
| [EN-M41](encoding.md) | [`test_encoding_percent_malformed_high`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [EN-M42a](encoding.md) | [`test_encoding_cursor_null_input`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M42b](encoding.md) | [`test_encoding_cursor_null_index`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M42c](encoding.md) | [`test_encoding_cursor_null_output`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M43](encoding.md) | [`test_encoding_cursor_at_end`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M44a](encoding.md) | [`test_encoding_cursor_bad_lead`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M44b](encoding.md) | [`test_encoding_cursor_bad_continuation`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M45](encoding.md) | [`test_encoding_cursor_truncated`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EN-M46](encoding.md) | [`test_encoding_diagnostic_text_recovers`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [ER-M01](encoding_remaining.md) | [`test_encoding_base64_encode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M02](encoding_remaining.md) | [`test_encoding_base64url_encode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M03](encoding_remaining.md) | [`test_encoding_base32_er_m03_base32_encode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [ER-M04](encoding_remaining.md) | [`test_encoding_hex_encode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M05](encoding_remaining.md) | [`test_encoding_percent_encode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M06](encoding_remaining.md) | [`test_encoding_base64_decode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M07](encoding_remaining.md) | [`test_encoding_base64url_decode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M08](encoding_remaining.md) | [`test_encoding_base32_er_m08_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [ER-M09](encoding_remaining.md) | [`test_encoding_hex_decode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M10](encoding_remaining.md) | [`test_encoding_percent_decode_empty_null`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M11](encoding_remaining.md) | [`test_encoding_base64_decode_omitted_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M12](encoding_remaining.md) | [`test_encoding_base64url_decode_omitted_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M13](encoding_remaining.md) | [`test_encoding_base32_er_m13_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) | Earlier |
| [ER-M14](encoding_remaining.md) | [`test_encoding_hex_decode_omitted_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M15](encoding_remaining.md) | [`test_encoding_percent_decode_omitted_length`](../../Test/Test/test_encoding_codec_guards.cpp) | Encoding |
| [ER-M16](encoding_remaining.md) | [`test_encoding_base64url_into_empty_null`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [ER-M17](encoding_remaining.md) | [`test_encoding_url_decode_into_empty_null`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [ER-M18](encoding_remaining.md) | [`test_encoding_hex_into_empty_null`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [ER-M19](encoding_remaining.md) | [`test_encoding_url_decode_into_invalid_span`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [ER-M20](encoding_remaining.md) | [`test_encoding_url_decode_into_one_symbol`](../../Test/Test/test_encoding_caller_storage.cpp) | Encoding |
| [ER-M21](encoding_remaining.md) | [`test_encoding_diagnostic_thread_isolation`](../../Test/Test/test_encoding_cursor_and_diagnostics.cpp) | Encoding |
| [EUF-M01](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m01_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M02](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m02_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M03](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m03_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M04](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m04_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M05](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m05_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M06](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m06_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M07](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m07_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M08](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m08_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
| [EUF-M09](encoding_utf8_followup.md) | [`test_encoding_utf8_euf_m09_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) | Earlier |
