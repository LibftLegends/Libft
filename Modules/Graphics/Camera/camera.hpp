#ifndef FT_CAMERA_HPP
# define FT_CAMERA_HPP

#include "../Renderer/renderer.hpp"
#include "../../Engine/Transform/transform.hpp"

constexpr uint32_t FT_CAMERA_PERSPECTIVE = 1U;
constexpr uint32_t FT_CAMERA_ORTHOGRAPHIC = 2U;

struct ft_camera
{
    // Camera-to-world rigid transform. The camera looks along local -Z.
    ft_transform_world pose = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0};
    uint32_t projection = FT_CAMERA_PERSPECTIVE;
    double vertical_fov = 1.5707963267948966;
    double vertical_span = 2.0;
    double near_plane = 0.1;
    double far_plane = 1000.0;
};

struct ft_render_position
{
    double x;
    double y;
    double z;
};

struct ft_camera_sample
{
    double x;
    double y;
    double depth;
};

struct ft_camera_ray
{
    ft_render_position origin;
    ft_render_position direction;
};

int32_t camera_project(const ft_camera &camera, ft_render_size canvas,
    ft_render_position point, ft_camera_sample &output) noexcept;
int32_t camera_unproject(const ft_camera &camera, ft_render_size canvas,
    ft_camera_sample sample, ft_render_position &output) noexcept;
int32_t camera_pick(const ft_camera &camera, ft_render_size canvas,
    ft_render_point cell, ft_camera_ray &output) noexcept;

#endif
