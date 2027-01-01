# Graphics/Culling

cull_visible tests a sprite or chunk against a positive ft_render_rect viewport. Touching edges and empty bounds are invisible. Endpoints are widened to accommodate large coordinates.

See [culling.hpp](culling.hpp) for signatures. Build with `make Graphics/Culling` and run `make test-Graphics-Culling`.
