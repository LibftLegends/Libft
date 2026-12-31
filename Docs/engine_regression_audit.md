# Engine regression audit

The review covers the 41 submodules added for the engine since `b158d227`
and future engine additions. The [implementation tracker](engine_implementation_progress.md)
records the architecture backlog separately. Existing Libft modules remain
in the unfiltered suite. Two earlier AI reviews are recorded separately
and do not count toward the engine total.

Run `python -B tools/engine_coverage.py Engine/Core --archive Test/Full_Libft_test.a`
from a Windows checkout with a current GCC test archive. Use the matching
archive on Linux. Add `--sanitize` on Ubuntu for a separate ASan and
UBSan run with the same test selection. This instruments the selected
implementation and tests. Dependencies linked from the archive retain
their original build flags. The default run builds with gcov,
runs registered tests matching its selector and saves line and branch
details under `build/coverage/<parent>/<feature>/report.json`. Coverage
measures execution. Review the assertions separately. A passing test count
alone does not close any column. Use an unfiltered suite for the overall count, including legacy tests
outside these selectors.

- **Lifecycle** includes fresh, failed initialization, repeated destruction,
  self move, moves between states, invalid use, reinitialization and destructor
  behavior for each class. For plain values review reset, reuse, and borrowed
  resources including invalid lifecycle calls where applicable.
- **Input/output** includes observable results, limits, ordering and repeatability.
- **Failure** includes invalid input, exact downstream errors, partial state,
  cleanup, retry, allocation and locking where applicable.
- **Evidence** records the platforms and measured gaps. Keep exclusions visible.

## Review queue

| Feature | Lifecycle | Input/output | Failure | Evidence |
| --- | --- | --- | --- | --- |
| AI/Navigation | value reuse and borrowed wall lifetimes | distance budget, arrival, shortcut and A* detour | endpoint locks, invalid vectors, sweep overflow and retry | 46 Windows and Ubuntu, 65/65 lines, 52/52 branches |
| AI/Steering | Pending | Pending | Pending | Pending |
| AI/Perception | Pending | Pending | Pending | Pending |
| Audio/WavStream | Pending | Pending | Pending | Pending |
| Audio/Music | Pending | Pending | Pending | Pending |
| Audio/Effects | Pending | Pending | Pending | Pending |
| Audio/Spatial | Pending | Pending | Pending | Pending |
| Audio/Sound | Pending | Pending | Pending | Pending |
| Audio/Device | Pending | Pending | Pending | Pending |
| Audio/Mixer | Pending | Pending | Pending | Pending |
| Development/Inspector | Pending | Pending | Pending | Pending |
| Development/Scenario | Pending | Pending | Pending | Pending |
| Development/Replay | Pending | Pending | Pending | Pending |
| Engine/Core | Move matrix and invalid-state aborts | Tick budgets and callback order | Stop, reentry, overflow and retries | 105 passed on Windows and Ubuntu. GCC 97/97 lines, 42/42 branches. |
| Engine/Entity | 36 moves, failed and moved guards, destructor balance | Identity, stale handles, slot reuse, commit and cancel | Generation exhaustion, allocation, visitor rollback | 47 passed on Windows and Ubuntu. GCC 189/189 lines, 82/84 branches. |
| Engine/Event | 36 move pairs, guards, reuse | FIFO, wraparound, listener identity | capacity, reentry, first callback error | 68/68 Windows and Ubuntu, 114/114 lines, 64/64 branches |
| Engine/Simulation | 36 move pairs, guards, restart | timing, snapshots, replay, phase order | sticky phase errors, reentry, overflow | 172/172 Windows and Ubuntu, 179/179 lines, 138/138 branches |
| Engine/Transform | 36 state pairs, guarded calls, retry | hierarchy, 3D composition, handle reuse | all 12 overflow outputs, allocation, generation exhaustion | 125/125 Windows and Ubuntu, 237/238 lines, 140/142 branches |
| Engine/Input | move pairs, all guarded methods, simulation lifetime | all actions, full bindings, disconnect and replay | invalid input, busy and failed simulation, retry | 66/66 Windows and Ubuntu, 149/150 lines, 81/82 branches |
| Engine/Prefab | snapshot reuse, borrowed registry and cache lifecycle | field order, signed limits, override aliasing | definition errors, missing assets, atomic spawn | 28/28 Windows and Ubuntu, 81/81 lines, 72/72 branches |
| Engine/Resource | 36 state pairs, provider ownership and guards | load, borrow, reload, dependency release order | exhaustion, partial provider failure, reentry, retry | 96/96 Windows and Ubuntu, 191/191 lines, 133/134 branches |
| Engine/Scene | 49 move pairs, invalid state guards, destructor | scene transitions, pending requests, replay | reentry, callback failures, allocation, rollback | 62/62 Windows and Ubuntu, 126/126 lines, 64/64 branches |
| Graphics/Animation | Pending | Pending | Pending | Pending |
| Graphics/Camera | Pending | Pending | Pending | Pending |
| Graphics/Renderer | Pending | Pending | Pending | Pending |
| Graphics/Render2D | Pending | Pending | Pending | Pending |
| Graphics/Render3D | Pending | Pending | Pending | Pending |
| Physics/Collision | Pending | Pending | Pending | Pending |
| Physics/Character | Pending | Pending | Pending | Pending |
| Physics/Raycast | Pending | Pending | Pending | Pending |
| Physics/RigidBody | Pending | Pending | Pending | Pending |
| Physics/SpatialPartition | Pending | Pending | Pending | Pending |
| Physics/Constraint | Pending | Pending | Pending | Pending |
| Physics/World | Pending | Pending | Pending | Pending |
| Physics/Trigger | Pending | Pending | Pending | Pending |
| UI/Font | Pending | Pending | Pending | Pending |
| UI/Layout | Pending | Pending | Pending | Pending |
| UI/Widget | Pending | Pending | Pending | Pending |
| UI/Theme | Pending | Pending | Pending | Pending |
| UI/Menu | Pending | Pending | Pending | Pending |
| UI/Accessibility | Pending | Pending | Pending | Pending |

