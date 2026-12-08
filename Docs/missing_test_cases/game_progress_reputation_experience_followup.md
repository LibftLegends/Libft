# Game progression storage and lifecycle

One registration per row. U, D and I mean default-constructed, destroyed and initialized. To check a receiver, initialize all other lifecycle operands. To check an argument, initialize the receiver except when testing its explicit initialization boundary. Assert the native child abort at the targeted guard. An aborted call that gets there through an unrelated invalid operand is insufficient. Use the existing optional safety queries and idempotent no-mutex cleanup behavior when determining whether a call is an ordinary operation.

The directly relevant registrations were checked in the progress tracker lifecycle/additional/copy/live files, the reputation lifecycle/core/copy files, and the experience table lifecycle, boundary, lookup and destroyed-state files. Existing cases already assert initialized tracker copy and named move into I, intentionally retryable busy failures, reputation map growth and the second map's move-lock fault, and experience table movement into I. Remaining allocation sites require selectors that distinguish the affected map or level buffer from earlier setup. For the embedded maps, each default initialization allocates its own fixed-capacity array, so permit the earlier allocation if testing the second. Verify specific fault consumption and the exact outstanding ownership before claiming cleanup.

| ID | Owner and operation | State or fixture | Required assertion |
|---|---|---|---|
| GAME-PRE-001 | `game_progress_tracker::unlock` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-002 | `game_progress_tracker::get_error_str` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-003 | `game_progress_tracker::enable_thread_safety` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-004 | `game_progress_tracker::lock` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-005 | `game_progress_tracker::unlock` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-006 | `game_progress_tracker::get_achievements` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-007 | `game_progress_tracker::get_achievements const` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-008 | `game_progress_tracker::get_quests` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-009 | `game_progress_tracker::get_quests const` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-010 | `game_progress_tracker::set_achievements` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-011 | `game_progress_tracker::set_quests` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-012 | `game_progress_tracker::register_achievement` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-013 | `game_progress_tracker::register_quest` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-014 | `game_progress_tracker::update_goal_target` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-015 | `game_progress_tracker::update_goal_progress` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-016 | `game_progress_tracker::add_goal_progress` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-017 | `game_progress_tracker::is_achievement_complete` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-018 | `game_progress_tracker::set_quest_phase` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-019 | `game_progress_tracker::advance_quest_phase` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-020 | `game_progress_tracker::is_quest_complete` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-021 | `game_progress_tracker::set_achievements` | argument U | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-022 | `game_progress_tracker::set_achievements` | argument D | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-023 | `game_progress_tracker::set_quests` | argument U | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-024 | `game_progress_tracker::set_quests` | argument D | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-025 | `game_progress_tracker::register_achievement` | argument U | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-026 | `game_progress_tracker::register_achievement` | argument D | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-027 | `game_progress_tracker::register_quest` | argument U | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-028 | `game_progress_tracker::register_quest` | argument D | Use an active receiver with entries. Abort before receiver locking or changes to its entries. |
| GAME-PRE-029 | `game_progress_tracker::initialize(copy)` | source D, destination U | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-030 | `game_progress_tracker::initialize(copy)` | source D, destination D | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-031 | `game_progress_tracker::initialize(copy)` | source D, destination I | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-032 | `game_progress_tracker::initialize(rvalue)` | source D, destination U | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-033 | `game_progress_tracker::initialize(rvalue)` | source D, destination D | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-034 | `game_progress_tracker::initialize(rvalue)` | source D, destination I | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-035 | `game_progress_tracker::move` | source D, destination U | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-036 | `game_progress_tracker::move` | source D, destination D | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-037 | `game_progress_tracker::move` | source D, destination I | Require successful D propagation, cleanup of old storage when present, and unchanged destroyed source state. |
| GAME-PRE-038 | `game_progress_tracker::initialize(copy)` | source I, destination U | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-039 | `game_progress_tracker::initialize(copy)` | source I, destination D | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-040 | `game_progress_tracker::initialize(copy)` | active self | Require success and unchanged map entries. |
| GAME-PRE-041 | `game_progress_tracker::initialize(rvalue)` | source I, destination U | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-042 | `game_progress_tracker::initialize(rvalue)` | source I, destination D | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-043 | `game_progress_tracker::initialize(rvalue)` | source I, destination I | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-044 | `game_progress_tracker::initialize(rvalue)` | active self | Require success and unchanged map entries. |
| GAME-PRE-045 | `game_progress_tracker::move` | source I, destination U | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-046 | `game_progress_tracker::move` | source I, destination D | Use distinct live achievement and quest entries. Verify copied independence or transferred entry identity, as applicable. |
| GAME-PRE-047 | `game_progress_tracker::move` | active self | Require success and unchanged map entries. |
| GAME-PRE-048 | `game_progress_tracker::initialize` | first map allocation fails | Observe the exact achievement map allocation failure, require parent D and no retained child owner, then retry. |
| GAME-PRE-049 | `game_progress_tracker::initialize` | second map allocation fails | Allow achievement map setup, fail quest map allocation, and require cleanup of the first map plus parent D. |
| GAME-PRE-050 | `game_progress_tracker::initialize(copy)` | quest map copy allocation fails | Complete target initialization and achievement-map copy, then deny an oversized quest-map allocation. Preserve source, clean both target maps and require D. |
| GAME-PRE-051 | `game_progress_tracker::initialize(copy)` | source owner lock fails | Set thread safety on the source tracker only. Verify sole lock fault, unchanged source, and D destination. |
| GAME-PRE-052 | `game_progress_tracker::set_achievements` | replacement allocation fails | Deny the exact replacement allocation with a populated source and preserve the original tracker entry. |
| GAME-PRE-053 | `game_progress_tracker::move` | source quest-map lock fails | Enable thread safety only on the source quest map. Deny its lock, after earlier lock checks succeed. Verify D destination and unchanged source maps. |
| GAME-PRE-054 | `game_progress_tracker::destroy` | fresh U | Require success and unchanged U, with both embedded maps inactive. |
| GAME-PRE-055 | `game_progress_tracker::enable_thread_safety` | mutex wrapper allocation fails | Target wrapper allocation. Verify no published mutex and successful retry. |
| GAME-PRE-056 | `game_progress_tracker::enable_thread_safety` | native mutex creation fails | Allow wrapper allocation, consume native mutex failure hook, verify wrapper release and retry. |
| GAME-PRE-057 | `game_progress_tracker::disable_thread_safety` | current owner holds mutex | Require FT_ERR_THREAD_BUSY and preserve live lock and the mutex until explicit unlock. Use the existing same-thread lock-state observation fixture. |
| GAME-PRE-058 | `game_reputation::enable_thread_safety` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-059 | `game_reputation::lock` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-060 | `game_reputation::unlock` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-061 | `game_reputation::get_milestones` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-062 | `game_reputation::get_milestones const` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-063 | `game_reputation::set_milestones` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-064 | `game_reputation::get_reps` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-065 | `game_reputation::get_reps const` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-066 | `game_reputation::set_reps` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-067 | `game_reputation::get_rep` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-068 | `game_reputation::set_rep` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-069 | `game_reputation::get_error` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-070 | `game_reputation::get_error_str` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-071 | `game_reputation::enable_thread_safety` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-072 | `game_reputation::lock` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-073 | `game_reputation::unlock` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-074 | `game_reputation::get_total_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-075 | `game_reputation::set_total_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-076 | `game_reputation::add_total_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-077 | `game_reputation::sub_total_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-078 | `game_reputation::get_current_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-079 | `game_reputation::set_current_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-080 | `game_reputation::add_current_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-081 | `game_reputation::sub_current_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-082 | `game_reputation::get_milestones` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-083 | `game_reputation::get_milestones const` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-084 | `game_reputation::set_milestones` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-085 | `game_reputation::get_milestone` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-086 | `game_reputation::set_milestone` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-087 | `game_reputation::get_reps` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-088 | `game_reputation::get_reps const` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-089 | `game_reputation::set_reps` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-090 | `game_reputation::get_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-091 | `game_reputation::set_rep` | receiver D | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-092 | `game_reputation::initialize(milestone map)` | map argument U | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-093 | `game_reputation::initialize(milestone map)` | map argument D | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-094 | `game_reputation::set_milestones` | map argument U | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-095 | `game_reputation::set_milestones` | map argument D | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-096 | `game_reputation::set_reps` | map argument U | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-097 | `game_reputation::set_reps` | map argument D | Abort before initializing or destroying receiver storage, locking it, or replacing maps. |
| GAME-PRE-098 | `game_reputation::initialize(copy)` | source U, live destination | Abort before changing the distinct initialized destination. |
| GAME-PRE-099 | `game_reputation::initialize(copy)` | source D, destination U | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-100 | `game_reputation::initialize(copy)` | source D, destination D | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-101 | `game_reputation::initialize(copy)` | source D, destination I | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-102 | `game_reputation::initialize(copy)` | active self | Preserve counters and maps on successful self operation. |
| GAME-PRE-103 | `game_reputation::initialize(rvalue)` | source U, live destination | Abort before changing the distinct initialized destination. |
| GAME-PRE-104 | `game_reputation::initialize(rvalue)` | source D, destination U | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-105 | `game_reputation::initialize(rvalue)` | source D, destination D | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-106 | `game_reputation::initialize(rvalue)` | source D, destination I | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-107 | `game_reputation::initialize(rvalue)` | active self | Preserve counters and maps on successful self operation. |
| GAME-PRE-108 | `game_reputation::move` | source U, live destination | Abort before changing the distinct initialized destination. |
| GAME-PRE-109 | `game_reputation::move` | source D, destination U | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-110 | `game_reputation::move` | source D, destination D | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-111 | `game_reputation::move` | source D, destination I | Propagate D successfully and release only the destination’s prior resources. |
| GAME-PRE-112 | `game_reputation::move` | active self | Preserve counters and maps on successful self operation. |
| GAME-PRE-113 | `game_reputation::initialize` | receiver I | Assert duplicate lifecycle abort with the live receiver already set up. |
| GAME-PRE-114 | `game_reputation::destroy` | receiver U | Require success and unchanged U. |
| GAME-PRE-115 | `game_reputation::destroy` | receiver D | Repeat cleanup after real initialized destruction; require success and unchanged D. |
| GAME-PRE-116 | `game_reputation::initialize` | receiver D | Reinitialize after explicit destroy; assert counters and both maps reset. |
| GAME-PRE-117 | `game_reputation::initialize` | milestones map allocation fails | Require exact first allocation failure and parent D. |
| GAME-PRE-118 | `game_reputation::initialize` | reps map allocation fails | Allow first map, deny second and require no retained allocation and parent D. |
| GAME-PRE-119 | `game_reputation::set_milestones` | replacement map allocation fails | Force the milestone replacement to grow and deny its allocation. Preserve prior entries and totals. |
| GAME-PRE-120 | `game_reputation::initialize(milestone map)` | map-copy allocation fails | Allow both embedded maps to initialize. Fail copying an oversized milestone map, then verify both child allocations were released and require D. |
| GAME-PRE-121 | `game_reputation::initialize(copy)` | milestone copy allocation fails | Use an oversized source milestone map and ordinary reps map. Fail milestone copy after both target maps initialize. Preserve source and verify target D. |
| GAME-PRE-122 | `game_reputation::initialize(copy)` | source owner lock fails | Enable only the source owner mutex and inject its lock fault. Verify source still usable and destination D. |
| GAME-PRE-123 | `game_reputation::move` | source milestone-map lock fails | Enable only the source milestone map lock, fail it, and verify source maps and D destination. A separate existing body covers the reps-map lock path. |
| GAME-PRE-124 | `game_reputation::enable_thread_safety` | mutex wrapper allocation fails | Target wrapper allocation, verify no published mutex, and retry. |
| GAME-PRE-125 | `game_reputation::enable_thread_safety` | native mutex creation fails | Permit wrapper allocation, consume the existing native hook, verify wrapper cleanup, and retry. |
| GAME-PRE-126 | `game_experience_table::set_levels` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-127 | `game_experience_table::generate_levels_total` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-128 | `game_experience_table::generate_levels_scaled` | receiver U | Require the lifecycle abort at this operation before the first normal side effect. |
| GAME-PRE-129 | `game_experience_table::move` | source D, destination U | Verify destination becomes or remains D, previous levels in an active destination are released, and source remains D. |
| GAME-PRE-130 | `game_experience_table::move` | source D, destination D | Verify destination becomes or remains D, previous levels in an active destination are released, and source remains D. |
| GAME-PRE-131 | `game_experience_table::move` | source D, destination I | Verify destination becomes or remains D, previous levels in an active destination are released, and source remains D. |
| GAME-PRE-132 | `game_experience_table::move` | source I, destination U | Verify the level block and order validity transfer, source becomes D and retains no allocation, and both objects clean up. |
| GAME-PRE-133 | `game_experience_table::move` | source I, destination D | Verify the level block and order validity transfer, source becomes D and retains no allocation, and both objects clean up. |
| GAME-PRE-134 | `game_experience_table::move` | source U, live destination | Require abort before destroying the destination. |
| GAME-PRE-135 | `game_experience_table::move` | active self | Require unchanged table and its heap buffer. |
| GAME-PRE-136 | `game_experience_table::resize` | level growth allocation fails | Use a populated table and deny the exact requested larger allocation. Verify original thresholds and lookup remain intact, then retry. |
| GAME-PRE-137 | `game_experience_table::set_levels` | replacement growth fails | Supply a larger sorted level set. Observe and fail its allocation, preserve prior count, buffer and ordering state. |
| GAME-PRE-138 | `game_experience_table::generate_levels_total` | level growth fails | Use ordinary finite settings with a count requiring growth. Deny its allocation, preserve the current table and retry with restored allocations. |
| GAME-PRE-139 | `game_experience_table::generate_levels_scaled` | level growth fails | Observe denial at the scaled entry point after earlier validation. Preserve the current table and retry. |
| GAME-PRE-140 | `game_experience_table::enable_thread_safety` | mutex wrapper allocation fails | Deny exactly the mutex wrapper allocation; leave no pointer and retry. |
| GAME-PRE-141 | `game_experience_table::enable_thread_safety` | native mutex creation fails | Let the wrapper allocation succeed. Consume the native failure hook, verify wrapper cleanup and retry. |
| GAME-PRE-142 | `game_experience_table::destroy` | internal mutex lock fails | Observe the injected lock failure while checking ownership before reattempting cleanup. Preserve the buffer and valid state on this documented retry path. |
| GAME-PRE-143 | `game_progress_tracker::default constructor` | thread-local error already set | On an initialized sibling, query a missing quest and verify the nonzero error. Default-construct a second object and verify the sibling still reports the same error before the second object leaves scope. |
| GAME-PRE-144 | `game_reputation::default constructor` | thread-local error already set | On an initialized sibling, trigger documented counter overflow and verify the nonzero error. Default-construct a second object and verify the sibling still reports the same error before the second object leaves scope. |
| GAME-PRE-145 | `game_experience_table::default constructor` | thread-local error already set | On an initialized sibling, query a value outside the level range and verify the nonzero error. Default-construct a second object and verify the sibling still reports the same error before the second object leaves scope. |

## Existing registrations to correct

- Initialize achievement and quest arguments in `test_game_progress_tracker_register_achievement_uninitialised_aborts` and `test_game_progress_tracker_register_quest_uninitialised_aborts`. Today each fixture passes an inactive argument as well as an inactive receiver, so a misplaced argument guard can satisfy the test.
- Separate the bulk replacement fault from owner copy failure in `test_game_reputation_copy_reports_partial_allocation_failure`. The two paths currently share one allocation cap and only report identical error results. Reestablish the fixture and capture the exact allocation failure after both destination maps and the copied milestones succeed for the owner copy portion.
- Split the independently observable busy move and busy destroy paths in `test_game_experience_table_busy_move_and_destroy_are_retryable`. Restore the lock before assertions. The existing busy tracker body similarly groups the two operations with two lock scopes. Keep the separately targeted native cases as fixture corrections.

**Count.** 145 missing cases, including 141 lifecycle or ownership cases, and five existing-body corrections.
