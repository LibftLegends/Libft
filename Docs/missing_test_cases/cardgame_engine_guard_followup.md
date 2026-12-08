# CardGame engine receiver and move states

One independent test registration per row. U, D and I indicate default-constructed, destroyed and initialized live C++ objects. Use a valid small rules fixture. For D, initialize successfully and then explicitly destroy the engine. A native child test proves that the requested method reaches the lifecycle abort with the engine as the sole inactive object. Current status-return behavior in these public APIs is a guard gap where the ordinary operation requires a live engine.

For registration, use the same local definitions as the engine tests and valid no-op callbacks. For match operations use two ordinary players, registered card/zone identifiers, copied valid command/action records, and a neutral context. Read operations use valid initialized output storage. For snapshot, delta and replay operations, obtain the data from a separate initialized fixture through the normal public APIs. Keep malformed input and externally supplied record behaviors outside these receiver-state probes. For the two play variants ensure the card kind and target match the rules fixture in the initialized control run. Observe that receiver guards precede queueing, callback invocation and state publication on the named path.

The snapshot and delta argument records are ordinary aggregate carriers with nested resource owners and no standalone public lifecycle state. Use valid prepared aggregates for this ledger. Their publication and allocation rollback cases belong to the separate snapshot review. Unregister is an explicit teardown boundary used after parent shutdown. The existing `is_initialised()` method is a safe state query.

