# Graphics/Lighting2D

light_sample accumulates movable ft_point_light sources over ambient darkness. Each contributes strength times one minus squared normalized distance, rounded to the nearest byte. Closed rectangular blockers stop a light ray, including grazing contact. Use nearby walls and lights per sample. Output is a saturated brightness for tinting sprites, tile corners or a light map.

See [lighting2d.hpp](lighting2d.hpp) for signatures. Build with `make Graphics/Lighting2D` and run `make test-Graphics-Lighting2D`.
