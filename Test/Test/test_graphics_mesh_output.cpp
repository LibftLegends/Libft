#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Mesh/mesh.hpp"
#include <limits>

FT_TEST(test_graphics_mesh_identity)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(3, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_translation)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world.position_x = 5;
    world.position_y = 7;
    world.position_z = -4;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(6, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(9, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_reflection)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world.xx = -1;
    world.yy = -2;
    world.zz = -3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-4, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-9, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_rotation)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world = {0, -1, 0, 1, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(1, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(3, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_axes)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world = {0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(2, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(3, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(1, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_shear)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world.xy = 3;
    world.zy = 2;
    world.xz = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(4, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(7, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_degenerate)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    indices[0] = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(10, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(11, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(12, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_zero)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    world = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0x7f123456U, output, 3U));
    FT_ASSERT_DOUBLE_EQ(0, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(0, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(0, output[0].vertices[0].z);
    FT_ASSERT_EQ(0x7f123456U, output[0].color);
    FT_ASSERT_EQ(0x7f123456U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    return (1);
}

FT_TEST(test_graphics_mesh_empty)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    mesh.index_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({}, world, 0U, nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 0U, output, 0U));
    FT_ASSERT_EQ(111U, output[0].color);
    return (1);
}

FT_TEST(test_graphics_mesh_reuse)
{
    ft_render_position vertices[] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    uint32_t indices[] = {0U, 1U, 2U, 2U, 0U, 3U};
    ft_mesh_view mesh = {vertices, 4U, indices, 6U};
    ft_transform_world world = {1, 0, 0, 0, 1, 0};
    ft_render_triangle output[3] = {};
    output[0].color = 111U;
    output[0].vertices[0] = {-1, -2, -3};
    output[1].color = 222U;
    output[2].color = 333U;

    mesh.index_count = 3U;
    vertices[3].z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 1U, output, 1U));
    FT_ASSERT_DOUBLE_EQ(7, output[0].vertices[2].x);
    vertices[2].x = 40;
    FT_ASSERT_DOUBLE_EQ(7, output[0].vertices[2].x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand(mesh, world, 2U, output, 1U));
    FT_ASSERT_DOUBLE_EQ(40, output[0].vertices[2].x);
    FT_ASSERT_EQ(2U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}
