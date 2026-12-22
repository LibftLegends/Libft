# Third Libft test implementation batch

This batch adds 1,000 individual registrations in 43 files across 17 modules. Each design ID below maps to one test. These results update the original source inventories and are separate from the [first 104](lifecycle_implementation_batch_2026-12.md), the [previous 1,000](lifecycle_implementation_batch_1000.md) and the campus foundation tests.

## Windows verification

The focused MinGW C++17 runner passed **1,001/1,001** on Windows. The total includes 767 new abort checks, 233 other new tests and one existing Windows cleanup test. Windows denied symbolic-link creation (error 1314), so that part of the cleanup test was skipped. The test sources compiled individually with warnings treated as errors. The runner used current CMA, Errno internals, test runner and modified implementation files with cached Windows test archives for other dependencies. Run from `Libft/Test` so storage tests can read [the store fixture](../../Test/Fixtures/lifecycle_store.json).

Guard checks verify SIGABRT using the [shared fixture](../../Test/Test/test_lifecycle_guard_fixture.hpp). The fixture keeps setup and teardown outside signal capture. Exact diagnostic text, child-process isolation and proof of no side effects on the abort path remain open where the individual ledgers request those checks. These are focused results. A complete library run and other operating systems remain unverified.

A separate Windows run of existing tests passed 248/249. The schema migration registry growth test failed and the process exited with access violation 0xC0000005 after the summary. The same runner reproduced both symptoms with the committed implementation and the same cached dependencies. The isolated schema run passed 5/5. The cause remains unresolved.

## Changes covered

- Unordered-map iterator copy and rvalue initialization reject uninitialized sources and propagate destroyed sources. Mutable dereference rejects destroyed iterators.
- JSON document operations validate receiver state before storage or I/O. HTML rejects uninitialized self-transfers and enabling a mutex after destruction.
- Logger instance methods validate lifecycle before touching shared logging configuration or emitting messages. Context guard diagnostics reject uninitialized receivers.
- Storage entry mutex teardown checks receiver state before returning success for an absent mutex.
- Base32 allocation failures check the exact rejected allocation size and phase. Other regression cases cover codec boundaries, FFT aliasing, arithmetic saturation and cancellation.

## Registrations by module

| Module | Added |
|---|---:|
| Template | 144 |
| RNG | 86 |
| Compression | 6 |
| Threading | 137 |
| CSV | 42 |
| XML | 27 |
| YAML | 31 |
| HTML | 47 |
| JSon | 66 |
| Parser | 70 |
| BMP | 43 |
| Logger | 87 |
| Storage | 87 |
| Time | 14 |
| Math | 18 |
| Networking | 59 |
| Encoding | 36 |
| **Total** | **1,000** |

## [bmp](bmp.md) (43)

