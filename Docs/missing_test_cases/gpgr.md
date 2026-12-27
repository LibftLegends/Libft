# GPGR missing-test census

**Eight shader and loader cases passed. All [39 window cases](gpgr_window_batch.md) also passed.** See the [GPGR shaders and loader results](gpgr_shader_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Windows source and registered `FT_TEST` body review, 2026-12-07. One independently runnable lifecycle/state gap is retained. No test, code, or build was changed or run. The review used the GPGR implementation and test bodies directly; fake GL function-pointer seams in `test_gpgr_shader.cpp` are existing test infrastructure, not raw object fixtures.

## Confirmed missing case

| ID | Status | Independent setup | Expected assertions / evidence |
|---|---|---|---|
| GPG-L01 | MISSING | Initialize source and destination `ft_gpu_shader` objects with the fake GL seam, then explicitly destroy the destination before `destination.move(source)`. | Assert success, destination ready, source no longer ready, and destination use targets the source program; destroying destination deletes that program exactly once. This exercises a destroyed destination (state 1), distinct from the existing uninitialized destination (state 0), without relying on `destroy()` from state 0. `ft_gpu_shader::move` accepts a destroyed destination and transfers the program/state. `test_gpgr_shader_move_transfers_program_and_state` moves into an uninitialized destination. `test_gpgr_shader_move_destroyed_source_replaces_destination` covers destroyed source into initialized destination, not initialized source into destroyed destination. |

## Historical grouped baseline and retirements

The full historical module entries are in [`missing_test_case_count.md`](../missing_test_case_count.md#gpgr). Its GPGR MISSING rows are GP-L08, GP-L09, GP-O05, and GP-O06. GP-L04 is marked COVERED: `test_gpgr_shader_move_transfers_program_and_state`, `test_gpgr_shader_move_replaces_destination`, the destroyed-source tests, and `test_gpgr_shader_self_move_is_noop` cover those named paths. Those bodies do not cover GPG-L01's destroyed destination state.

- Retired exact historical MISSING parents: **none**. GPG-L01 is an additional state pairing, not a retirement of GP-L08, GP-L09, GP-O05, or GP-O06.
