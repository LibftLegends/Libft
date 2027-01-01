# Engine/WorldTime

Advance a caller-owned ft_world_clock with world_advance. Speed is numerator divided by denominator. Zero numerator pauses. Keep the fractional remainder with the tick count when saving. Reset the remainder when changing denominator. Invalid fractions and overflow preserve the clock.

world_calendar writes an ft_world_date with zero-based year, day and tick. Daylight includes sunrise and excludes sunset, even across midnight. Matching endpoints mean darkness. Use zero and day length for continuous light.

See [world_time.hpp](world_time.hpp) for signatures. Build with `make Engine/WorldTime` and run `make test-Engine-WorldTime`.