## Previously reviewed Libft dependencies

| Feature | Lifecycle | Input/output | Failure | Evidence |
| --- | --- | --- | --- | --- |
| AI/BehaviourTree | 144 state pairs, guarded receivers and retry | tick order, callback replacement, copied records | ownership, allocation, lock failure, diagnostic propagation | 561 Windows, Ubuntu 558 plus 3, 1020/1095 lines, 317/374 branches |
| AI/Pathfinding | transfers, guards and ownership | A* and graph reference comparisons, cache invalidation | mutex, allocation, listener and output errors | 657 Windows and Ubuntu, 912/972 lines, 403/498 branches |

## Review notes

### Engine/Core

[Recovery](../Test/Test/test_engine_core_recovery.cpp) completes the public
operation checks after initialization failure and move. It verifies repeated
destruction, self move, preserved errors and restart. The
[move matrix](../Test/Test/test_engine_core_move_states.cpp) covers all 36
source and destination combinations. The [callback tests](../Test/Test/test_engine_core_callback_boundaries.cpp)
verify tick commit order and that a rejected move during a callback leaves
the source usable. An active destination now rejects replacement through
destroy(), and move() propagates its exact status. Windows GCC coverage
measured engine_core.cpp. The Ubuntu run used ASan and UBSan.

### Engine/Entity

[Registry tests](../Test/Test/test_engine_entity_registry_lifecycle.cpp)
exercise all guarded methods after invalid initialization, denied allocation,
move and destroy. [Generation tests](../Test/Test/test_engine_entity_registry_generation.cpp)
use an isolated test-only counter to force a stale read, reserve the final
generation and reject more creates without losing a pending removal.
The [move matrix](../Test/Test/test_engine_entity_registry_move_states.cpp)
checks fresh, destroyed, failed, empty, live and pending registries.

Windows x64 GCC left two branches untaken. The UINT32_MAX capacity guard
rejects inputs before the larger PTRDIFF_MAX byte limit can fire. The array
placement expression also has a compiler-generated edge after the size
and null checks. Retain the size guard for narrower targets. These counts
do not establish 32-bit coverage. The Ubuntu run used ASan and UBSan.

### Engine/Event

[Recovery tests](../Test/Test/test_engine_event_recovery.cpp) distinguish
listeners by type, callback and context. Moving into a dispatching queue
propagates the destination destroy error. Moving from a dispatching queue
rejects the operation before changing either queue. Ubuntu used ASan and
UBSan. The standalone reference compared one million operations on both
platforms before the teardown refactor.

