# DUMB audio lifecycle and clip-argument follow-up

[DUMB playback draft registrations](dumb_playback_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB audio and WAV draft registrations](dumb_audio_drafts.md) are awaiting compilation and execution. The original audit follows.

This inventory covers the public lifecycle contract of `ft_sound_clip` and the `ft_sound_device` base, plus the Win32 playback boundary where a clip is consumed. The platform backend skeleton exemption in [AGENTS.md](../../AGENTS.md) applies to `ft_sound_device_win32` while it remains a thin adapter; it does not exempt the DUMB base classes or authorize bypassing a clip's lifecycle guard before use.

Existing bodies were reconciled in [test_dumb_lifecycle.cpp](../../Test/Test/test_dumb_lifecycle.cpp), [test_dumb_sound_clip_uninitialized_abort.cpp](../../Test/Test/test_dumb_sound_clip_uninitialized_abort.cpp), [test_dumb_sound_device_uninitialized_abort.cpp](../../Test/Test/test_dumb_sound_device_uninitialized_abort.cpp), [test_dumb_sound_clip_move.cpp](../../Test/Test/test_dumb_sound_clip_move.cpp), and [test_dumb_sound_win32_playback.cpp](../../Test/Test/test_dumb_sound_win32_playback.cpp). The two Win32 playback bodies currently cover refill/reuse and prepare-failure cleanup. This inventory does not repeat WAV/stream cases, factory allocation cases, CSD native fault cases, or playback controls already listed in [dumb_playback_followup.md](dumb_playback_followup.md).

Each row is one independently runnable test body. Suggested tests use local deterministic fixtures; Win32 playback rows use the existing waveOut mock. No physical audio device is needed.

