#pragma once
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t check_render_target()
{
    const uint32_t pixels[] = {0xff112233U, 0xff556677U, 0xff99aabbU, 0xffddeeffU};
    const ft_sprite_view source = {pixels, 4U, {2, 2}, 2U};
    const ft_sprite_instance quad = {{0, 0, 2, 2}, {0, 0, 2, 2}};
    ft_gpu_canvas input;
    ft_gpu_canvas output;
    ft_gpu_canvas moved;
    uint32_t reference[35] = {};
    uint32_t result[35] = {};
    ft_color_matrix matrix = {{{0, 0, 1, 3}, {0, 1, 0, -50}, {1, 0, 0, 100}}};
    if (input.initialize({2, 2}) || output.initialize({7, 5}) || input.upload(source)
        || input.draw(&quad, 1U) || output.clear(0x123456U))
        return (182);
    if (output.resolve(output) != FT_ERR_INVALID_ARGUMENT || output._resolve_shader.ready())
        return (183);
    ft_color_matrix invalid = {};
    invalid.rows[2][3] = std::numeric_limits<double>::quiet_NaN();
    if (output.resolve(input, invalid) != FT_ERR_INVALID_ARGUMENT || output._resolve_shader.ready()
        || output.capture(result, 35U) || result[34] != 0xff123456U)
        return (184);
    if (render_target_resolve(source, {reference, 35U, {7, 5}, 7U}, matrix)
        || output.resolve(input, matrix) || output.capture(result, 35U)
        || std::memcmp(result, reference, sizeof(result)))
        return (185);
    const GLuint program = output._resolve_shader._program;
    if (!program || output.resolve(input) || output._resolve_shader._program != program
        || moved.move(output) || output._resolve_shader.ready()
        || moved._resolve_shader._program != program || moved.resize({2, 2})
        || moved.resolve(input) || moved.capture(result, 35U)
        || std::memcmp(result, pixels, sizeof(pixels)))
        return (186);
    if (input.resolve(moved, matrix) || input.capture(result, 35U)
        || render_target_resolve(source, {reference, 4U, {2, 2}, 2U}, matrix)
        || std::memcmp(result, reference, sizeof(pixels)))
        return (187);
    if (moved.destroy() || moved.destroy() || output.destroy() || input.destroy())
        return (188);
    std::puts("Offscreen GPU passes matched CPU color transforms and scaling");
    return (0);
}
