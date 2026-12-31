# AI/BehaviourTree

Evaluate action trees and behaviour profiles.

| From the Libft root | Command or location |
| --- | --- |
| Headers | [behavior_action.hpp](behavior_action.hpp), [behavior_profile.hpp](behavior_profile.hpp), [behavior_table.hpp](behavior_table.hpp), [behavior_tree.hpp](behavior_tree.hpp) |
| Direct gameplay dependencies | None |
| Build | `make AI/BehaviourTree` |
| Default archive | `build/features/AI/BehaviourTree.a` |
| Focused tests | `make test-AI-BehaviourTree` |

See the [AI overview](../README.md) and [lifecycle rules](../../../AGENTS.md).

## Lifecycle and failure handling

Initialize actions, profiles, tables, composite nodes and the tree before
using them. After a successful move, initialize the source again before
using its data. Invalid receiver access and duplicate default initialization
abort. Error queries remain valid after destruction. A default context
and a callback leaf are directly usable.

A failed root assignment leaves the original root installed. Read
`get_error()` immediately after `set_root()` to detect a lock failure.
All nodes on one thread share a diagnostic. A selector or sequence visits
the child on a new tick even if a previous tick reported an error. Read
the error immediately after the tick to distinguish an ordinary failure
status from an error in the callback or storage.
