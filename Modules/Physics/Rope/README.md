# Physics/Rope

rope_step advances a chain of ft_rope_node positions one fixed tick with Verlet integration. Set previous positions equal to current positions at rest. Damping is retained velocity. Fixed nodes are anchors. Each pass relaxes stretched segments toward the maximum length without pushing slack apart. Use one to 256 passes.

See [rope.hpp](rope.hpp) for signatures. Build with `make Physics/Rope` and run `make test-Physics-Rope`.
