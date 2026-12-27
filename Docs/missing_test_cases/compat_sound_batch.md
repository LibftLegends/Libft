# Sound device regression results

All 30 [native playback cases](compat_sound_devices.md) have registrations. The checkpoint credits 12 Windows and eight Linux cases. The ten CoreAudio cases remain pending native macOS execution. CSD-S01 strengthens the [second-header preparation test](../../Test/Test/test_dumb_sound_win32_playback.cpp) by matching the unprepared header to the first successful preparation, checking both array releases and both event closes, and verifying cleared device state.

The unfiltered Windows suite passed **18,415/18,415** (build/regression_20261219/native_sound_batch_all_complete.log) with 1,437 linked test objects, including 13 new input and 12 new sound tests and all older registrations.

## Verification

- Windows passed 32/32 including all 12 new cases, two existing playback tests and 18 control tests. Failure injection targets specific wave operations, handles, and individual arrays. Successful worker creation still uses a real Windows worker and events.
- Ubuntu under WSL passed 20/20 including all eight ALSA cases and 12 control tests. The native write fixture runs the production worker synchronously. It records sample addresses and frame counts, including the eight-byte advance after a short write of two stereo frames.
- All ten CoreAudio tests passed in a Linux simulation using the adapter source, substitute queue types and scripted native calls. This checks callback and queue logic without exercising Apple's ABI or audio hardware.
- Production syntax checks passed for the Windows and ALSA adapters with test hooks disabled. The Linux check promoted useless casts to errors. Logs are in build/regression_20261219/sound_windows.log, sound_linux.log and sound_sim.log.

## New cases

| Plan | Regression | Coverage |
| --- | --- | --- |
| [CSD-01](compat_sound_devices.md) | [`test_cmp_sound_win_null_spec`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-02](compat_sound_devices.md) | [`test_cmp_sound_win_byte_rate`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-03](compat_sound_devices.md) | [`test_cmp_sound_win_completion_event`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-04](compat_sound_devices.md) | [`test_cmp_sound_win_stop_event`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-05](compat_sound_devices.md) | [`test_cmp_sound_win_header_storage`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-06](compat_sound_devices.md) | [`test_cmp_sound_win_sample_storage`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-07](compat_sound_devices.md) | [`test_cmp_sound_win_open_failure`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-08](compat_sound_devices.md) | [`test_cmp_sound_win_first_prepare`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-09](compat_sound_devices.md) | [`test_cmp_sound_win_worker_retry`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-10](compat_sound_devices.md) | [`test_cmp_sound_win_first_write`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-11](compat_sound_devices.md) | [`test_cmp_sound_win_reset_retry`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-12](compat_sound_devices.md) | [`test_cmp_sound_win_unprepare_retry`](../../Test/Test/test_dumb_sound_win32_playback.cpp) | Windows |
| [CSD-13](compat_sound_devices.md) | [`test_cmp_sound_alsa_open_failure`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-14](compat_sound_devices.md) | [`test_cmp_sound_alsa_apply_failure`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-15](compat_sound_devices.md) | [`test_cmp_sound_alsa_zero_period`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-16](compat_sound_devices.md) | [`test_cmp_sound_alsa_thread_retry`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-17](compat_sound_devices.md) | [`test_cmp_sound_alsa_short_write`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-18](compat_sound_devices.md) | [`test_cmp_sound_alsa_recover_retry`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-19](compat_sound_devices.md) | [`test_cmp_sound_alsa_failed_recovery`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-20](compat_sound_devices.md) | [`test_cmp_sound_alsa_zero_write`](../../Test/Test/test_cmp_sound_alsa.cpp) | Linux |
| [CSD-21](compat_sound_devices.md) | [`test_cmp_sound_mac_queue_failure`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-22](compat_sound_devices.md) | [`test_cmp_sound_mac_first_buffer`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-23](compat_sound_devices.md) | [`test_cmp_sound_mac_second_buffer`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-24](compat_sound_devices.md) | [`test_cmp_sound_mac_incomplete_frame`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-25](compat_sound_devices.md) | [`test_cmp_sound_mac_trailing_bytes`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-26](compat_sound_devices.md) | [`test_cmp_sound_mac_enqueue_failure`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-27](compat_sound_devices.md) | [`test_cmp_sound_mac_start_failure`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-28](compat_sound_devices.md) | [`test_cmp_sound_mac_stop_retry`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-29](compat_sound_devices.md) | [`test_cmp_sound_mac_disabled_refill`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
| [CSD-30](compat_sound_devices.md) | [`test_cmp_sound_mac_drained`](../../Test/Test/test_cmp_sound_coreaudio.cpp) | macOS simulation |
