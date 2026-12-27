# DUMB public playback behavior on Windows

[DUMB playback draft registrations](dumb_playback_drafts.md) are awaiting compilation and execution. The original audit follows.

Use the [existing mock wave fixture](../../Test/Test/test_dumb_sound_win32_playback.cpp) with scoped recorders for pause and resume. Initialize devices explicitly and keep any supplied clip alive until playback stops. These cases cover the observable DUMB control behavior. The [Compatibility sound review](compat_sound_devices.md) already tracks Win32 creation, wave write, and native teardown failures.

| ID | Status | Test case |
|---|---|---|
| DU-P01 | MISSING | Pause an initialized closed device. Assert no wave call and unchanged device state. |
| DU-P02 | MISSING | Resume an initialized closed device. Assert no wave call and unchanged device state. |
| DU-P03 | MISSING | Play an initialized nonempty clip through an initialized closed device. Assert no wave reset or write and no borrowed playback state. |
| DU-P04 | MISSING | Stop an initialized closed device. Assert no native reset or state change. |
| DU-P05 | MISSING | Close a device that was initialized but never opened. Assert no native resources are released and normal open is still possible afterward. |
| DU-P06 | MISSING | Call open again with a valid spec while already open. Assert `FT_ERR_INVALID_STATE`, one live worker, and no new native open, event, or buffer acquisition. |
| DU-P07 | MISSING | Call play with a null clip while a valid clip has queued buffers. Assert the existing playback position, queued buffers and wave call counters are unchanged. |
| DU-P08 | MISSING | Play an initialized empty clip on an open idle device. Assert zero writes and a valid open device ready for later playback. |
| DU-P09 | MISSING | Pause an open device. Assert exactly one `waveOutPause` call with the original handle and no reset or release. |
| DU-P10 | MISSING | Resume an open device following a successful pause. Assert exactly one `waveOutRestart` call and preservation of the live device. |
| DU-P11 | MISSING | Close an opened device, clear observation counters, then call close again. Assert no duplicate release of the worker, events, headers or wave handle. |
| DU-P12 | STRENGTHEN | In `test_dumb_win32_audio_refills_from_completion_event_and_reuses_capacity`, explicitly initialize the receiver before public playback and verify that fixture-owned threads and handles are released at teardown. The corresponding second-header failure body belongs to existing-body correction CSD-S01 and should also initialize its receiver. |
| DU-P13 | MISSING | Through an `ft_sound_device &`, call `destroy()` on an open native mock device with a live worker. Verify the worker, events, buffers and wave handle are released before the receiver becomes destroyed. Reinitialize and open the same object. Current base destroy only clears the base mutex and state. |

The public methods distinguish closed state, in-progress close, and active playback. These tests use initialized receivers so the result is evidence of the playback state rather than a lifecycle guard. [Native implementation](../../Modules/Compatebility/Compatebility_dumb_sound_win32.cpp), [audio API](../../Modules/DUMB/README.md)

**Count.** 12 additional cases, including one lifecycle cleanup case and 11 ordinary cases, plus one existing-body correction. Closed controls refine the historical DU-O09 candidate. The existing invalid-spec case and CSD native fault cases retain their original counts.

An inherited move can leave the concrete source marked destroyed while its native worker remains active. Decide the open-device transfer contract before adding a positive move assertion. Whatever transfer policy is chosen needs to preserve an initialized owner for active resources and explicitly handle native teardown failures.
