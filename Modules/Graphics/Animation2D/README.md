# Graphics/Animation2D

blend_skeleton interpolates local ft_bone_pose translations and shortest-angle rotations, then composes parent transforms. Parents precede children. SIZE_MAX marks a root. Supply a weight from zero through one and one pose per bone in each array.

The entire scratch range must be separate from both input pose arrays and
the output. Even a one-bone overlap returns `FT_ERR_INVALID_ARGUMENT` before
any writes. Adjacent ranges are valid. The output may replace an input
in place because the function composes the whole skeleton in scratch
before copying it to the output. Failed blends preserve the output.

See [animation2d.hpp](animation2d.hpp) for signatures. Build with `make Graphics/Animation2D` and run `make test-Graphics-Animation2D`.
