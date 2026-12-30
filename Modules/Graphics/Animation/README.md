# Graphics/Animation

Use [ft_sprite_animation](animation.hpp) to select atlas rectangles on a
simulation clock. Each frame lasts a positive number of ticks. Advancing
time and drawing are separate, so skipped renders and repeated captures
do not change playback.

## Play a clip

```cpp
static constexpr ft_animation_frame frames[] = {
    {{0, 0, 16, 16}, 2U}, {{16, 0, 16, 16}, 3U}
};
static constexpr ft_animation_clip walk = {1U, frames, 2U, FT_TRUE};
ft_sprite_animation player;
int32_t status = player.initialize(walk);
if (status == FT_ERR_SUCCESS)
    status = player.advance(2U);
```

On success the second frame is visible at ticks 2, 3 and 4. Tick 5 wraps
to the first frame. Between an initialized renderer's `begin` and `finish`,
call `player.draw(renderer, atlas, destination)` and check its result.
For batched drawing use `player.state().source` with
[Render2D](../Render2D/README.md). Atlas bounds are checked at draw time.

The player copies clip descriptors and borrows their frame arrays. Keep
both active and queued arrays alive and immutable until released, including
after moving playback to another player. The atlas is borrowed only during
drawing. The player is single-threaded and allocates no heap storage.

## Playback rules

| Operation | Effect |
| --- | --- |
| `play(clip)` | Restart immediately at tick zero, unpause and clear the queue. |
| `queue(clip)` | Cut to the new clip at the next cycle boundary, even when looping. Extra ticks carry into the new clip. |
| `cancel_transition()` | Clear the single pending clip. An empty queue is valid. |
| `set_paused(FT_TRUE)` | Freeze advancement. Drawing and seeking remain available. |
| `seek(tick)` | Select a tick below the duration without changing pause or queue. Seeking can rewind a finished clip. |
| `advance(ticks)` | Skip whole cycles or hold the last pose of a completed one-shot at tick equal to duration. |
| `state()` | Read the current clip ID, pending ID (zero if empty), tick, duration, frame index, rectangle, pause and completion flags. |

Use a nonzero ID, a nonempty frame array, valid boolean flags and positive
frame dimensions and durations. Invalid values return `FT_ERR_INVALID_ARGUMENT`.
Negative origins, rectangles outside the signed 32-bit coordinate range,
oversized arrays and out-of-range seeks return `FT_ERR_OUT_OF_RANGE`.
Queueing after completion returns `FT_ERR_INVALID_STATE`. A second pending
clip returns `FT_ERR_ALREADY_EXISTS`. Failed playback commands preserve state.

Check initialization before calling playback methods. Double initialization
and playback on an uninitialized or destroyed player abort. Initialization
can be retried after failure. Destruction is idempotent. Use `move` for
explicit transfer, which releases the previous destination and leaves a
distinct live source destroyed.

## Build and verify

```sh
make Graphics/Animation
make test-Graphics-Animation
g++ -std=c++17 Examples/graphics_animation/main.cpp build/features/Graphics/Animation.a -pthread -o build/fox
./build/fox
```

The [fox demo](../../../Examples/graphics_animation/main.cpp) checks all 120
frames without opening a window. To export the six-second loop on a
little-endian Linux host, supply a new output filename.

```sh
./build/fox build/fox.bgra
ffmpeg -f rawvideo -pixel_format bgra -video_size 320x180 -framerate 20 -i build/fox.bgra -vf scale=640:360:flags=neighbor -loop 0 build/fox.gif
```

The registered tests cover lifecycle violations, boundaries, timing,
moves and captured pixels. The standalone [reference test](../../../Test/Reference/test_graphics_animation.cpp)
compares 100,000 seeded operations against a one-tick model.
