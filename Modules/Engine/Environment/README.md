# Engine/Environment

climate_transition interpolates two ft_climate samples. Temperature is in tenths of a degree Celsius, wind is horizontal pixels per tick, precipitation, fog and progress are thousandths. Schedule keyframes with world time.

See [environment.hpp](environment.hpp) for signatures. Build with `make Engine/Environment` and run `make test-Engine-Environment`.
