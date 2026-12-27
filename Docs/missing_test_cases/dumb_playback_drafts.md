# DUMB playback tests awaiting verification

27 registrations are written. No compilation or execution has been attempted for this batch. The verified totals remain unchanged.

Windows mock playback only. DU-P12 and CSD-S01 strengthen existing tests and are excluded. Invalid clip checks run in child processes because an abort may strand the worker lock.

| Checklist | Registration |
| --- | --- |
| [DU-O09-INVALID-SPEC](dumb_cardgame_followup.md) | [test_dumb_playback_zero_channels](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P01](dumb_playback_followup.md) | [test_dumb_playback_pause_closed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P02](dumb_playback_followup.md) | [test_dumb_playback_resume_closed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P03](dumb_playback_followup.md) | [test_dumb_playback_play_closed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P04](dumb_playback_followup.md) | [test_dumb_playback_stop_closed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P05](dumb_playback_followup.md) | [test_dumb_playback_close_closed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P06](dumb_playback_followup.md) | [test_dumb_playback_double_open](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P07](dumb_playback_followup.md) | [test_dumb_playback_null_preserves_queue](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P08](dumb_playback_followup.md) | [test_dumb_playback_empty_then_valid](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P09](dumb_playback_followup.md) | [test_dumb_playback_pause_handle](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P10](dumb_playback_followup.md) | [test_dumb_playback_restart_handle](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P11](dumb_playback_followup.md) | [test_dumb_playback_close_twice](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DU-P13](dumb_playback_followup.md) | [test_dumb_playback_base_destroy](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R01](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_open_fresh](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R02](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_open_destroyed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R03](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_close_fresh](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R04](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_close_destroyed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R05](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_pause_fresh](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R06](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_pause_destroyed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R07](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_play_fresh](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R08](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_play_destroyed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R09](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_stop_fresh](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-R10](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_stop_destroyed](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-W01](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_queued_fresh_clip](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-W02](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_queued_destroyed_clip](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-W03](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_closed_fresh_clip](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
| [DUMB-AL-W04](dumb_audio_lifecycle_followup.md) | [test_dumb_playback_closed_destroyed_clip](../../Test/Test/test_dumb_sound_win32_playback.cpp) |
