# CardGame snapshot and delta failure tests

This batch covers CSF-01 through CSF-14 in cardgame_snapshot_fault_followup.md. The 65 new registrations include additional allocation stages. The existing event-copy failure test in test_card_game_snapshot_transaction.cpp now starts with an owned event, verifies the second allocation was denied at the expected size, checks cleanup before controller reset and confirms two successful captures after failure.

| File under Test/Test | New cases | Boundaries |
|---|---:|---|
| test_card_game_engine_snapshot_capture.cpp | 18 | Snapshot and delta publication, each at nine allocation stages (CSF-01 to CSF-07 and CSF-11) |
| test_card_game_engine_snapshot_application.cpp | 35 | Snapshot and delta before-state capture, eight decode allocations and nine post-decode rollback allocations (CSF-09, CSF-10 and CSF-12) |
| test_card_game_engine_snapshot_serialization.cpp | 12 | Nine capture allocations, final wire allocation and two null outputs (CSF-08, CSF-13 and CSF-14) |

The shared fixture queues a host intent through a callback, leaves a second event pending and populates the zone, resource pool, unit, allowance, choice and usage limit records. Each failure checks the allocation ordinal and requested size, with zero tracked allocations left before controller teardown. The ordinals depend on this capture order. Application tests compare the state hash and serialized bytes after failure, then verify the target hash on retry.

Windows MinGW passed 66/66 focused checks and 1,029/1,029 with the test_card_game_, test_scripting_ and test_cma_failure_controller_ filters together. The focused run is included in the combined count. No production changes were required for this batch.
