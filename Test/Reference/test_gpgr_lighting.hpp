#pragma once
#include "../../Modules/Graphics/Shadow/shadow.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t check_gpu_lighting()
{
    ft_gpu_canvas source;
    ft_gpu_canvas result;
    ft_gpu_canvas moved;
    ft_gpu_texture normals;
    ft_gpu_texture shadow;
    const uint32_t vectors[] = {0xff8080ffU, 0xffff8080U, 0xff808000U, 0xff808080U};
    const uint32_t depths[] = {0xff000000U, 0xff7f0000U, 0xff800000U, 0xffff0000U};
    uint32_t output[4] = {};
    ft_directional_light lights[8] = {};
    lights[0] = {{0.0, 0.0, 1.0}, 0xff0000U, 1.0};
    lights[1] = {{1.0, 0.0, 0.0}, 0x00ff00U, 1.0};
    ft_gpu_lighting pass = {lights, 2U, 0x000020U, &normals};

    if (source.initialize({4, 1}) || result.initialize({4, 1}) || source.clear(0xffffffU)
        || normals.initialize({vectors, 4U, {4, 1}, 4U})
        || shadow.initialize({depths, 4U, {4, 1}, 4U}))
        return (189);
    if (source.illuminate(source, pass) != FT_ERR_INVALID_ARGUMENT
        || result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xffff0020U || output[1] != 0xff00ff20U
        || output[2] != 0xff000020U || output[3] != 0xffff0020U)
        return (190);
    pass.normals = nullptr;
    pass.shadow = &shadow;
    pass.receiver_depth = 128U;
    if (result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xffff0020U || output[1] != 0xff000020U
        || output[2] != 0xffff0020U || output[3] != 0xffff0020U)
        return (191);
    pass.radius = 1U;
    if (result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xff800020U || output[1] != 0xffaa0020U
        || output[2] != 0xffaa0020U || output[3] != 0xffff0020U)
        return (192);
    pass.bias = 1U;
    pass.radius = 4U;
    if (result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xffff0020U || output[1] != 0xffff0020U)
        return (193);
    if (shadow.refresh({depths, 1U, {1, 1}, 1U})
        || result.illuminate(source, pass) != FT_ERR_INVALID_ARGUMENT
        || result.capture(output, 4U) || output[1] != 0xffff0020U)
        return (194);
    pass.shadow = nullptr;
    pass.normals = &shadow;
    if (result.illuminate(source, pass) != FT_ERR_INVALID_ARGUMENT)
        return (195);
    pass.normals = nullptr;
    pass.bias = 0U;
    pass.radius = 0U;
    pass.visibility = &shadow;
    if (result.illuminate(source, pass) != FT_ERR_INVALID_ARGUMENT
        || result.capture(output, 4U) || output[1] != 0xffff0020U)
        return (198);
    double depths_light[4] = {};
    double surfaces[4] = {2, 1, 0, 3};
    ft_shadow_view sun = {{}, {4, 1}, {depths_light, 4U}};
    ft_shadow_view scene = {{}, {4, 1}, {surfaces, 4U}};
    const ft_render_triangle face = {{{-10, -5, -1}, {10, -5, -1}, {0, 10, -1}}, 0xff000000U};
    uint32_t mask[4] = {};
    if (render3d_depth(sun.camera, sun.size, sun.depth, &face, 1U)
        || shadow_project(sun, scene, 0.0, 0U, mask, 4U)
        || shadow.refresh({mask, 4U, {4, 1}, 4U})
        || result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xff000020U || output[1] != 0xffff0020U
        || output[2] != 0xffff0020U || output[3] != 0xff000020U)
        return (199);
    mask[0] = 0xff800000U;
    if (shadow.refresh({mask, 4U, {4, 1}, 4U})
        || result.illuminate(source, pass) || result.capture(output, 4U)
        || output[0] != 0xff800020U)
        return (200);
    std::puts("Projected depth, per-pixel receivers and ambient preservation passed");
    pass.visibility = nullptr;
    pass.count = 8U;
    ft_size_t index = 0U;
    while (index < pass.count)
    {
        lights[index++] = {{0.0, 0.0, 1.0}, 0x202010U, 0.5};
    }
    uint32_t reference = 0U;
    if (lighting_diffuse(0xffffffffU, {0.0, 0.0, 1.0}, pass.ambient,
            lights, pass.count, reference) || moved.move(result) || !moved._lighting_shader.ready()
        || result._lighting_shader.ready() || moved.illuminate(source, pass)
        || moved.capture(output, 4U) || output[0] != reference)
        return (196);
    if (moved.illuminate(source, {}) || moved.capture(output, 4U)
        || output[0] != 0xff000000U || source.destroy() || result.destroy()
        || moved.destroy() || normals.destroy() || shadow.destroy())
        return (197);
    std::puts("Directional lights, normal maps, shadow bias and filtering passed");
    return (0);
}