| ID | Engine entry point | Fixture | Required result |
|---|---|---|---|
| CGE-001 | `register_card` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-002 | `register_card` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-003 | `register_card_with_type` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-004 | `register_card_with_type` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-005 | `register_card_type` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-006 | `register_card_type` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-007 | `get_card_type` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-008 | `get_card_type` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-009 | `register_effect` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-010 | `register_effect` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-011 | `register_effect_callback` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-012 | `register_effect_callback` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-013 | `register_effect_callback_with_priority` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-014 | `register_effect_callback_with_priority` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-015 | `register_effect_callback_with_usage_limit` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-016 | `register_effect_callback_with_usage_limit` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-017 | `unregister_effect_callback` | receiver U | Require success and no callback/resource changes. The owner-thread teardown operation explicitly tolerates an inactive engine. |
| CGE-018 | `unregister_effect_callback` | receiver D | Require success and no callback/resource changes. The owner-thread teardown operation explicitly tolerates an inactive engine. |
| CGE-019 | `register_host_intent_type` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-020 | `register_host_intent_type` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-021 | `get_pending_host_intent_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-022 | `get_pending_host_intent_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-023 | `get_next_host_intent_sequence` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-024 | `get_next_host_intent_sequence` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-025 | `inspect_pending_host_intent` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-026 | `inspect_pending_host_intent` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-027 | `peek_pending_host_intent` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-028 | `peek_pending_host_intent` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-029 | `acknowledge_host_intent` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-030 | `acknowledge_host_intent` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-031 | `register_phase` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-032 | `register_phase` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-033 | `register_zone` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-034 | `register_zone` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-035 | `configure_draw_policy` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-036 | `configure_draw_policy` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-037 | `get_zone` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-038 | `get_zone` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-039 | `start_match (default)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-040 | `start_match (default)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-041 | `start_match (configured)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-042 | `start_match (configured)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-043 | `register_start_override` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-044 | `register_start_override` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-045 | `register_usage_limit` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-046 | `register_usage_limit` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-047 | `get_usage_limit` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-048 | `get_usage_limit` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-049 | `consume_usage_limit` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-050 | `consume_usage_limit` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-051 | `reset_usage_limits` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-052 | `reset_usage_limits` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-053 | `register_resource_pool` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-054 | `register_resource_pool` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-055 | `add_resource_units` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-056 | `add_resource_units` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-057 | `get_resource_pool` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-058 | `get_resource_pool` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-059 | `lock_resource_units` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-060 | `lock_resource_units` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-061 | `create_resource_payment_plan` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-062 | `create_resource_payment_plan` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-063 | `spend_resource_payment` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-064 | `spend_resource_payment` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-065 | `create_resource_cost_plan` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-066 | `create_resource_cost_plan` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-067 | `spend_resource_cost` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-068 | `spend_resource_cost` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-069 | `register_allowance_predicate` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-070 | `register_allowance_predicate` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-071 | `grant_action_allowance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-072 | `grant_action_allowance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-073 | `consume_action_allowance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-074 | `consume_action_allowance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-075 | `open_choice` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-076 | `open_choice` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-077 | `add_choice_option` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-078 | `add_choice_option` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-079 | `choose_option` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-080 | `choose_option` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-081 | `resolve_expired_choices` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-082 | `resolve_expired_choices` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-083 | `resolve_all_pending_choices_to_default` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-084 | `resolve_all_pending_choices_to_default` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-085 | `get_choice` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-086 | `get_choice` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-087 | `query_pending_choices` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-088 | `query_pending_choices` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-089 | `query_legal_actions` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-090 | `query_legal_actions` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-091 | `set_player_mana` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-092 | `set_player_mana` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-093 | `modify_player_health` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-094 | `modify_player_health` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-095 | `play_card` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-096 | `play_card` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-097 | `end_turn` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-098 | `end_turn` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-099 | `emit_event` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-100 | `emit_event` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-101 | `resolve_events` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-102 | `resolve_events` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-103 | `advance_phase` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-104 | `advance_phase` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-105 | `get_player_health` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-106 | `get_player_health` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-107 | `get_player_mana` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-108 | `get_player_mana` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-109 | `get_board_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-110 | `get_board_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-111 | `get_deck_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-112 | `get_deck_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-113 | `get_hand_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-114 | `get_hand_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-115 | `hand_inspect` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-116 | `hand_inspect` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-117 | `draw_to_hand` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-118 | `draw_to_hand` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-119 | `hand_remove_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-120 | `hand_remove_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-121 | `discard_hand_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-122 | `discard_hand_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-123 | `mulligan_hand` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-124 | `mulligan_hand` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-125 | `play_card_from_hand` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-126 | `play_card_from_hand` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-127 | `zone_push_top` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-128 | `zone_push_top` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-129 | `zone_push_bottom` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-130 | `zone_push_bottom` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-131 | `zone_insert_at` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-132 | `zone_insert_at` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-133 | `zone_inspect` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-134 | `zone_inspect` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-135 | `zone_pop_top` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-136 | `zone_pop_top` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-137 | `zone_pop_bottom` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-138 | `zone_pop_bottom` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-139 | `zone_remove_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-140 | `zone_remove_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-141 | `zone_move_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-142 | `zone_move_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-143 | `zone_shuffle (external RNG)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-144 | `zone_shuffle (external RNG)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-145 | `zone_shuffle (owned RNG)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-146 | `zone_shuffle (owned RNG)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-147 | `get_zone_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-148 | `get_zone_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-149 | `deck_push_top` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-150 | `deck_push_top` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-151 | `deck_push_bottom` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-152 | `deck_push_bottom` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-153 | `deck_insert_at` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-154 | `deck_insert_at` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-155 | `deck_push_top_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-156 | `deck_push_top_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-157 | `deck_push_bottom_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-158 | `deck_push_bottom_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-159 | `deck_insert_instance_at` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-160 | `deck_insert_instance_at` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-161 | `deck_inspect` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-162 | `deck_inspect` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-163 | `deck_get_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-164 | `deck_get_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-165 | `deck_draw_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-166 | `deck_draw_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-167 | `deck_peek_top` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-168 | `deck_peek_top` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-169 | `deck_peek_bottom` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-170 | `deck_peek_bottom` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-171 | `deck_draw_top (ID output)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-172 | `deck_draw_top (ID output)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-173 | `deck_draw_top (card output)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-174 | `deck_draw_top (card output)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-175 | `deck_draw_bottom` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-176 | `deck_draw_bottom` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-177 | `deck_remove` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-178 | `deck_remove` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-179 | `shuffle_deck (external RNG)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-180 | `shuffle_deck (external RNG)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-181 | `shuffle_deck (owned RNG)` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-182 | `shuffle_deck (owned RNG)` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-183 | `set_random_seed` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-184 | `set_random_seed` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-185 | `get_random_state` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-186 | `get_random_state` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-187 | `random_bounded` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-188 | `random_bounded` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-189 | `get_turn` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-190 | `get_turn` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-191 | `get_current_phase` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-192 | `get_current_phase` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-193 | `get_phase` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-194 | `get_phase` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-195 | `get_instance` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-196 | `get_instance` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-197 | `add_card_modifier` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-198 | `add_card_modifier` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-199 | `remove_card_modifier` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-200 | `remove_card_modifier` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-201 | `get_card_modifier` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-202 | `get_card_modifier` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-203 | `get_effective_instance_stats` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-204 | `get_effective_instance_stats` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-205 | `resolve_combat` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-206 | `resolve_combat` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-207 | `get_snapshot` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-208 | `get_snapshot` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-209 | `serialize_snapshot` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-210 | `serialize_snapshot` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-211 | `restore_snapshot` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-212 | `restore_snapshot` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-213 | `get_rules_hash` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-214 | `get_rules_hash` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-215 | `get_script_environment_hash` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-216 | `get_script_environment_hash` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-217 | `get_state_hash` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-218 | `get_state_hash` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-219 | `apply_snapshot` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-220 | `apply_snapshot` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-221 | `create_delta` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-222 | `create_delta` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-223 | `apply_delta` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-224 | `apply_delta` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-225 | `submit_command` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-226 | `submit_command` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-227 | `submit_action` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-228 | `submit_action` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-229 | `submit_host_action` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-230 | `submit_host_action` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-231 | `get_command_record_count` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-232 | `get_command_record_count` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-233 | `get_command_record` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-234 | `get_command_record` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-235 | `serialize_command_records` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-236 | `serialize_command_records` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-237 | `deserialize_command_records` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-238 | `deserialize_command_records` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-239 | `replay_command_records` | receiver U | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-240 | `replay_command_records` | receiver D | Require lifecycle abort before ordinary processing or any result publication. |
| CGE-241 | `initialize` | receiver I | With valid rules and an active populated engine, require abort before acquiring or replacing storage. |
| CGE-242 | `destroy` | receiver D | Destroy an active engine, then destroy again. Require success, D state and no duplicate releases. |
| CGE-243 | `move` | distinct source U, destination I | Require source-state abort before destination cleanup. |
| CGE-244 | `move` | source D, destination U | Require successful transfer of destroyed state with any old destination storage released. |
| CGE-245 | `move` | source D, destination D | Require successful transfer of destroyed state with any old destination storage released. |
| CGE-246 | `move` | source D, destination I | Require successful transfer of destroyed state with any old destination storage released. |
| CGE-247 | `move` | source I, destination D | Compare active source and moved destination state hashes and verify moved-from D. Existing live U/I destination paths remain covered. |

The existing engine tests already cover reinitialization after destruction, live-source transfer into U and I destinations, and initialization allocator rollback. The historical default-destroy and live-self-move cases remain in CARDGAME-L04a and CG-LIFE-01. The `get_turn` D case here resolves the representative CARDGAME-L05 receiver guard. No ordinary engine rule behavior is counted twice under a leaf owner.

**Count.** 247 missing lifecycle cases and zero additional existing-body corrections.
