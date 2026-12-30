# Audio/Device

Use [ft_audio_device](device.hpp) to play [Audio/Mixer](../Mixer/README.md)
output through the default DUMB sound backend. All counts here are stereo
frames. One frame contains two signed 16-bit samples (four bytes).

## Feed the output

Initialize the mixer and device on one control thread. Check every status.
For example, after starting a voice on an initialized mixer, prime the
device and start playback.

```cpp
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
  close must finish outstanding callbacks before returning. For an installed
  kit using this overload, add `--header Modules/Backends/DUMB/sound_device.hpp`
  to the kit command. Never re-enter
  the backend from a callback.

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
1,048,576 stereo frames against an independent sequence without hardware.
Windows tests also exercise WinMM completion events and submission failures.
