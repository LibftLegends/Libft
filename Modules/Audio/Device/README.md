# Audio/Device

Use [ft_audio_device](device.hpp) to play [Audio/Mixer](../Mixer/README.md)
output or already processed samples through the default DUMB sound backend.
Queue sizes are stereo frames. One frame contains two signed 16-bit samples
(four bytes). A PCM view counts individual samples.

## Feed the output

Initialize the mixer and device on one control thread. Check every status.
For example, after starting a voice on an initialized mixer, prime the
device and start playback.

```cpp
#include "Modules/Audio/Device/device.hpp"

int32_t start_output(ft_audio_device &device, ft_audio_mixer &mixer)
{
    int32_t status = device.initialize(48000, 256);

    if (status == FT_ERR_SUCCESS)
        status = device.submit(mixer, 2048U);
    if (status == FT_ERR_SUCCESS)
        status = device.start();
    return (status);
}

int32_t refill_output(ft_audio_device &device, ft_audio_mixer &mixer)
{
    const uint32_t queued = device.queued_frames();

    if (queued < 2048U)
        return (device.submit(mixer, 2048U - queued));
    return (FT_ERR_SUCCESS);
}
```

Call `refill_output` regularly from the control thread. At 48 kHz, 2048 frames
hold about 43 ms of audio. A larger fill target tolerates slower updates but
delays the effect of new controls. The period is a backend request. Actual
callback sizes can differ. Use PCM at the output rate. There is no resampling.

On Windows, WinMM streams use four output buffers. Each contains at least
10 ms of frames, rounded up, or one quarter of the requested frame count
rounded up, whichever is larger. At 48 kHz, requests of 256, 512 and 1024
all use 480 frames per callback. Starting the stream immediately consumes
up to 1920 queued frames to fill those buffers. Prime the queue before
starting and leave room for several callbacks between control updates.
The additional WinMM buffering can delay audible changes. The device's
`queued_frames()` excludes samples already submitted to WinMM. Ordinary
clip playback opened without a callback still uses two buffers.

## Submit a processed buffer

Use `device.submit_pcm({samples, count})` when you need to process a mixer
buffer with [Audio/Effects](../Effects/README.md) before playback. For example, reserve space for a 256-frame block
by checking the queue on the single control thread before advancing the mixer.

```cpp
#include "Modules/Audio/Device/device.hpp"

int32_t refill_processed(ft_audio_device &device, ft_audio_mixer &mixer)
{
    if (device.queued_frames() > FT_AUDIO_QUEUE_FRAMES - 256U)
        return (FT_ERR_FULL);
    int16_t block[512] = {};
    const int32_t status = mixer.mix(block, 512U);
    if (status != FT_ERR_SUCCESS)
        return (status);
    // Apply game effects to block here.
    return (device.submit_pcm({block, 512U}));
}
```

With a single producer, the callback can only increase the available space.
Both submission methods append in order. A successful PCM submission copies
the complete block. Reuse it immediately. On `FT_ERR_FULL`, retry the same
block after space is available. The device never accepts part of a block.
An odd sample count or a null pointer with nonzero count returns
`FT_ERR_INVALID_ARGUMENT`. Zero samples is a no-op. A block larger than the
queue returns `FT_ERR_OUT_OF_RANGE`.

## Queue and lifecycle

- The device owns one 8192-frame queue, allocated at initialization. The
  game thread mixes into free space. A single backend callback consumes
  published frames and writes silence for any shortage. It never calls the
  mixer or allocates. The game retains ownership of the mixer and its clips.
- `submit` advances the mixer immediately. It returns `FT_ERR_FULL` without
  advancing when there is too little space. A zero-frame submission is valid.
  A request above capacity returns `FT_ERR_OUT_OF_RANGE`.
- `queued_frames()` counts frames waiting for the callback. A zero count
  does not guarantee that the hardware has finished playing its buffers.
- `start()` may prime the backend synchronously. A failed start stops the
  backend and restores the queue for retry. Starting twice returns
  `FT_ERR_INVALID_STATE`. `stop()` drops pending frames even before start.
  It leaves the device open and does not rewind the mixer.
- `destroy()` closes output and releases the queue. It is safe to repeat.
  Explicit `move` transfers an open or running device without changing the
  callback address. A distinct live source becomes destroyed. Reinitialize
  before using it again. Lifecycle misuse aborts.
- For an injected backend, call `initialize(backend, rate, frames)` with an
  initialized, closed `ft_sound_device`. Keep it alive and exclusively
  available to the device until destruction. The adapter closes that backend
  but the caller destroys it. Its callbacks must be serialized, and stop and
  close must finish outstanding callbacks before returning. Kits with
  `Audio/Device` include `Modules/Backends/DUMB/sound_device.hpp` automatically.
  Never re-enter the backend from a callback.

## Verify

```sh
make Audio/Device
make test-Audio-Device
g++ -std=c++17 Examples/audio_device/main.cpp build/features/Audio/Device.a -pthread -lasound -o build/audio-device
./build/audio-device
```

The [silent example](../../../Examples/audio_device/main.cpp) opens the default
output once, then starts, stops and restarts the stream.
The Linux CI check selects an ALSA null sink for this process only. The
[concurrent test](../../../Test/Reference/test_audio_device.cpp) verifies
1,048,576 stereo frames per submission path against an independent sequence
without hardware.
Windows tests also exercise WinMM completion events and submission failures.

### Sustained silent device check

Build [the sustained probe](../../../Test/Reference/test_audio_device_sustained.cpp)
against the Audio/Device archive for the target computer. For example, on
Windows with MinGW and a built feature archive, run

```sh
g++ -std=c++17 -O2 Test/Reference/test_audio_device_sustained.cpp build/features/Audio/Device.a -pthread -lwinmm -lws2_32 -lgdi32 -ldbghelp -lz -o build/audio-sustained.exe
./build/audio-sustained.exe
```

The test opens the default output three times. It checks ordered, numbered
stereo frames in a separate scratch buffer. Only zeros reach the output.
Each period request must consume 960,000 frames at 48 kHz in 19 to 21
seconds, with no gaps or invalid frames before the end. The probe stops
waiting after 30 seconds per request. A virtual sink that consumes data
without real-time pacing will fail this timing check.

It reports time between backend callbacks, including callbacks that prime
the queue. This measures delivery to the callback. Speaker latency, device
underruns downstream of the callback and audible quality require other
measurements.
