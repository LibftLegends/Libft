#include "../../Modules/Graphics/Camera/camera.hpp"
#include <cmath>
#include <cstdio>

static ft_bool close_value(double actual, double expected)
{
    return (std::abs(actual - expected) < 1e-8);
}

// Apply the three rotations separately, independent of the camera basis.
static ft_render_position rotate_point(const ft_transform_local &pose, ft_render_position point)
{
    const double vertical = point.y * std::cos(pose.radians_x) - point.z * std::sin(pose.radians_x);
    const double depth = point.y * std::sin(pose.radians_x) + point.z * std::cos(pose.radians_x);
    const double horizontal = point.x * std::cos(pose.radians_y) + depth * std::sin(pose.radians_y);

    return (ft_render_position{horizontal * std::cos(pose.radians) - vertical * std::sin(pose.radians),
        horizontal * std::sin(pose.radians) + vertical * std::cos(pose.radians),
        depth * std::cos(pose.radians_y) - point.x * std::sin(pose.radians_y)});
}

static ft_bool check_cell(const ft_camera &camera, const ft_transform_local &pose,
    ft_render_size size, ft_render_point cell)
{
    const double depth = 7.5;
    const double horizontal = (2.0 * cell.x + 1.0 - size.width) / size.height;
    const double vertical = (size.height - 2.0 * cell.y - 1.0) / size.height;
    double radius = 3.0;

    // 60 degree vertical field of view or six world units of vertical span.
    if (camera.projection == FT_CAMERA_PERSPECTIVE)
        radius = depth / std::sqrt(3.0);
    const ft_render_position local = {horizontal * radius, vertical * radius, -depth};
    ft_render_position expected = rotate_point(pose, local);

    expected.x += pose.position_x;
    expected.y += pose.position_y;
    expected.z += pose.position_z;
    ft_camera_sample sample = {};
    ft_camera_ray ray = {};
    ft_render_position point = {};

    if (camera_project(camera, size, expected, sample) != FT_ERR_SUCCESS
        || !close_value(sample.x, cell.x + 0.5) || !close_value(sample.y, cell.y + 0.5)
        || !close_value(sample.depth, depth)
        || camera_unproject(camera, size, {cell.x + 0.5, cell.y + 0.5, depth}, point) != FT_ERR_SUCCESS
        || !close_value(point.x, expected.x) || !close_value(point.y, expected.y)
        || !close_value(point.z, expected.z) || camera_pick(camera, size, cell, ray) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    double distance = depth - camera.near_plane;

    if (camera.projection == FT_CAMERA_PERSPECTIVE)
        distance *= std::sqrt(1.0 + (horizontal * horizontal + vertical * vertical) / 3.0);
    return (close_value(ray.origin.x + distance * ray.direction.x, expected.x)
        && close_value(ray.origin.y + distance * ray.direction.y, expected.y)
        && close_value(ray.origin.z + distance * ray.direction.z, expected.z)
        && close_value(std::hypot(ray.direction.x, ray.direction.y, ray.direction.z), 1.0));
}

int main()
{
    const ft_render_size sizes[] = {{1, 1}, {1, 19}, {23, 1}, {32, 24}, {47, 73}, {128, 72}};
    ft_transform_tree tree;
    ft_transform_handle handle = {};
    ft_camera camera;
    uint32_t frame = 0U;

    if (tree.initialize(1U) != FT_ERR_SUCCESS || tree.create(1U, handle) != FT_ERR_SUCCESS)
        return (1);
    camera.vertical_fov = 1.0471975511965976;
    camera.vertical_span = 6.0;
    camera.near_plane = 0.75;
    while (frame < 16U)
    {
        ft_transform_local pose;

        pose.position_x = 3.0 * frame;
        pose.position_y = -2.0 * frame;
        pose.position_z = 7.5;
        pose.radians_x = 0.37 * frame;
        pose.radians_y = -0.51 * frame;
        pose.radians = 0.19 * frame;
        if (tree.set_local(handle, pose) != FT_ERR_SUCCESS
            || tree.get_world(handle, camera.pose) != FT_ERR_SUCCESS)
            return (1);
        camera.projection = FT_CAMERA_PERSPECTIVE;
        while (camera.projection <= FT_CAMERA_ORTHOGRAPHIC)
        {
            ft_size_t index = 0U;

            while (index < sizeof(sizes) / sizeof(sizes[0]))
            {
                const ft_render_size size = sizes[index++];
                ft_render_point cell = {};

                while (cell.y < size.height)
                {
                    cell.x = 0;
                    while (cell.x < size.width)
                    {
                        if (!check_cell(camera, pose, size, cell))
                        {
                            std::fprintf(stderr, "Camera reference mismatch\n");
                            return (1);
                        }
                        ++cell.x;
                    }
                    ++cell.y;
                }
            }
            ++camera.projection;
        }
        ++frame;
    }
    return (tree.destroy());
}
