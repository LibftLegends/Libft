# Native input regression results

The [input checklist](compat_controls.md) has 26 new registrations. The checkpoint credits 13 Windows and nine Linux cases. The four macOS cases require native verification. CIN-S01 strengthens the [existing failed-warp test](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) by checking both axes of the initial sample and verifying motion from the actual position after two unsuccessful warps.

## Verification

- Windows passed 20/20. The filter included 13 new cases, two existing pointer tests, three public polling tests and two existing Win32 audio tests.
- Ubuntu under WSL passed 12/12 including nine X11 cases and three public polling tests.
- Four macOS cases passed in a Linux simulation using the adapter source with substitute Core Graphics types and geometry operations. A native macOS build remains pending.
- The fixtures substitute input calls in test translation units. They use window tokens and scripted keyboard and pointer samples. The tests request no real cursor changes or display access. Named logs are in build/regression_20261219/controls_windows.log, controls_linux.log and controls_sim.log.

## New cases

| Plan | Regression | Coverage |
| --- | --- | --- |
| [CIN-01](compat_controls.md) | [`test_cmp_controls_win_screen_bounds`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-02](compat_controls.md) | [`test_cmp_controls_win_failed_rectangle`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-03](compat_controls.md) | [`test_cmp_controls_win_failed_second_corner`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-04](compat_controls.md) | [`test_cmp_controls_win_repeat_capture`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-05](compat_controls.md) | [`test_cmp_controls_win_unrelated_release`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-06](compat_controls.md) | [`test_cmp_controls_win_matching_release`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-07](compat_controls.md) | [`test_cmp_controls_win_null_release`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-08](compat_controls.md) | [`test_cmp_controls_win_refocus`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-09](compat_controls.md) | [`test_cmp_controls_win_cursor_failure`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-10](compat_controls.md) | [`test_cmp_controls_win_missing_sample_rectangle`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-11](compat_controls.md) | [`test_cmp_controls_win_transition_bit`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-12](compat_controls.md) | [`test_cmp_controls_win_azerty_forward`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-13](compat_controls.md) | [`test_cmp_controls_win_alternate_left`](../../Test/Test/test_dumb_controls_win32_mouse_poll.cpp) | Windows |
| [CIN-14](compat_controls.md) | [`test_cmp_controls_x11_missing_display`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-15](compat_controls.md) | [`test_cmp_controls_x11_aggregate_sample`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-16](compat_controls.md) | [`test_cmp_controls_x11_unmapped_key`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-17](compat_controls.md) | [`test_cmp_controls_x11_secondary_button`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-18](compat_controls.md) | [`test_cmp_controls_x11_lost_pointer`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-19](compat_controls.md) | [`test_cmp_controls_x11_uncaptured_movement`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-20](compat_controls.md) | [`test_cmp_controls_x11_missing_window_size`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-21](compat_controls.md) | [`test_cmp_controls_x11_translated_baseline`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-22](compat_controls.md) | [`test_cmp_controls_x11_unrelated_window`](../../Test/Test/test_cmp_controls_x11.cpp) | Linux |
| [CIN-23](compat_controls.md) | [`test_cmp_controls_mac_failed_event`](../../Test/Test/test_cmp_controls_mac.cpp) | macOS simulation |
| [CIN-24](compat_controls.md) | [`test_cmp_controls_mac_centered_event`](../../Test/Test/test_cmp_controls_mac.cpp) | macOS simulation |
| [CIN-25](compat_controls.md) | [`test_cmp_controls_mac_offset_event`](../../Test/Test/test_cmp_controls_mac.cpp) | macOS simulation |
| [CIN-26](compat_controls.md) | [`test_cmp_controls_mac_single_key`](../../Test/Test/test_cmp_controls_mac.cpp) | macOS simulation |
