#pragma once
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t check_texture_cache()
{
    ft_gpu_canvas canvas;
    ft_gpu_texture first;
    ft_gpu_texture second;
    const ft_texture_key key = {9U, 1U};
    uint32_t colors[] = {0xffff0000U, 0xff00ff00U, 0U, 0xff0000ffU, 0xffffffffU};
    const ft_sprite_view image = {colors, 5U, {2, 2}, 3U};
    const ft_sprite_view single = {colors + 1, 1U, {1, 1}, 1U};
    const ft_sprite_instance all = {{0, 0, 2, 2}, {0, 0, 2, 2}};
    const ft_sprite_instance corner = {{0, 0, 1, 1}, {1, 1, 1, 1}};
    uint32_t output[4] = {};

    if (canvas.initialize({2, 2}) || canvas.upload(single)
        || first.initialize({}) != FT_ERR_INVALID_ARGUMENT || first.initialize(image, key)
        || second.initialize(single) || !first.matches(key) || first.matches({8U, 1U})
        || first.matches({9U, 2U}) || second.matches({}) || first.size().width != 2)
        return (160);
    const GLuint original = first._image;
    colors[0] = 0xff123456U;
    if (first.refresh(image, key) || first._image != original
        || first.refresh(single, key) != FT_ERR_INVALID_ARGUMENT
        || first.refresh({}, key) != FT_ERR_INVALID_ARGUMENT
        || first.refresh({colors, 4U, {2, 2}, 3U}, {9U, 2U}) != FT_ERR_OUT_OF_RANGE
        || first._image != original || !first.matches(key))
        return (161);
    if (canvas.clear(0U) || canvas.draw(first, &all, 1U)
        || canvas.draw(second, &corner, 1U) || canvas.capture(output, 4U)
        || output[0] != 0xffff0000U || output[1] != colors[1]
        || output[2] != colors[3] || output[3] != colors[1])
        return (162);
    if (canvas.draw(second, &all, 1U) != FT_ERR_OUT_OF_RANGE
        || canvas.draw(first, nullptr, 1U) != FT_ERR_INVALID_ARGUMENT
        || canvas.draw(first, nullptr, 0U) || canvas.draw(first, &all, SIZE_MAX) != FT_ERR_OUT_OF_RANGE)
        return (163);
    glEnable(0xffffffffU);
    if (first.refresh(image, {9U, 2U}) != FT_ERR_INTERNAL || first._image != original
        || !first.matches(key) || glGetError() != GL_NO_ERROR || !glIsTexture(original))
        return (164);
    if (first.refresh(image, {9U, 2U}) || first._image == original || glIsTexture(original)
        || !first.matches({9U, 2U}) || canvas.draw(first, &all, 1U)
        || canvas.capture(output, 4U) || output[0] != colors[0] || output[3] != colors[4])
        return (165);
    const GLuint replaced = second._image;
    const GLuint moved = first._image;
    if (second.move(first) || second.move(second) || first._image || second._image != moved
        || glIsTexture(replaced) || !second.matches({9U, 2U}) || first.destroy()
        || canvas.draw(second, &all, 1U) || canvas.draw(&corner, 1U)
        || canvas.capture(output, 4U) || output[3] != colors[1])
        return (166);
    if (second.refresh(single) || second.size().width != 1 || second.size().height != 1
        || second.matches({}) || glIsTexture(moved))
        return (167);
    const GLuint uncached = second._image;
    if (second.refresh(single) || second._image == uncached || glIsTexture(uncached)
        || second.move(first) || second._image || second.destroy() || second.destroy())
        return (168);
    GLuint temporary = 0U;
    {
        ft_gpu_texture scoped;
        if (scoped.initialize(image))
            return (169);
        temporary = scoped._image;
    }
    if (glIsTexture(temporary) || canvas.destroy() || glGetError() != GL_NO_ERROR)
        return (170);
    std::puts("Texture cache, rollback, sprite pixels and resource lifetimes passed");
    return (0);
}