| Design ID | Registration |
|---|---|
| BMP-L14 | [`test_bmp_image_bmp_l14_duplicate_initialize`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L17 | [`test_bmp_image_bmp_l17_initialize_rgb`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L20 | [`test_bmp_image_bmp_l20_data`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L21 | [`test_bmp_image_bmp_l21_data`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L22 | [`test_bmp_image_bmp_l22_width`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L23 | [`test_bmp_image_bmp_l23_width`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L24 | [`test_bmp_image_bmp_l24_height`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L25 | [`test_bmp_image_bmp_l25_height`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L26 | [`test_bmp_image_bmp_l26_pixel_size`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L27 | [`test_bmp_image_bmp_l27_pixel_size`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L28 | [`test_bmp_image_bmp_l28_enable_thread_safety`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L29 | [`test_bmp_image_bmp_l29_enable_thread_safety`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L30 | [`test_bmp_image_bmp_l30_is_thread_safe`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L31 | [`test_bmp_image_bmp_l31_is_thread_safe`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L32 | [`test_bmp_image_bmp_l32_encoded_size`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L33 | [`test_bmp_image_bmp_l33_encoded_size`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L34 | [`test_bmp_image_bmp_l34_encode`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L35 | [`test_bmp_image_bmp_l35_encode`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L36 | [`test_bmp_image_bmp_l36_save`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L37 | [`test_bmp_image_bmp_l37_save`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L38 | [`test_bmp_image_bmp_l38_fill`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L39 | [`test_bmp_image_bmp_l39_fill`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L40 | [`test_bmp_image_bmp_l40_flip_horizontal`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L41 | [`test_bmp_image_bmp_l41_flip_horizontal`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L42 | [`test_bmp_image_bmp_l42_flip_vertical`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L43 | [`test_bmp_image_bmp_l43_flip_vertical`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L44 | [`test_bmp_image_bmp_l44_grayscale`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L45 | [`test_bmp_image_bmp_l45_grayscale`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L46 | [`test_bmp_image_bmp_l46_invert_colors`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L47 | [`test_bmp_image_bmp_l47_invert_colors`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L48 | [`test_bmp_image_bmp_l48_adjust_brightness`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L49 | [`test_bmp_image_bmp_l49_adjust_brightness`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L50 | [`test_bmp_image_bmp_l50_crop`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L51 | [`test_bmp_image_bmp_l51_crop`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L52 | [`test_bmp_image_bmp_l52_resize_nearest`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L53 | [`test_bmp_image_bmp_l53_resize_nearest`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L54 | [`test_bmp_image_bmp_l54_get_pixel`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L55 | [`test_bmp_image_bmp_l55_get_pixel`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L56 | [`test_bmp_image_bmp_l56_set_pixel`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L57 | [`test_bmp_image_bmp_l57_set_pixel`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L58 | [`test_bmp_image_bmp_l58_get_error`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L59 | [`test_bmp_image_bmp_l59_get_error_str`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |
| BMP-L60 | [`test_bmp_image_bmp_l60_move`](../../Test/Test/test_bmp_image_lifecycle_cases.cpp) |

## [compression_options_lifecycle](compression_options_lifecycle.md) (6)

| Design ID | Registration |
|---|---|
| CSO-G01-D | [`test_compression_stream_options_cso_g01_d_enable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |
| CSO-G01-U | [`test_compression_stream_options_cso_g01_u_enable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |
| CSO-G02-D | [`test_compression_stream_options_cso_g02_d_disable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |
| CSO-G02-U | [`test_compression_stream_options_cso_g02_u_disable_thread_safety`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |
| CSO-G03-D | [`test_compression_stream_options_cso_g03_d_is_thread_safe`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |
| CSO-G03-U | [`test_compression_stream_options_cso_g03_u_is_thread_safe`](../../Test/Test/test_compression_stream_options_lifecycle_cases.cpp) |

## [csv_document](csv_document.md) (42)

| Design ID | Registration |
|---|---|
| CSVG-001 | [`test_csv_document_csvg_001_row_count`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-002 | [`test_csv_document_csvg_002_row_count`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-003 | [`test_csv_document_csvg_003_column_count`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-004 | [`test_csv_document_csvg_004_column_count`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-005 | [`test_csv_document_csvg_005_has_header`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-006 | [`test_csv_document_csvg_006_has_header`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-007 | [`test_csv_document_csvg_007_delimiter`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-008 | [`test_csv_document_csvg_008_delimiter`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-009 | [`test_csv_document_csvg_009_get_row`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-010 | [`test_csv_document_csvg_010_get_row`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-011 | [`test_csv_document_csvg_011_get_field`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-012 | [`test_csv_document_csvg_012_get_field`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-013 | [`test_csv_document_csvg_013_get_field_by_name`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-014 | [`test_csv_document_csvg_014_get_field_by_name`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-015 | [`test_csv_document_csvg_015_get_header`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-016 | [`test_csv_document_csvg_016_get_header`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-017 | [`test_csv_document_csvg_017_get_int64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-018 | [`test_csv_document_csvg_018_get_int64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-019 | [`test_csv_document_csvg_019_get_int64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-020 | [`test_csv_document_csvg_020_get_int64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-021 | [`test_csv_document_csvg_021_get_double`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-022 | [`test_csv_document_csvg_022_get_double`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-023 | [`test_csv_document_csvg_023_get_double`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-024 | [`test_csv_document_csvg_024_get_double`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-025 | [`test_csv_document_csvg_025_get_uint64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-026 | [`test_csv_document_csvg_026_get_uint64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-027 | [`test_csv_document_csvg_027_get_uint64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-028 | [`test_csv_document_csvg_028_get_uint64`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-029 | [`test_csv_document_csvg_029_get_bool`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-030 | [`test_csv_document_csvg_030_get_bool`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-031 | [`test_csv_document_csvg_031_get_bool`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-032 | [`test_csv_document_csvg_032_get_bool`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-033 | [`test_csv_document_csvg_033_write_to_string`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-034 | [`test_csv_document_csvg_034_write_to_string`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-035 | [`test_csv_document_csvg_035_write_to_backend`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-036 | [`test_csv_document_csvg_036_write_to_backend`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-037 | [`test_csv_document_csvg_037_write_to_file`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-038 | [`test_csv_document_csvg_038_write_to_file`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-039 | [`test_csv_document_csvg_039_get_error`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVG-041 | [`test_csv_document_csvg_041_get_error_str`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVL-03 | [`test_csv_document_csvl_03_duplicate_initialize`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |
| CSVL-34 | [`test_csv_document_csvl_34_copy_source`](../../Test/Test/test_csv_document_lifecycle_cases.cpp) |

## [encoding_base32_followup](encoding_base32_followup.md) (18)

| Design ID | Registration |
|---|---|
| EBT-01 | [`test_encoding_base32_ebt_01_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EBT-02 | [`test_encoding_base32_ebt_02_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EBT-03 | [`test_encoding_base32_ebt_03_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M14 | [`test_encoding_base32_en_m14_null_nonempty`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M15 | [`test_encoding_base32_en_m15_size_overflow`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M16 | [`test_encoding_base32_en_m16_encode_allocation_failure`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M17 | [`test_encoding_base32_en_m17_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M18 | [`test_encoding_base32_en_m18_decode_allocation_failure`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M19 | [`test_encoding_base32_en_m19_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M20 | [`test_encoding_base32_en_m20_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M21 | [`test_encoding_base32_en_m21_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M22 | [`test_encoding_base32_en_m22_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M23 | [`test_encoding_base32_en_m23_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M24 | [`test_encoding_base32_en_m24_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| EN-M25 | [`test_encoding_base32_en_m25_decode_rejection`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| ER-M03 | [`test_encoding_base32_er_m03_base32_encode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| ER-M08 | [`test_encoding_base32_er_m08_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |
| ER-M13 | [`test_encoding_base32_er_m13_base32_decode`](../../Test/Test/test_encoding_base32_boundaries.cpp) |

## [encoding_base64_followup](encoding_base64_followup.md) (4)

| Design ID | Registration |
|---|---|
| EBF-M01 | [`test_encoding_base64_ebf_m01_base64_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) |
| EBF-M02 | [`test_encoding_base64_ebf_m02_base64_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) |
| EBF-M03 | [`test_encoding_base64_ebf_m03_base64url_decode`](../../Test/Test/test_encoding_base64_boundaries.cpp) |
| EBF-M06 | [`test_encoding_base64_ebf_m06_base64url_encode`](../../Test/Test/test_encoding_base64_boundaries.cpp) |

## [encoding_hex_percent_followup](encoding_hex_percent_followup.md) (5)

| Design ID | Registration |
|---|---|
| EHP-01 | [`test_encoding_hex_percent_ehp_01_hex_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) |
| EHP-03 | [`test_encoding_hex_percent_ehp_03_hex_decode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) |
| EHP-05 | [`test_encoding_hex_percent_ehp_05_percent_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) |
| EHP-06 | [`test_encoding_hex_percent_ehp_06_percent_encode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) |
| EHP-07 | [`test_encoding_hex_percent_ehp_07_percent_decode`](../../Test/Test/test_encoding_hex_percent_boundaries.cpp) |

## [encoding_utf8_followup](encoding_utf8_followup.md) (9)

| Design ID | Registration |
|---|---|
| EUF-M01 | [`test_encoding_utf8_euf_m01_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M02 | [`test_encoding_utf8_euf_m02_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M03 | [`test_encoding_utf8_euf_m03_validate`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M04 | [`test_encoding_utf8_euf_m04_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M05 | [`test_encoding_utf8_euf_m05_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M06 | [`test_encoding_utf8_euf_m06_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M07 | [`test_encoding_utf8_euf_m07_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M08 | [`test_encoding_utf8_euf_m08_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |
| EUF-M09 | [`test_encoding_utf8_euf_m09_next_codepoint`](../../Test/Test/test_encoding_utf8_boundaries.cpp) |

## [html_lifecycle_followup](html_lifecycle_followup.md) (47)

| Design ID | Registration |
|---|---|
| HL-01 | [`test_html_document_hl_01_create_node`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-02 | [`test_html_document_hl_02_create_node`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-03 | [`test_html_document_hl_03_create_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-04 | [`test_html_document_hl_04_create_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-05 | [`test_html_document_hl_05_add_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-06 | [`test_html_document_hl_06_add_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-07 | [`test_html_document_hl_07_remove_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-08 | [`test_html_document_hl_08_remove_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-09 | [`test_html_document_hl_09_add_child`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-10 | [`test_html_document_hl_10_add_child`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-11 | [`test_html_document_hl_11_append_node`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-12 | [`test_html_document_hl_12_append_node`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-13 | [`test_html_document_hl_13_write_to_file`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-14 | [`test_html_document_hl_14_write_to_file`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-15 | [`test_html_document_hl_15_write_to_string`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-16 | [`test_html_document_hl_16_write_to_string`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-17 | [`test_html_document_hl_17_remove_nodes_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-18 | [`test_html_document_hl_18_remove_nodes_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-19 | [`test_html_document_hl_19_remove_nodes_by_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-20 | [`test_html_document_hl_20_remove_nodes_by_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-21 | [`test_html_document_hl_21_remove_nodes_by_text`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-22 | [`test_html_document_hl_22_remove_nodes_by_text`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-23 | [`test_html_document_hl_23_find_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-24 | [`test_html_document_hl_24_find_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-25 | [`test_html_document_hl_25_find_by_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-26 | [`test_html_document_hl_26_find_by_attr`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-27 | [`test_html_document_hl_27_find_by_text`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-28 | [`test_html_document_hl_28_find_by_text`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-29 | [`test_html_document_hl_29_find_by_selector`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-30 | [`test_html_document_hl_30_find_by_selector`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-31 | [`test_html_document_hl_31_count_nodes_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-32 | [`test_html_document_hl_32_count_nodes_by_tag`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-33 | [`test_html_document_hl_33_clear`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-34 | [`test_html_document_hl_34_clear`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-36 | [`test_html_document_hl_36_duplicate_initialize`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-37 | [`test_html_document_hl_37_uninitialised_source`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-41 | [`test_html_document_hl_41_uninitialised_self`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-42 | [`test_html_document_hl_42_uninitialised_source`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-46 | [`test_html_document_hl_46_uninitialised_self`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-47 | [`test_html_document_hl_47_uninitialised_source`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-52 | [`test_html_document_hl_52_uninitialised_self`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-59 | [`test_html_document_hl_59_enable_thread_safety`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-60 | [`test_html_document_hl_60_enable_thread_safety`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-67 | [`test_html_document_hl_67_safety_query`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HL-68 | [`test_html_document_hl_68_safety_query`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HTML-02 | [`test_html_document_html_02_get_error`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |
| HTML-03 | [`test_html_document_html_03_get_error_str`](../../Test/Test/test_html_document_lifecycle_cases.cpp) |

## [json_document](json_document.md) (66)

| Design ID | Registration |
|---|---|
| JDL-10 | [`test_json_document_jdl_10_uninitialised_source`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-24 | [`test_json_document_jdl_24_get_error`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-25 | [`test_json_document_jdl_25_get_error_str`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-28 | [`test_json_document_jdl_28_enable_thread_safety`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-29 | [`test_json_document_jdl_29_disable_thread_safety`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-30 | [`test_json_document_jdl_30_enable_thread_safety`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-31 | [`test_json_document_jdl_31_disable_thread_safety`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-36 | [`test_json_document_jdl_36_create_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-37 | [`test_json_document_jdl_37_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-38 | [`test_json_document_jdl_38_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-39 | [`test_json_document_jdl_39_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-40 | [`test_json_document_jdl_40_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-41 | [`test_json_document_jdl_41_add_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-42 | [`test_json_document_jdl_42_append_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-43 | [`test_json_document_jdl_43_write_to_file`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-44 | [`test_json_document_jdl_44_write_to_backend`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-45 | [`test_json_document_jdl_45_write_to_string`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-46 | [`test_json_document_jdl_46_read_from_file`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-47 | [`test_json_document_jdl_47_read_from_file_streaming`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-48 | [`test_json_document_jdl_48_read_from_backend`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-49 | [`test_json_document_jdl_49_read_from_string`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-50 | [`test_json_document_jdl_50_find_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-51 | [`test_json_document_jdl_51_find_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-52 | [`test_json_document_jdl_52_find_item_by_pointer`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-53 | [`test_json_document_jdl_53_get_value_by_pointer`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-54 | [`test_json_document_jdl_54_remove_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-55 | [`test_json_document_jdl_55_remove_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-56a | [`test_json_document_jdl_56a_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-56b | [`test_json_document_jdl_56b_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-56c | [`test_json_document_jdl_56c_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-56d | [`test_json_document_jdl_56d_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-57 | [`test_json_document_jdl_57_clear`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-58 | [`test_json_document_jdl_58_get_groups`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-59 | [`test_json_document_jdl_59_set_manual_error`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-60 | [`test_json_document_jdl_60_create_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-61 | [`test_json_document_jdl_61_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-62 | [`test_json_document_jdl_62_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-63 | [`test_json_document_jdl_63_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-64 | [`test_json_document_jdl_64_create_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-65 | [`test_json_document_jdl_65_add_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-66 | [`test_json_document_jdl_66_append_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-67 | [`test_json_document_jdl_67_write_to_file`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-68 | [`test_json_document_jdl_68_write_to_backend`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-69 | [`test_json_document_jdl_69_write_to_string`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-70 | [`test_json_document_jdl_70_read_from_file`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-71 | [`test_json_document_jdl_71_read_from_file_streaming`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-72 | [`test_json_document_jdl_72_read_from_backend`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-73 | [`test_json_document_jdl_73_read_from_string`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-74 | [`test_json_document_jdl_74_find_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-75 | [`test_json_document_jdl_75_find_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-76 | [`test_json_document_jdl_76_find_item_by_pointer`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-77 | [`test_json_document_jdl_77_get_value_by_pointer`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-78 | [`test_json_document_jdl_78_remove_group`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-79 | [`test_json_document_jdl_79_remove_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-80a | [`test_json_document_jdl_80a_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-80b | [`test_json_document_jdl_80b_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-80c | [`test_json_document_jdl_80c_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-80d | [`test_json_document_jdl_80d_update_item`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-81 | [`test_json_document_jdl_81_clear`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-82 | [`test_json_document_jdl_82_get_groups`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-83 | [`test_json_document_jdl_83_set_manual_error`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-84 | [`test_json_document_jdl_84_duplicate_initialize`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-85 | [`test_json_document_jdl_85_safety_query`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-86 | [`test_json_document_jdl_86_safety_query`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-89 | [`test_json_document_jdl_89_uninitialised_source`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |
| JDL-91 | [`test_json_document_jdl_91_uninitialised_source`](../../Test/Test/test_json_document_lifecycle_cases.cpp) |

## [logger_receiver_lifecycle_followup](logger_receiver_lifecycle_followup.md) (87)

| Design ID | Registration |
|---|---|
| LOG-G-01D | [`test_logger_receiver_log_g_01d_set_global`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-01U | [`test_logger_receiver_log_g_01u_set_global`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-02D | [`test_logger_receiver_log_g_02d_set_level`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-02U | [`test_logger_receiver_log_g_02u_set_level`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-03D | [`test_logger_receiver_log_g_03d_set_file`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-03U | [`test_logger_receiver_log_g_03u_set_file`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-04D | [`test_logger_receiver_log_g_04d_set_rotation`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-04U | [`test_logger_receiver_log_g_04u_set_rotation`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-05D | [`test_logger_receiver_log_g_05d_get_rotation`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-05U | [`test_logger_receiver_log_g_05u_get_rotation`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-06D | [`test_logger_receiver_log_g_06d_add_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-06U | [`test_logger_receiver_log_g_06u_add_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-07D | [`test_logger_receiver_log_g_07d_remove_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-07U | [`test_logger_receiver_log_g_07u_remove_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-08D | [`test_logger_receiver_log_g_08d_set_alloc_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-08U | [`test_logger_receiver_log_g_08u_set_alloc_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-09D | [`test_logger_receiver_log_g_09d_get_alloc_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-09U | [`test_logger_receiver_log_g_09u_get_alloc_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-10D | [`test_logger_receiver_log_g_10d_set_api_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-10U | [`test_logger_receiver_log_g_10u_set_api_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-11D | [`test_logger_receiver_log_g_11d_get_api_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-11U | [`test_logger_receiver_log_g_11u_get_api_logging`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-12D | [`test_logger_receiver_log_g_12d_set_color`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-12U | [`test_logger_receiver_log_g_12u_set_color`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-13D | [`test_logger_receiver_log_g_13d_get_color`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-13U | [`test_logger_receiver_log_g_13u_get_color`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-14D | [`test_logger_receiver_log_g_14d_close`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-14U | [`test_logger_receiver_log_g_14u_close`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-15D | [`test_logger_receiver_log_g_15d_set_syslog`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-15U | [`test_logger_receiver_log_g_15u_set_syslog`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-16D | [`test_logger_receiver_log_g_16d_set_remote_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-16U | [`test_logger_receiver_log_g_16u_set_remote_sink`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-17D | [`test_logger_receiver_log_g_17d_enable_thread_safety`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-17U | [`test_logger_receiver_log_g_17u_enable_thread_safety`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-18D | [`test_logger_receiver_log_g_18d_set_async_queue_limit`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-18U | [`test_logger_receiver_log_g_18u_set_async_queue_limit`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-19D | [`test_logger_receiver_log_g_19d_get_async_queue_limit`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-19U | [`test_logger_receiver_log_g_19u_get_async_queue_limit`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-20D | [`test_logger_receiver_log_g_20d_get_async_metrics`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-20U | [`test_logger_receiver_log_g_20u_get_async_metrics`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-21D | [`test_logger_receiver_log_g_21d_reset_async_metrics`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-21U | [`test_logger_receiver_log_g_21u_reset_async_metrics`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-22D | [`test_logger_receiver_log_g_22d_enable_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-22U | [`test_logger_receiver_log_g_22u_enable_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-23D | [`test_logger_receiver_log_g_23d_set_remote_health_interval`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-23U | [`test_logger_receiver_log_g_23u_set_remote_health_interval`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-24D | [`test_logger_receiver_log_g_24d_probe_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-24U | [`test_logger_receiver_log_g_24u_probe_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-25D | [`test_logger_receiver_log_g_25d_get_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-25U | [`test_logger_receiver_log_g_25u_get_remote_health`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-26D | [`test_logger_receiver_log_g_26d_push_context`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-26U | [`test_logger_receiver_log_g_26u_push_context`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-27D | [`test_logger_receiver_log_g_27d_pop_context`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-27U | [`test_logger_receiver_log_g_27u_pop_context`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-28D | [`test_logger_receiver_log_g_28d_make_context_guard`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-28U | [`test_logger_receiver_log_g_28u_make_context_guard`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-29D | [`test_logger_receiver_log_g_29d_debug`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-29U | [`test_logger_receiver_log_g_29u_debug`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-30D | [`test_logger_receiver_log_g_30d_info`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-30U | [`test_logger_receiver_log_g_30u_info`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-31D | [`test_logger_receiver_log_g_31d_warn`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-31U | [`test_logger_receiver_log_g_31u_warn`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-32D | [`test_logger_receiver_log_g_32d_error`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-32U | [`test_logger_receiver_log_g_32u_error`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-33D | [`test_logger_receiver_log_g_33d_structured`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-33U | [`test_logger_receiver_log_g_33u_structured`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-34D | [`test_logger_receiver_log_g_34d_structured_debug`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-34U | [`test_logger_receiver_log_g_34u_structured_debug`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-35D | [`test_logger_receiver_log_g_35d_structured_info`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-35U | [`test_logger_receiver_log_g_35u_structured_info`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-36D | [`test_logger_receiver_log_g_36d_structured_warn`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-36U | [`test_logger_receiver_log_g_36u_structured_warn`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-37D | [`test_logger_receiver_log_g_37d_structured_error`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-G-37U | [`test_logger_receiver_log_g_37u_structured_error`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-LT-01 | [`test_logger_receiver_log_lt_01_duplicate_initialize`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-LT-03 | [`test_logger_receiver_log_lt_03_uninitialised_self`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-LT-04 | [`test_logger_receiver_log_lt_04_uninitialised_self`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-LT-05 | [`test_logger_receiver_log_lt_05_uninitialised_self`](../../Test/Test/test_logger_receiver_lifecycle_cases.cpp) |
| LOG-LT-10 | [`test_logger_context_guard_log_lt_10_initialize`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-11 | [`test_logger_context_guard_log_lt_11_initialize`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-12 | [`test_logger_context_guard_log_lt_12_initialize`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-13 | [`test_logger_context_guard_log_lt_13_move`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-14 | [`test_logger_context_guard_log_lt_14_get_error`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-15 | [`test_logger_context_guard_log_lt_15_get_error_str`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-16 | [`test_logger_context_guard_log_lt_16_destroyed_diagnostic`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-17 | [`test_logger_context_guard_log_lt_17_destroyed_diagnostic`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |
| LOG-LT-18 | [`test_logger_context_guard_log_lt_18_repeated_destroy`](../../Test/Test/test_logger_context_guard_lifecycle_cases.cpp) |

## [math_fft_storage_followup](math_fft_storage_followup.md) (16)

| Design ID | Registration |
|---|---|
| MFST-01 | [`test_math_fft_aliasing_mfst_01_math_fft_r_i_r_i_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-02 | [`test_math_fft_aliasing_mfst_02_math_ifft_r_i_i_r_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-03 | [`test_math_fft_aliasing_mfst_03_math_fft_r_i_r_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-04 | [`test_math_fft_aliasing_mfst_04_math_fft_r_i_o_i_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-05 | [`test_math_fft_aliasing_mfst_05_math_fft_r_i_i_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-06 | [`test_math_fft_aliasing_mfst_06_math_fft_r_i_o_r_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-07 | [`test_math_fft_aliasing_mfst_07_math_ifft_r_i_r_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-08 | [`test_math_fft_aliasing_mfst_08_math_ifft_r_i_o_i_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-09 | [`test_math_fft_aliasing_mfst_09_math_ifft_r_i_i_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-10 | [`test_math_fft_aliasing_mfst_10_math_ifft_r_i_o_r_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-11 | [`test_math_fft_aliasing_mfst_11_math_fft_r_r_o_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-12 | [`test_math_fft_aliasing_mfst_12_math_ifft_r_r_o_p_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-13 | [`test_math_fft_aliasing_mfst_13_math_ifft_r_i_o_o_`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-14 | [`test_math_fft_aliasing_mfst_14_convolution`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-15 | [`test_math_fft_aliasing_mfst_15_convolution`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |
| MFST-16 | [`test_math_fft_aliasing_mfst_16_convolution`](../../Test/Test/test_math_fft_aliasing_boundaries.cpp) |

## [math_scalar_public_followup](math_scalar_public_followup.md) (2)

| Design ID | Registration |
|---|---|
| MATH-STAT-FU-01 | [`test_math_statistics_math_stat_fu_01_median`](../../Test/Test/test_math_statistics_boundaries.cpp) |
| MATH-STAT-FU-02 | [`test_math_statistics_math_stat_fu_02_mode`](../../Test/Test/test_math_statistics_boundaries.cpp) |

## [networking_socket_state_followup](networking_socket_state_followup.md) (59)

| Design ID | Registration |
|---|---|
| NET-FD-02-D | [`test_networking_socket_handle_net_fd_02_d_close`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-FD-02-U | [`test_networking_socket_handle_net_fd_02_u_close`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-FD-03-D | [`test_networking_socket_handle_net_fd_03_d_is_valid`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-FD-03-U | [`test_networking_socket_handle_net_fd_03_u_is_valid`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-FD-04-D | [`test_networking_socket_handle_net_fd_04_d_get`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-FD-04-U | [`test_networking_socket_handle_net_fd_04_u_get`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-SRC-11 | [`test_networking_socket_config_net_src_11_uninitialised_source`](../../Test/Test/test_networking_socket_config_lifecycle_cases.cpp) |
| NET-SRC-12 | [`test_networking_socket_config_net_src_12_uninitialised_source`](../../Test/Test/test_networking_socket_config_lifecycle_cases.cpp) |
| NET-SRC-13 | [`test_networking_socket_config_net_src_13_propagate_destroyed`](../../Test/Test/test_networking_socket_config_lifecycle_cases.cpp) |
| NET-SRC-14 | [`test_networking_socket_config_net_src_14_uninitialised_source`](../../Test/Test/test_networking_socket_config_lifecycle_cases.cpp) |
| NET-SRC-15 | [`test_networking_socket_config_net_src_15_propagate_destroyed`](../../Test/Test/test_networking_socket_config_lifecycle_cases.cpp) |
| NET-SRC-21 | [`test_networking_socket_net_src_21_uninitialised_source`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-SRC-22 | [`test_networking_socket_net_src_22_uninitialised_source`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-SRC-23 | [`test_networking_socket_net_src_23_propagate_destroyed`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-SRC-24 | [`test_networking_socket_net_src_24_uninitialised_source`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-SRC-25 | [`test_networking_socket_net_src_25_propagate_destroyed`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-SRC-31 | [`test_networking_udp_socket_net_src_31_uninitialised_source`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-SRC-32 | [`test_networking_udp_socket_net_src_32_uninitialised_source`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-SRC-33 | [`test_networking_udp_socket_net_src_33_propagate_destroyed`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-SRC-34 | [`test_networking_udp_socket_net_src_34_uninitialised_source`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-SRC-35 | [`test_networking_udp_socket_net_src_35_propagate_destroyed`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-SRC-41 | [`test_networking_socket_handle_net_src_41_uninitialised_source`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-SRC-42 | [`test_networking_socket_handle_net_src_42_uninitialised_source`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-SRC-43 | [`test_networking_socket_handle_net_src_43_propagate_destroyed`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-SRC-44 | [`test_networking_socket_handle_net_src_44_uninitialised_source`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-SRC-45 | [`test_networking_socket_handle_net_src_45_propagate_destroyed`](../../Test/Test/test_networking_socket_handle_lifecycle_cases.cpp) |
| NET-TCP-01-D | [`test_networking_socket_net_tcp_01_d_send_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-01-U | [`test_networking_socket_net_tcp_01_u_send_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-03-D | [`test_networking_socket_net_tcp_03_d_send_all`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-03-U | [`test_networking_socket_net_tcp_03_u_send_all`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-04-D | [`test_networking_socket_net_tcp_04_d_receive_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-04-U | [`test_networking_socket_net_tcp_04_u_receive_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-05-D | [`test_networking_socket_net_tcp_05_d_close_socket`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-05-U | [`test_networking_socket_net_tcp_05_u_close_socket`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-06-D | [`test_networking_socket_net_tcp_06_d_broadcast_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-06-U | [`test_networking_socket_net_tcp_06_u_broadcast_data`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-09-D | [`test_networking_socket_net_tcp_09_d_disconnect_all_clients`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-09-U | [`test_networking_socket_net_tcp_09_u_disconnect_all_clients`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-10-D | [`test_networking_socket_net_tcp_10_d_get_client_count`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-10-U | [`test_networking_socket_net_tcp_10_u_get_client_count`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-12-D | [`test_networking_socket_net_tcp_12_d_get_file_descriptor`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-12-U | [`test_networking_socket_net_tcp_12_u_get_file_descriptor`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-13-D | [`test_networking_socket_net_tcp_13_d_get_address`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-13-U | [`test_networking_socket_net_tcp_13_u_get_address`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-14-D | [`test_networking_socket_net_tcp_14_d_join_multicast_group`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-14-U | [`test_networking_socket_net_tcp_14_u_join_multicast_group`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-TCP-16-D | [`test_networking_socket_net_tcp_16_d_disable_after_destroy`](../../Test/Test/test_networking_socket_lifecycle_cases.cpp) |
| NET-UDP-01-D | [`test_networking_udp_socket_net_udp_01_d_initialize`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-01-U | [`test_networking_udp_socket_net_udp_01_u_initialize`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-02-D | [`test_networking_udp_socket_net_udp_02_d_send_to`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-02-U | [`test_networking_udp_socket_net_udp_02_u_send_to`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-03-D | [`test_networking_udp_socket_net_udp_03_d_receive_from`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-03-U | [`test_networking_udp_socket_net_udp_03_u_receive_from`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-04-D | [`test_networking_udp_socket_net_udp_04_d_close_socket`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-04-U | [`test_networking_udp_socket_net_udp_04_u_close_socket`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-05-D | [`test_networking_udp_socket_net_udp_05_d_get_fd`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-05-U | [`test_networking_udp_socket_net_udp_05_u_get_fd`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-06-D | [`test_networking_udp_socket_net_udp_06_d_get_address`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |
| NET-UDP-06-U | [`test_networking_udp_socket_net_udp_06_u_get_address`](../../Test/Test/test_networking_udp_socket_lifecycle_cases.cpp) |

## [parser_dom_guard_broader_followup](parser_dom_guard_broader_followup.md) (70)

| Design ID | Registration |
|---|---|
| PDD-G01D | [`test_parser_dom_document_pdd_g01d_enable_thread_safety`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G01U | [`test_parser_dom_document_pdd_g01u_enable_thread_safety`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G02D | [`test_parser_dom_document_pdd_g02d_lock`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G02U | [`test_parser_dom_document_pdd_g02u_lock`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G03D | [`test_parser_dom_document_pdd_g03d_unlock`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G03U | [`test_parser_dom_document_pdd_g03u_unlock`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G04D | [`test_parser_dom_document_pdd_g04d_replace_root`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G04U | [`test_parser_dom_document_pdd_g04u_replace_root`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G05D | [`test_parser_dom_document_pdd_g05d_set_root`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G05U | [`test_parser_dom_document_pdd_g05u_set_root`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G06D | [`test_parser_dom_document_pdd_g06d_clear`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-G06U | [`test_parser_dom_document_pdd_g06u_clear`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L01I | [`test_parser_dom_document_pdd_l01i_duplicate_initialize`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L02D | [`test_parser_dom_document_pdd_l02d_destroy`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L02U | [`test_parser_dom_document_pdd_l02u_destroy`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L03D | [`test_parser_dom_document_pdd_l03d_disable`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L03U | [`test_parser_dom_document_pdd_l03u_disable`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L04D | [`test_parser_dom_document_pdd_l04d_query`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L04U | [`test_parser_dom_document_pdd_l04u_query`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L05I | [`test_parser_dom_document_pdd_l05i_enable_twice`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDD-L06I | [`test_parser_dom_document_pdd_l06i_disable_twice`](../../Test/Test/test_parser_dom_document_lifecycle_cases.cpp) |
| PDN-G01D | [`test_parser_dom_node_pdn_g01d_enable_thread_safety`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G01U | [`test_parser_dom_node_pdn_g01u_enable_thread_safety`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G02D | [`test_parser_dom_node_pdn_g02d_lock`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G02U | [`test_parser_dom_node_pdn_g02u_lock`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G03D | [`test_parser_dom_node_pdn_g03d_unlock`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G03U | [`test_parser_dom_node_pdn_g03u_unlock`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G04D | [`test_parser_dom_node_pdn_g04d_set_type`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G04U | [`test_parser_dom_node_pdn_g04u_set_type`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G05D | [`test_parser_dom_node_pdn_g05d_set_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G05U | [`test_parser_dom_node_pdn_g05u_set_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G06D | [`test_parser_dom_node_pdn_g06d_set_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G06U | [`test_parser_dom_node_pdn_g06u_set_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G07D | [`test_parser_dom_node_pdn_g07d_get_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G07U | [`test_parser_dom_node_pdn_g07u_get_name`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G08D | [`test_parser_dom_node_pdn_g08d_set_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G08U | [`test_parser_dom_node_pdn_g08u_set_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G09D | [`test_parser_dom_node_pdn_g09d_set_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G09U | [`test_parser_dom_node_pdn_g09u_set_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G10D | [`test_parser_dom_node_pdn_g10d_get_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G10U | [`test_parser_dom_node_pdn_g10u_get_value`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G11D | [`test_parser_dom_node_pdn_g11d_add_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G11U | [`test_parser_dom_node_pdn_g11u_add_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G12D | [`test_parser_dom_node_pdn_g12d_get_children`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G12U | [`test_parser_dom_node_pdn_g12u_get_children`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G13D | [`test_parser_dom_node_pdn_g13d_add_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G13U | [`test_parser_dom_node_pdn_g13u_add_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G14D | [`test_parser_dom_node_pdn_g14d_add_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G14U | [`test_parser_dom_node_pdn_g14u_add_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G15D | [`test_parser_dom_node_pdn_g15d_has_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G15U | [`test_parser_dom_node_pdn_g15u_has_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G16D | [`test_parser_dom_node_pdn_g16d_get_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G16U | [`test_parser_dom_node_pdn_g16u_get_attribute`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G17D | [`test_parser_dom_node_pdn_g17d_get_attribute_keys`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G17U | [`test_parser_dom_node_pdn_g17u_get_attribute_keys`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G18D | [`test_parser_dom_node_pdn_g18d_get_attribute_values`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G18U | [`test_parser_dom_node_pdn_g18u_get_attribute_values`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G19D | [`test_parser_dom_node_pdn_g19d_find_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G19U | [`test_parser_dom_node_pdn_g19u_find_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G20D | [`test_parser_dom_node_pdn_g20d_find_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-G20U | [`test_parser_dom_node_pdn_g20u_find_child`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L01I | [`test_parser_dom_node_pdn_l01i_duplicate_initialize`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L02D | [`test_parser_dom_node_pdn_l02d_destroy`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L02U | [`test_parser_dom_node_pdn_l02u_destroy`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L03D | [`test_parser_dom_node_pdn_l03d_disable`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L03U | [`test_parser_dom_node_pdn_l03u_disable`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L04D | [`test_parser_dom_node_pdn_l04d_query`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L04U | [`test_parser_dom_node_pdn_l04u_query`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L05I | [`test_parser_dom_node_pdn_l05i_enable_twice`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |
| PDN-L06I | [`test_parser_dom_node_pdn_l06i_disable_twice`](../../Test/Test/test_parser_dom_node_lifecycle_cases.cpp) |

## [rng_deck_loot_lifecycle](rng_deck_loot_lifecycle.md) (47)

| Design ID | Registration |
|---|---|
| RLO-DKG01-D | [`test_rng_deck_rlo_dkg01_d_pop_random_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG01-U | [`test_rng_deck_rlo_dkg01_u_pop_random_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG02-D | [`test_rng_deck_rlo_dkg02_d_get_random_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG02-U | [`test_rng_deck_rlo_dkg02_u_get_random_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG03-D | [`test_rng_deck_rlo_dkg03_d_draw_top_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG03-U | [`test_rng_deck_rlo_dkg03_u_draw_top_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG04-D | [`test_rng_deck_rlo_dkg04_d_peek_top_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG04-U | [`test_rng_deck_rlo_dkg04_u_peek_top_element`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG05-D | [`test_rng_deck_rlo_dkg05_d_shuffle`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG05-U | [`test_rng_deck_rlo_dkg05_u_shuffle`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG06-D | [`test_rng_deck_rlo_dkg06_d_enable_thread_safety`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKG06-U | [`test_rng_deck_rlo_dkg06_u_enable_thread_safety`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKL04 | [`test_rng_deck_rlo_dkl04_duplicate_initialize`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKL17 | [`test_rng_deck_rlo_dkl17_uninitialised_self`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKL18 | [`test_rng_deck_rlo_dkl18_uninitialised_self`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSC-D | [`test_rng_deck_rlo_dksc_d_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSC-I | [`test_rng_deck_rlo_dksc_i_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSC-U | [`test_rng_deck_rlo_dksc_u_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSM-D | [`test_rng_deck_rlo_dksm_d_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSM-I | [`test_rng_deck_rlo_dksm_i_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-DKSM-U | [`test_rng_deck_rlo_dksm_u_uninitialised_source`](../../Test/Test/test_rng_deck_lifecycle_cases.cpp) |
| RLO-LEL05 | [`test_rng_loot_entry_rlo_lel05_duplicate_initialize`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LEL23 | [`test_rng_loot_entry_rlo_lel23_uninitialised_self`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LEL24 | [`test_rng_loot_entry_rlo_lel24_uninitialised_self`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESC-D | [`test_rng_loot_entry_rlo_lesc_d_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESC-I | [`test_rng_loot_entry_rlo_lesc_i_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESC-U | [`test_rng_loot_entry_rlo_lesc_u_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESM-D | [`test_rng_loot_entry_rlo_lesm_d_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESM-I | [`test_rng_loot_entry_rlo_lesm_i_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LESM-U | [`test_rng_loot_entry_rlo_lesm_u_uninitialised_source`](../../Test/Test/test_rng_loot_entry_lifecycle_cases.cpp) |
| RLO-LTG01-D | [`test_rng_loot_table_rlo_ltg01_d_add_element`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG01-U | [`test_rng_loot_table_rlo_ltg01_u_add_element`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG02-D | [`test_rng_loot_table_rlo_ltg02_d_get_random_loot`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG02-U | [`test_rng_loot_table_rlo_ltg02_u_get_random_loot`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG03-D | [`test_rng_loot_table_rlo_ltg03_d_pop_random_loot`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG03-U | [`test_rng_loot_table_rlo_ltg03_u_pop_random_loot`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG04-D | [`test_rng_loot_table_rlo_ltg04_d_size`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTG04-U | [`test_rng_loot_table_rlo_ltg04_u_size`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTL04 | [`test_rng_loot_table_rlo_ltl04_duplicate_initialize`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTL20 | [`test_rng_loot_table_rlo_ltl20_uninitialised_self`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTL21 | [`test_rng_loot_table_rlo_ltl21_uninitialised_self`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSC-D | [`test_rng_loot_table_rlo_ltsc_d_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSC-I | [`test_rng_loot_table_rlo_ltsc_i_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSC-U | [`test_rng_loot_table_rlo_ltsc_u_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSM-D | [`test_rng_loot_table_rlo_ltsm_d_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSM-I | [`test_rng_loot_table_rlo_ltsm_i_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |
| RLO-LTSM-U | [`test_rng_loot_table_rlo_ltsm_u_uninitialised_source`](../../Test/Test/test_rng_loot_table_lifecycle_cases.cpp) |

## [rng_stream_lifecycle](rng_stream_lifecycle.md) (39)

| Design ID | Registration |
|---|---|
| RGS-G01-D | [`test_rng_stream_rgs_g01_d_enable_thread_safety`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G01-U | [`test_rng_stream_rgs_g01_u_enable_thread_safety`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G02-D | [`test_rng_stream_rgs_g02_d_disable_thread_safety`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G02-U | [`test_rng_stream_rgs_g02_u_disable_thread_safety`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G03-D | [`test_rng_stream_rgs_g03_d_reseed`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G03-U | [`test_rng_stream_rgs_g03_u_reseed`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G04-D | [`test_rng_stream_rgs_g04_d_reseed_from_string`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G04-U | [`test_rng_stream_rgs_g04_u_reseed_from_string`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G05-D | [`test_rng_stream_rgs_g05_d_random_int`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G05-U | [`test_rng_stream_rgs_g05_u_random_int`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G06-D | [`test_rng_stream_rgs_g06_d_dice_roll`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G06-U | [`test_rng_stream_rgs_g06_u_dice_roll`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G07-D | [`test_rng_stream_rgs_g07_d_random_float`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G07-U | [`test_rng_stream_rgs_g07_u_random_float`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G08-D | [`test_rng_stream_rgs_g08_d_random_normal`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G08-U | [`test_rng_stream_rgs_g08_u_random_normal`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G09-D | [`test_rng_stream_rgs_g09_d_random_exponential`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G09-U | [`test_rng_stream_rgs_g09_u_random_exponential`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G10-D | [`test_rng_stream_rgs_g10_d_random_poisson`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G10-U | [`test_rng_stream_rgs_g10_u_random_poisson`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G11-D | [`test_rng_stream_rgs_g11_d_random_binomial`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G11-U | [`test_rng_stream_rgs_g11_u_random_binomial`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G12-D | [`test_rng_stream_rgs_g12_d_random_geometric`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G12-U | [`test_rng_stream_rgs_g12_u_random_geometric`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G13-D | [`test_rng_stream_rgs_g13_d_random_gamma`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G13-U | [`test_rng_stream_rgs_g13_u_random_gamma`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G14-D | [`test_rng_stream_rgs_g14_d_random_beta`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G14-U | [`test_rng_stream_rgs_g14_u_random_beta`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G15-D | [`test_rng_stream_rgs_g15_d_random_chi_squared`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-G15-U | [`test_rng_stream_rgs_g15_u_random_chi_squared`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L05 | [`test_rng_stream_rgs_l05_duplicate_initialize`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L06 | [`test_rng_stream_rgs_l06_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L07 | [`test_rng_stream_rgs_l07_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L08 | [`test_rng_stream_rgs_l08_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L09 | [`test_rng_stream_rgs_l09_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L10 | [`test_rng_stream_rgs_l10_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L11 | [`test_rng_stream_rgs_l11_uninitialised_source`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L26 | [`test_rng_stream_rgs_l26_uninitialised_self`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |
| RGS-L27 | [`test_rng_stream_rgs_l27_uninitialised_self`](../../Test/Test/test_rng_stream_lifecycle_cases.cpp) |

## [storage_entry_guard_followup](storage_entry_guard_followup.md) (29)

| Design ID | Registration |
|---|---|
| STO-G-C01 | [`test_storage_kv_store_entry_sto_g_c01_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-C02 | [`test_storage_kv_store_entry_sto_g_c02_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D01 | [`test_storage_kv_store_entry_sto_g_d01_enable_thread_safety`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D02 | [`test_storage_kv_store_entry_sto_g_d02_set_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D03 | [`test_storage_kv_store_entry_sto_g_d03_set_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D04 | [`test_storage_kv_store_entry_sto_g_d04_copy_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D05 | [`test_storage_kv_store_entry_sto_g_d05_get_value_pointer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D06 | [`test_storage_kv_store_entry_sto_g_d06_configure_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D07 | [`test_storage_kv_store_entry_sto_g_d07_has_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D08 | [`test_storage_kv_store_entry_sto_g_d08_get_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-D09 | [`test_storage_kv_store_entry_sto_g_d09_is_expired`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-M01 | [`test_storage_kv_store_entry_sto_g_m01_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-M02 | [`test_storage_kv_store_entry_sto_g_m02_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-Q01 | [`test_storage_kv_store_entry_sto_g_q01_disable_thread_safety`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-Q02 | [`test_storage_kv_store_entry_sto_g_q02_disable_thread_safety`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-Q03 | [`test_storage_kv_store_entry_sto_g_q03_query`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-Q04 | [`test_storage_kv_store_entry_sto_g_q04_query`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-S04 | [`test_storage_kv_store_entry_sto_g_s04_copy_into_destroyed`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U01 | [`test_storage_kv_store_entry_sto_g_u01_enable_thread_safety`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U02 | [`test_storage_kv_store_entry_sto_g_u02_set_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U03 | [`test_storage_kv_store_entry_sto_g_u03_set_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U04 | [`test_storage_kv_store_entry_sto_g_u04_copy_value`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U05 | [`test_storage_kv_store_entry_sto_g_u05_get_value_pointer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U06 | [`test_storage_kv_store_entry_sto_g_u06_configure_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U07 | [`test_storage_kv_store_entry_sto_g_u07_has_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U08 | [`test_storage_kv_store_entry_sto_g_u08_get_expiration`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-U09 | [`test_storage_kv_store_entry_sto_g_u09_is_expired`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-X01 | [`test_storage_kv_store_entry_sto_g_x01_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |
| STO-G-X02 | [`test_storage_kv_store_entry_sto_g_x02_transfer`](../../Test/Test/test_storage_kv_store_entry_lifecycle_cases.cpp) |

## [storage_store_receiver_followup](storage_store_receiver_followup.md) (58)

| Design ID | Registration |
|---|---|
| KSR-01 | [`test_storage_kv_store_ksr_01_enable_thread_safety`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-02 | [`test_storage_kv_store_ksr_02_enable_thread_safety`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-03 | [`test_storage_kv_store_ksr_03_disable_thread_safety`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-04 | [`test_storage_kv_store_ksr_04_disable_thread_safety`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-05 | [`test_storage_kv_store_ksr_05_configure_encryption`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-06 | [`test_storage_kv_store_ksr_06_configure_encryption`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-07 | [`test_storage_kv_store_ksr_07_register_replication_sink`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-08 | [`test_storage_kv_store_ksr_08_register_replication_sink`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-09 | [`test_storage_kv_store_ksr_09_unregister_replication_sink`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-10 | [`test_storage_kv_store_ksr_10_unregister_replication_sink`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-11 | [`test_storage_kv_store_ksr_11_ship_replication_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-12 | [`test_storage_kv_store_ksr_12_ship_replication_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-13 | [`test_storage_kv_store_ksr_13_set_backend`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-14 | [`test_storage_kv_store_ksr_14_set_backend`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-15 | [`test_storage_kv_store_ksr_15_get_backend`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-16 | [`test_storage_kv_store_ksr_16_get_backend`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-17 | [`test_storage_kv_store_ksr_17_write_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-18 | [`test_storage_kv_store_ksr_18_write_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-19 | [`test_storage_kv_store_ksr_19_read_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-20 | [`test_storage_kv_store_ksr_20_read_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-21 | [`test_storage_kv_store_ksr_21_prune_expired`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-22 | [`test_storage_kv_store_ksr_22_prune_expired`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-23 | [`test_storage_kv_store_ksr_23_kv_set`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-24 | [`test_storage_kv_store_ksr_24_kv_set`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-25 | [`test_storage_kv_store_ksr_25_kv_insert_if_absent`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-26 | [`test_storage_kv_store_ksr_26_kv_insert_if_absent`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-27 | [`test_storage_kv_store_ksr_27_kv_contains`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-28 | [`test_storage_kv_store_ksr_28_kv_contains`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-29 | [`test_storage_kv_store_ksr_29_kv_get`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-30 | [`test_storage_kv_store_ksr_30_kv_get`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-31 | [`test_storage_kv_store_ksr_31_kv_delete`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-32 | [`test_storage_kv_store_ksr_32_kv_delete`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-33 | [`test_storage_kv_store_ksr_33_kv_delete_if_value_matches`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-34 | [`test_storage_kv_store_ksr_34_kv_delete_if_value_matches`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-35 | [`test_storage_kv_store_ksr_35_kv_delete_unreplicated_keys_by_suffix`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-36 | [`test_storage_kv_store_ksr_36_kv_delete_unreplicated_keys_by_suffix`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-37 | [`test_storage_kv_store_ksr_37_kv_flush`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-38 | [`test_storage_kv_store_ksr_38_kv_flush`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-39 | [`test_storage_kv_store_ksr_39_get_metrics`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-40 | [`test_storage_kv_store_ksr_40_get_metrics`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-41 | [`test_storage_kv_store_ksr_41_export_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-42 | [`test_storage_kv_store_ksr_42_export_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-43 | [`test_storage_kv_store_ksr_43_export_key_suffixes`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-44 | [`test_storage_kv_store_ksr_44_export_key_suffixes`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-45 | [`test_storage_kv_store_ksr_45_export_snapshot_to_file`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-46 | [`test_storage_kv_store_ksr_46_export_snapshot_to_file`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-47 | [`test_storage_kv_store_ksr_47_kv_apply`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-48 | [`test_storage_kv_store_ksr_48_kv_apply`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-49 | [`test_storage_kv_store_ksr_49_kv_apply_incrementing`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-50 | [`test_storage_kv_store_ksr_50_kv_apply_incrementing`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-51 | [`test_storage_kv_store_ksr_51_kv_compare_and_swap`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-52 | [`test_storage_kv_store_ksr_52_kv_compare_and_swap`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-53 | [`test_storage_kv_store_ksr_53_import_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-54 | [`test_storage_kv_store_ksr_54_import_snapshot`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-55 | [`test_storage_kv_store_ksr_55_start_background_compaction`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-56 | [`test_storage_kv_store_ksr_56_start_background_compaction`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-57 | [`test_storage_kv_store_ksr_57_stop_background_compaction`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |
| KSR-58 | [`test_storage_kv_store_ksr_58_stop_background_compaction`](../../Test/Test/test_storage_kv_store_lifecycle_cases.cpp) |

## [task_scheduler_lifecycle_guards](task_scheduler_lifecycle_guards.md) (46)

| Design ID | Registration |
|---|---|
| TS-A01 | [`test_threading_task_scheduler_ts_a01_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A02 | [`test_threading_task_scheduler_ts_a02_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A03 | [`test_threading_task_scheduler_ts_a03_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A04 | [`test_threading_task_scheduler_ts_a04_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A05 | [`test_threading_task_scheduler_ts_a05_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A06 | [`test_threading_task_scheduler_ts_a06_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A07 | [`test_threading_task_scheduler_ts_a07_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A08 | [`test_threading_task_scheduler_ts_a08_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A09 | [`test_threading_task_scheduler_ts_a09_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-A10 | [`test_threading_task_scheduler_ts_a10_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G01 | [`test_threading_task_scheduler_ts_g01_submit`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G02 | [`test_threading_task_scheduler_ts_g02_submit`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G03 | [`test_threading_task_scheduler_ts_g03_schedule_after`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G04 | [`test_threading_task_scheduler_ts_g04_schedule_after`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G05 | [`test_threading_task_scheduler_ts_g05_schedule_every`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G06 | [`test_threading_task_scheduler_ts_g06_schedule_every`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G07 | [`test_threading_task_scheduler_ts_g07_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G08 | [`test_threading_task_scheduler_ts_g08_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G09 | [`test_threading_task_scheduler_ts_g09_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G10 | [`test_threading_task_scheduler_ts_g10_get_queue_size`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G11 | [`test_threading_task_scheduler_ts_g11_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G12 | [`test_threading_task_scheduler_ts_g12_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G13 | [`test_threading_task_scheduler_ts_g13_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G14 | [`test_threading_task_scheduler_ts_g14_get_scheduled_task_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G15 | [`test_threading_task_scheduler_ts_g15_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G16 | [`test_threading_task_scheduler_ts_g16_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G17 | [`test_threading_task_scheduler_ts_g17_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G18 | [`test_threading_task_scheduler_ts_g18_get_worker_active_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G19 | [`test_threading_task_scheduler_ts_g19_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G20 | [`test_threading_task_scheduler_ts_g20_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G21 | [`test_threading_task_scheduler_ts_g21_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G22 | [`test_threading_task_scheduler_ts_g22_get_worker_idle_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G23 | [`test_threading_task_scheduler_ts_g23_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G24 | [`test_threading_task_scheduler_ts_g24_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G25 | [`test_threading_task_scheduler_ts_g25_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G26 | [`test_threading_task_scheduler_ts_g26_get_worker_total_count`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G27 | [`test_threading_task_scheduler_ts_g27_enable_thread_safety`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G28 | [`test_threading_task_scheduler_ts_g28_enable_thread_safety`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G29 | [`test_threading_task_scheduler_ts_g29_disable_thread_safety`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G30 | [`test_threading_task_scheduler_ts_g30_disable_thread_safety`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G31 | [`test_threading_task_scheduler_ts_g31_is_thread_safe`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G32 | [`test_threading_task_scheduler_ts_g32_is_thread_safe`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G33 | [`test_threading_task_scheduler_ts_g33_lock`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G34 | [`test_threading_task_scheduler_ts_g34_lock`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G35 | [`test_threading_task_scheduler_ts_g35_unlock`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |
| TS-G36 | [`test_threading_task_scheduler_ts_g36_unlock`](../../Test/Test/test_threading_task_scheduler_lifecycle_cases.cpp) |

## [template_optional](template_optional.md) (14)

| Design ID | Registration |
|---|---|
| OPT-G05D | [`test_template_optional_opt_g05d_dereference`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G05U | [`test_template_optional_opt_g05u_dereference`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G06D | [`test_template_optional_opt_g06d_dereference`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G06U | [`test_template_optional_opt_g06u_dereference`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G07D | [`test_template_optional_opt_g07d_arrow`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G07U | [`test_template_optional_opt_g07u_arrow`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G08D | [`test_template_optional_opt_g08d_arrow`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G08U | [`test_template_optional_opt_g08u_arrow`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G09D | [`test_template_optional_opt_g09d_conversion`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G09U | [`test_template_optional_opt_g09u_conversion`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G10D | [`test_template_optional_opt_g10d_enable_thread_safety`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G10U | [`test_template_optional_opt_g10u_enable_thread_safety`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G11D | [`test_template_optional_opt_g11d_disable_thread_safety`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |
| OPT-G11U | [`test_template_optional_opt_g11u_disable_thread_safety`](../../Test/Test/test_template_optional_lifecycle_cases.cpp) |

## [template_pool](template_pool.md) (13)

| Design ID | Registration |
|---|---|
| POL-G01D | [`test_template_pool_pol_g01d_resize`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G01U | [`test_template_pool_pol_g01u_resize`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G02D | [`test_template_pool_pol_g02d_acquire`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G02U | [`test_template_pool_pol_g02u_acquire`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G03D | [`test_template_pool_pol_g03d_enable_thread_safety`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G03U | [`test_template_pool_pol_g03u_enable_thread_safety`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G04D | [`test_template_pool_pol_g04d_is_thread_safe`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G04U | [`test_template_pool_pol_g04u_is_thread_safe`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G05U | [`test_template_pool_pol_g05u_lock`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G06U | [`test_template_pool_pol_g06u_get_error`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-G07U | [`test_template_pool_pol_g07u_get_error_str`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-L01 | [`test_template_pool_pol_l01_initialize_twice`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |
| POL-L09 | [`test_template_pool_pol_l09_move_source`](../../Test/Test/test_template_pool_lifecycle_cases.cpp) |

## [template_sharedptr_followup](template_sharedptr_followup.md) (30)

| Design ID | Registration |
|---|---|
| SHR-G01D | [`test_template_shared_ptr_shr_g01d_dereference`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G01U | [`test_template_shared_ptr_shr_g01u_dereference`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G02D | [`test_template_shared_ptr_shr_g02d_dereference`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G02U | [`test_template_shared_ptr_shr_g02u_dereference`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G03D | [`test_template_shared_ptr_shr_g03d_arrow`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G03U | [`test_template_shared_ptr_shr_g03u_arrow`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G04D | [`test_template_shared_ptr_shr_g04d_arrow`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G04U | [`test_template_shared_ptr_shr_g04u_arrow`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G05D | [`test_template_shared_ptr_shr_g05d_subscript`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G05U | [`test_template_shared_ptr_shr_g05u_subscript`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G06D | [`test_template_shared_ptr_shr_g06d_subscript`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G06U | [`test_template_shared_ptr_shr_g06u_subscript`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G07D | [`test_template_shared_ptr_shr_g07d_get`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G07U | [`test_template_shared_ptr_shr_g07u_get`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G08D | [`test_template_shared_ptr_shr_g08d_get`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G08U | [`test_template_shared_ptr_shr_g08u_get`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G09D | [`test_template_shared_ptr_shr_g09d_retained_visit`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G09U | [`test_template_shared_ptr_shr_g09u_retained_visit`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G10D | [`test_template_shared_ptr_shr_g10d_retained_visit`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G10U | [`test_template_shared_ptr_shr_g10u_retained_visit`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G11D | [`test_template_shared_ptr_shr_g11d_count`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G11U | [`test_template_shared_ptr_shr_g11u_count`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G12D | [`test_template_shared_ptr_shr_g12d_unique`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G12U | [`test_template_shared_ptr_shr_g12u_unique`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G13D | [`test_template_shared_ptr_shr_g13d_conversion`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-G13U | [`test_template_shared_ptr_shr_g13u_conversion`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-L14 | [`test_template_shared_ptr_shr_l14_initialize`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-L15 | [`test_template_shared_ptr_shr_l15_initialize`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-L21 | [`test_template_shared_ptr_shr_l21_move`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |
| SHR-L22 | [`test_template_shared_ptr_shr_l22_move`](../../Test/Test/test_template_shared_ptr_lifecycle_cases.cpp) |

## [template_tuple](template_tuple.md) (21)

| Design ID | Registration |
|---|---|
| TUP-G01D | [`test_template_tuple_tup_g01d_get_0_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G01U | [`test_template_tuple_tup_g01u_get_0_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G02D | [`test_template_tuple_tup_g02d_get_0_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G02U | [`test_template_tuple_tup_g02u_get_0_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G03D | [`test_template_tuple_tup_g03d_get_int32_t_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G03U | [`test_template_tuple_tup_g03u_get_int32_t_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G04D | [`test_template_tuple_tup_g04d_get_int32_t_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G04U | [`test_template_tuple_tup_g04u_get_int32_t_`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G05D | [`test_template_tuple_tup_g05d_reset`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G05U | [`test_template_tuple_tup_g05u_reset`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G06D | [`test_template_tuple_tup_g06d_enable_thread_safety`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G06U | [`test_template_tuple_tup_g06u_enable_thread_safety`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G07D | [`test_template_tuple_tup_g07d_is_thread_safe`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G07U | [`test_template_tuple_tup_g07u_is_thread_safe`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G08D | [`test_template_tuple_tup_g08d_lock`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G08U | [`test_template_tuple_tup_g08u_lock`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G09D | [`test_template_tuple_tup_g09d_unlock`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-G09U | [`test_template_tuple_tup_g09u_unlock`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-L01 | [`test_template_tuple_tup_l01_initialize_twice`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-L02 | [`test_template_tuple_tup_l02_initialize_after_reset`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |
| TUP-L13 | [`test_template_tuple_tup_l13_move_source`](../../Test/Test/test_template_tuple_lifecycle_cases.cpp) |

## [template_unique_ptr](template_unique_ptr.md) (22)

| Design ID | Registration |
|---|---|
| UP-G01D | [`test_template_unique_ptr_up_g01d_dereference`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G01U | [`test_template_unique_ptr_up_g01u_dereference`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G02D | [`test_template_unique_ptr_up_g02d_dereference`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G02U | [`test_template_unique_ptr_up_g02u_dereference`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G03D | [`test_template_unique_ptr_up_g03d_arrow`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G03U | [`test_template_unique_ptr_up_g03u_arrow`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G04D | [`test_template_unique_ptr_up_g04d_arrow`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G04U | [`test_template_unique_ptr_up_g04u_arrow`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G05D | [`test_template_unique_ptr_up_g05d_subscript`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G05U | [`test_template_unique_ptr_up_g05u_subscript`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G06D | [`test_template_unique_ptr_up_g06d_subscript`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G06U | [`test_template_unique_ptr_up_g06u_subscript`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G07D | [`test_template_unique_ptr_up_g07d_get`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G07U | [`test_template_unique_ptr_up_g07u_get`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G08D | [`test_template_unique_ptr_up_g08d_get`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G08U | [`test_template_unique_ptr_up_g08u_get`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G09D | [`test_template_unique_ptr_up_g09d_release`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G09U | [`test_template_unique_ptr_up_g09u_release`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G11D | [`test_template_unique_ptr_up_g11d_conversion`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-G11U | [`test_template_unique_ptr_up_g11u_conversion`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-L01 | [`test_template_unique_ptr_up_l01_get_error`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |
| UP-L02 | [`test_template_unique_ptr_up_l02_get_error_str`](../../Test/Test/test_template_unique_ptr_lifecycle_cases.cpp) |

## [template_unordered_map_nested_types](template_unordered_map_nested_types.md) (44)

| Design ID | Registration |
|---|---|
| UCI-L01 | [`test_template_unordered_map_const_iterator_uci_l01_initialize`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L02 | [`test_template_unordered_map_const_iterator_uci_l02_initialize`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L03 | [`test_template_unordered_map_const_iterator_uci_l03_initialize`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L04 | [`test_template_unordered_map_const_iterator_uci_l04_destroyed_source`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L05 | [`test_template_unordered_map_const_iterator_uci_l05_initialize`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L06 | [`test_template_unordered_map_const_iterator_uci_l06_destroyed_source`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L07 | [`test_template_unordered_map_const_iterator_uci_l07_move`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L13 | [`test_template_unordered_map_const_iterator_uci_l13_error`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L15 | [`test_template_unordered_map_const_iterator_uci_l15_dereference`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L16 | [`test_template_unordered_map_const_iterator_uci_l16_dereference`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L17 | [`test_template_unordered_map_const_iterator_uci_l17_arrow`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L18 | [`test_template_unordered_map_const_iterator_uci_l18_arrow`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L19 | [`test_template_unordered_map_const_iterator_uci_l19_increment`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L20 | [`test_template_unordered_map_const_iterator_uci_l20_increment`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L21 | [`test_template_unordered_map_const_iterator_uci_l21_equal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L22 | [`test_template_unordered_map_const_iterator_uci_l22_equal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L23 | [`test_template_unordered_map_const_iterator_uci_l23_equal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L24 | [`test_template_unordered_map_const_iterator_uci_l24_equal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L25 | [`test_template_unordered_map_const_iterator_uci_l25_unequal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L26 | [`test_template_unordered_map_const_iterator_uci_l26_unequal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L27 | [`test_template_unordered_map_const_iterator_uci_l27_unequal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UCI-L28 | [`test_template_unordered_map_const_iterator_uci_l28_unequal`](../../Test/Test/test_template_unordered_map_const_iterator_lifecycle_cases.cpp) |
| UMI-L01 | [`test_template_unordered_map_iterator_umi_l01_initialize`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L02 | [`test_template_unordered_map_iterator_umi_l02_initialize`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L03 | [`test_template_unordered_map_iterator_umi_l03_initialize`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L04 | [`test_template_unordered_map_iterator_umi_l04_destroyed_source`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L05 | [`test_template_unordered_map_iterator_umi_l05_initialize`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L06 | [`test_template_unordered_map_iterator_umi_l06_destroyed_source`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L07 | [`test_template_unordered_map_iterator_umi_l07_move`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L13 | [`test_template_unordered_map_iterator_umi_l13_error`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L15 | [`test_template_unordered_map_iterator_umi_l15_dereference`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L16 | [`test_template_unordered_map_iterator_umi_l16_dereference`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L17 | [`test_template_unordered_map_iterator_umi_l17_arrow`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L18 | [`test_template_unordered_map_iterator_umi_l18_arrow`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L19 | [`test_template_unordered_map_iterator_umi_l19_increment`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L20 | [`test_template_unordered_map_iterator_umi_l20_increment`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L21 | [`test_template_unordered_map_iterator_umi_l21_equal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L22 | [`test_template_unordered_map_iterator_umi_l22_equal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L23 | [`test_template_unordered_map_iterator_umi_l23_equal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L24 | [`test_template_unordered_map_iterator_umi_l24_equal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L25 | [`test_template_unordered_map_iterator_umi_l25_unequal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L26 | [`test_template_unordered_map_iterator_umi_l26_unequal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L27 | [`test_template_unordered_map_iterator_umi_l27_unequal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |
| UMI-L28 | [`test_template_unordered_map_iterator_umi_l28_unequal`](../../Test/Test/test_template_unordered_map_iterator_lifecycle_cases.cpp) |

## [thread_pool_lifecycle](thread_pool_lifecycle.md) (17)

| Design ID | Registration |
|---|---|
| TP-G14c | [`test_threading_thread_pool_tp_g14c_get_error_str`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G14d | [`test_threading_thread_pool_tp_g14d_get_error`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G15 | [`test_threading_thread_pool_tp_g15_move`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G17a | [`test_threading_thread_pool_tp_g17a_submit`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G17b | [`test_threading_thread_pool_tp_g17b_submit`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G20a | [`test_threading_thread_pool_tp_g20a_wait`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G20b | [`test_threading_thread_pool_tp_g20b_wait`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G21a | [`test_threading_thread_pool_tp_g21a_enable_thread_safety`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G21b | [`test_threading_thread_pool_tp_g21b_enable_thread_safety`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G22a | [`test_threading_thread_pool_tp_g22a_disable_thread_safety`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G22b | [`test_threading_thread_pool_tp_g22b_disable_thread_safety`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G23a | [`test_threading_thread_pool_tp_g23a_is_thread_safe`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G23b | [`test_threading_thread_pool_tp_g23b_is_thread_safe`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G24a | [`test_threading_thread_pool_tp_g24a_lock`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G24b | [`test_threading_thread_pool_tp_g24b_lock`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G25a | [`test_threading_thread_pool_tp_g25a_unlock`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |
| TP-G25b | [`test_threading_thread_pool_tp_g25b_unlock`](../../Test/Test/test_threading_thread_pool_lifecycle_cases.cpp) |

## [threading_cancellation](threading_cancellation.md) (48)

| Design ID | Registration |
|---|---|
| CAN-O01 | [`test_threading_cancellation_state_can_o01_empty_callback`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-O02 | [`test_threading_cancellation_state_can_o02_empty_callback`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-O03 | [`test_threading_cancellation_state_can_o03_cancel_twice`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-O04 | [`test_threading_cancellation_state_can_o04_callback_order`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-O05 | [`test_threading_cancellation_state_can_o05_cancel_empty`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-O10 | [`test_threading_cancellation_source_can_o10_cancel_twice`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-O11 | [`test_threading_cancellation_token_can_o11_default_validity`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O12 | [`test_threading_cancellation_token_can_o12_default_cancelled`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O13 | [`test_threading_cancellation_token_can_o13_default_registration`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O14 | [`test_threading_cancellation_token_can_o14_copy`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O15 | [`test_threading_cancellation_token_can_o15_copy`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O16 | [`test_threading_cancellation_token_can_o16_move`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O17 | [`test_threading_cancellation_token_can_o17_move`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-O18 | [`test_threading_cancellation_token_can_o18_register_before_cancel`](../../Test/Test/test_threading_cancellation_token_lifecycle_cases.cpp) |
| CAN-OL01 | [`test_threading_cancellation_source_can_ol01_duplicate_initialize`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL02 | [`test_threading_cancellation_source_can_ol02_destroy_fresh`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL03 | [`test_threading_cancellation_source_can_ol03_destroy_twice`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL06 | [`test_threading_cancellation_source_can_ol06_reuse`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL11 | [`test_threading_cancellation_source_can_ol11_self_move`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL12 | [`test_threading_cancellation_source_can_ol12_invalid_self`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-OL13 | [`test_threading_cancellation_source_can_ol13_reuse_moved_source`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SL01 | [`test_threading_cancellation_state_can_sl01_duplicate_initialize`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL02 | [`test_threading_cancellation_state_can_sl02_destroy_fresh`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL03 | [`test_threading_cancellation_state_can_sl03_destroy_twice`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL06 | [`test_threading_cancellation_state_can_sl06_reuse`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL11 | [`test_threading_cancellation_state_can_sl11_invalid_self`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL12 | [`test_threading_cancellation_state_can_sl12_enable_twice`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SL13 | [`test_threading_cancellation_state_can_sl13_disable_twice`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-SOG05-D | [`test_threading_cancellation_source_can_sog05_d_get_token`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOG05-U | [`test_threading_cancellation_source_can_sog05_u_get_token`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOG06-D | [`test_threading_cancellation_source_can_sog06_d_request_cancel`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOG06-U | [`test_threading_cancellation_source_can_sog06_u_request_cancel`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOG07-D | [`test_threading_cancellation_source_can_sog07_d_is_cancellation_requested`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOG07-U | [`test_threading_cancellation_source_can_sog07_u_is_cancellation_requested`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOM-D | [`test_threading_cancellation_source_can_som_d_invalid_source`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOM-I | [`test_threading_cancellation_source_can_som_i_invalid_source`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-SOM-U | [`test_threading_cancellation_source_can_som_u_invalid_source`](../../Test/Test/test_threading_cancellation_source_lifecycle_cases.cpp) |
| CAN-STG01-D | [`test_threading_cancellation_state_can_stg01_d_register_callback`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG01-U | [`test_threading_cancellation_state_can_stg01_u_register_callback`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG02-D | [`test_threading_cancellation_state_can_stg02_d_request_cancel`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG02-U | [`test_threading_cancellation_state_can_stg02_u_request_cancel`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG03-D | [`test_threading_cancellation_state_can_stg03_d_is_cancelled`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG03-U | [`test_threading_cancellation_state_can_stg03_u_is_cancelled`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG04-D | [`test_threading_cancellation_state_can_stg04_d_enable_thread_safety`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STG04-U | [`test_threading_cancellation_state_can_stg04_u_enable_thread_safety`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STM-D | [`test_threading_cancellation_state_can_stm_d_invalid_source`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STM-I | [`test_threading_cancellation_state_can_stm_i_invalid_source`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |
| CAN-STM-U | [`test_threading_cancellation_state_can_stm_u_invalid_source`](../../Test/Test/test_threading_cancellation_state_lifecycle_cases.cpp) |

## [threading_once_latch_queue](threading_once_latch_queue.md) (26)

| Design ID | Registration |
|---|---|
| CL-L13 | [`test_threading_countdown_latch_cl_l13_reuse`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O01 | [`test_threading_countdown_latch_cl_o01_wait`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O02 | [`test_threading_countdown_latch_cl_o02_count_down`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O03 | [`test_threading_countdown_latch_cl_o03_count_down`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O04 | [`test_threading_countdown_latch_cl_o04_wait_for`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O05 | [`test_threading_countdown_latch_cl_o05_wait`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| CL-O08 | [`test_threading_countdown_latch_cl_o08_invalid_token`](../../Test/Test/test_threading_countdown_latch_lifecycle_cases.cpp) |
| ON-L08 | [`test_threading_once_on_l08_destroy_fresh`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-L09 | [`test_threading_once_on_l09_destroy_twice`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-L11 | [`test_threading_once_on_l11_reinitialize`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O01 | [`test_threading_once_on_o01_retry`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O02 | [`test_threading_once_on_o02_empty_callback`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O03 | [`test_threading_once_on_o03_empty_callback`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O04 | [`test_threading_once_on_o04_empty_callback`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O05 | [`test_threading_once_on_o05_empty_callback`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| ON-O06 | [`test_threading_once_on_o06_void_once`](../../Test/Test/test_threading_once_lifecycle_cases.cpp) |
| TQ-L14 | [`test_threading_thread_safe_queue_tq_l14_destroy_fresh`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-L15 | [`test_threading_thread_safe_queue_tq_l15_destroy_twice`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-L17 | [`test_threading_thread_safe_queue_tq_l17_reuse`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O01 | [`test_threading_thread_safe_queue_tq_o01_null_output`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O02 | [`test_threading_thread_safe_queue_tq_o02_null_output`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O03 | [`test_threading_thread_safe_queue_tq_o03_null_output`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O04 | [`test_threading_thread_safe_queue_tq_o04_null_output`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O05 | [`test_threading_thread_safe_queue_tq_o05_const_push`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O06 | [`test_threading_thread_safe_queue_tq_o06_pop`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |
| TQ-O10 | [`test_threading_thread_safe_queue_tq_o10_pop`](../../Test/Test/test_threading_thread_safe_queue_lifecycle_cases.cpp) |

## [time_arithmetic_followup](time_arithmetic_followup.md) (14)

| Design ID | Registration |
|---|---|
| TAR-01 | [`test_time_fixed_unit_tar_01_time_add_seconds`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-02 | [`test_time_fixed_unit_tar_02_time_add_seconds`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-03 | [`test_time_fixed_unit_tar_03_time_add_minutes`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-04 | [`test_time_fixed_unit_tar_04_time_add_minutes`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-05 | [`test_time_fixed_unit_tar_05_time_add_hours`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-06 | [`test_time_fixed_unit_tar_06_time_add_hours`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-07 | [`test_time_fixed_unit_tar_07_time_add_weeks`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-08 | [`test_time_fixed_unit_tar_08_time_add_weeks`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-09 | [`test_time_fixed_unit_tar_09_time_floor_to_hour`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-10 | [`test_time_fixed_unit_tar_10_time_floor_to_day`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-11 | [`test_time_fixed_unit_tar_11_time_floor_to_week`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-12 | [`test_time_fixed_unit_tar_12_time_ceiling_to_hour`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-13 | [`test_time_fixed_unit_tar_13_time_ceiling_to_day`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |
| TAR-14 | [`test_time_fixed_unit_tar_14_time_ceiling_to_week`](../../Test/Test/test_time_fixed_unit_boundaries.cpp) |

## [xml_document](xml_document.md) (27)

| Design ID | Registration |
|---|---|
| XMLG-001 | [`test_xml_document_xmlg_001_load_from_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-002 | [`test_xml_document_xmlg_002_load_from_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-003 | [`test_xml_document_xmlg_003_load_from_file`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-004 | [`test_xml_document_xmlg_004_load_from_file`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-005 | [`test_xml_document_xmlg_005_load_from_backend`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-006 | [`test_xml_document_xmlg_006_load_from_backend`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-007 | [`test_xml_document_xmlg_007_write_to_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-008 | [`test_xml_document_xmlg_008_write_to_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-009 | [`test_xml_document_xmlg_009_write_to_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-010 | [`test_xml_document_xmlg_010_write_to_string`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-011 | [`test_xml_document_xmlg_011_write_to_file`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-012 | [`test_xml_document_xmlg_012_write_to_file`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-013 | [`test_xml_document_xmlg_013_write_to_backend`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-014 | [`test_xml_document_xmlg_014_write_to_backend`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-015 | [`test_xml_document_xmlg_015_get_root`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-016 | [`test_xml_document_xmlg_016_get_root`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-017 | [`test_xml_document_xmlg_017_set_manual_error`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-018 | [`test_xml_document_xmlg_018_set_manual_error`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-019 | [`test_xml_document_xmlg_019_enable_thread_safety`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-020 | [`test_xml_document_xmlg_020_enable_thread_safety`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-021 | [`test_xml_document_xmlg_021_disable_thread_safety`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-022 | [`test_xml_document_xmlg_022_disable_thread_safety`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-023 | [`test_xml_document_xmlg_023_get_error`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLG-025 | [`test_xml_document_xmlg_025_get_error_str`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLL-03 | [`test_xml_document_xmll_03_duplicate_initialize`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLL-14 | [`test_xml_document_xmll_14_copy_source`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |
| XMLL-27 | [`test_xml_document_xmll_27_move`](../../Test/Test/test_xml_document_lifecycle_cases.cpp) |

## [yaml_document](yaml_document.md) (31)

| Design ID | Registration |
|---|---|
| YAMLG-001 | [`test_yaml_value_yamlg_001_set_type`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-002 | [`test_yaml_value_yamlg_002_set_type`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-003 | [`test_yaml_value_yamlg_003_get_type`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-004 | [`test_yaml_value_yamlg_004_get_type`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-005 | [`test_yaml_value_yamlg_005_set_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-006 | [`test_yaml_value_yamlg_006_set_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-007 | [`test_yaml_value_yamlg_007_assign_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-008 | [`test_yaml_value_yamlg_008_assign_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-009 | [`test_yaml_value_yamlg_009_get_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-010 | [`test_yaml_value_yamlg_010_get_scalar`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-011 | [`test_yaml_value_yamlg_011_add_list_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-012 | [`test_yaml_value_yamlg_012_add_list_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-013 | [`test_yaml_value_yamlg_013_try_add_list_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-014 | [`test_yaml_value_yamlg_014_try_add_list_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-015 | [`test_yaml_value_yamlg_015_get_list`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-016 | [`test_yaml_value_yamlg_016_get_list`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-017 | [`test_yaml_value_yamlg_017_add_map_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-018 | [`test_yaml_value_yamlg_018_add_map_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-019 | [`test_yaml_value_yamlg_019_try_add_map_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-020 | [`test_yaml_value_yamlg_020_try_add_map_item`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-021 | [`test_yaml_value_yamlg_021_get_map`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-022 | [`test_yaml_value_yamlg_022_get_map`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-023 | [`test_yaml_value_yamlg_023_get_map_keys`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-024 | [`test_yaml_value_yamlg_024_get_map_keys`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-025 | [`test_yaml_value_yamlg_025_enable_thread_safety`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-026 | [`test_yaml_value_yamlg_026_enable_thread_safety`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-027 | [`test_yaml_value_yamlg_027_disable_thread_safety`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLG-028 | [`test_yaml_value_yamlg_028_disable_thread_safety`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLL-03 | [`test_yaml_value_yamll_03_duplicate_initialize`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLL-14 | [`test_yaml_value_yamll_14_copy_source`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
| YAMLL-21 | [`test_yaml_value_yamll_21_rvalue_source`](../../Test/Test/test_yaml_value_lifecycle_cases.cpp) |
