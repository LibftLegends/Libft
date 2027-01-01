# Development/ScenarioBuilder

Start an ft_scenario_builder with empty action storage and a fixed duration. scenario_hold inserts a press and a release in tick order, rejecting overlaps on the same action. Holds ending at the scenario boundary need no release. Borrow actions and count as the ft_scenario input.

See [scenario_builder.hpp](scenario_builder.hpp) for signatures. Build with `make Development/ScenarioBuilder` and run `make test-Development-ScenarioBuilder`.
