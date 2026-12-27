# Compatebility native sound devices

See the [sound device results](compat_sound_batch.md) for current Compatebility test coverage.

This review adds **30 ordinary MISSING cases** and **one existing-body correction**. The DUMB public factory and base lifecycle tests retain their existing counts. No historical MISSING rows are retired.

The [Windows](../../Modules/Compatebility/Compatebility_dumb_sound_win32.cpp), [ALSA](../../Modules/Compatebility/Compatebility_dumb_sound_linux_alsa.cpp), and [CoreAudio](../../Modules/Compatebility/Compatebility_dumb_sound_macos_coreaudio.cpp) adapters were matched to the [Windows playback tests](../../Test/Test/test_dumb_sound_win32_playback.cpp), the [standalone CoreAudio check](../../Test/Efficiency/Standalone/check_macos_coreaudio_offline.cpp), and the [DUMB ownership audit](dumb.md). Use scoped device shims and fixture clips that outlive playback. Linux and macOS cases have source and test-body evidence only under the current Windows-only execution requirement.

## Windows event-driven playback

The existing tests replace selected wave calls in a test instance of the production implementation and use a real Windows worker and events. They cover successful refill, short final chunks, replay from the beginning, and rollback after the second header preparation fails. For new allocation and event cases, verify the specific operation and use a bounded fixture rather than requiring an audio device.

| ID | Test and assertion |
|---|---|
| CSD-01 | Reject a null spec before making any Win32 or wave calls. Assert invalid argument. |
| CSD-02 | Supply otherwise valid positive fields that exceed the Windows PCM byte-rate limit. Assert out-of-range before any resources are acquired. |
| CSD-03 | Fail creation of the completion event, with a successful stop-event creation. Assert I/O status and release of the acquired stop event. |
| CSD-04 | Fail creation of the stop event after successful completion-event creation. Assert I/O status and release of the acquired completion event. |
| CSD-05 | Deny just the wave-header array allocation after both events exist. Assert no-memory and release of any sample array and both events. |
| CSD-06 | Deny just the sample-array allocation after headers are allocated. Assert no-memory and release of the header array and both events. |
| CSD-07 | Fail `waveOutOpen` after events and arrays exist. Assert I/O status, release of all acquired resources, and no header prepare. |
| CSD-08 | Fail the first header preparation. Assert I/O status, no unprepare of an unowned header, and exactly one device close. |
| CSD-09 | Fail worker creation after both headers are prepared. Assert I/O status, both headers unprepared once, device released, and reopening succeeds after the failure is cleared. |
| CSD-10 | Fail the first write through a valid, opened device. Assert the queued flag is false, the position does not advance, and no further buffer is submitted for that play attempt. |
| CSD-11 | Make reset fail on an opened device with queued buffers during `stop()`. Assert submitted headers remain accounted for and a repeat stop can retry the native reset. |
| CSD-12 | Fail one unprepare during explicit close. Assert still-owned resources stay live, then restore the native call and verify a second close resumes release without unpreparing a previously released header. |

**CSD-S01** extends the existing second-header failure body to verify it unprepares the first header by identity and clears both events, both arrays, and the device pointer. The current body checks the unprepare count and only a subset of the fields.

Verify the shutdown contract when stop signaling or the worker wait fails. The Windows close path ignores both return values and proceeds assuming the worker exited. Reset, unprepare, and device-close errors can also leave resources for a later explicit close, which may be unavailable when the destructor is the caller.

## Linux ALSA playback

Script native hardware configuration, writes, and worker calls. For playback loop cases verify actual sample offset and frame count. A fake device should report deterministic progress independent of sound hardware.

| ID | Test and assertion |
|---|---|
| CSD-13 | Fail `snd_pcm_open`. Assert I/O status, no configuration calls, and an unopened object. |
| CSD-14 | Fail hardware parameter application after all parameter setters succeed. Assert the acquired device closes exactly once and is never published. |
| CSD-15 | Return a negotiated period of zero after successful parameter setters. Assert I/O status, device close, and no hardware parameter application. |
| CSD-16 | Fail native playback thread creation after opening the PCM. Assert current clip is cleared, stop does not join that failed creation, and retry can play. |
| CSD-17 | Return a short positive write followed by completion. Assert frame count shrinks and the sample pointer advances by the exact completed frames. |
| CSD-18 | Report a write error, successful recovery, and a successful retry. Assert the retried write starts at the same sample pointer and frame count. |
| CSD-19 | Report a write error followed by failed recovery. Assert the worker stops without another write. |
| CSD-20 | Report zero frames written while frames remain. Assert the worker returns without looping or moving the cursor. |

ALSA stop joins the playback thread without first requesting cancellation of the write loop. Confirm whether stop promises prompt interruption or waits for playback to drain. The backend factory uses throwing allocation while Windows uses nothrow allocation. The public factory's failure semantics should be made consistent before adding cross-platform allocation assertions.

## macOS CoreAudio playback

The standalone check is evidence for offline render/replay behavior under its special run-loop setup. It is not a registered test of allocation, enqueue, or device shutdown errors. Drive queue calls from an isolated shim with known buffer capacities and use initialized clips.

| ID | Test and assertion |
|---|---|
| CSD-21 | Fail `AudioQueueNewOutput` and assert I/O status, no buffer allocation, and no published queue. |
| CSD-22 | Fail the first queue buffer allocation after queue creation. Assert no-memory and immediate disposal of that queue. |
| CSD-23 | Allocate the first queue buffer and fail the second. Assert the partial queue is disposed and neither buffer is published. |
| CSD-24 | Provide a clip with fewer bytes than one full frame. Assert no enqueue or start. |
| CSD-25 | Provide a clip ending with a partial frame. Assert the enqueued data stops at the last complete frame. |
| CSD-26 | Fail the first buffer enqueue after preparing the clip. Assert the queue never starts and successful stop resets the cursor and clip state. |
| CSD-27 | Allow initial enqueue, then fail queue start. Assert refill is disabled, successful stop clears clip state, and the device is not running. |
| CSD-28 | Fail stopping an active queue. Assert refill is disabled while clip state is retained, and a second successful stop clears the state. |
| CSD-29 | Invoke a fixture callback after refill is disabled. Assert it neither enqueues nor changes playback position. |
| CSD-30 | Call back after all complete frames have been submitted. Assert the refill path asks the queue to drain without an immediate stop and without queuing an empty buffer. |

All three playback backends borrow clip storage while native playback or refilling can still be active. Clarify clip lifetime and mutation requirements for callers. Keep backend-specific lifecycle guards and failure propagation open where the native methods currently return void.
