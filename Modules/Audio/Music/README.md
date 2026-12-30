# Audio/Music

[ft_music_stream](music.hpp) adds a long track to an existing stereo PCM
buffer. The game supplies a function that reads frames by position. The
stream stores one block, regardless of track length. Build with
`make Audio/Music`. This includes [Audio/Mixer](../Mixer/README.md).

## Start a track

The [example](../../../Examples/audio_music/main.cpp) uses a small memory
fixture to demonstrate an intro, loop and outro. For WAV files use
[Audio/WavStream](../WavStream/README.md). For other formats,
supply a reader that returns samples at the device rate. For example, if
the intro lasts one second and the loop ends at five seconds at 48 kHz,
use the following setup with a track at least five seconds long.

```cpp
#include "Modules/Audio/Music/music.hpp"

int32_t start_track(ft_music_stream &stream, ft_music_source source)
{
    int32_t status = stream.initialize(source, 2048U);
    if (status == FT_ERR_SUCCESS)
        status = stream.set_loop(48000U, 240000U);
    if (status == FT_ERR_SUCCESS)
        status = stream.play();
    return (status);
}
```

All positions, loop ends, reader lengths and the block capacity are stereo
frames. The default capacity is 2048 frames. Only `mix(samples, count)`
counts individual signed 16-bit samples. Pass twice the frame count.

1. Check space on [Audio/Device](../Device/README.md) before rendering.
2. Start with a zeroed block or fill it with `mixer.mix` for game sounds.
3. Call `stream.mix` to add the track. On reader failure the block and
   playback state are unchanged. Retry this step with the same block.
   Repeating the previous step would advance effect voices twice.
4. Optionally [process effects](../Effects/README.md), then send the
   finished block with `device.submit_pcm`.

## Reader contract

An `ft_music_source` contains a function pointer, a borrowed context and a
positive frame count. A null context is fine for a stateless reader.
Keep the reader and any context alive while the stream can use them,
including after a move. The stream never closes the source.

The reader runs synchronously on the control thread, outside the device
callback. Given an absolute first frame and a count, write exactly that
many left/right pairs to the supplied buffer and return `FT_ERR_SUCCESS`,
or return an error. Do not retain the pointer or re-enter the stream.
A loop can split one block into multiple reads. A later failure discards
all output for that block. Readers must support repeating an earlier
request. Internal reader side effects cannot be rolled back.

## Playback rules

- A stream starts stopped. `play()` starts or resumes, and rewinds at
  the end of the source. `pause()` retains position. `stop()` rewinds
  without changing gain or loop settings. `position()` reports the next
  frame to read, independent of samples already waiting on a device.
- `seek(frame)` changes position without starting playback. Seeking to
  the track length stops playback. A greater value is out of range.
- `set_loop(first, end)` repeats the half-open interval when playback
  reaches its exclusive end from below. It does not seek. Positions before
  the loop play through the intro. Seeking to or beyond the loop end skips
  the loop. `clear_loop()` lets playback continue into the outro.
- `set_gain` accepts 0 to 1000. Gain scales each track sample before
  addition, truncating toward zero. The sum saturates to signed 16-bit
  range. Zero gain advances. Paused playback and the remainder of a
  final short block leave existing output untouched.
- A zero sample count is a no-op. Odd counts, nonempty null buffers,
  zero capacity, zero track length, missing readers, invalid gains and
  empty or reversed loops return `FT_ERR_INVALID_ARGUMENT`. Blocks larger
  than capacity and positions past the end return `FT_ERR_OUT_OF_RANGE`.
  Rejected commands preserve the previous state.
- Initialize and check success before use. The stream allocates four bytes
  per frame of capacity. Allocation failure returns `FT_ERR_NO_MEMORY`.
  A failed initialization can be retried. Destroy is idempotent. Explicit
  move replaces the destination and transfers controls, position, source
  and storage. Calling playback methods on a fresh or destroyed stream
  or initializing a live stream aborts.

## Verification

Run `make test-Audio-Music`. The [reference test](../../../Test/Reference/test_audio_music.cpp)
compares 20,000 randomized commands and buffers with a frame-by-frame model.

```sh
make Audio/Music
g++ -std=c++17 Examples/audio_music/main.cpp build/features/Audio/Music.a -pthread -o build/stream
./build/stream
```
