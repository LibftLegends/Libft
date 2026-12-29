#ifndef EXAMPLE_GRAPHICS_RENDER3D_SCENE_HPP
# define EXAMPLE_GRAPHICS_RENDER3D_SCENE_HPP

#include "../../Modules/Graphics/Render3D/render3d.hpp"

constexpr ft_render_size SCENE_CANVAS = {321, 181};

struct scene_data
{
    ft_transform_tree hierarchy;
    ft_transform_handle cube;
    ft_camera camera;
    double depth[SCENE_CANVAS.width * SCENE_CANVAS.height];
};

int32_t scene_initialize(scene_data &scene) noexcept;
int32_t scene_draw(scene_data &scene, ft_renderer &renderer, double angle) noexcept;
int32_t scene_pick(const scene_data &scene, ft_render_point cell, ft_render_position &point) noexcept;

#endif
