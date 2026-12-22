# CardGame formats, collection and deck codes

The follow-up matrix maps to 36 format tests, 44 collection tests, 22 deck code registrations and two random sequence tests. The collection file also covers repeated destruction (CARDGAME-L14a). The existing 500-card test now compares the original encoded bytes after rejecting card 501. Quantity overflow and exhausted selection tests check seed rollback.

- test_card_game_format_boundaries.cpp exercises owner states, hash and configuration transfer, null outputs, deck diagnostics and zone sizes independently of per-card copy limits.
- test_card_game_collection_engine_boundaries.cpp exercises owner states, registration, lookups, pack limits and output preservation. A failed oversized pack advanced the seed from 41 to 15290087830941266119. Draws now commit the candidate seed only alongside the validated pack.
- test_card_game_deck_code_boundaries.cpp uses fixed payloads with independently calculated CRC32C, including invalid revision, repeated zones and unsorted or repeated entries. The decoder uses the guarded string size query before parsing.

Windows MinGW passed 368/368 CardGame registrations at this checkpoint. The abort fixture checks signals and state in the test build, which suppresses lifecycle diagnostic text.
