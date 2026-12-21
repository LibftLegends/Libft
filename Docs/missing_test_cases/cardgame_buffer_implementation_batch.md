# CardGame operation buffer and host-intent snapshot

The 53 CGHO rows in cardgame_engine_buffer_followup.md have standalone registrations in test_card_game_operation_buffer_transitions.cpp and test_card_game_host_intent_snapshot_transitions.cpp. A separate 54th test denies exactly the buffer growth allocation, verifies unchanged storage, retries and checks prior data. The older capacity and malformed-intent tests no longer issue inactive calls during setup.

The first focused run passed 9 of 29 tests. The corrected buffer now guards public calls, preserves fresh state on teardown and transfers destroyed state. Snapshot copy checks the source before cleanup and handles self, destroyed and populated destinations. Event resolution tracks lazy initialization explicitly, since size() now requires a live buffer.

Windows MinGW passed all 263 CardGame registrations at this checkpoint, including the original 209. The signal fixture checks abort and visible state. The test build suppresses diagnostic text, so this run does not verify its exact wording.
