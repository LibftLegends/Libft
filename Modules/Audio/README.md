# Audio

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
