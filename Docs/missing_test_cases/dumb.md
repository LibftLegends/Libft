# DUMB ownership / lifecycle census

[DUMB audio and WAV draft registrations](dumb_audio_drafts.md) are awaiting compilation and execution. The original audit follows.

Native Windows source and test-body census, 2026-12-07. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, the active `foundation_baseline.md`, the historical grouped ledger in `missing_test_case_count.md`, DUMB public API/source, and the complete lifecycle `FT_TEST` bodies.

## Proposed independent case

| ID | Status | Setup | Expected assertions / evidence |
|---|---|---|---|
| DUMB-OWN-01 | MISSING | On the supported native Windows test build, call `ft_create_sound_device()` without opening playback. Require a non-null result, assert `_initialised_state == FT_CLASS_STATE_INITIALISED`, and verify the returned object is present in the test-only CMA leak entries. Delete it and verify its pointer is absent from the leak entries afterward (or use an equivalent allocation-ownership snapshot if the harness reports it differently). | This prevents an always-failing factory from passing and checks observable release without touching audio hardware. The factory calls the Windows backend allocator (`Compatebility_dumb_sound_win32.cpp::cmp_create_sound_device`), returns the pointer, and `dumb_sound.cpp::ft_create_sound_device` initializes it. Test-build global `new` routes through `cma_malloc`; `CMA.hpp` exposes `cma_get_leak_entries`, so the allocation itself can be observed before and after `delete`. Existing `test_dumb_lifecycle.cpp` covers base lifecycle/move state but contains no factory ownership test. |

## Lifecycle census

The existing `test_dumb_lifecycle.cpp` contains direct lifecycle `FT_TEST` bodies for `ft_sound_device`, `ft_sound_clip`, and `ft_render_window`: destroy/reinitialize, destroyed-source copy/move propagation, self-move and self-initialize, destination state variants, thread-safety mutex transfer/failure (sound device), and repeated destroy / repeated initialize abort paths. Related files cover uninitialized-operation guards, clip load/move/copy allocation behavior, window shader callbacks, and mutex balance. The proposed factory case is the supported ordinary ownership gap recorded here; it does not reproduce an invalid-state access.

## Historical ledger relationship and retirements

The historical grouped ledger records DUMB lifecycle parents `DU-L01`–`DU-L12` and ordinary parents including `DU-O09` for device open/spec/backend failure. `DUMB-OWN-01` checks factory allocation, initialized construction, and caller deletion without opening a device; it is distinct from those lifecycle transitions and from `DU-O09`'s open/control behavior. No historical DUMB parent is retired, and no existing ledger alias for this exact factory ownership scenario was found. The narrower `foundation_baseline.md` does not cover DUMB; its published totals remain 69 MISSING / 8 PROVISIONAL / 11 DRAFTED.
