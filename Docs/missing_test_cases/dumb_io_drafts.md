# DUMB console, controls and files tests awaiting verification

27 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Tests use the existing staged console reader and a source-included file I/O fixture. Injected close errors follow one real close. Control setters restore the previous layout or capture setting before assertions.

| Checklist | Registration |
| --- | --- |
| [DCC-01](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_line_null](../../Test/Test/test_dumb_console_read_line.cpp) |
| [DCC-02](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_line_zero](../../Test/Test/test_dumb_console_read_line.cpp) |
| [DCC-03](dumb_console_io_controls_followup.md) | [test_dumb_boundary_print_character](../../Test/Test/test_dumb_console_read_line.cpp) |
| [DCC-04](dumb_console_io_controls_followup.md) | [test_dumb_boundary_print_string](../../Test/Test/test_dumb_console_read_line.cpp) |
| [DCC-05](dumb_console_io_controls_followup.md) | [test_dumb_boundary_print_line](../../Test/Test/test_dumb_console_read_line.cpp) |
| [DCC-07](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_null_path](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-08](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_null_output](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-09](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_null_length](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-10](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_missing](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-11](dumb_console_io_controls_followup.md) | [test_dumb_boundary_read_denied](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-13](dumb_console_io_controls_followup.md) | [test_dumb_boundary_write_null_path](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-14](dumb_console_io_controls_followup.md) | [test_dumb_boundary_write_null_bytes](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-15](dumb_console_io_controls_followup.md) | [test_dumb_boundary_write_missing_directory](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-18](dumb_console_io_controls_followup.md) | [test_dumb_boundary_keyboard_layout_ft_dumb_keyboard_layout_azerty](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-20](dumb_console_io_controls_followup.md) | [test_dumb_boundary_mouse_captured_ft_false](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-22](dumb_console_io_controls_followup.md) | [test_dumb_boundary_keyboard_layout_ft_dumb_keyboard_layout_qwerty](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-23](dumb_console_io_controls_followup.md) | [test_dumb_boundary_mouse_captured_ft_true](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-24](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_fallback](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-25](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_seek_end](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-26](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_tell](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-27](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_rewind](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-28](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_short_read](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-29](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_short_write](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-30](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_close_nonempty](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DCC-31](dumb_console_io_controls_followup.md) | [test_dumb_boundary_file_close_empty](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DU-O13-IS-DOWN-COUNT](dumb_cardgame_followup.md) | [test_dumb_boundary_is_down_limit](../../Test/Test/test_dumb_io_boundaries.cpp) |
| [DU-O13-WAS-PRESSED-COUNT](dumb_cardgame_followup.md) | [test_dumb_boundary_was_pressed_limit](../../Test/Test/test_dumb_io_boundaries.cpp) |
