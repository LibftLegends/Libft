# Software window regression results

The first 20 cases in the [native render plan](compat_render_windows.md) have verified registrations. CRW-21 through CRW-28 [passed on macOS](compat_render_drafts.md) in [GitHub Actions run 52153836206](https://github.com/LibftLegends/Libft/actions/runs/52153836206).

## Verification

- Windows passed 43/43 including 11 new window tests, 14 playback tests and 18 controls tests. The fixture injects failures at each creation stage and checks the native error, output sentinels and release order. Presentation cases cover an empty client area, a geometry query failure and a failed stretch from 4 by 3 pixels to 100 by 80 pixels.
- Ubuntu under WSL passed 29/29 including nine new X11 cases, eight ALSA tests and 12 controls tests. A scripted X11 backend checks resource identity, display cleanup, back-buffer fallback, swap order and event queue draining.
- No visible windows or live displays are required. Named test results are in build/regression_20261219/render_windows.log and render_linux.log.

## New cases

| Plan | Regression | Coverage |
| --- | --- | --- |
| [CRW-01](compat_render_windows.md) | [`test_cmp_render_win_state_allocation`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-02](compat_render_windows.md) | [`test_cmp_render_win_class_registration`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-03](compat_render_windows.md) | [`test_cmp_render_win_class_exists`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-04](compat_render_windows.md) | [`test_cmp_render_win_window_failure`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-05](compat_render_windows.md) | [`test_cmp_render_win_screen_dc`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-06](compat_render_windows.md) | [`test_cmp_render_win_dib_failure`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-07](compat_render_windows.md) | [`test_cmp_render_win_memory_dc`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-08](compat_render_windows.md) | [`test_cmp_render_win_select_failure`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-09](compat_render_windows.md) | [`test_cmp_render_win_empty_width`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-10](compat_render_windows.md) | [`test_cmp_render_win_geometry_error`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-11](compat_render_windows.md) | [`test_cmp_render_win_failed_blit`](../../Test/Test/test_cmp_render_win32.cpp) | Windows |
| [CRW-12](compat_render_windows.md) | [`test_cmp_render_x11_stride`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-13](compat_render_windows.md) | [`test_cmp_render_x11_display_failure`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-14](compat_render_windows.md) | [`test_cmp_render_x11_window_failure`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-15](compat_render_windows.md) | [`test_cmp_render_x11_gc_failure`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-16](compat_render_windows.md) | [`test_cmp_render_x11_pixel_failure`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-17](compat_render_windows.md) | [`test_cmp_render_x11_image_failure`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-18](compat_render_windows.md) | [`test_cmp_render_x11_direct_present`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-19](compat_render_windows.md) | [`test_cmp_render_x11_buffered_present`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
| [CRW-20](compat_render_windows.md) | [`test_cmp_render_x11_close_events`](../../Test/Test/test_cmp_render_x11.cpp) | Linux |
