# Audio/Mixer

[ft_audio_mixer](mixer.hpp) mixes up to 32 simultaneous stereo voices into
a caller-owned buffer. It stores voice state inline and allocates no heap
memory. No audio device is required.

## Mix two overlapping effects

```cpp
#include "Modules/Audio/Mixer/mixer.hpp"

int32_t mix_example(int16_t (&output)[6])
{
    static constexpr int16_t hit[] = {12000, 8000, -6000, -4000};
    static constexpr int16_t click[] = {2000, -2000};
    ft_audio_mixer mixer;
    int32_t status = mixer.initialize();

    if (status == FT_ERR_SUCCESS)
        status = mixer.play(1U, {hit, 4U}, 1000U, FT_FALSE);
    if (status == FT_ERR_SUCCESS)
        status = mixer.play(2U, {click, 2U}, 500U, FT_FALSE);
    if (status == FT_ERR_SUCCESS)
        status = mixer.mix(output, 6U);
    return (status);
}
```

The output is `{13000, 7000, -6000, -4000, 0, 0}`. Each frame contains a
left sample followed by a right sample. Counts are individual samples,
so six samples represent three frames. All sources must use the same
sample rate as the output. Decode and resample before submitting a clip.

## Ownership and controls

- Initialize once and check the result. A second initialization and operations
  on a fresh or destroyed mixer abort. Destruction is idempotent. Explicit
  `move` replaces the destination, transfers cursors and controls and leaves
  a distinct live source destroyed. Reinitialization restores unity gain.
- Use one thread for all calls, including playback controls. For a device
  callback, submit control changes to the owning thread between buffers.
  Never mutate a mixer concurrently. The mixer does not open a sound device.
- Choose a nonzero voice ID. With [Audio/Sound](../Sound/README.md), the
  mixer retains the samples automatically and may free them when a voice
  ends. With direct `mixer.play`, keep samples readable and immutable while
  playing or paused, including after moving the mixer. A one-shot releases
  the buffer as it consumes the last frame. A looping voice keeps it until
  stopped or destroyed. Multiple voices may borrow the same samples.
- `active_count()` includes paused and muted voices. `set_paused` freezes
  a cursor. Muting with `set_gain` or `set_master_gain` keeps time advancing.
  Both gains range from 0 to 1000 (unity). Each channel sums the weighted
  samples in 64 bits, applies master gain, truncates toward zero once and
  saturates to the signed 16-bit range. No intermediate clipping occurs.
- `set_channel_gain(id, {left, right})` scales each channel independently
  from 0 to 1000 in the same calculation. New voices start with both at
  1000. [Audio/Spatial](../Spatial/README.md) computes these from positions.
- `stop(id)` releases one voice. `stop_all()` preserves master gain.
  IDs can be reused after completion or stop. The caller must retire stale IDs.
- `mix` overwrites the requested output and fills unused frames with silence.
  A zero-length request is a no-op, even with a null output. Output must
  not overlap any active clip. Rejected calls preserve playback and output.

Duplicate IDs return `FT_ERR_ALREADY_EXISTS`, and a full mixer returns
`FT_ERR_FULL`. Unknown controls return `FT_ERR_NOT_FOUND` for absent IDs.
Invalid IDs, flags, gains, pointers, odd sample counts, empty clips and
overlapping output return `FT_ERR_INVALID_ARGUMENT`. Unrepresentable
buffer sizes return `FT_ERR_OUT_OF_RANGE`. Supply the actual accessible
sample count for each buffer.

## Fades and crossfades

Use `fade_gain(id, target, frames)` to change volume, or
`fade_channels(id, {left, right}, frames)` to change balance. For example,
at 48 kHz a 10 ms transition lasts 480 stereo frames. The mixer counts
frames here, even though `mix` takes a count of individual samples.

- The next frame takes the first step. Frame N uses the exact target.
  Intermediate gains use linear interpolation rounded to the nearest
  thousandth, with ties going up. Each step uses the original endpoints.
  Zero frames applies the request immediately, including while paused.
- `fade_gain(id, 0U, frames)` keeps playing silently. `fade_out(id, frames)`
  releases the voice on its last, silent frame. A one-shot may finish sooner.
  To crossfade, start a second voice at zero gain and raise it over the
  same interval. See the [example](../../../Examples/audio_fades/main.cpp).
- Replacing a fade starts from the current gain. A volume command cancels a
  pending automatic stop. Channel changes leave volume and stop timing alone.
  Immediate setters cancel the corresponding fade. Master gain is independent.
- Pausing freezes both fades. Muting the master still advances them. Fades
  continue across loop boundaries, mixer moves and calls to `mix`. Rejected
  commands leave them intact. Already queued audio cannot be changed.

The [fade comparison](../../../Test/Reference/test_audio_fades.cpp) checks
524,288 samples against absolute frame positions with 1 to 32 voices.

## Verification

Run the registered lifecycle and playback tests with `make test-Audio-Mixer`.
The [reference check](../../../Test/Reference/test_audio_mixer.cpp) calculates
samples from absolute offsets, reverses voice order and varies buffer sizes.

```sh
make Audio/Mixer
g++ -std=c++17 Test/Reference/test_audio_mixer.cpp build/features/Audio/Mixer.a -pthread -o build/mixer-reference
./build/mixer-reference
```
