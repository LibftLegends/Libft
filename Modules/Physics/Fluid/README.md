# Physics/Fluid

fluid_step computes submerged area against an ft_fluid rectangle, blends velocity toward the current by drag and applies upward lift per fixed tick. Y increases downward. Apply ordinary gravity separately.

See [fluid.hpp](fluid.hpp) for signatures. Build with `make Physics/Fluid` and run `make test-Physics-Fluid`.
