# GPGR window results

All 39 Windows window cases passed. Together with [eight shader and loader cases](gpgr_shader_batch.md), this completes the 47 GPGR entries. GPW-15 and GPW-20 cover the historical GP-L08 and GP-L09 cases without duplicate credit.

The unfiltered Windows suite passed **18,794/18,794** (build/regression_20261219/gpgr_window_batch_all_complete.log) with 1,454 linked test objects, including the older tests and all 47 planned GPGR cases.

## Verification

- The Windows GPGR run passed 97/97. The initial run passed 84/96. The extra registration checks a failed move into a fresh destination. Named results are in build/regression_20261219/gpw_windows.log. Production compilation passed with test hooks disabled.
- The factory created real hidden windows and WGL contexts. The tests tracked native handles, function loading, message routing, input state and exact teardown calls. The fixtures sent messages directly to their own windows. No visible game session was required.
- Separate mouse guards, fresh destroy state and a real destroyed source strengthen three existing registrations. The guard cases use the native abort fixture. Polling and swapping now enforce the receiver lifecycle. Fresh destruction preserves the fresh state.
- The allocation test targets the concrete owner size. Calls during initialization fail one at a time and the same owner must retry successfully. A failed rectangle adjustment now stops before window creation. Partial initialization uses a dedicated cleanup path.
- Failed moves leave the destination destroyed. The source retains ownership and its original message target. Failed GL reload clears the dispatch table through a missing symbol, then tests that the source recovers a usable context and dispatch table.
- Each synthetic teardown failure follows a real successful release. The tests verify first-error reporting, continued cleanup and no second release by the destructor. This exercises error handling without deliberately stranding operating system resources. These results cover Win32 only.

## Window cases

| Plan | Regression | Passed on |
| --- | --- | --- |
| [GPW-01](gpgr_window_followup.md) | [`test_gpgr_window_get_width_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-02](gpgr_window_followup.md) | [`test_gpgr_window_get_height_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-03](gpgr_window_followup.md) | [`test_gpgr_window_should_close_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-04](gpgr_window_followup.md) | [`test_gpgr_window_get_mouse_x_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-05](gpgr_window_followup.md) | [`test_gpgr_window_get_mouse_y_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-06](gpgr_window_followup.md) | [`test_gpgr_window_was_mouse_clicked_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-07](gpgr_window_followup.md) | [`test_gpgr_window_primary_press_count_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-08](gpgr_window_followup.md) | [`test_gpgr_window_was_settings_key_pressed_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-09](gpgr_window_followup.md) | [`test_gpgr_window_set_cursor_visible_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-10](gpgr_window_followup.md) | [`test_gpgr_window_poll_events_fresh_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-11](gpgr_window_followup.md) | [`test_gpgr_window_poll_events_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-12](gpgr_window_followup.md) | [`test_gpgr_window_swap_buffers_fresh_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-13](gpgr_window_followup.md) | [`test_gpgr_window_swap_buffers_destroyed_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-14](gpgr_window_followup.md) | [`test_gpgr_window_initialize_active_aborts`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-15](gpgr_window_followup.md) | [`test_gpgr_window_reinitialize_native`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-16](gpgr_window_followup.md) | [`test_gpgr_window_destroyed_into_destroyed`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-17](gpgr_window_followup.md) | [`test_gpgr_window_destroyed_into_live`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-18](gpgr_window_followup.md) | [`test_gpgr_window_live_into_fresh`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-19](gpgr_window_followup.md) | [`test_gpgr_window_live_into_destroyed`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-20](gpgr_window_followup.md) | [`test_gpgr_window_live_into_live`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-21](gpgr_window_followup.md) | [`test_gpgr_window_live_into_self`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-22](gpgr_window_followup.md) | [`test_gpgr_window_repeat_real_destroy`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-23](gpgr_window_followup.md) | [`test_gpgr_window_owner_allocation_denied`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-24](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_registration`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-25](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_rectangle`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-26](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_create`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-27](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_device`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-28](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_choose_format`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-29](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_set_format`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-30](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_context`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-31](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_bind`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-32](gpgr_window_followup.md) | [`test_gpgr_window_retry_after_load`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-33](gpgr_window_followup.md) | [`test_gpgr_window_failed_move_bind`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-34](gpgr_window_followup.md) | [`test_gpgr_window_failed_move_reload`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-35](gpgr_window_followup.md) | [`test_gpgr_window_failed_move_retarget`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-36](gpgr_window_followup.md) | [`test_gpgr_window_cleanup_failure_unbind`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-37](gpgr_window_followup.md) | [`test_gpgr_window_cleanup_failure_delete_context`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-38](gpgr_window_followup.md) | [`test_gpgr_window_cleanup_failure_release_dc`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
| [GPW-39](gpgr_window_followup.md) | [`test_gpgr_window_cleanup_failure_destroy_window`](../../Test/Test/test_gpgr_window_win32.cpp) | Windows |
