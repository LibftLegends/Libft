# CardGame command fields and retries

These 200 additional cases extend the command history tests beyond the
completed engine lifecycle checklist.

| File under Test/Test | Cases | Coverage |
| --- | ---: | --- |
| test_card_game_engine_field_draw.cpp | 70 | Draw and discard limits, unexpected card, source and target IDs |
| test_card_game_engine_field_choice.cpp | 54 | Choice IDs, expiry actor and results, effect fields and destination |
| test_card_game_engine_field_turn.cpp | 45 | End-turn fields and duplicate request IDs |
| test_card_game_engine_field_replay.cpp | 2 | Rejected draw events and retry at the same sequence |
| test_card_game_engine_retry.cpp | 29 | Action schemas 1 through 3, conflicting retries and original results |

The 169 command history cases start with a valid two-record import, then
change one field in the second record. Rejections must preserve the entire
serialized history. Accepted limits must change only the expected bytes.
The action cases advance the turn twice before retrying the first request,
so the original result and the current state are distinguishable.

Before the fix, 24 of the 171 field cases failed. Command log versions 3
through 13 and replay events accepted draws with a nonzero card ID or
target instance. Both readers now enforce the same restriction as live
command submission. Previously accepted histories containing these invalid
draws will fail validation.

Windows MinGW passed 200/200 focused tests and 1,636/1,636 with the combined
CardGame, scripting and CMA failure-controller filters. Both changed engine
files passed strict syntax checks without test flags.
