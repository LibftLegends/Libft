# Engine regression audit

## World and engine expansion

The 156 focused cases include the existing streaming tests. They passed on
Ubuntu with ASan, UBSan and leak detection. A separate GCC coverage run
executed 1,899 of 1,901 measured C++ lines across the expansion and streaming.
The audio cue search has a defensive fallback after counting valid matches.
Material response checks that interpolating two finite speeds stays finite.
Neither guard fired. This figure excludes the four supporting implementations
(Camera, TileCollision, Validation and Decision), the live GPGR backend,
the project CLI and headers. It measures lines, not branch or platform coverage.

## Earlier measurements

The [platformer verification record](engine_implementation_progress.md#2d-platformer-features)
covers the 13 later features. Their tests are separate from the historical
coverage measurements below.

The nine submodules under `Modules/Engine/` passed 769 focused tests
on each platform. GCC measured 1,363 of 1,365 lines and 816 of 822
branches on Windows. The notes below explain the remaining gaps.
The 23 additional features passed 740 focused tests per platform. Earlier Libft
dependencies stay in the full tester. The [implementation tracker](engine_implementation_progress.md)
lists the remaining design work.

Run `python -B tools/engine_coverage.py Engine/Core --archive Test/build/Full_Libft_test.a`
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
| AI/StateMachine | reset, reused state and borrowed tables | rule priority, self transitions and event streams | guard and action errors, invalid tables, retry | 35 Windows and Ubuntu, 26/26 lines, 24/24 branches |
| Graphics/Texture | borrowed views and writer reuse | alpha filtering, stride, wrapping and clamping | invalid spans, nonfinite coordinates and upload retry | 43 Windows and Ubuntu, 68/68 lines, 44/44 branches |
| Graphics/Material | borrowed pixel changes, reset and reuse | all byte products and alpha thresholds | sampler, view, mode and coordinate errors with retry | 24 Windows and Ubuntu, 26/26 lines, 18/18 branches |
| Graphics/Mesh | empty, reused and edited views | winding, transforms, colors and bounds | nonfinite vertices, bad indices, partial writes and retry | 36 Windows and Ubuntu, 36/36 lines, 38/38 branches |
| Graphics/Shader | stage and context reuse | ordered callbacks, material discard and early stop | invalid data, callback failure and retry | 22 Windows and Ubuntu, 26/26 lines, 34/34 branches |
| Graphics/Lighting | borrowed light reuse and in-place output | RGB accumulation, scaled normals and opacity | bad direction, intensity and count with retry | 29 Windows and Ubuntu, 45/45 lines, 36/36 branches |
| Graphics/Shadow | edited and reused depth buffers | clipped neighborhoods, bias and ties | invalid dimensions, late depth failure and retry | 31 Windows and Ubuntu, 34/34 lines, 46/46 branches |
| Graphics/Particle | spawn, expiry, full array and slot reuse | motion, stable order and lifetimes | invalid storage, nonfinite input and overflow rollback | 30 Windows and Ubuntu, 53/53 lines, 52/52 branches |
| Graphics/PostProcessing | in-place edits and reuse | clamp, rounding, stride and alpha | bad spans, all coefficient positions and retry | 39 Windows and Ubuntu, 39/39 lines, 20/20 branches |
| Voxel/Streaming | start, resume, completion and unload | overlap, ordering and per-tick budgets | coordinate bounds, cursor overflow and callback retry | 28 Windows and Ubuntu, 48/48 lines, 46/46 branches |
| Multiplayer/Session | all 49 move pairs, guards, restart and release | capacity, stale handles, readiness and phases | allocator denial, registry errors and retry | 67 Windows and Ubuntu, 113/113 lines, 54/54 branches |
| Multiplayer/Replication | reset, reuse, replay and resynchronization | byte order, high bits and field masks | stale ticks, missing baseline, length and capacity | 26 Windows and Ubuntu, 72/72 lines, 66/66 branches |
| Multiplayer/Synchronisation | first sample, subsequent replies and reset | latency, delay, bracketing and hold | reordered input, clock overflow and retry | 25 Windows and Ubuntu, 42/42 lines, 42/42 branches |
| Multiplayer/Prediction | history reset and in-place reconciliation | tick prefixes, idle input and high ticks | bad history, gaps and callback error rollback | 23 Windows and Ubuntu, 30/30 lines, 26/26 branches |
| Multiplayer/Matchmaking | unmodified queue, retry and reuse | age, mode, rating and tie order | duplicates, bad IDs, missing queue and no match | 24 Windows and Ubuntu, 43/43 lines, 46/46 branches |
| Development/Profiler | zeroed counters, interval reset and reuse | extrema, totals and budget equality | clock and task failures, reversed time and overflow | 19 Windows and Ubuntu, 32/32 lines, 34/34 branches |
| Development/Capture | fresh, failed, moved and destroyed renderer, buffer reuse | completed frame, border pixels and layout | incomplete frame, bad capacity and retry | 14 Windows and Ubuntu, 15/15 lines, 8/8 branches |
| Development/Validation | record and diagnostic reuse | first failing record, forward references and paths | cycles, duplicate IDs, missing assets and callback errors | 27 Windows and Ubuntu, 60/60 lines, 66/66 branches |
| Development/Documentation | static string lifetime and output reuse | sorted enumeration, dependencies and search | bad names, invalid indices and stale generation | 19 Windows and Ubuntu, 21/21 lines, 12/12 branches |
| AI/Steering | value reuse and borrowed wall lifetimes | arrival, acceleration, collision normals on all three planes | nonfinite steps, invalid limits, velocity overflow and lock failures | 54 Windows and Ubuntu, 59/59 lines, 74/74 branches |
| AI/Perception | value reuse and borrowed wall lifetimes | range, cone, layers, nearest distance and ID tie order | late invalid coordinates, visibility errors and retry | 48 Windows and Ubuntu, 52/52 lines, 68/68 branches |
| AI/Navigation | value reuse and borrowed wall lifetimes | distance budget, arrival, shortcut and A* detour | endpoint locks, invalid vectors, sweep overflow and retry | 46 Windows and Ubuntu, 65/65 lines, 52/52 branches |
| Input/Keyboard | borrowed input guards, disconnect, move and rebind | chord overlap, shared actions and modifier masks | late conflict, invalid spans, retry | 23 Windows and Ubuntu, 19/19 lines, 26/26 branches |
| Input/Mouse | input and renderer guards, focus and resize | button masks, scroll, canvas and border | suspended renderer, recovery | 25 Windows and Ubuntu, 27/27 lines, 16/16 branches |
| Input/Controller | input guards, disconnect and rebind | normalized axes, thresholds and extremes | invalid calibration preserves output and actions | 28 Windows and Ubuntu, 26/26 lines, 22/22 branches |
| Input/Touch | input and renderer guards, cancellation and rebind | contact order, shared controls and overlaps | duplicate IDs, invalid extents, suspension and retry | 29 Windows and Ubuntu, 34/34 lines, 44/44 branches |
| Engine/Core | Move matrix and invalid-state aborts | Tick budgets and callback order | Stop, reentry, overflow and retries | 105 passed on Windows and Ubuntu. GCC 97/97 lines, 42/42 branches. |
| Engine/Entity | 36 moves, failed and moved guards, destructor balance | Identity, stale handles, slot reuse, commit and cancel | Generation exhaustion, allocation, visitor rollback | 47 passed on Windows and Ubuntu. GCC 189/189 lines, 82/84 branches. |
| Engine/Event | 36 move pairs, guards, reuse | FIFO, wraparound, listener identity | capacity, reentry, first callback error | 68/68 Windows and Ubuntu, 114/114 lines, 64/64 branches |
| Engine/Simulation | 36 move pairs, guards, restart | timing, snapshots, replay, phase order | sticky phase errors, reentry, overflow | 172/172 Windows and Ubuntu, 179/179 lines, 138/138 branches |
| Engine/Transform | 36 state pairs, guarded calls, retry | hierarchy, 3D composition, handle reuse | all 12 overflow outputs, allocation, generation exhaustion | 125/125 Windows and Ubuntu, 237/238 lines, 140/142 branches |
| Engine/Input | move pairs, all guarded methods, simulation lifetime | all actions, full bindings, disconnect and replay | invalid input, busy and failed simulation, retry | 66/66 Windows and Ubuntu, 149/150 lines, 81/82 branches |
| Engine/Prefab | snapshot reuse, borrowed registry and cache lifecycle | field order, signed limits, override aliasing | definition errors, missing assets, atomic spawn | 28/28 Windows and Ubuntu, 81/81 lines, 72/72 branches |
| Engine/Resource | 36 state pairs, provider ownership and guards | load, borrow, reload, dependency release order | exhaustion, partial provider failure, reentry, retry | 96/96 Windows and Ubuntu, 191/191 lines, 133/134 branches |
| Engine world runtime | actor eviction, reload, task reuse, worker cancellation and drain | clock, origin, signed partition, journal, scheduling and cross-feature journeys | corrupt saves, overflow, worker and transfer retry | 14 focused Windows and Ubuntu sanitizer cases plus 100,000 reference ticks |
| AI expansion | expiration, replacement, re-election, replay | directed bonds, migration, group offsets, routines, needs, messages, routing | saturation, malformed links, partial broadcast, overflow | 18 focused cases and 64,000 independent routes |
| Gameplay expansion | respawn, cooldown, landing, discovery, migration | offers, flags, standings, survival | callback failure, migration rollback, bounds and cooldown overflow | 18 focused checks and 100,000 survival intervals |
| Streaming resources and 2D graphics | cancellation, release, particle reuse, transitions | bones, light, viewport, offsets and order | invalid clips, overflow, callbacks and partial loads | 16 focused tests and 10,000 reference frames |
| Physics and environment | breaking and retry, anchors, weather transitions | moving contacts, climb and jump candidates, currents and friction | invalid geometry, capacity, failed removal | 16 focused tests and 100,100 contact checks |
| Audio and GPGR scene | block reuse, interrupted fades, geometry replacement, target resize and release | formats, attenuation, depth and lit pixels | short reads, invalid mesh, out-of-range filter, oversized resize | 15 focused checks plus three hidden 2,048-frame runs |
| Development tools | reload, retry, failure, cleanup | headless input, event order, inspection, comparisons and thresholds | bad data and callback failures | 14 focused checks and 14 Ubuntu project tests |
| Engine/Streaming | cold start, retarget, cancel, drain and reuse | signed coordinates, prediction, 600 moving windows, simulation timing | stale worker, capacity, budget, load, save and eviction retries | 16 focused Windows cases passed |
| Engine/Scene | 49 move pairs, invalid state guards, destructor | scene transitions, pending requests, replay | reentry, callback failures, allocation, rollback | 62/62 Windows and Ubuntu, 126/126 lines, 64/64 branches |
| AI/Decision | fresh utility, choice reuse and context reset | ranking, ties, switch margin and signed limits | invalid inputs, callback errors and retry | 31 Windows and Ubuntu, 26/26 lines, 30/30 branches |

## Earlier checks outside Engine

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

### AI/Decision

Plain values carry no owned state. A [public consumer](../Test/Reference/test_ai_decision.cpp)
compared 20,480 selections with an independent incumbent-bonus calculation on
both platforms. Errors at every callback position preserve the prior output.

### AI/StateMachine

The caller owns the state ID and table. The [public consumer](../Test/Reference/test_ai_state_machine.cpp)
validated all 65,536 sixteen-event sequences against a bit history on both
platforms. The callback tests verify invocation order, rejected guards and
unchanged state after errors at each of three positions.

### Graphics/Texture

The [consumer](../Test/Reference/test_graphics_texture.cpp) independently
checked 16,900 samples on each platform using integer sums. All 16 Render2D
tests passed on both after sharing the view validator. Measurements cover
graphics_texture.cpp. The backend callback was tested without GPU hardware.

### Graphics/Material

The [consumer](../Test/Reference/test_graphics_material.cpp) checked every pair
of tint and source bytes plus every pair of mask threshold and alpha values.
Both platforms passed. The focused run compiled the new Texture dependency
directly using the coverage tool's --dependency option.

### Graphics/Mesh

A [public consumer](../Test/Reference/test_graphics_mesh.cpp) compared
4,096 pairs of indexed triangles with independent matrix multiplication.
Only referenced vertices are read. Input storage must remain stable and
must not overlap the caller's triangle buffer.

### Graphics/Shader

A [public consumer](../Test/Reference/test_graphics_shader.cpp) verified 65,536
checker pixels per platform. This exercises the CPU fragment path. It makes
no claim about native GPU drivers or program compilation.

### Graphics/Lighting

A [public consumer](../Test/Reference/test_graphics_lighting.cpp) checked a
33 by 33 by 33 grid of normals against a long double calculation. Both
platforms passed, including the zero vector error and its untouched output.

### Graphics/Shadow

A [public consumer](../Test/Reference/test_graphics_shadow.cpp) checked every
binary 3 by 3 depth pattern at each cell and three radii on both platforms.

### Graphics/Particle

A [public consumer](../Test/Reference/test_graphics_particle.cpp) verified
positions and lifetimes from absolute age for 4,096 ticks on both platforms.
The emitter owns no storage. The tests separately check late errors before
compaction and the reuse of newly free slots.

### Graphics/PostProcessing

A [public consumer](../Test/Reference/test_graphics_post_processing.cpp)
compared 65,536 pixels to integer channel calculations. Each matrix
position has nonfinite and overflow cases with exact buffer checks.

### Voxel/Streaming

A [public consumer](../Test/Reference/test_voxel_streaming.cpp) compared
2,916 moves against a residency grid and rejected redundant operations.
The host callback owns terrain generation, storage and transfer rollback.

### Multiplayer/Session

The [consumer](../Test/Reference/test_multiplayer_session.cpp) ran 256
full rounds of 64 players and rejected old handles after reuse. Busy registry
failures were injected through test-build access. Runtime sessions expose
no registry mutation outside the session methods.

### Multiplayer/Replication

A [public consumer](../Test/Reference/test_multiplayer_replication.cpp)
checked all 64 fields and packet sizes after 4,096 updates on both platforms.
The tests also check prior output after errors and recovery by full snapshot.

### Multiplayer/Synchronisation

A [consumer](../Test/Reference/test_multiplayer_synchronisation.cpp) compared
65,536 reconstructed playback times with clamped signed arithmetic on both
platforms. These are deterministic clock inputs without live network traffic.

### Multiplayer/Prediction

A [consumer](../Test/Reference/test_multiplayer_prediction.cpp) verified 4,096
replicated corrections against a closed-form result with up to 63 pending
inputs. The test passes packets in memory without a live transport.

### Multiplayer/Matchmaking

A [consumer](../Test/Reference/test_multiplayer_matchmaking.cpp) compared
all permutations of six tickets over 64 mode assignments with a sorted
reference selection. Both platforms passed.

### Development/Profiler

A [consumer](../Test/Reference/test_development_profiler.cpp) compared
65,536 durations to closed-form totals over 256 different budgets.
The focused cases verify call order and untouched counters after errors.

### Development/Capture

A [consumer](../Test/Reference/test_development_capture.cpp) verified all
pixels across 256 sizes with distinct frame and border colors. These are
headless checks. Separate physical display verification remains open.

### Development/Validation

A [consumer](../Test/Reference/test_development_validation.cpp) used an
independent iterative resolver over 625 dependency graphs. Validation
checks lexical paths. Disk case and format verification belong to the
host callback.

### Development/Documentation

A [consumer](../Test/Reference/test_development_documentation.cpp) verified
all 96 selector entries on both platforms. [CLI checks](../Test/Reference/test_engine_catalog.py)
compare names and fields to manifests and reject stale generated C++ data.

### AI/Steering

The bounded step tests cover zero and invalid horizons, overflow in velocity differences and impacts normal to each axis. The public consumer samples 4,097 arrival distances. Borrowed wall endpoints retain their own lifecycle guards.

### AI/Perception

A closer target wins even with a larger ID. Equal distance and ID preserve the first position. A nonfinite coordinate in any axis after a valid candidate leaves every output field untouched. Repairing the target allows the same call to succeed. The public consumer checks 1,681 integer cone cases.

## Local tester outputs

Launch programs from `Test/`. The standalone visual programs remain opt-in.
Generated files have separate destinations.

| Directory | Contents |
| --- | --- |
| `Test/build/` | Full test archives, configuration stamps, temporary link response files and the secure-wipe runtime helper |
| `Test/build_logs/` | Benchmark JSON, visual tester log and CI diagnostics |
| `Test/tmp/build_logs/` | Temporary test files, failure records and current-test tracing when launched from Test |

The regression runner resolves `tmp/build_logs` relative to its working
directory. The visual and efficiency programs resolve `build_logs` beside
the executable. Pass the new archive path to standalone tools that take
an explicit `--archive` argument.
