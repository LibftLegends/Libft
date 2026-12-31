# Graphics/Shader

[shader_fragment](shader.hpp) evaluates a material and a sequence of C++
fragment callbacks on the CPU. The pixel position is in canvas coordinates.
Use finite UVs and finite nonnegative depth. A stage can use its own context
for uniforms, modify straight-alpha color or set discard. A discard skips
remaining stages and yields transparent black with the discard flag set.

Pass a null stage list and zero count for the material alone. A malformed
list fails before callbacks. The first material or stage failure propagates
unchanged and leaves the output untouched. Context side effects remain with
the game. Keep the table, textures and contexts alive and stable during
evaluation. No resources are retained. GPGR owns native GPU programs.

See the [checker example](../../../Test/Reference/test_graphics_shader.cpp).
Run `make Graphics/Shader` and `make test-Graphics-Shader`.
