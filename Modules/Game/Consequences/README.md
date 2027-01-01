# Game/Consequences

game_apply_choice evaluates ft_consequence rules matching an action in table order. Later rules see earlier changes. Set a grant bit as a blocker to make a reward one-time. Commit ft_outcome only if a rule matched and all updates are valid.

See [consequences.hpp](consequences.hpp) for signatures. Build with `make Game/Consequences` and run `make test-Game-Consequences`.
