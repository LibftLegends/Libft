# Audio/Sound

Use [ft_sound](sound.hpp) to load a short effect once and play it on
multiple [mixer](../Mixer/README.md) voices. The sound owns its samples.
Each playing voice retains the version it started with.

## Load and play

```cpp
#include "Modules/Audio/Sound/sound.hpp"

int32_t play_hit(ft_audio_mixer &mixer, const char *path)
{
    ft_sound sound;
    int32_t status = sound.initialize(48000);

    if (status == FT_ERR_SUCCESS)
        status = sound.load_wav(path);
    if (status == FT_ERR_SUCCESS)
        status = sound.play(mixer, 42U);
    return (status);
}
```

The caller initializes the mixer first. Voice 42 can finish after the
local sound leaves scope. For repeated hits, keep the sound in your game,
load it before gameplay and call `sound.play(mixer, id, gain, loop)` with
a different nonzero ID for each simultaneous voice. Defaults are unity
gain (1000) and one-shot playback. Use the mixer to pause, adjust or stop
individual voices. Submit the mixer to [Audio/Device](../Device/README.md)
for speaker output. The example below runs entirely in memory.

## Formats and lifetime

- Initialize with the intended output rate in Hz. `load_wav` accepts
  nonempty, 16-bit PCM WAV files at that rate with one or two channels.
  Mono samples are duplicated into left and right. The loader decodes
  little-endian samples and preserves stereo channel order. The mixer itself has no sample-rate setting.
- `assign({samples, count})` copies native signed 16-bit interleaved stereo
  samples at the configured rate. Count individual samples. A frame is a
  left and right pair, so `frame_count()` returns half the input count.
- Failed assignments and file loads preserve the previous sound. A rate
  mismatch in the strict loader, empty payload, invalid path argument or unsupported channel
  count returns `FT_ERR_INVALID_ARGUMENT`. File errors and unsupported
  encodings propagate from the DUMB WAV loader.
- An empty sound returns `FT_ERR_INVALID_STATE` on play. Otherwise mixer
  errors propagate, including duplicate IDs and exhausted voice slots.
  Failed plays retain no samples.
- Replacing, unloading, moving or destroying a sound leaves existing
  voices playing their original samples. `unload()` is idempotent and keeps
  the configured rate. Paused and looping voices retain storage until
  stopped or completed. The final release can free memory on the control
  thread. The audio device callback only reads already mixed frames.
- Use one control thread for each object. Check initialization before use.
  Double initialization and operations on fresh or destroyed sounds abort.
  Moving replaces the destination and leaves a distinct source destroyed.
  Destroying twice is safe. Reinitialize after a failed initialization.

## Convert at load time

When your source and playback rates differ, use the
[conversion example](../../../Examples/audio_resample/main.cpp).
After `sound.initialize(48000)`, either call

- `sound.load_wav_resampled(path, 240000U)` for a mono or stereo WAV file, or
- `sound.assign_resampled({data, count}, 44100, 240000U)` for interleaved
  stereo samples recorded at 44.1 kHz.

The last argument limits **output frames**, here five seconds of audio.
It limits the converted buffer only. The WAV decoder still reads the source
payload first. Both operations keep the previous asset on failure. A zero
limit or nonpositive input rate returns `FT_ERR_INVALID_ARGUMENT`. Exceeding
the limit or addressable storage returns `FT_ERR_OUT_OF_RANGE`. An allocation
failure returns `FT_ERR_NO_MEMORY`.

The frame count is the input frame count times output rate divided by input
rate, rounded up. Equal rates preserve every sample. Increasing the rate uses
linear interpolation and holds the last sample through the end. Decreasing
the rate averages the samples covered by each output interval in proportion
to overlap, including a partial last interval. Results round to the nearest
integer with ties away from zero. Channels are independent. This simple
averaging filter can leave audible aliasing at high frequencies. For effects
where that matters, prepare the assets at the playback rate beforehand.

Run conversion on the control thread before playback. The
[reference check](../../../Test/Reference/test_audio_resample.cpp) uses
integrals at absolute frame boundaries to verify timing and sample values.

## Verification

Run from the Libft root on Linux. An optional argument to the example
selects a 48 kHz WAV file. With no argument it verifies known sample values.

```sh
make Audio/Sound
make test-Audio-Sound
g++ -std=c++17 Examples/audio_sound/main.cpp build/features/Audio/Sound.a -pthread -lasound -o build/sound-example
./build/sound-example
```

The [example](../../../Examples/audio_sound/main.cpp) mixes two voices after
the asset leaves scope. The [reference test](../../../Test/Reference/test_audio_sound.cpp)
compares 10,000 replacements against separate sample copies. The registered
allocation tests use Libft's CMA global allocation overloads. When linking
a custom sanitizer runner, include `Modules/Memory/CMA/memory_cma_global_overloads.cpp`
so allocation faults reach both scalar and array allocations.
