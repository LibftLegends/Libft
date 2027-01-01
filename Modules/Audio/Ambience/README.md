# Audio/Ambience

audio_ambience updates independent ft_ambient_layer gains in thousandths per tick according to environment flags. Fade is the maximum change per tick. Apply current to each looping voice. Invalid layers leave all gains unchanged.

See [ambience.hpp](ambience.hpp) for signatures. Build with `make Audio/Ambience` and run `make test-Audio-Ambience`.
