# Headless audio scene

[main.cpp](main.cpp) shows how a game can combine all seven
[Audio](../../Modules/Audio/README.md) features in a fixed update loop.
It prints 9,600 stereo pairs as text. It never opens a window or plays
audio through the speakers. The simulated backend drains the real device
queue on demand, so a test can inspect every output sample.

## Run the scene

Use a nonempty mono or stereo 16-bit PCM WAV file recorded at 48 kHz.
From the Libft root on Linux, run the following commands.

```sh
make -j4 Audio/WavStream Audio/Sound Audio/Spatial Audio/Effects Audio/Device
g++ -std=c++17 -O2 Examples/audio_scene/main.cpp \
    build/features/Audio/WavStream.a build/features/Audio/Sound.a \
    build/features/Audio/Spatial.a build/features/Audio/Effects.a \
    build/features/Audio/Device.a -pthread -lasound -o build/audio-scene
./build/audio-scene path-to-input.wav 256 > build/scene-samples.txt
```

The optional block size is 1 through 800 frames. The default is 256.
Each update covers 800 stereo frames at 60 updates per second. The last
block of an update is shortened so game commands always land on the same
audio frame. Do not copy this synchronous drain into a real device loop.
With a hardware backend, refill based on [queue space](../../Modules/Audio/Device/README.md)
and let its audio thread consume the finished samples.

## Follow one update

| Location in the example | What the game owns |
| --- | --- |
| `run` | Opens a [WAV reader](../../Modules/Audio/WavStream/README.md) before the [stream](../../Modules/Audio/Music/README.md) that borrows it. The stream loops the file at quarter gain. |
| `start_beacon` | Converts a short [sound](../../Modules/Audio/Sound/README.md) from 24 to 48 kHz. A looping voice keeps the samples alive after the asset leaves scope. |
| `update_scene` | Moves the [source](../../Modules/Audio/Spatial/README.md) from left to right, then away from the listener. Fades span one update. |
| `render_block` | Checks queue space, fills the buffer with [mixer](../../Modules/Audio/Mixer/README.md) output, adds the stream, applies [delay](../../Modules/Audio/Effects/README.md) and submits the processed samples. |
| `capture_device` | Invokes the queue callback, then releases the captured data to the test. |

Tick 5 fades out the looping effect. Tick 7 stops the stream. Subsequent
updates render silence through the delay so that echoes can finish.
The twelve updates also exercise the 8,192-frame queue boundary.

For a real game, handle a temporary reader failure by retrying the stream
step on the same block. The example exits on failure. Mixing the whole
block again would advance the other voices.

## Verify from a relocated kit

After building the five archives above, run the following command.
The test writes its own fixtures. No input file or device is needed.

```sh
python3 -B Test/Reference/test_audio_scene.py -v
```

For a suffixed archive build, set `LIBFT_ARCHIVE_SUFFIX` to the same suffix
when running the test. The [package test](../../Test/Reference/test_audio_scene.py)
installs the selected features and the public backend header, relocates the
kit, and compiles both consumers with only its public headers and archives.
Music and Mixer are included through feature dependencies. The test also
compiles each C++ snippet in the audio feature guides as a separate source.

The independent model uses absolute frame times and full delay history.
It checks mono, stereo, exact and uneven loop lengths, block sizes from
one frame to one tick, invalid arguments and malformed inputs. The
[stress test](../../Test/Reference/test_audio_scene_stress.cpp) compares
60 seconds of audio rendered as complete updates and smaller blocks. Each
update fills all 32 voice slots, fades one voice to completion and reuses
its slot on the next update. It also moves the mixer and delay while
playback is active. These checks cover sample correctness and ownership.
Physical device latency, underruns and audible quality need hardware tests.
