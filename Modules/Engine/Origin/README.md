# Engine/Origin

Store absolute positions in ft_world_point in integer subunits. Choose a nearby camera origin each frame. world_local subtracts that origin before conversion to rendering coordinates. world_absolute reverses the translation and supports in-place origin shifts. Overflow leaves the destination unchanged.

See [origin.hpp](origin.hpp) for signatures. Build with `make Engine/Origin` and run `make test-Engine-Origin`.
