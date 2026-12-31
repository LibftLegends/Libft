#pragma once
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t check_gpu_material()
{
    const uint32_t colors[] = {0x00ff0000U, 0x7f00ff00U, 0x800000ffU, 0xff804020U};
    const ft_sprite_view image = {colors, 4U, {4, 1}, 4U};
    const ft_sprite_instance quad = {{0, 0, 4, 1}, {0, 0, 4, 1}};
    ft_gpu_canvas canvas;
    ft_gpu_texture texture;
    ft_gpu_shader custom;
    ft_gpu_program_diagnostic diagnostic = {};
    uint32_t pixels[4] = {};

    if (canvas.initialize({4, 1}) || texture.initialize(image) || canvas.clear(0U))
        return (171);
    ft_gpu_material material = {};
    if (canvas.draw_material(material, &quad, 1U) != FT_ERR_INVALID_ARGUMENT)
        return (172);
    material.texture = &texture;
    material.tint = 0xff808080U;
    if (canvas.draw_material(material, &quad, 1U) || canvas.capture(pixels, 4U)
        || pixels[0] != 0xff800000U || pixels[1] != 0xff008000U
        || pixels[2] != 0xff000080U || pixels[3] != 0xff402010U)
        return (173);
    material.tint = 0xffffffffU;
    material.mode = FT_MATERIAL_MASK;
    if (canvas.clear(0x123456U) || canvas.draw_material(material, &quad, 1U)
        || canvas.capture(pixels, 4U) || pixels[0] != 0xff123456U || pixels[1] != 0xff123456U
        || pixels[2] != 0xff0000ffU || pixels[3] != colors[3])
        return (174);
    material.mode = FT_MATERIAL_BLEND;
    if (canvas.clear(0U) || canvas.draw_material(material, &quad, 1U)
        || canvas.capture(pixels, 4U) || pixels[0] != 0xff000000U || pixels[1] != 0xff007f00U
        || pixels[2] != 0xff000080U || pixels[3] != colors[3])
        return (175);
    material.mode = 3U;
    if (canvas.draw_material(material, &quad, 1U) != FT_ERR_INVALID_ARGUMENT)
        return (176);
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 255U;
    material.tint = 0xfeffffffU;
    if (canvas.clear(0x010203U) || canvas.draw_material(material, &quad, 1U)
        || canvas.capture(pixels, 4U) || pixels[3] != 0xff010203U)
        return (177);
    const char *fragment = R"(#version 150
uniform sampler2D sheet;
uniform vec4 tint;
flat in ivec4 region;
flat in ivec4 bounds;
out vec4 color;
void main()
{
    ivec2 offset = ivec2(gl_FragCoord.xy) - bounds.xy;
    vec4 sampleColor = texelFetch(sheet, region.xy + offset, 0);
    color = vec4(sampleColor.bgr * tint.rgb, 1.0);
}
)";
    if (custom.initialize({gpu_canvas_vertex_source(), fragment}, diagnostic))
        return (178);
    material.program = &custom;
    material.tint = 0xffff00ffU;
    if (canvas.draw_material(material, &quad, 1U) || canvas.capture(pixels, 4U)
        || pixels[0] != 0xff0000ffU || pixels[1] != 0xff000000U
        || pixels[2] != 0xffff0000U || pixels[3] != 0xff200080U)
        return (179);
    if (canvas.clear(0U) || canvas.draw(texture, &quad, 1U)
        || canvas.capture(pixels, 4U) || pixels[0] != 0xff000000U || pixels[3] != colors[3])
        return (180);
    if (custom.destroy() || texture.destroy() || canvas.destroy())
        return (181);
    std::puts("Material tint, mask boundary, blending and custom program passed");
    return (0);
}
