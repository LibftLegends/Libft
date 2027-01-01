# Physics/Material

material_response takes normal and tangential contact velocities. Negative normal is approaching. ft_contact_material applies restitution and blends tangent toward the conveyor speed using a friction fraction. Separating bodies stay unchanged.

See [material.hpp](material.hpp) for signatures. Build with `make Physics/Material` and run `make test-Physics-Material`.
