# ReadLine Unicode helpers

26 of the 41 [Unicode and navigation cases](readline_unicode_navigation_followup.md) passed. RDU-04 through RDU-11 and RDU-21 through RDU-27 subsequently passed in the [scripted input batch](readline_script_batch.md).

The test_readline_utf8_ filter passed 31/31 on Windows and under WSL including five older tests. Logs are in build/regression_20261219/rdu_windows.log and rdu_linux.log. The tests use literal UTF-8 bytes and fixed expected widths. Invalid calls check the unchanged output values wherever a pointer was supplied.

| Planned case | [Registered regression](../../Test/Test/test_readline_utf8.cpp) |
| --- | --- |
| RDU-01 | `test_readline_utf8_width_u1100` |
| RDU-02 | `test_readline_utf8_width_u1f600` |
| RDU-03 | `test_readline_utf8_width_u0085` |
| RDU-12 | `test_readline_utf8_width_u2329` |
| RDU-13 | `test_readline_utf8_width_uac00` |
| RDU-14 | `test_readline_utf8_width_uf900` |
| RDU-15 | `test_readline_utf8_width_ufe10` |
| RDU-16 | `test_readline_utf8_width_ufe30` |
| RDU-17 | `test_readline_utf8_width_uff10` |
| RDU-18 | `test_readline_utf8_width_uffe0` |
| RDU-19 | `test_readline_utf8_width_u1f9d0` |
| RDU-20 | `test_readline_utf8_width_u20000` |
| RDU-28 | `test_readline_utf8_columns_null_input` |
| RDU-29 | `test_readline_utf8_columns_null_output` |
| RDU-30 | `test_readline_utf8_metrics_null_state` |
| RDU-31 | `test_readline_utf8_metrics_missing_buffer` |
| RDU-32 | `test_readline_utf8_previous_null_buffer` |
| RDU-33 | `test_readline_utf8_previous_null_start` |
| RDU-34 | `test_readline_utf8_previous_null_end` |
| RDU-35 | `test_readline_utf8_previous_null_width` |
| RDU-36 | `test_readline_utf8_next_null_buffer` |
| RDU-37 | `test_readline_utf8_next_null_start` |
| RDU-38 | `test_readline_utf8_next_null_end` |
| RDU-39 | `test_readline_utf8_next_null_width` |
| RDU-40 | `test_readline_utf8_previous_at_begin` |
| RDU-41 | `test_readline_utf8_next_negative_cursor` |
