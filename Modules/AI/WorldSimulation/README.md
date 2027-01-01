# AI/WorldSimulation

ai_population_step applies signed growth to each distant ft_population over a coarse interval. It then applies each ft_population_flow in order, limiting migration by available individuals and destination capacity. Use a fixed interval for reproducibility. A group can receive and send migrants in the same interval. Invalid routes leave all populations unchanged.

See [world_simulation.hpp](world_simulation.hpp) for signatures. Build with `make AI/WorldSimulation` and run `make test-AI-WorldSimulation`.
