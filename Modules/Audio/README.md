# Audio

[Audio/Device](Device/README.md) queues mixer output for the platform audio
callback. Build with `make Audio/Device` and run `make test-Audio-Device`.

[Audio/Mixer](Mixer/README.md) combines short stereo effects into signed
16-bit PCM. Build it with `make Audio/Mixer` and run `make test-Audio-Mixer`.
The mixer is independent of the platform sound device. A game can render
buffers offline or hand them to its playback backend.
