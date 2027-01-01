# Game/WorldEvent

Poll game_trigger with world flags and time. ft_world_trigger holds eligibility and cooldown. Zero interval fires once. A failed ft_world_event_action remains eligible for retry. Keep callbacks non-reentrant.

See [world_event.hpp](world_event.hpp) for signatures. Build with `make Game/WorldEvent` and run `make test-Game-WorldEvent`.
