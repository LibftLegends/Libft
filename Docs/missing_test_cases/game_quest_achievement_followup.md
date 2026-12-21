# Quest, achievement, and goal progression follow-up

**Implemented 60/60**  QAG-01–13 and 15–61. QAG-14 remains held outside the count. QAG-22 follows the safe state query used by the other owners. After destruction is_thread_safe() returns false. The original abort expectation has been corrected. [Batch evidence](game_cardgame_1000_implementation_batch.md)

Source-to-body audit of `game_quest`, `game_achievement`, and `game_goal` progression APIs. Every row below is one independently runnable native test. The existing `test_expect_sigabrt_signal_uninitialised` helper constructs a default uninitialized receiver; it cannot establish destroyed-receiver behavior. For destroyed-state cases, initialize and destroy inside the child operation, explicitly assert both setup return codes before invoking the target method, and verify the abort capture reports the signal rather than setup failure.

## Existing coverage verified

- Quest has a direct uninitialized-receiver abort body for every ordinary getter, setter, completion/progression method, thread-safety enable, and error query in `test_game_quest_lifecycle_uninitialised.cpp`. Destroy and no-mutex cleanup remain separate from ordinary runtime operations. The quest U-state safety query already has an abort registration.
- Quest behavior bodies cover phase boundaries, completion, text/reward round trips, thread safety, copy/move, destroy reset, and storage/allocation behavior. `set_description` / `set_objective` copy only if both strings are initialized; if either is not, the method uses assignment and then reads destination error. This makes argument-state tests distinct from the existing uninitialized-receiver wrappers, whose receiver aborts first.
- Achievement and goal have broad uninitialized receiver abort coverage across getters/setters, progression, locks, thread safety, and error access. An existing U-state helper which also passes an inactive argument cannot isolate the receiver. Keep receiver and argument cases separate. Lifecycle transition tests cover initialize-twice, self-copy/move behavior, destroy, and copy/move values.
- Existing quest/achievement/goal tests do not provide a destroyed-receiver method matrix. Existing destroyed-state assertions primarily verify moved-from sources become destroyed, not ordinary post-destroy access.

## Missing independent specs