### Engine/Simulation

[Lifecycle tests](../Test/Test/test_engine_simulation_lifecycle.cpp)
exercise each method after failed initialization and move. A paused
snapshot retains the final pending tick, fractional time and held input
at the index limit. Destination teardown propagates errors during dispatch.
The first Ubuntu sanitizer run stopped in the optional callback tests.
The shared fixture bound a reference through a null pointer before checking
whether the probe was enabled. Moving that binding after the check fixed
the fixture. The complete selector passed with ASan and UBSan enabled.

### Engine/Transform

[Overflow tests](../Test/Test/test_engine_transform_overflow.cpp) isolate
each nonfinite matrix component, verify all output sentinels and retry
after repairing the parent. The generation test uses a thread-local
test counter to force a stale read and exhaustion without affecting
other trees. Ubuntu used ASan and UBSan. Windows GCC left the array
placement edge after checked allocation and the defensive destroy error
return in move uncovered. The current destroy always succeeds.

### Engine/Input

[Recovery tests](../Test/Test/test_engine_input_recovery.cpp)
exercise all 128 bindings and all 64 actions. Failed submission preserves
all three masks across a move. Successful retry clears only the edges.
Submitting to an invalid simulation aborts in the simulation method.
Windows GCC left the defensive teardown error return in move uncovered
because destroy always succeeds. Ubuntu used ASan and UBSan.

### Engine/Prefab

Prefab instances are plain values. [Lifecycle tests](../Test/Test/test_engine_prefab_lifecycle.cpp)
cover both owners after failed initialization, allocation denial and move,
including retry on a restarted owner. Spawn tests compare exact validation
errors, previous output and registry size. Ubuntu used ASan and UBSan.

### Engine/Resource

[Recovery tests](../Test/Test/test_engine_resource_recovery.cpp)
check the final generation and rejected reload before provider entry,
cross-provider ownership, and a busy destination rejecting an incoming
cache without losing either asset. The sole unobserved Windows GCC branch
is compiler-generated array placement after checked allocation. Ubuntu
used ASan and UBSan.

### Engine/Scene

[Move tests](../Test/Test/test_engine_scene_move_states.cpp)
cross fresh, destroyed, failed, empty, pending, active and transitioning
managers. Cleanup cannot restart a destroyed source during transfer.
Failed setup and moved-from guards exercise all seven public operations.
Ubuntu used ASan and UBSan.

### AI/BehaviourTree

Added 205 registrations. The [tree transfers](../Test/Test/test_game_behavior_tree_move_states.cpp)
and [record transfers](../Test/Test/test_game_behavior_record_transfer.cpp)
include fresh, destroyed and populated owners. Invalid class calls now
abort in the owning method. Two older tests inspected moved-from action
fields through public getters. They now check the cleared storage in the
test build, with separate abort checks for those getters.

Fixed stale diagnostics skipping unrelated children, suppressed lock
errors in root replacement and lost errors in cleanup and transfers.
Ubuntu ASan and UBSan passed 558 tests followed by 73 tests in the
changed files, including the three additions. Do not sum those runs.
Remaining GCC gaps include post-abort statements, the protected
validate_child helper, exception handling, and internal initialization
and teardown errors. This is a review checkpoint with open coverage gaps.

### AI/Pathfinding

The 126 added cases cover [transfers](../Test/Test/test_game_path_transfer.cpp),
[moved receivers](../Test/Test/test_game_path_moved_guards.cpp) and
[failures](../Test/Test/test_game_path_failures.cpp). Both platforms passed
the selector including 14 previously omitted operand tests. A listener error
leaves the edit committed and invalidates the cached route by revision.
Unmeasured paths include intermediate allocation and teardown failures,
changing locks during a search and returns after nonreturning guards.
This earlier dependency review is outside the engine count.

### AI/Navigation

The agent is a plain value. The [validation cases](../Test/Test/test_ai_navigation_validation.cpp)
exercise nonfinite coordinates and a finite endpoint that rounds to infinity
during collision testing. Both APIs preserve the agent and accept a corrected
route. The separate borrowed-vector checks cover uninitialized and destroyed
wall endpoints.
