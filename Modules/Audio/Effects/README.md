# Audio/Effects

Use [ft_audio_delay](effects.hpp) to add echoes to a stereo buffer. It
runs entirely on the control thread without a device. Build with
`make Audio/Effects`. The archive includes [Audio/Mixer](../Mixer/README.md).

## Apply a short echo

At 48 kHz, 4,800 frames give 100 ms of delay. Create the effect once and
keep it alive between buffers. The initializer takes dry, wet and feedback
gains in that order. Check that `delay.initialize(4800U, {800U, 400U, 250U})`
succeeds before calling this function.

```cpp
#include "Modules/Audio/Effects/effects.hpp"

int32_t render_echo(ft_audio_mixer &mixer, ft_audio_delay &delay,
    int16_t *samples, ft_size_t count)
{
    const int32_t status = mixer.mix(samples, count);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (delay.process(samples, count));
}
```

To play the result, also build [Audio/Device](../Device/README.md).
Check space with `device.queued_frames()` before rendering, then call
`device.submit_pcm({samples, count})`. The queue measures frames. A stereo
frame contains two samples. Process silence after voices end to hear the tail.
Use `clear()` to cut off echoes immediately, for example on a scene change.

## Controls and lifetime

- Delay length is a positive frame count. Initialization allocates four
  bytes per frame and zeroes the history. An unrepresentable size returns
  `FT_ERR_OUT_OF_RANGE`. Allocation failure returns `FT_ERR_NO_MEMORY`.
  Check the result before use. A failed initialization can be retried.
- The default mix is `{1000U, 500U, 0U}`, giving the full input plus one
  half-volume repeat. Dry and wet accept 0 through 1000. Feedback accepts
  0 through 999. Invalid settings or zero delay return `FT_ERR_INVALID_ARGUMENT`.
- Each channel uses its own delayed sample. Output is the dry input plus
  the wet echo, scaled in thousandths and truncated once toward zero.
  The next history value is the input plus the feedback portion of the
  echo, truncating that portion toward zero. Both saturate to signed
  16-bit range. Leave headroom for overlapping signals.
- `set_mix` preserves history. Muting the wet output still records input.
  `clear` preserves length and mix. Neither allocates. `process` updates
  samples in place, accepts zero samples as a no-op, and rejects null
  nonempty buffers or odd counts. Rejected calls preserve state and output.
- One thread owns the effect. Moving transfers pending echoes and the write
  position, replacing the destination. Destroy is idempotent. Double
  initialization or processing on a fresh or destroyed instance aborts.

## Verification

Run `make test-Audio-Effects`. The [example](../../../Examples/audio_effects/main.cpp)
renders an echo after a one-shot ends. The [reference test](../../../Test/Reference/test_audio_effects.cpp)
compares the ring buffer with a complete history for 256 delay lengths.

```sh
make Audio/Effects
g++ -std=c++17 Examples/audio_effects/main.cpp build/features/Audio/Effects.a -pthread -o build/echo
./build/echo
```
