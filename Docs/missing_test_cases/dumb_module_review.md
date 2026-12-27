# DUMB broader review

[DUMB playback draft registrations](dumb_playback_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB rendering draft registrations](dumb_render_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB console, controls and files draft registrations](dumb_io_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB audio and WAV draft registrations](dumb_audio_drafts.md) are awaiting compilation and execution. The original audit follows.

The inventory matches the public DUMB wrappers, audio and render owners, and lifecycle arguments to registered test bodies. Each missing case is a separate registration. Native adapter internals are counted under Compatibility.

| Checklist | Additional missing cases | Existing-body corrections |
|---|---:|---:|
| [WAV loader and sound factory](dumb_wav_followup.md) | 32 | 2 |
| [Public playback](dumb_playback_followup.md) | 12 | 1 |
| [Console, file I/O and controls](dumb_console_io_controls_followup.md) | 25 | 0 |
| [Render window lifecycle and operations](dumb_render_followup.md) | 42 | 0 |
| [Destroyed-source tests](#destroyed-source-test-corrections) | 0 | 6 |
| [Audio lifecycle and playback arguments](dumb_audio_lifecycle_followup.md) | 56 | 1 |
| **Broader review additions** | **167** | **10** |

**DUMB has completed broader source and registered-test review.** The original [ownership audit](dumb.md) and [ordinary follow-up](dumb_cardgame_followup.md#dumb--selected-ordinary-cases) contribute six independent missing cases, for **173 missing cases and ten existing-body corrections**.

- Use the native child fixture for new lifecycle abort cases. The older registered bodies get Windows signal compatibility from the test support header. [Render review](dumb_render_followup.md)
- Playback can reset the active clip before checking the incoming clip state. Require the argument guard before the reset or the closed-device early return. A sound device can also currently be explicitly destroyed while its native worker remains open. Test resource release through the public base reference and verify reopening after initialization. The contract for moving an open device remains held. [Public playback](dumb_playback_followup.md)
- Distinguish reject-before-publication from a read, seek, allocation or close failure after temporary state exists. The rejected-WAV and sparse allocation bodies need to assert the failure stage and old clip preservation immediately. [WAV loader and sound factory](dumb_wav_followup.md)
- Keep fake platform creation separate from real window setup. The owner-level depth-allocation case should prove that successful native creation is undone when the owner cannot allocate depth storage. [Render window lifecycle and operations](dumb_render_followup.md)

Production changes and Windows execution follow completion of the full inventory.

## Destroyed source test corrections

These six registered positive tests expect the signal helper to return zero. The helper also returns zero if setup, capture, or restoration fails, so a failed fixture can pass without checking propagation. Replace each positive body with direct status and lifecycle assertions. Initialize and destroy the source with checked results, verify the destination ends destroyed, and observe destruction and reinitialization of the resulting state. [Existing DUMB lifecycle bodies](../../Test/Test/test_dumb_lifecycle.cpp)

| ID | Status | Existing registration |
|---|---|---|
| DU-LS01 | STRENGTHEN | `test_dumb_sound_clip_initialize_copy_from_destroyed_source_succeeds` |
| DU-LS02 | STRENGTHEN | `test_dumb_sound_clip_initialize_move_from_destroyed_source_succeeds` |
| DU-LS03 | STRENGTHEN | `test_dumb_sound_device_initialize_copy_from_destroyed_source_succeeds` |
| DU-LS04 | STRENGTHEN | `test_dumb_sound_device_initialize_move_from_destroyed_source_succeeds` |
| DU-LS05 | STRENGTHEN | `test_dumb_render_window_initialize_copy_from_destroyed_source_succeeds` |
| DU-LS06 | STRENGTHEN | `test_dumb_render_window_initialize_move_from_destroyed_source_succeeds` |
