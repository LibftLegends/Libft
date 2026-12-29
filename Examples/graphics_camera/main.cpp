#include "../../Modules/Graphics/Camera/camera.hpp"
#include <cmath>

int main()
{
    ft_renderer renderer;
    const ft_render_size canvas = {321, 181};
    ft_camera camera;
    ft_camera_sample marker = {};
    ft_render_point cell = {};
    ft_camera_ray ray = {};

    // A window with side bars and two framebuffer pixels per window unit.
    if (renderer.initialize({canvas, {401, 181}, {802, 362}}) != FT_ERR_SUCCESS)
        return (1);
    camera.pose.position_y = 2.0;
    if (camera_project(camera, canvas, {0.0, 2.0, -5.0}, marker) != FT_ERR_SUCCESS
        || renderer.window_to_canvas({200, 90}, cell) != FT_ERR_SUCCESS
        || camera_pick(camera, canvas, cell, ray) != FT_ERR_SUCCESS)
        return (1);
    if (std::abs(marker.x - cell.x - 0.5) > 1e-9 || std::abs(marker.y - cell.y - 0.5) > 1e-9
        || std::abs(ray.origin.y - 2.0) > 1e-9 || std::abs(ray.direction.z + 1.0) > 1e-9)
        return (1);
    return (renderer.destroy());
}