| ID | Status | Test case |
|---|---|---|
| DUMB-AL-C01 | MISSING | On a destroyed clip, call `get_data()` and assert lifecycle abort. |
| DUMB-AL-C02 | MISSING | On a destroyed clip, call `get_size()` and assert lifecycle abort. |
| DUMB-AL-C03 | MISSING | On a destroyed clip, call `get_spec()` and assert lifecycle abort. |
| DUMB-AL-C04 | MISSING | On a destroyed clip, call `enable_thread_safety()` and assert lifecycle abort. |
| DUMB-AL-C05 | MISSING | On a destroyed clip, call `disable_thread_safety()` and assert lifecycle abort. |
| DUMB-AL-C06 | MISSING | On a destroyed clip, call `is_thread_safe()` and assert lifecycle abort. |
| DUMB-AL-D01 | MISSING | On a destroyed device, call `enable_thread_safety()` and assert lifecycle abort. |
| DUMB-AL-D02 | MISSING | On a destroyed device, call `disable_thread_safety()` and assert lifecycle abort. |
| DUMB-AL-D03 | MISSING | On a destroyed device, call `is_thread_safe()` and assert lifecycle abort. |
| DUMB-AL-S01 | MISSING | Copy-initialize a distinct clip from an uninitialized source and assert lifecycle abort before destination state is changed. |
| DUMB-AL-S02 | MISSING | Move-initialize a distinct clip from an uninitialized source and assert lifecycle abort before destination state is changed. |
| DUMB-AL-S03 | MISSING | Copy-initialize a distinct device from an uninitialized source and assert lifecycle abort before destination state is changed. |
| DUMB-AL-S04 | MISSING | Move-initialize a distinct device from an uninitialized source and assert lifecycle abort before destination state is changed. |
| DUMB-AL-CC01 | MISSING | Copy-initialize an uninitialized clip destination from a populated initialized clip; assert independent sample storage, equal bytes/size/spec values, and unchanged source. |
| DUMB-AL-CC02 | MISSING | Copy-initialize a destroyed clip destination from a populated initialized clip; assert independent sample storage, equal bytes/size/spec values, and unchanged source. |
| DUMB-AL-CC03 | MISSING | Copy-initialize an initialized clip destination from a populated initialized clip; assert replacement contents and unchanged source. |
| DUMB-AL-CD01 | MISSING | Copy-initialize an uninitialized device destination from an initialized device; assert success and both objects remain usable/initialized. |
| DUMB-AL-CD02 | MISSING | Copy-initialize a destroyed device destination from an initialized device; assert success and both objects remain usable/initialized. |
| DUMB-AL-CD03 | MISSING | Copy-initialize an initialized device destination from an initialized device; assert success and both objects remain usable/initialized. |
| DUMB-AL-MC01 | MISSING | Move-initialize an uninitialized clip destination from an initialized clip with deterministic sample data; assert sample ownership transfer and a usable initialized source afterward. |
| DUMB-AL-MC02 | MISSING | Move-initialize a destroyed clip destination from an initialized clip with deterministic sample data; assert sample ownership transfer and a usable initialized source afterward. |
| DUMB-AL-MD01 | MISSING | Move-initialize an uninitialized device destination from an initialized device with thread safety enabled; assert the documented base mutex transfer, source destroyed state, and successful source reinitialization. |
| DUMB-AL-MD02 | MISSING | Move-initialize a destroyed device destination from an initialized device with thread safety enabled; assert the documented base mutex transfer, source destroyed state, and successful source reinitialization. |
| DUMB-AL-XC01 | MISSING | Call `clip_destination.move(clip_source)` with both clips initialized and distinct; assert sample/spec transfer, source reset, and both expected lifecycle states. |
| DUMB-AL-XD01 | MISSING | Call `device_destination.move(device_source)` with both devices initialized and thread safety enabled; assert base mutex transfer and source state. |
| DUMB-AL-DC01 | MISSING | Copy-initialize an initialized clip destination from a destroyed clip source; assert successful propagation to destroyed destination and cleared clip resources. |
| DUMB-AL-DC02 | MISSING | Move-initialize an initialized clip destination from a destroyed clip source; assert successful propagation to destroyed destination and cleared clip resources. |
| DUMB-AL-DD01 | MISSING | Copy-initialize an initialized device destination from a destroyed device source; assert successful propagation to destroyed destination. |
| DUMB-AL-DD02 | MISSING | Move-initialize an initialized device destination from a destroyed device source; assert successful propagation to destroyed destination. |
| DUMB-AL-W01 | MISSING | In the native mock, open a device, queue a valid clip, then call `play()` with a distinct uninitialized clip. Assert the lifecycle abort occurs before `waveOutReset`, any new write, or loss of queued playback state. |
| DUMB-AL-W02 | MISSING | In the native mock, open a device, queue a valid clip, destroy a second clip, then call `play()` with that destroyed clip. Assert the lifecycle abort occurs before `waveOutReset`, any new write, or loss of queued playback state. |
| DUMB-AL-W03 | MISSING | Pass a non-null uninitialized clip to `play()` on an initialized closed device. Assert the clip argument guard runs before the closed-state early return. |
| DUMB-AL-W04 | MISSING | Pass a non-null explicitly destroyed clip to `play()` on an initialized closed device. Assert the clip argument guard runs before the closed-state early return. |
| DUMB-AL-C07 | MISSING | Call `load_wav()` on a destroyed clip with a valid fixture path. Require lifecycle abort before open. |
| DUMB-AL-C08 | MISSING | Call explicit `ft_sound_clip::move()` from a destroyed source into a distinct live destination. Require destroyed-state propagation and release of its previous clip. |
| DUMB-AL-D04 | MISSING | Call explicit `ft_sound_device::move()` from a destroyed source into a distinct initialized closed destination. Require destroyed-state propagation and release of its previous base mutex. |

For W01 and W02, use an isolated native Windows death fixture or an equivalent abort catcher that can observe mock counters after abort. The asserted preflight order follows the base lifecycle and “valid before use” contract: the current `play()` path takes the playback lock and calls `reset_playback()` before `get_size()`, whose clip guard aborts. The current order can therefore reset active playback before the guard fires. Do not rely on a signal catcher that leaves the playback lock held or obscures the counter observations.

## Base receiver state at the public playback boundary

Call through an `ft_sound_device &` bound to the native mock. The adapter can use its inherited lifecycle state. Keep destructor cleanup callable internally without a public abort. For `open` use a valid PCM spec, and for `play` pass an initialized clip. Each row asserts termination at the receiver guard before any native work.

