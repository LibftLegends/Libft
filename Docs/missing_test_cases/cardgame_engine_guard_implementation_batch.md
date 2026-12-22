# CardGame engine lifecycle regression batch

The 207 tests under `test_card_game_engine_guard_` cover CGE-001 through
CGE-206 in [the engine checklist](cardgame_engine_guard_followup.md)
and one live control. The second batch below completes CGE-207 through CGE-247.

| Checklist range | Test file under Test/Test |
| --- | --- |
| CGE-001 through CGE-044 | test_card_game_engine_registration_guards.cpp |
| CGE-045 through CGE-074 | test_card_game_engine_resources_guards.cpp |
| CGE-075 through CGE-126 and live play | test_card_game_engine_actions_guards.cpp |
| CGE-127 through CGE-148 | test_card_game_engine_zones_guards.cpp |
| CGE-149 through CGE-182 | test_card_game_engine_deck_guards.cpp |
| CGE-183 through CGE-206 | test_card_game_engine_stats_guards.cpp |

Each pair exercises a fresh engine and an engine explicitly destroyed after
starting a two-player match. The live control plays a creature from hand
and directly, then verifies both reached the board. CGE-017 and CGE-018
preserve successful callback removal during teardown.

Before the fix, 200 of 206 checklist cases failed. The two bottom insertion
overloads already triggered SIGABRT in the nested deck size query. All 102
ordinary entry points now check engine state before touching members or
validating arguments.

The Windows MinGW run passed 207/207 focused tests and 1,236/1,236 with
`test_card_game_,test_scripting_,test_cma_failure_controller_`.
The Windows signal fixture catches SIGABRT in process. It cannot verify
the diagnostic text or distinguish an engine abort from a nested abort.
Guard placement was checked separately in the source.

## Snapshot, command and move coverage

The 41 cases in `test_card_game_engine_transfer_guards.cpp` complete the
engine checklist. CGE-207 through CGE-240 exercise 17 methods on fresh
and destroyed engines. CGE-241 through CGE-247 cover repeated initialization,
repeated destruction and moves. A subsequent move distinguishes a destroyed
object from one that has never been initialized.

All 41 cases failed before the lifecycle changes. This includes cases where
the follow-up move failed after the primary operation succeeded. A destroyed
source now transfers destroyed state. An uninitialized source aborts before
the destination releases its storage.

## Command history compatibility

The other 159 tests extend coverage beyond the lifecycle checklist.
The fixture in `test_card_game_engine_journal_fixture.hpp` builds little-endian
records for versions 1 through 13 independently of the production encoder.

- `test_card_game_engine_journal_import.cpp` covers 77 supported version
  and command combinations. Each test checks the upgraded version 13 bytes.
- `test_card_game_engine_journal_rejection.cpp` covers 82 malformed inputs.
  Each case accepts the original two-record input on a separate engine,
  checks rejection after a single change, compares the live history byte
  for byte, and checks both repeated and next command sequence numbers.

Windows MinGW passed 200/200 new tests and 1,436/1,436 with the combined
CardGame, scripting and CMA failure-controller filters. The four modified
engine translation units also passed strict syntax checks without test flags.
