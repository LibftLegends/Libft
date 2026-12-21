# CardGame replay regression batch

The 112 registrations below cover the replay rows in cardgame_replay_resolution_followup.md. The test count includes variants of overlapping requirements. The historical inventory is unchanged.

| Test file under Test/Test | Cases | Coverage |
|---|---:|---|
| test_card_game_replay_guards.cpp | 29 | Fresh and destroyed receivers, repeated initialization and destruction, inactive engine arguments |
| test_card_game_replay_event_validation.cpp | 36 | Command fields, ordering, private data bounds, results, accessors and projection |
| test_card_game_replay_legacy_formats.cpp | 32 | Versions 1 through 11 in memory and on disk, result fields, record order, invalid headers, record lengths and checksums |
| test_card_game_replay_rollback.cpp | 15 | Allocation denial, retry, exact serialization limits, engine state and destroyed output owners |

The legacy fixtures use fixed field offsets with a separately computed checksum. Version 3 checks the implied one-card draw. Version 10 checks the migration of the effect destination from the draw field. Invalid layout cases have a valid checksum so that they exercise parsing.

The initial replay selection passed 10/38. Public replay operations now check receiver state before reading fields, and replay_into validates the engine before the empty-session shortcut or allocation. Fresh destroy preserves the fresh state. Loading, deserialization and projection still produce initialized outputs. The abort fixture checks signals and observable state. Test builds suppress the exact diagnostic text.

Final Windows MinGW selection with FT_TEST_NAME_FILTER=test_card_game_ and FT_TEST_HIDE_SUCCESSFUL=1 passed 857/857, including 745 earlier cases. The production replay source also passed a warnings-as-errors syntax check without LIBFT_TEST_BUILD. Other platforms and the full Libft suite were not run for this batch.
