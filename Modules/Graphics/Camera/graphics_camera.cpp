#include "graphics_camera_internal.hpp"
#include <cmath>

static ft_bool finite_position(ft_render_position point) noexcept
{
    return (std::isfinite(point.x) && std::isfinite(point.y) && std::isfinite(point.z));
}

static double dot(ft_render_position left, ft_render_position right) noexcept
{
    return (left.x * right.x + left.y * right.y + left.z * right.z);
}

static ft_bool rigid_pose(const ft_transform_world &pose) noexcept
{
    const ft_render_position right = {pose.xx, pose.yx, pose.zx};
    const ft_render_position up = {pose.xy, pose.yy, pose.zy};
    const ft_render_position back = {pose.xz, pose.yz, pose.zz};
    constexpr double TOLERANCE = 1e-10;

    if (!finite_position({pose.position_x, pose.position_y, pose.position_z})
        || !finite_position(right) || !finite_position(up) || !finite_position(back)
        || std::abs(dot(right, right) - 1.0) > TOLERANCE
        || std::abs(dot(up, up) - 1.0) > TOLERANCE
        || std::abs(dot(back, back) - 1.0) > TOLERANCE)
        return (FT_FALSE);
    const ft_render_position cross = {right.y * up.z - right.z * up.y,
        right.z * up.x - right.x * up.z, right.x * up.y - right.y * up.x};

    return (std::abs(dot(right, up)) <= TOLERANCE
        && std::abs(cross.x - back.x) <= TOLERANCE
        && std::abs(cross.y - back.y) <= TOLERANCE
        && std::abs(cross.z - back.z) <= TOLERANCE);
}

int32_t camera_prepare(const ft_camera &camera, ft_render_size canvas,
    ft_camera_view &output) noexcept
{
    if (canvas.width <= 0 || canvas.height <= 0 || !rigid_pose(camera.pose)
        || !std::isfinite(camera.near_plane) || !std::isfinite(camera.far_plane)
        || camera.near_plane <= 0.0 || camera.far_plane <= camera.near_plane)
        return (FT_ERR_INVALID_ARGUMENT);
    double scale;

    if (camera.projection == FT_CAMERA_PERSPECTIVE)
    {
        if (!std::isfinite(camera.vertical_fov) || camera.vertical_fov <= 0.0
            || camera.vertical_fov >= 3.141592653589793)
            return (FT_ERR_INVALID_ARGUMENT);
        const double tangent = std::tan(camera.vertical_fov * 0.5);

        if (tangent <= 0.0)
            return (FT_ERR_OUT_OF_RANGE);
        scale = (0.5 * canvas.height) / tangent;
    }
    else if (camera.projection == FT_CAMERA_ORTHOGRAPHIC)
    {
        if (!std::isfinite(camera.vertical_span) || camera.vertical_span <= 0.0)
            return (FT_ERR_INVALID_ARGUMENT);
        scale = canvas.height / camera.vertical_span;
    }
    else
        return (FT_ERR_INVALID_ARGUMENT);
    if (!std::isfinite(scale) || scale <= 0.0)
        return (FT_ERR_OUT_OF_RANGE);
    output = {camera, 0.5 * canvas.width, 0.5 * canvas.height, scale};
    return (FT_ERR_SUCCESS);
}

// Transpose the rigid basis and flip local Z so depth increases forward.
int32_t camera_to_view(const ft_camera_view &view, ft_render_position point,
    ft_render_position &output) noexcept
{
    if (!finite_position(point))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_transform_world &pose = view.camera.pose;
    const ft_render_position offset = {point.x - pose.position_x,
        point.y - pose.position_y, point.z - pose.position_z};
    const ft_render_position local = {dot(offset, {pose.xx, pose.yx, pose.zx}),
        dot(offset, {pose.xy, pose.yy, pose.zy}), -dot(offset, {pose.xz, pose.yz, pose.zz})};

    if (!finite_position(local))
        return (FT_ERR_OUT_OF_RANGE);
    output = local;
    return (FT_ERR_SUCCESS);
}

