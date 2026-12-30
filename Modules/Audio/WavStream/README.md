# Audio/WavStream

[ft_wav_reader](wav_stream.hpp) opens a WAV file for [Audio/Music](../Music/README.md).
It keeps the file open and reads frames as needed. Build with
`make Audio/WavStream`. The archive contains Music, Mixer and the DUMB
WAV parser. It works without opening a sound device.

## Open a track

Declare the file owner before the stream so it outlives playback. The
following helper accepts fresh objects. Keep both alive after it returns.

```cpp
#include "Modules/Audio/WavStream/wav_stream.hpp"

int32_t open_track(ft_wav_reader &file, ft_music_stream &stream, const char *path)
{
    int32_t status = file.initialize(path, 48000);
    if (status == FT_ERR_SUCCESS)
        status = stream.initialize(file.source(), 1024U);
    if (status == FT_ERR_SUCCESS)
        status = stream.play();
    return (status);
}
```

Check each result. If stream initialization fails, the file remains open
and can be used to retry. Call `stream.mix` on an existing stereo buffer or
a zeroed one. Stop using the stream before destroying or replacing its file.
For a [complete example](../../../Examples/audio_wavstream/main.cpp), scan
a 48 kHz file in 1024-frame blocks and report the peak sample magnitude.

## Formats and ownership

- Supply nonempty 16-bit PCM RIFF/WAVE with one or two channels. The
  supplied output rate must match the file. The reader duplicates mono
  samples and preserves stereo channel order. For short assets requiring
  rate conversion use [Audio/Sound](../Sound/README.md).
- Opening scans chunk metadata. Reads use up to 4096 bytes of temporary
  source data at a time. Memory use depends on the stream block size,
  independently of track duration. The file must remain readable and
  unchanged. File I/O is synchronous. Use one control thread and allow
  time to refill the device queue.
- `source()` returns a borrowed description, including the frame count.
  Multiple streams can read the same source sequentially on that thread.
  Moving the reader transfers the open file and preserves existing borrows
  from the source. Stop using any previous destination borrows first.
- A failed seek or read returns `FT_ERR_IO`. The music stream leaves its
  position and the destination mix intact. A retry seeks to the required
  offset even when a short read advanced the underlying file.
- A null or empty path, bad rate, rate mismatch, empty payload, malformed
  structure or unsupported channel count returns `FT_ERR_INVALID_ARGUMENT`.
  Unsupported sample encodings return `FT_ERR_UNSUPPORTED_TYPE`. An
  inaccessible file returns `FT_ERR_IO`. Initialization failures can be
  retried. A close error consumes the handle and returns `FT_ERR_IO`.
  A failed close during move leaves the source live and the destination
  destroyed. Repeated destruction succeeds. Calling `source()` on a fresh
  or destroyed reader or initializing a live reader aborts.

## Verification

Run `make test-Audio-WavStream`. The [reference test](../../../Test/Reference/test_audio_wavstream.cpp)
checks 2,000 random seeks against generated mono and stereo fixtures.
On Linux, build the example from the repository root and supply a local file.

```sh
make Audio/WavStream
g++ -std=c++17 Examples/audio_wavstream/main.cpp build/features/Audio/WavStream.a -pthread -lasound -o build/wavstream-example
./build/wavstream-example path-to-48000-hz.wav
```
