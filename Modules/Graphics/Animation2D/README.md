# Graphics/Animation2D

blend_skeleton interpolates local ft_bone_pose translations and shortest-angle rotations, then composes parent transforms. Parents precede children. SIZE_MAX marks a root. Supply a weight from zero through one, separate scratch and an output pose per bone. Failed blends preserve output.

See [animation2d.hpp](animation2d.hpp) for signatures. Build with `make Graphics/Animation2D` and run `make test-Graphics-Animation2D`.
