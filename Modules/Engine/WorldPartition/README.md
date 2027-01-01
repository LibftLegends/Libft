# Engine/WorldPartition

ft_partition defines cell size, load radius, lookahead ticks and maximum lead. partition_window converts focus and velocity to the target used by stream_step. The pool checks capacity and boundary overflow at submission. partition_local returns a signed cell key and nonnegative local offset in separate outputs. Set the unused axis extent to one and its radius to zero in 2D.

See [world_partition.hpp](world_partition.hpp) for signatures. Build with `make Engine/WorldPartition` and run `make test-Engine-WorldPartition`.
