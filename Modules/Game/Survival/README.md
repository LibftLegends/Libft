# Game/Survival

game_survive updates ft_survivor needs using AI/Needs. Every tick ending at maximum hunger, fatigue or exposure costs one health per saturated need. Danger informs decisions without dealing direct damage. Fixed rate updates work across multiple ticks.

See [survival.hpp](survival.hpp) for signatures. Build with `make Game/Survival` and run `make test-Game-Survival`.