int32_t camera_to_canvas(const ft_camera_view &view, ft_render_position point,
    ft_camera_sample &output) noexcept
{
    if (point.z < view.camera.near_plane || point.z > view.camera.far_plane)
        return (FT_ERR_OUT_OF_RANGE);
    if (view.camera.projection == FT_CAMERA_PERSPECTIVE)
    {
        point.x /= point.z;
        point.y /= point.z;
    }
    const double column = view.center_x + point.x * view.scale;
    const double row = view.center_y - point.y * view.scale;

    if (!std::isfinite(column) || !std::isfinite(row))
        return (FT_ERR_OUT_OF_RANGE);
    output = {column, row, point.z};
    return (FT_ERR_SUCCESS);
}

int32_t camera_project(const ft_camera &camera, ft_render_size canvas,
    ft_render_position point, ft_camera_sample &output) noexcept
{
    ft_camera_view view;
    int32_t status = camera_prepare(camera, canvas, view);
    ft_render_position local;

    if (status == FT_ERR_SUCCESS)
        status = camera_to_view(view, point, local);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (camera_to_canvas(view, local, output));
}

static ft_render_position rotate(const ft_transform_world &pose, ft_render_position local) noexcept
{
    return (ft_render_position{dot(local, {pose.xx, pose.xy, pose.xz}),
        dot(local, {pose.yx, pose.yy, pose.yz}), dot(local, {pose.zx, pose.zy, pose.zz})});
}

static int32_t to_world(const ft_camera_view &view, ft_render_position local,
    ft_render_position &output) noexcept
{
    const ft_transform_world &pose = view.camera.pose;
    ft_render_position point = rotate(pose, local);

    point.x += pose.position_x;
    point.y += pose.position_y;
    point.z += pose.position_z;
    if (!finite_position(point))
        return (FT_ERR_OUT_OF_RANGE);
    output = point;
    return (FT_ERR_SUCCESS);
}

int32_t camera_unproject(const ft_camera &camera, ft_render_size canvas,
    ft_camera_sample sample, ft_render_position &output) noexcept
{
    ft_camera_view view;
    const int32_t status = camera_prepare(camera, canvas, view);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (camera_from_canvas(view, sample, output));
}

int32_t camera_from_canvas(const ft_camera_view &view, ft_camera_sample sample,
    ft_render_position &output) noexcept
{
    const ft_camera &camera = view.camera;
    if (!std::isfinite(sample.x) || !std::isfinite(sample.y) || !std::isfinite(sample.depth))
        return (FT_ERR_INVALID_ARGUMENT);
    if (sample.depth < camera.near_plane || sample.depth > camera.far_plane)
        return (FT_ERR_OUT_OF_RANGE);
    ft_render_position local = {(sample.x - view.center_x) / view.scale,
        (view.center_y - sample.y) / view.scale, -sample.depth};

    if (camera.projection == FT_CAMERA_PERSPECTIVE)
    {
        local.x *= sample.depth;
        local.y *= sample.depth;
    }
    return (to_world(view, local, output));
}

int32_t camera_pick(const ft_camera &camera, ft_render_size canvas,
    ft_render_point cell, ft_camera_ray &output) noexcept
{
    ft_camera_view view;
    int32_t status = camera_prepare(camera, canvas, view);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (cell.x < 0 || cell.y < 0 || cell.x >= canvas.width || cell.y >= canvas.height)
        return (FT_ERR_OUT_OF_RANGE);
    ft_render_position local = {(cell.x + 0.5 - view.center_x) / view.scale,
        (view.center_y - cell.y - 0.5) / view.scale, -1.0};
    ft_render_position direction = {0.0, 0.0, -1.0};

    if (camera.projection == FT_CAMERA_PERSPECTIVE)
    {
        direction = local;
        local.x *= camera.near_plane;
        local.y *= camera.near_plane;
    }
    local.z = -camera.near_plane;
    ft_camera_ray ray;

    status = to_world(view, local, ray.origin);
    if (status != FT_ERR_SUCCESS)
        return (status);
    direction = rotate(camera.pose, direction);
    const double length = std::hypot(direction.x, direction.y, direction.z);

    if (!std::isfinite(length) || length <= 0.0)
        return (FT_ERR_OUT_OF_RANGE);
    ray.direction = {direction.x / length, direction.y / length, direction.z / length};
    output = ray;
    return (FT_ERR_SUCCESS);
}
