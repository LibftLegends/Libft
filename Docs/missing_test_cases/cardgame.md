# CardGame lifecycle / ownership census

**Current status**  CG-LIFE-01 is implemented. See the [CardGame tracker](cardgame_module_review.md) for all five earlier cases and the six completed checklists.

Native Windows source and test-body census, 2026-12-07. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, the active `foundation_baseline.md`, the historical grouped ledger in `missing_test_case_count.md`, CardGame lifecycle implementation, and relevant `FT_TEST` bodies.

## Completed independent case

| ID | Status | Setup | Expected assertions / evidence |
|---|---|---|---|
| CG-LIFE-01 | IMPLEMENTED | Start a match, add a card with an explicit instance ID and move the live engine into itself. | [test_card_game_engine_transfer_live_self_move](../../Test/Test/test_card_game_engine_transfer_guards.cpp) checks success, unchanged hash, the next draw and destruction. |

## Historical ledger relationship and retirements

The grouped historical ledger has CardGame lifecycle parents `CARDGAME-L01`–`L17`, including `CARDGAME-L02` for transfer between distinct engines. `CG-LIFE-01` is a separate self-alias state transition: it does not duplicate or retire `CARDGAME-L02` or another historical grouped parent. The historical ledger and its atomic reconciliation keep their existing rows unchanged. The narrower `foundation_baseline.md` does not cover CardGame and its published totals remain 69 MISSING / 8 PROVISIONAL / 11 DRAFTED.
