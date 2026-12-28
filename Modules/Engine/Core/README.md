# Engine/Core

Build and run the [example](../../../Examples/engine_core/main.cpp) from
the Libft root on Linux.

```sh
make Engine/Core
g++ -std=c++17 Examples/engine_core/main.cpp build/features/Engine/Core.a -pthread -o build/engine-example
./build/engine-example
make test-Engine-Core
```

The example moves a player one position by hand and runs the same update
until the player reaches position five. It exits with zero on success.
Only [engine.hpp](engine.hpp) is needed by the client.

## One step

Use `ft_engine_callbacks callbacks = {}` and set `callbacks.update`.
Initialize and check your services first. Pass the callbacks and a pointer
to your state to `ft_engine::initialize`. A missing update returns
`FT_ERR_INVALID_ARGUMENT` and leaves the engine ready for another attempt.
A null context is valid when the callbacks do not need state.

Each callback sees the same tick number within a step. Count starts at zero.

| Phase | Stop requested in this phase | Callback returns an error |
| --- | --- | --- |
| Poll input, if installed | Skip update and presentation | No update committed |
| Update once | Commit and present the final update | Skip presentation and leave the count unchanged |
| Present committed state, if installed | Finish the step | Keep the committed update |

An error stops dispatch and is returned unchanged by subsequent `step`
and `run` calls. The engine cannot undo writes to borrowed data. Stage
fallible changes in the game before committing them. A normal stop makes
subsequent calls succeed without running callbacks. `run(0)` does no work.
A step that would overflow the counter fails before polling. The runner
does no sleeping or wall-clock scheduling.

## Lifetime and ownership

Use one thread per runner. During dispatch, queries and `request_stop`
are safe. Nested `step` or `run`, teardown and transfers between runners
return `FT_ERR_INVALID_STATE`. Never delete an engine from its callback.
Call `move` only between steps. It replaces the destination and leaves
the source destroyed. Moving a destroyed source propagates that state.

Stop the loop and call `destroy` before releasing callback targets and
services in reverse order. Check cleanup separately from the first failure.
Repeated destruction is harmless. To restart, destroy and initialize again.
Using a fresh or destroyed runner for dispatch, queries or stop requests
triggers the shared lifecycle abort. See [the project rules](../../../AGENTS.md)
and [the API overview](../README.md).
