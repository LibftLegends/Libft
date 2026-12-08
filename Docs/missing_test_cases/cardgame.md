# CardGame lifecycle / ownership census

Native Windows source and test-body census, 2026-12-07. Documentation only; no tests/builds run. Reviewed `Libft/AGENTS.md`, the active `foundation_baseline.md`, the historical grouped ledger in `missing_test_case_count.md`, CardGame lifecycle implementation, and relevant `FT_TEST` bodies.

## Proposed independent case

| ID | Status | Setup | Expected assertions / evidence |
|---|---|---|---|
| CG-LIFE-01 | MISSING | Initialize one `card_game_engine`, populate at least one card/deck or zone, capture its state hash, then call `engine.move(engine)`. | Assert success, unchanged state hash and continued usability, then destroy. `card_game_engine::move` has an explicit `this == &other` success branch (`Modules/CardGame/card_game_core.cpp`); `test_card_game_engine_move_preserves_live_state_and_zone_growth` exercises distinct source/destination only. No CardGame `FT_TEST` self-move body found. This is a safe ordinary self-ownership/state case. |

## Historical ledger relationship and retirements

The grouped historical ledger has CardGame lifecycle parents `CARDGAME-L01`–`L17`, including `CARDGAME-L02` for transfer between distinct engines. `CG-LIFE-01` is a separate self-alias state transition: it does not duplicate or retire `CARDGAME-L02` or another historical grouped parent. The historical ledger and its atomic reconciliation keep their existing rows unchanged. The narrower `foundation_baseline.md` does not cover CardGame and its published totals remain 69 MISSING / 8 PROVISIONAL / 11 DRAFTED.
