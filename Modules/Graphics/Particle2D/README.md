# Graphics/Particle2D

emit_sparks copies an ft_spark prototype into an ft_emitter using deterministic signed velocity spread. A rejected burst preserves the seed. step_sparks applies acceleration, saturates coordinates and compacts survivors in order. Units are pixels per fixed tick.

See [particle2d.hpp](particle2d.hpp) for signatures. Build with `make Graphics/Particle2D` and run `make test-Graphics-Particle2D`.
