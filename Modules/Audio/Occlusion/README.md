# Audio/Occlusion

audio_occlusion multiplies gain by transmission in thousandths for each ft_sound_wall segment crossed between source and listener. Tangencies and endpoint touches are open. Supply local coordinates for stable side tests.

See [occlusion.hpp](occlusion.hpp) for signatures. Build with `make Audio/Occlusion` and run `make test-Audio-Occlusion`.
