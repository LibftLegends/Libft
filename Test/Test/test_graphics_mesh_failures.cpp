#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Mesh/mesh.hpp"
#include <limits>

FT_TEST(test_graphics_mesh_no_vertices)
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

    mesh.vertices = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_no_indices)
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

    mesh.indices = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_no_output)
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

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, nullptr, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_incomplete)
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

    mesh.index_count = 5U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_one)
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

    mesh.index_count = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_no_vertices_count)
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

    mesh.vertex_count = 0U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_short)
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

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 1U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_no_space)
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

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 0U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_large_capacity)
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

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, SIZE_MAX));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_large_input)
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

    mesh.vertex_count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_large_index_count)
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

    mesh.index_count = SIZE_MAX - SIZE_MAX % 3U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_0)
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

    indices[0] = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_1)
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

    indices[1] = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_2)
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

    indices[2] = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_3)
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

    indices[3] = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_4)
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

    indices[4] = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_bad_index_5)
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

    indices[5] = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_nan_x)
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

    vertices[3].x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_infinity_x)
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

    vertices[3].x = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_overflow_x)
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

    world.xx = std::numeric_limits<double>::max() / 9.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_nan_y)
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

    vertices[3].y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_infinity_y)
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

    vertices[3].y = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_overflow_y)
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

    world.yy = std::numeric_limits<double>::max() / 9.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_nan_z)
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

    vertices[3].z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_infinity_z)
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

    vertices[3].z = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}

FT_TEST(test_graphics_mesh_overflow_z)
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

    world.zz = std::numeric_limits<double>::max() / 9.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_expand(mesh, world, 99U, output, 2U));
    FT_ASSERT_EQ(111U, output[0].color);
    FT_ASSERT_DOUBLE_EQ(-1, output[0].vertices[0].x);
    FT_ASSERT_DOUBLE_EQ(-2, output[0].vertices[0].y);
    FT_ASSERT_DOUBLE_EQ(-3, output[0].vertices[0].z);
    FT_ASSERT_EQ(222U, output[1].color);
    FT_ASSERT_EQ(333U, output[2].color);
    uint32_t retry[] = {0U, 0U, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_expand({vertices, 4U, retry, 3U}, {1, 0, 0, 0, 1, 0}, 19U, output, 1U));
    FT_ASSERT_EQ(19U, output[0].color);
    FT_ASSERT_EQ(222U, output[1].color);
    return (1);
}
