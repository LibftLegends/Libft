#pragma once
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t check_gpu_program()
{
    const char *vertex = R"(#version 150
out vec2 uv;
void main()
{
    uv = vec2(gl_VertexID == 1 ? 2.0 : 0.0, gl_VertexID == 2 ? 2.0 : 0.0);
    gl_Position = vec4(uv * 2.0 - 1.0, 0.0, 1.0);
}
)";
    const char *fragment = R"(#version 150
in vec2 uv;
uniform vec4 tint;
out vec4 color;
void main() { color = tint * vec4(1.0, step(0.5, uv.x), 0.0, 1.0); }
)";
    const char *mismatch = R"(#version 150
in vec3 uv;
out vec4 color;
void main() { color = vec4(uv, 1.0); }
)";
    ft_gpu_canvas canvas;
    ft_gpu_shader shader;
    ft_gpu_program_diagnostic diagnostic = {};

    if (canvas.initialize({2, 1}) || canvas.clear(0U))
        return (150);
    if (shader.initialize({"invalid", fragment}, diagnostic) != FT_ERR_INITIALIZATION_FAILED
        || diagnostic.stage != FT_GPU_PROGRAM_VERTEX || !diagnostic.message[0])
        return (151);
    if (shader.initialize({vertex, "invalid"}, diagnostic) != FT_ERR_INITIALIZATION_FAILED
        || diagnostic.stage != FT_GPU_PROGRAM_FRAGMENT || !diagnostic.message[0])
        return (152);
    if (shader.initialize({vertex, mismatch}, diagnostic) != FT_ERR_INITIALIZATION_FAILED
        || diagnostic.stage != FT_GPU_PROGRAM_LINK || !diagnostic.message[0])
        return (153);
    if (shader.initialize({vertex, fragment}, diagnostic)
        || diagnostic.stage != FT_GPU_PROGRAM_NONE || diagnostic.message[0])
        return (154);
    ft_gpu_shader moved;
    if (moved.move(shader) || shader.ready() || !moved.ready())
        return (155);
    glBindFramebuffer(GL_FRAMEBUFFER, canvas._framebuffer);
    glBindVertexArray(canvas._array);
    glViewport(0, 0, 2, 1);
    moved.use();
    const GLint tint = moved.uniform("tint");
    if (tint < 0 || moved.uniform("unused") != -1)
        return (156);
    glUniform4f(tint, 1.0F, 1.0F, 1.0F, 1.0F);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glUseProgram(0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    uint32_t pixels[2] = {};
    if (canvas.capture(pixels, 2U) || pixels[0] != 0xffff0000U || pixels[1] != 0xffffff00U)
        return (157);
    if (moved.destroy() || moved.destroy() || shader.destroy() || canvas.destroy())
        return (158);
    std::puts("Shader compile, link diagnostics and uniform pixel checks passed");
    return (0);
}
