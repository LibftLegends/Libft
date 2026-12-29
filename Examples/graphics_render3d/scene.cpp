#include "scene.hpp"

struct cube_face
{
    uint32_t corners[4];
    uint32_t color;
};

static constexpr cube_face FACES[] = {
    {{0, 1, 3, 2}, 0xFF377499U}, {{4, 5, 7, 6}, 0xFF49CCB1U},
    {{0, 2, 6, 4}, 0xFFFC916DU}, {{1, 3, 7, 5}, 0xFFDA5E76U},
    {{0, 1, 5, 4}, 0xFF554795U}, {{2, 3, 7, 6}, 0xFFFFD979U}
};

static void build_cube(const ft_transform_world &world, ft_render_triangle *triangles) noexcept
{
    ft_render_position vertices[8];
    uint32_t index = 0U;

    while (index < 8U)
    {
        const double horizontal = static_cast<double>(index & 1U) * 2.0 - 1.0;
        const double vertical = static_cast<double>((index >> 1U) & 1U) * 2.0 - 1.0;
        const double depth = static_cast<double>(index >> 2U) * 2.0 - 1.0;

        vertices[index++] = {
            world.xx * horizontal + world.xy * vertical + world.xz * depth + world.position_x,
            world.yx * horizontal + world.yy * vertical + world.yz * depth + world.position_y,
            world.zx * horizontal + world.zy * vertical + world.zz * depth + world.position_z};
    }
    index = 0U;
    while (index < 6U)
    {
        const cube_face &face = FACES[index];
        const uint32_t *corner = face.corners;

        triangles[index * 2U] = {{vertices[corner[0]], vertices[corner[1]], vertices[corner[2]]}, face.color};
        triangles[index * 2U + 1U] = {{vertices[corner[0]], vertices[corner[2]], vertices[corner[3]]}, face.color};
        ++index;
    }
    return ;
}

int32_t scene_initialize(scene_data &scene) noexcept
{
    scene.camera.pose.position_z = 4.0;
    scene.camera.vertical_fov = 1.0471975511965976;
    scene.camera.vertical_span = 5.0;
    const int32_t status = scene.hierarchy.initialize(1U);

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (scene.hierarchy.create(1U, scene.cube));
}

int32_t scene_draw(scene_data &scene, ft_renderer &renderer, double angle) noexcept
{
    ft_transform_local pose;
    ft_transform_world world = {};
    ft_render_triangle triangles[12];
    const ft_depth_buffer depth = {scene.depth, SCENE_CANVAS.width * SCENE_CANVAS.height};

    pose.radians_x = 0.4;
    pose.radians_y = angle;
    int32_t status = scene.hierarchy.set_local(scene.cube, pose);

    if (status == FT_ERR_SUCCESS)
        status = scene.hierarchy.get_world(scene.cube, world);
    if (status != FT_ERR_SUCCESS)
        return (status);
    build_cube(world, triangles);
    status = renderer.begin(0xFF101A32U, 0xFF080D1BU);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = render3d_clear(renderer, depth);
    if (status == FT_ERR_SUCCESS)
        status = render3d_batch(renderer, scene.camera, depth, triangles, 12U);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({157, 90, 7, 1}, 0xFFFFFFFFU);
    if (status == FT_ERR_SUCCESS)
        status = renderer.fill({160, 87, 1, 7}, 0xFFFFFFFFU);
    if (status != FT_ERR_SUCCESS)
    {
        (void)renderer.cancel();
        return (status);
    }
    return (renderer.finish());
}

int32_t scene_pick(const scene_data &scene, ft_render_point cell, ft_render_position &point) noexcept
{
    if (cell.x < 0 || cell.y < 0 || cell.x >= SCENE_CANVAS.width || cell.y >= SCENE_CANVAS.height)
        return (FT_ERR_OUT_OF_RANGE);
    const double depth = scene.depth[cell.y * SCENE_CANVAS.width + cell.x];

    if (depth <= 0.0)
        return (FT_ERR_NOT_FOUND);
    return (camera_unproject(scene.camera, SCENE_CANVAS, {cell.x + 0.5, cell.y + 0.5, depth}, point));
}
