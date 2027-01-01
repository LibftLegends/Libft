# Game/Discovery

ft_exploration uses a zeroed row-major bit map. game_discover records a first visit once. game_known reads without revealing a location. Use a single row for a separate list of landmarks. Store the words and dimensions with the save.

See [discovery.hpp](discovery.hpp) for signatures. Build with `make Game/Discovery` and run `make test-Game-Discovery`.
