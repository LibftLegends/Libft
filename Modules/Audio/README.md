# Audio

Start with the [headless audio scene](../../Examples/audio_scene/README.md)
to see the complete path from source files and game events to a device queue.
It includes a sample-by-sample check and a 32-voice stress test.

[Audio/WavStream](WavStream/README.md) reads WAV files in blocks for Music.
Build with `make Audio/WavStream` and run `make test-Audio-WavStream`.

[Audio/Music](Music/README.md) streams a seekable track from a reader.
Build with `make Audio/Music` and run `make test-Audio-Music`.

[Audio/Effects](Effects/README.md) processes stereo buffers with a feedback
delay. Build with `make Audio/Effects` and run `make test-Audio-Effects`.

[Audio/Spatial](Spatial/README.md) positions voices relative to a listener.
Build with `make Audio/Spatial` and run `make test-Audio-Spatial`.

[Audio/Sound](Sound/README.md) owns WAV or copied PCM samples and keeps
active effects alive during reloads. It can convert sample rates on load.
Build with `make Audio/Sound` and run
`make test-Audio-Sound`.

[Audio/Device](Device/README.md) queues mixer output or processed PCM for the
platform audio callback. Build with `make Audio/Device` and run `make test-Audio-Device`.

[Audio/Mixer](Mixer/README.md) combines short stereo effects into signed
16-bit PCM with independent volume and stereo fades. Build it with `make Audio/Mixer` and run `make test-Audio-Mixer`.
The mixer is independent of the platform sound device. A game can render
buffers offline or hand them to its playback backend.

- [Audio/Occlusion](Occlusion/README.md) — audio_occlusion multiplies gain by transmission in thousandths for each ft_sound_wall segment crossed between source and listener.
- [Audio/Ambience](Ambience/README.md) — audio_ambience updates independent ft_ambient_layer gains in thousandths per tick according to environment flags.
- [Audio/AdaptiveMusic](AdaptiveMusic/README.md) — audio_transition retargets an ft_track_blend from its current mix toward 0 for the first track or 65536 for the second.
- [Audio/Streaming](Streaming/README.md) — Use audio_read_pcm as an ft_music_source reader over ft_raw_audio mono or stereo unsigned 8-bit, big-endian signed 16-bit or little-endian signed 24-bit samples.
- [Audio/Surface](Surface/README.md) — audio_surface chooses a sound ID for a material and event from ft_surface_cue records.

## Reproduce the focused memory checks

From the repository root on Linux, use the same test configuration as the
full runner. The commands below use GCC, GNU Make, OpenSSL, zlib, X11,
Xext and ALSA development libraries. To reuse an existing build, export
`LIBFT_TEST_ARCHIVE` with the absolute path to the matching Linux test
archive first. The default uses the repository's standard test archive.

This command instruments the Audio sources, the shared WAV reader and
the CMA allocation hooks. The remaining support code comes from the test
archive. It runs the registered audio tests and a CMA fault-injection
check. Run the full suite separately for the older backend tests.

```bash
set -eu
archive=${LIBFT_TEST_ARCHIVE:-Test/build/Full_Libft_test.a}
if [ -z "${LIBFT_TEST_ARCHIVE:-}" ]; then make -j4 "$archive"; fi
mkdir -p build/audio-check
g++ -std=c++17 -O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
    -Wall -Wextra -Werror -Wconversion -Wshadow -Wuseless-cast \
    -DLIBFT_INTERNAL_HEADERS -DLIBFT_TEST_BUILD \
    Modules/Memory/CMA/memory_cma_global_overloads.cpp \
    Test/Test/test_audio_*.cpp Test/Test/test_cma_failure_injection.cpp \
    Modules/Audio/*/*.cpp Modules/Backends/DUMB/backends_dumb_sound_clip.cpp \
    -x c++ - -x none "$archive" -lssl -lcrypto -lz -pthread -ldl -lX11 -lXext -lasound \
    -o build/audio-check/tests <<'CPP'
#include "Modules/System/System_utils/test_system_utils_runner.hpp"
int main()
{
    return (ft_run_registered_tests());
}
CPP
cd build/audio-check
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 \
    FT_TEST_HIDE_SUCCESSFUL=1 ./tests
```

See the [registration breakdown](../../Docs/missing_test_case_count.md#audio-engine-regression-run-2026-12-30)
and the [public kit test](../../Test/Reference/test_audio_scene.py).
