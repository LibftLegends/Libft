# DUMB ordinary and CardGame lifecycle follow-up

[DUMB playback draft registrations](dumb_playback_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB console, controls and files draft registrations](dumb_io_drafts.md) are awaiting compilation and execution. The original audit follows.

[DUMB audio and WAV draft registrations](dumb_audio_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and `FT_TEST` body review, 2026-12-07. Documentation only: no tests, builds, or source changes. This follow-up validates selected children of the historical grouped rows in [`missing_test_case_count.md`](../missing_test_case_count.md). Unresolved grouped parents remain pending full expansion and contract reconciliation.

## DUMB — selected ordinary cases

| Case | Status | Independent setup and assertions | Source/body evidence and historical relationship |
|---|---|---|---|
| DU-O06-RIFF-SHORT | MISSING | Start with a valid small WAV clip loaded; change only the RIFF declared length so the declared range excludes the data chunk; assert `FT_ERR_INVALID_ARGUMENT` and the existing clip's sample pointer/spec/bytes remain unchanged. | `dumb_wav_find_payload` scans only through `riff_end` and requires both format and data payload. `test_dumb_sound_clip_load_wav_rejects_truncated_or_unsupported_reloads` covers a physically truncated input, not actual bytes extending beyond a too-short declared RIFF range. Maps to atomic proposal `test_dumb_wav_inconsistent_riff_size`. This is a fixed-fixture format rejection and clip-preservation check, not an overflow or unsafe-input reproduction. Other malformed forms in DU-O06 remain open. |
| DU-O07-ZERO-CHANNELS | MISSING | Start with a valid small WAV clip loaded; change its channel count to zero; assert `FT_ERR_INVALID_ARGUMENT` and preserve existing samples/spec. | `dumb_wav_find_payload` rejects `channels == 0`. The existing reload body checks 8-bit unsupported input and malformed data length, not zero channels. Maps to atomic proposal `test_dumb_wav_channel_rate_bit_depth_boundaries`. This is a normal unsupported-format rejection with a fixed fixture. Retain the wider DU-O07 parent for remaining boundaries. |
| DU-O09-INVALID-SPEC | MISSING | On the Windows playback test fixture with mocked `waveOut*` calls, call backend `open` with an invalid spec (for example zero channels); assert `FT_ERR_INVALID_ARGUMENT`, no mocked waveOut call, and no opened device/resources. | `ft_sound_device_win32::open` validates null/nonpositive frequency, channels, and samples before taking the lock or creating resources. `test_dumb_sound_win32_playback.cpp` includes deterministic waveOut mocks but only exercises successful open and prepare failure. Maps to atomic proposal `test_dumb_sound_device_invalid_spec`; controls-before-open/backend-open failure remain separate. No audio device is required. |
| DU-O13-IS-DOWN-COUNT | MISSING | Call `ft_dumb_control_is_down(FT_DUMB_CONTROL_COUNT)`; assert `FT_FALSE`. | The public query returns false when `control >= FT_DUMB_CONTROL_COUNT`. Existing `test_dumb_controls_pressed_tracks_down_transitions` uses valid `JUMP` values and does not assert this invalid-enumerator path. No cast below the enum's minimum is used. |
| DU-O13-WAS-PRESSED-COUNT | MISSING | Call `ft_dumb_control_was_pressed(FT_DUMB_CONTROL_COUNT)`; assert `FT_FALSE`. | Same upper-bound guard, independently exercised through the second public query. No negative enum conversion is used. Together, these two children fully replace the narrow historical DU-O13 scope. |

### Existing behavior credited; broader parents retained

- DU-O08's binary/empty file round-trip candidate is covered by `test_dumb_io_read_file_preserves_binary_and_empty_files`, which asserts write/read success, exact binary content, and empty-file null/zero result. Keep DU-O08 for its untested open/write error cases.
- DU-O10's invalid descriptor candidate is covered by `test_dumb_render_mutex_is_recursive_and_balanced`, which passes zero dimensions/null title and asserts `FT_ERR_INVALID_ARGUMENT`. Keep DU-O10 for partial native-create failure/retry; its deterministic platform seam remains unresolved.
- DU-O06, DU-O07, and DU-O09 each include behavior beyond the selected case above; retain those grouped parents. Backend open-failure and native render-create failures remain provisional where the historical ledger says so.

**DUMB count effect:** 5 selected MISSING ordinary cases are supported (three cases already enumerated in the atomic proposal list plus the two distinct DU-O13 method cases). Retire the single narrow DU-O13 grouped parent and replace it with its two independently runnable method cases. If the three selected atomic children are imported as unique cases, the resulting grouped-ledger delta is **+4 ordinary MISSING** (five children minus one retired parent). Do not duplicate the three existing atomic candidates. DU-O06/07/09 parents stay open for their remaining scenarios; no unrelated DUMB parent is retired.

## CardGame — lifecycle rows and contract conflicts

The [CardGame tracker](cardgame_module_review.md) records the current status. The five previously held method probes now have destroyed-receiver abort tests in the follow-up checklists and add no separate cases.

| Child | Status | Independent setup and assertions | Source/body evidence |
|---|---|---|---|
| CARDGAME-L04a | IMPLEMENTED | On a default engine, call `destroy()` twice; assert each returns success and the engine remains uninitialized. | Verified in `test_card_game_engine_transfer_default_destroy` during the [1,000-test batch](game_cardgame_1000_implementation_batch.md). |
| CARDGAME-L12a | IMPLEMENTED | Initialize a resolution stack, destroy twice, assert both return success. | Resolution stack teardown checks both calls, state and storage. |
| CARDGAME-L13a | IMPLEMENTED | Initialize a replay, destroy twice; assert both returns are success, `_event_count == 0U`, and state is DESTROYED. | Verified in `test_card_game_replay_destroy_twice` during the [1,000-test batch](game_cardgame_1000_implementation_batch.md). |
| CARDGAME-L14a | IMPLEMENTED | Initialize a collection engine, destroy twice; assert both returns are success, `_set_entry_count == 0U`, `_product_count == 0U`, and state is DESTROYED. | Verified in `test_card_game_collection_engine_destroy_twice` during the [1,000-test batch](game_cardgame_1000_implementation_batch.md). |
| CARDGAME-L12b | COVERED | Require an abort when calling push on a destroyed owner. | See `test_card_game_resolution_stack_push_destroyed`. |
| CARDGAME-L12c | COVERED | Require an abort when calling pop_next on a destroyed owner. | See `test_card_game_resolution_stack_pop_next_destroyed`. |
| CARDGAME-L13b | COVERED | Require an abort when calling get_event on a destroyed owner. | See `test_card_game_replay_get_event_destroyed`. |
| CARDGAME-L13c | COVERED | Require an abort when calling append on a destroyed owner. | See `test_card_game_replay_append_destroyed`. |
| CARDGAME-L14b | COVERED | Require an abort when calling get_collection on a destroyed owner. | See `test_card_game_collection_engine_get_collection_destroyed`. |

## Original audit accounting

The accepted destroy cases are already among the atomic children CARDGAME-L04a/b, L12a, L13a, and L14a; this review deduplicates L04a/b because both test the same uninitialized-to-uninitialized no-op. L12b/c, L13b/c, and L14b stay held. Existing CARDGAME-L02 move remains distinct.

**CardGame count effect:** retire only historical `CARDGAME-L04`, replacing it with one accepted destroy case (net 0 for that parent). Keep `CARDGAME-L12`, `L13`, and `L14` open for their held method scopes while adding one accepted destroy case under each: **+3 lifecycle MISSING net**. Five post-destroy method cases are held and add no count.

## Original combined count effect

The supported ordinary source yields **5 DUMB MISSING child cases** and a **+4 ordinary MISSING net** if the three reviewed atomic children are imported uniquely and DU-O13 is replaced by its two children. CardGame yields **4 accepted lifecycle children**: retire one parent (`CARDGAME-L04`), keep three parents open, and add **+3 net lifecycle MISSING**; five method probes remain held due unresolved guard-contract conflict. No DUMB parent beyond DU-O13 is retired. The baseline and historical count files remain unchanged pending owner reconciliation.
