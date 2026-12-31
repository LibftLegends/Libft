# Engine/Input

Map device controls to game-defined action IDs before advancing the fixed
clock. The [menu example](../../../Examples/engine_input/main.cpp) accepts a
mouse click and a keyboard sample without a window. From the Libft root on
Linux, build and run it with the following commands.

```sh
make Engine/Input
g++ -std=c++17 Examples/engine_input/main.cpp build/features/Engine/Input.a -pthread -o build/menu
./build/menu
make test-Engine-Input
```

## From controls to actions

Use [input.hpp](input.hpp) and give each action a stable index from 0 to 63.
For example, bind both Enter and a primary button to action 0. A binding
takes an index. The corresponding bit in a tick is `1ULL << action`.
Include the meaning of those indices in your simulation content version.

- Create one single-threaded `ft_input` per independent input context. Call
  `initialize()` and check its result before use. The object holds up to
  `FT_INPUT_BINDINGS` (128) pairs inline and allocates no heap memory.
  `move(source)` replaces the destination, transferring held controls and
  pending edges. A destroyed source propagates its state. `destroy()` is
  repeatable. Reinitialization after destruction starts empty.
- An `ft_input_control` identifies an `ft_input_device` (keyboard, mouse,
  controller or touch), device instance and control code. The backend or
  game defines the numeric codes. Different instances can reuse codes.
  The caller polls hardware and owns device lifetimes.
- `bind(control, action)` is idempotent, including at capacity. A new pair
  at capacity returns `FT_ERR_FULL`. Adding an action to an already tracked
  held control presses it. `unbind(control, action)` returns
  `FT_ERR_NOT_FOUND` for a missing pair. Removing the last held source
  releases the action. Removing the last binding forgets that control.
- Use `feed(ft_input_event{control, down})` for ordered events. A press
  and release can both occur before the next tick. Repeated states do
  not create edges. Unbound controls are ignored.
- For a polled device, use `sample(device, instance, down_codes, count)`
  with the complete list of currently held codes. Codes absent from that
  device are released. The list is borrowed only during the call. Duplicates
  and unknown codes are harmless. A change between two keys for the same
  action in one sample preserves the hold. A sample cannot recover taps
  that begin and end between polls. Use ordered events for those.
- `disconnect(device, instance)` releases just that device. Use
  `release_all()` on focus loss. Both preserve bindings and pending edges.
- Invalid device kinds, non-boolean event states, null nonempty samples and
  indices outside `FT_INPUT_ACTIONS` return `FT_ERR_INVALID_ARGUMENT`
  without changing state or output arguments.

## Keyboard and mouse example

The optional [DUMB adapter](../../../Examples/engine_input/dumb_menu.cpp)
uses the public controls interface. Link the adapter into a game that already
uses DUMB. Bind `MENU_ENTER` and `MENU_CLICK` from
[dumb_menu.hpp](../../../Examples/engine_input/dumb_menu.hpp) to the same
action. After calling `ft_dumb_controls_poll()` once per frame, call
`sample_menu(input)`, check its status, then submit. Holding one control
while releasing the other in the same poll keeps the action active.
The [adapter check](../../../Test/Reference/test_engine_input_dumb.cpp)
uses the DUMB test hooks to exercise all 16 transitions without reading
a physical keyboard or mouse.

## Tick boundaries

Query `is_held`, `was_pressed` and `was_released` with an action index
and an `ft_bool` output. `pending()` returns all three masks without
consuming them. Pressed and released record whether a transition happened,
not the number or order of transitions.

Call `submit(simulation)` on an initialized [Simulation](../Simulation/README.md)
before advancing time. Only a successful submission clears local edges.
Held actions persist. The clock combines edges until a tick runs, including
frames that produce no ticks. During gameplay use `tick.actions` so catch-up
ticks consume each edge once. Submit one combined input context per clock
because each submission replaces its held mask.

Record and replay the resulting simulation ticks. The simulation checkpoint
owns submitted actions. It does not contain device bindings or unsubmitted
events. After restoring, resample live devices before resuming live play.

## Regression checks

The [tests](../../../Test/Test/test_engine_input_sequences.cpp) compare all
15,625 sequences of six press, release and focus-loss operations on two
sources with an independent state model. The other Input files cover
lifecycle aborts, all move states, capacity, polling, failed submission,
checkpoint restore and replay. Run `make test-Engine` for the integrated
engine suite.

The [stream reference](../../../Test/Reference/test_engine_input_stream.cpp)
checks 100,000 deterministic operations using only public headers. A second
model stores a bit set per control and compares held, pressed and released
masks after each change and at irregular tick boundaries.

```sh
g++ -std=c++17 Test/Reference/test_engine_input_stream.cpp build/features/Engine/Input.a -pthread -o build/input-reference
./build/input-reference
```

For the optional DUMB check on Linux with X11 development headers, use the
same test build flags on all participating sources.

```sh
g++ -std=c++17 -DLIBFT_INTERNAL_HEADERS -DLIBFT_TEST_BUILD \
    Test/Reference/test_engine_input_dumb.cpp Examples/engine_input/dumb_menu.cpp \
    Modules/Backends/DUMB/backends_dumb_controls.cpp Modules/Engine/Input/engine_input.cpp \
    Modules/Engine/Simulation/engine_simulation.cpp build/features/Engine/Input.a \
    -lX11 -pthread -o build/input-dumb
./build/input-dumb
```

## Live device changes

Use `active_source()` for prompts. It starts as keyboard instance 0.
A newly pressed bound control selects its device and instance, including
when another binding already holds the same action. Repeats, releases,
unchanged samples, unbound buttons and idle sticks leave the choice alone.
Use `pointer_motion(instance, dx, dy, threshold)` for real relative mouse
movement. Positive thresholds are inclusive on either axis. Filter cursor
warps in the host. For analog input, use the Controller adapter dead zone
and bind the relevant axis directions.

Disconnecting the active device selects the first remaining held binding
in binding order or keyboard 0 when idle. Focus loss can use `release_all()`
to release actions while retaining prompt style. A move transfers the
selection. Destruction resets it. All three new methods require a live input.

For a host with its own fixed tick, `consume()` returns pending actions and
clears both edge masks while keeping held actions. Call once per tick.
Hosts using `submit()` should continue using that method alone.
