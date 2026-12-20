# CardGame script bridge regression batch

The 89 new registrations cover the script bridge rows in cardgame_replay_resolution_followup.md plus additional failure paths. Overlapping checklist rows share coverage. The historical inventory is unchanged.

| Test file in Test/Test | Cases | Coverage |
|---|---:|---|
| test_card_game_script_bridge_guards.cpp | 31 | Fresh and destroyed receivers, inactive engines, duplicate initialization and teardown |
| test_card_game_script_bridge_registration.cpp | 18 | Effect registration, allocation denial and retry, limits, context keys and output preservation |
| test_card_game_script_bridge_runtime_errors.cpp | 10 | Direct and catalog-loaded scripts, context and choice errors, invalid random bounds |
| test_card_game_script_bridge_serialization.cpp | 28 | Empty encodings, field validation with corrected checksums, context preservation and catalog retry |
| test_card_game_script_bridge_catalog_rollback.cpp | 2 | Rejected manifest and partial registration with one callback slot left |

The first guard run passed 17/47. Public bridge operations now require a live receiver, including set_operation_limit. Initialize the engine, then initialize the bridge, then set the operation limit. The older engine lifecycle and manifest tests retain shutdown and null-output coverage. Their inactive calls now run as separate abort probes. The test build suppresses diagnostic text.

Both catalog rollback tests initially failed because unregistering staged callbacks left the effect count elevated. This changed the rules hash and consumed registration capacity. Rollback now reclaims only unpublished trailing IDs in reverse order. Both tests verify that the rules hash is unchanged and that the next valid registration receives the expected ID. Normal teardown still leaves published IDs retired.

Windows MinGW passed 963/963 with test_card_game_ and test_scripting_ together. The bridge and replay sources passed warnings-as-errors syntax checks without LIBFT_TEST_BUILD. Other platforms and the full Libft suite were not run for this batch.
