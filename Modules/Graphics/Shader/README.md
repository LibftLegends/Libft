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

## GPU programs

[gpu_program.hpp](gpu_program.hpp) defines a borrowed pair of GLSL sources
and a caller-owned diagnostic. Compile with GPGR in a current GL context.

```cpp
ft_gpu_shader program;
ft_gpu_program_diagnostic diagnostic = {};
const int32_t status = program.initialize({vertex, fragment}, diagnostic);
if (status != FT_ERR_SUCCESS)
    return (status);
program.use();
```

On failure, inspect `diagnostic.stage` for `FT_GPU_PROGRAM_VERTEX`,
`FT_GPU_PROGRAM_FRAGMENT` or `FT_GPU_PROGRAM_LINK`. The message holds
at most 1023 bytes of driver text followed by a zero byte. Missing sources
and creation failures can have an empty message. A successful retry clears
the message and reports `FT_GPU_PROGRAM_NONE`. The diagnostic survives
the program and can be reused. Destroy the program before its context.
