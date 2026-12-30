# Engine/Event

Use an `ft_event_queue` to deliver a gameplay fact to several systems on
one thread. In the [key and door example](../../../Examples/engine_event/main.cpp),
the door and the HUD both observe a key pickup. The second pickup unlocks
the door at commit. The HUD receives the door notification on the next tick.

## Run the example

From the repository root on Linux, run the following commands.

```bash
make Engine/Event Engine/Simulation
g++ -std=c++17 -Wall -Wextra -Werror Examples/engine_event/main.cpp \
    build/features/Engine/Event.a build/features/Engine/Simulation.a -pthread -o build/event-example
./build/event-example
g++ -std=c++17 -O2 -Wall -Wextra -Werror Test/Reference/test_engine_event_queue.cpp \
    build/features/Engine/Event.a -pthread -o build/event-model
./build/event-model
make test-Engine-Event
```

The [reference check](../../../Test/Reference/test_engine_event_queue.cpp)
uses a fixed seed to compare one million operations against a deque and
an ordered listener list. It compares callback order, payloads, errors
and pending counts after each operation.

[Event](event.hpp) works independently of Simulation. Include only the
event header and link only the Event archive when driving your own loop.
With `ft_simulation`, call `dispatch()` from the `events` callback after
physics and before commit. One call marks one delivery batch.

## Ownership and ordering

- Initialise the queue and check the return value. The queue stores up to
  128 events and 32 subscriptions inline. Queue operations do not allocate.
  A callback may allocate or return an error.
- A posted event copies three unsigned 64-bit words. Use a nonzero game
  type ID, a stable source ID and a value such as a key mask. Zero is
  valid for source and value. Keep pointers and device events out of the
  payload. The callback's event reference lasts only for the call.
- Subscribe with a type, a non-null handler and an optional borrowed
  context. The same tuple can appear only once. Unsubscribe with the
  same three arguments before releasing the context. Re-subscribing puts
  the handler last. Subscription changes apply to all still-queued events.
- Dispatch consumes the events present at entry in FIFO order. Each goes
  to matching subscribers in registration order. Unhandled events are
  consumed. Handlers can inspect `pending()` and post more events. The
  current event has already left the queue and new posts wait for the
  next dispatch. This keeps recursive posting bounded per call.
- During delivery, recursive dispatch, subscription changes, destruction
  through `destroy()` and moves involving that queue return
  `FT_ERR_INVALID_STATE`. Keep the actual C++ object and all borrowed
  contexts alive until delivery returns.
- Moving transfers pending events and subscriptions and replaces the
  destination's contents. Context pointers retain their original values.
  If a context refers to the previous queue, rebind it before dispatch.
  Destroying a queue discards its pending events and registrations without
  calling handlers. Initialise it again before reuse.

## Errors and recovery

Invalid type or handler arguments return `FT_ERR_INVALID_ARGUMENT`.
A duplicate registration returns `FT_ERR_ALREADY_EXISTS`. A missing
registration returns `FT_ERR_NOT_FOUND` on removal. Full queues and
subscription lists return `FT_ERR_FULL` without replacing entries.

When a handler fails, dispatch finishes the remaining handlers for that
event, returns the first error and leaves later events queued. The
failed event is consumed. The next dispatch starts with the oldest
remaining event. Already applied effects and posts are retained. For a
game that needs rollback, restore the game and queue together before
resuming the clock. The simulation snapshot does not contain this queue.
Record deferred work as game state or take replay checkpoints with no
pending events.