| ID | Test | Expected result | Why this reaches the intended operation | Progress |
|---|---|---|---|---|
| QAG-01 | Destroyed `game_quest`, then `get_id()` | Abort from the `game_quest::get_id` lifecycle guard. | Child fixture asserts initialize and destroy succeeded before calling getter. | IMPLEMENTED |
| QAG-02 | Destroyed `game_quest`, then `set_current_phase(0)` | Abort from the setter guard before state changes. | Valid phase argument prevents argument validation from being a competing failure. | IMPLEMENTED |
| QAG-03 | Destroyed `game_quest`, then `get_description()` | Abort from receiver guard. | No lifecycle string argument is involved; isolate receiver state. | IMPLEMENTED |
| QAG-04 | Destroyed `game_quest`, then `set_reward_items(initialized_empty_vector)` | Abort from receiver guard. | Initialize the vector first; this avoids testing an invalid vector source instead. | IMPLEMENTED |
| QAG-05 | Initialized quest, `set_description` with U string | Abort before assignment, locking or changes to the prior description. | Use an active quest and one fresh string. | IMPLEMENTED |
| QAG-06 | Initialized quest, `set_description` with D string | Abort before side effects. | Initialize and destroy the string before invoking the target method. | IMPLEMENTED |
| QAG-07 | Initialized quest, `set_objective` with U string | Abort before side effects. | Isolate this setter from description replacement. | IMPLEMENTED |
| QAG-08 | Initialized quest, `set_objective` with D string | Abort before side effects. | Use a live explicitly destroyed source string. | IMPLEMENTED |
| QAG-09 | Initialized quest, `set_reward_items` with U vector | Abort before changing the prior reward list. | Use a fresh vector as the sole inactive object. | IMPLEMENTED |
| QAG-10 | Initialized quest, `set_reward_items` with D vector | Abort before changing the prior reward list. | Use an initialized then destroyed vector. | IMPLEMENTED |
| QAG-11 | Destroyed `game_achievement`, then `get_goal(1)` | Abort from achievement receiver guard. | Valid nonnegative ID ensures no invalid-argument check masks lifecycle guard. | IMPLEMENTED |
| QAG-12 | Destroyed `game_achievement`, then `set_progress(1, 1)` | Abort from receiver guard before goal lookup/insertion. | Valid ID and progress isolate receiver state. | IMPLEMENTED |
| QAG-13 | Destroyed `game_achievement`, then `is_complete()` | Abort from receiver guard. | No additional arguments or map setup. | IMPLEMENTED |
| QAG-14 | HELD: map containing a U goal | An inactive stored value would need rejection. | The ordinary checked map API cannot insert a U lifecycle value. No public fixture for this state was established. | HELD |
| QAG-15 | Achievement `set_goals` with initialized map containing D value | Abort before replacing prior goals. | Insert a valid goal into the source map first, then explicitly destroy the stored goal through its mutable entry before calling the setter. | IMPLEMENTED |
| QAG-16 | Destroyed `game_goal`, then `get_target()` | Abort from goal guard. | Setup is verified before target invocation. | IMPLEMENTED |
| QAG-17 | Destroyed `game_goal`, then `set_progress(1)` | Abort from goal guard before mutation. | Valid scalar argument; independent method. | IMPLEMENTED |
| QAG-18 | Destroyed `game_goal`, then `add_progress(1)` | Abort from goal guard before arithmetic. | Valid scalar argument. | IMPLEMENTED |
| QAG-19 | `game_quest::lock` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-20 | `game_quest::unlock` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-21 | `game_quest::enable_thread_safety` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-22 | `game_quest::is_thread_safe` with receiver D | Return FT_FALSE after teardown. | Safe mutex state query, consistent with GES-09 and GES-109. | IMPLEMENTED |
| QAG-23 | `game_quest::lock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-24 | `game_quest::unlock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-25 | `game_quest::set_id` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-26 | `game_quest::get_phases` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-27 | `game_quest::set_phases` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-28 | `game_quest::get_current_phase` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-29 | `game_quest::set_description` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-30 | `game_quest::get_objective` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-31 | `game_quest::set_objective` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-32 | `game_quest::get_reward_experience` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-33 | `game_quest::set_reward_experience` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-34 | `game_quest::get_reward_items` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-35 | `game_quest::get_reward_items const` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-36 | `game_quest::is_complete` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-37 | `game_quest::advance_phase` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-38 | `game_achievement::enable_thread_safety` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-39 | `game_achievement::lock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-40 | `game_achievement::unlock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-41 | `game_achievement::get_id` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-42 | `game_achievement::set_id` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-43 | `game_achievement::get_goals` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-44 | `game_achievement::get_goals const` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-45 | `game_achievement::set_goals` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-46 | `game_achievement::set_goal` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-47 | `game_achievement::get_progress` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-48 | `game_achievement::add_progress` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-49 | `game_achievement::is_goal_complete` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-50 | `game_goal::lock` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-51 | `game_goal::unlock` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-52 | `game_goal::set_progress` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-53 | `game_goal::add_progress` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-54 | `game_goal::get_error_str` with receiver U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-55 | `game_goal::enable_thread_safety` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-56 | `game_goal::lock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-57 | `game_goal::unlock` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-58 | `game_goal::set_target` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-59 | `game_goal::get_progress` with receiver D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-60 | `game_achievement::set_goals` with map argument U | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |
| QAG-61 | `game_achievement::set_goals` with map argument D | Abort from the named boundary before ordinary effects. | Initialize all other lifecycle operands. | IMPLEMENTED |

## Abort-fixture requirements

- For QAG-01–04, 11–13, and 16–18, write a separate operation helper per row. Inside the helper, initialize the receiver, assert success, destroy it, assert success, then call exactly the target method. Never return early after failed setup and count the expected abort as passed.
- Existing uninitialized receiver wrappers for `set_description`, `set_objective`, and `set_reward_items` only prove receiver abort: the receiver guard executes before the argument path. Keep argument-state cases on initialized quest objects.
- For QAG-15, verify a live map and destroyed value before calling the setter. Use an operation observer in the native child to record whether replacement starts.
- Compare diagnostic method context as well as child termination when the operation delegates to a member guard.

**Original audit count.** 60 missing lifecycle cases and one held U nested-value fixture. The six quest argument-state cases require abort under the ordinary argument contract.