| ID | Status | Test case |
|---|---|---|
| DUMB-AL-R01 | MISSING | Open a fresh device. |
| DUMB-AL-R02 | MISSING | Open an explicitly destroyed device. |
| DUMB-AL-R03 | MISSING | Close a fresh device through the public API. |
| DUMB-AL-R04 | MISSING | Close an explicitly destroyed device through the public API. |
| DUMB-AL-R05 | MISSING | Pause a fresh device. |
| DUMB-AL-R06 | MISSING | Pause an explicitly destroyed device. |
| DUMB-AL-R07 | MISSING | Play a valid clip on a fresh device. |
| DUMB-AL-R08 | MISSING | Play a valid clip on an explicitly destroyed device. |
| DUMB-AL-R09 | MISSING | Stop a fresh device. |
| DUMB-AL-R10 | MISSING | Stop an explicitly destroyed device. |

The null-clip playback case is DU-P07. Active-device cleanup through base `destroy()` is DU-P13. Those cases and the native backends' optional skeleton requirements are tracked elsewhere.

## Exact initialization and transfer failures

| ID | Status | Test case |
|---|---|---|
| DUMB-AL-F01 | MISSING | Fail the specification allocation in direct clip initialization. Verify no-memory, destroyed state, no published pointer and successful same-object retry. |
| DUMB-AL-F02 | MISSING | Fail the destination specification allocation during clip copy initialization. Verify no sample copying, destroyed destination and unchanged source before retry. |
| DUMB-AL-F03 | MISSING | Fail the specification allocation in the clip rvalue initializer with a fresh destination. Assert no sample transfer and destroyed destination before successful retry. |
| DUMB-AL-F04 | MISSING | Fail the specification allocation during explicit clip move into a fresh destination. Assert no sample transfer and destroyed destination before retry via the same entry point. |
| DUMB-AL-F05 | MISSING | Fail the copy path's source mutex acquisition after destination specification allocation. Assert the exact error, destroyed destination including specification release, and intact source. |
| DUMB-AL-F06 | MISSING | Fail source mutex acquisition during explicit move to an initialized destination. Assert the exact error, destroyed destination including specification release, and intact source buffer. |
| DUMB-AL-F07 | MISSING | Fail clip mutex-object allocation in `enable_thread_safety()`. Verify no-memory, no mutex attached and successful retry. |
| DUMB-AL-F08 | MISSING | Fail native clip mutex setup after candidate allocation. Verify exact result, candidate release and successful retry. |
| DUMB-AL-F09 | MISSING | Fail device mutex-object allocation in `enable_thread_safety()`. Verify no-memory, no mutex attached and successful retry. |
| DUMB-AL-F10 | MISSING | Fail native device mutex setup after candidate allocation. Verify exact result, candidate release and successful retry. |
| DUMB-AL-F11 | STRENGTHEN | In `test_dumb_sound_clip_copy_allocation_failure_preserves_source`, observe successful destination spec allocation and a denied sample allocation. Verify the specification allocation has been released before retry. |

## Reconciliation and counts

The initialized-source move-to-initialized transfer path is already exercised through `initialize(T&&)` for clips in `test_dumb_sound_clip_move_reuses_destination_spec_and_transfers_samples` and devices in `test_dumb_sound_device_initialize_move_transfers_mutex`; the new X rows cover the separately public `move()` call. Existing lifecycle tests cover self operations, uninitialized/destroyed destination moves, no-op destroy, and initialize-twice aborts. They do not prove successful distinct-source copy initialization, the full receiver-state matrix, or destroyed-state access guards.

The positive tests for copy/move from destroyed sources are present, but their `dumb_expect_sigabrt()` result is not a valid success/status oracle; the root inventory tracks those six existing-body corrections separately. They are not included as new cases here. The clip allocation-failure body already asserts failed copy cleanup and source preservation.

**Count.** 56 additional lifecycle or argument-state cases and one existing-body correction. Use [the native child fixture](errno_diagnostic_cases.md) for all abort assertions and the existing recursive-mutex hooks for targeted setup failures.
