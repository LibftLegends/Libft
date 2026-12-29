#include "scene.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

int main()
{
    static scene_data scene;
    ft_renderer renderer;
    uint32_t frame = 0U;

    if (scene_initialize(scene) != FT_ERR_SUCCESS
        || renderer.initialize({SCENE_CANVAS, SCENE_CANVAS, SCENE_CANVAS}) != FT_ERR_SUCCESS)
        return (1);
    while (frame < 360U)
    {
        ft_render_frame image = {};
        ft_render_position point = {};
        ft_transform_world world = {};

        if (frame == 180U)
            scene.camera.projection = FT_CAMERA_ORTHOGRAPHIC;
        if (scene_draw(scene, renderer, frame * 0.035) != FT_ERR_SUCCESS
            || renderer.capture(image) != FT_ERR_SUCCESS || image.number != frame + 1U
            || image.pixels[90 * SCENE_CANVAS.width + 160] != 0xFFFFFFFFU
            || scene_pick(scene, {0, 0}, point) != FT_ERR_NOT_FOUND
            || scene_pick(scene, {160, 90}, point) != FT_ERR_SUCCESS
            || scene.hierarchy.get_world(scene.cube, world) != FT_ERR_SUCCESS)
            return (1);
        // The inverse of this pure rotation is its transpose. A hit in
        // cube-local coordinates must lie on the frontmost unit face.
        const double extent = std::max({std::abs(world.zx * point.z),
            std::abs(world.zy * point.z), std::abs(world.zz * point.z)});

        if (std::abs(point.x) > 1e-8 || std::abs(point.y) > 1e-8 || point.z <= 0.0
            || std::abs(extent - 1.0) > 1e-8)
            return (1);
        ++frame;
    }
    std::puts("360 frames passed, including depth picks through the crosshair.");
    return (0);
}
