# Audio/AdaptiveMusic

audio_transition retargets an ft_track_blend from its current mix toward 0 for the first track or 65536 for the second. Zero frames switches immediately. audio_blend combines synchronized stereo PCM16 frames. A new game event can interrupt a transition at any block boundary.

See [adaptive_music.hpp](adaptive_music.hpp) for signatures. Build with `make Audio/AdaptiveMusic` and run `make test-Audio-AdaptiveMusic`.
