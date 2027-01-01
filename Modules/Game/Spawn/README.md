# Game/Spawn

ft_spawn_site limits concurrent residents. game_spawn invokes a non-reentrant ft_spawn_action only when eligible. Each successful spawn starts the next cooldown if space remains. Call game_despawn on removal. Losing another resident during cooldown keeps the earlier deadline.

See [spawn.hpp](spawn.hpp) for signatures. Build with `make Game/Spawn` and run `make test-Game-Spawn`.
