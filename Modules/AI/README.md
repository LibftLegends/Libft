# In-game AI

Select individual AI features using the targets listed below. Game.a keeps the legacy AI symbols for existing callers.

- [AI/Memory](Memory/README.md) — Give each observer a zeroed ft_ai_memory array through ft_ai_memories.
- [AI/Relationships](Relationships/README.md) — Give each observer a zeroed ft_ai_bond array.
- [AI/Needs](Needs/README.md) — ft_ai_needs describes hunger, fatigue, danger and exposure from zero to 1000.
- [AI/Schedule](Schedule/README.md) — ai_routine_at selects the highest priority active ft_ai_routine for a recurring period.
- [AI/Utility](Utility/README.md) — ai_prioritize scores each available ft_ai_option by adding base to the weighted sum of four needs.
- [AI/Group](Group/README.md) — ai_formation selects the highest leadership among available ft_ai_member records.
- [AI/Navigation2D](Navigation2D/README.md) — ai_platform_route searches directed ft_platform_link edges by travel ticks.
- [AI/WorldSimulation](WorldSimulation/README.md) — ai_population_step applies signed growth to each distant ft_population over a coarse interval.
- [AI/Communication](Communication/README.md) — ai_broadcast shares a sighting with ft_ai_listener records within a circular range.

## A rescue remembered

The [headless rescue example](../../Examples/ai_rescue/README.md) shows
how a fox remembers a rescuer, returns home, warns its family and decides
whether to draw a dog away from the player. It includes a retry when a
listener's memory is full and checks when a delayed warning expires.

## Calling the API

The existing `game_*` names keep old callers source-compatible. Initialize
each lifecycle object and check the returned status before passing it on.
Use `move` for explicit transfers and `destroy` when finished. Check
`get_error()` after setters that return no status. Synchronize shared tree
and composite access in the caller.

### Choosing an action

[game_behavior_tree](BehaviourTree/behavior_tree.hpp) owns a root
`game_behavior_node` through a shared pointer. Assemble a `game_behavior_selector`
or `game_behavior_sequence` with `add_child` on the `game_behavior_composite`
base. Use `game_behavior_tree_action` for a leaf. Install the root with
`set_root`, populate `game_behavior_context` with the character or user data,
then call `tick(context)` to evaluate it.

For data-driven actions, group [game_behavior_action](BehaviourTree/behavior_action.hpp)
entries in a [game_behavior_profile](BehaviourTree/behavior_profile.hpp).
Use [game_behavior_table](BehaviourTree/behavior_table.hpp) to register profiles
with `register_profile`.

### Finding a route

Use [game_map3d](Pathfinding/map3d.hpp) for grid data.
[game_pathfinding](Pathfinding/pathfinding.hpp) provides `astar_grid` for
three-dimensional coordinates and `dijkstra_graph` for vertex IDs. Supply
an initialized output vector. The grid path contains `game_path_step` values.

## Selectable features

Run `make AI` for the module archive and `make test-AI` for focused tests.

| Feature | Responsibility |
| --- | --- |
| [BehaviourTree](BehaviourTree/README.md) | Evaluate action trees and behaviour profiles. |
| [Pathfinding](Pathfinding/README.md) | Find routes across a three-dimensional map. |
| [Navigation](Navigation/README.md) | Follow and shorten a route with body clearance checks. |
| [Steering](Steering/README.md) | Seek, flee, arrive and avoid swept collisions. |
| [Perception](Perception/README.md) | Filter targets by layer, sight cone, range and wall visibility. |
| [Decision](Decision/README.md) | Choose an available action by score with a switching margin. |
| [StateMachine](StateMachine/README.md) | Apply ordered event rules with optional guards and actions. |
