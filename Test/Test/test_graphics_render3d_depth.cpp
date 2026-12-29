#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render3D/render3d.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"

static constexpr ft_render_surface SQUARE = {{4, 4}, {4, 4}, {4, 4}};
static constexpr uint32_t RED = 0xFFFF0000U;
static constexpr uint32_t BLUE = 0xFF0000FFU;
static constexpr ft_render_triangle QUAD[] = {
    {{{-1.0, 1.0, -1.0}, {1.0, 1.0, -1.0}, {-1.0, -1.0, -1.0}}, RED},
    {{{1.0, -1.0, -1.0}, {1.0, 1.0, -1.0}, {-1.0, -1.0, -1.0}}, BLUE}
};

FT_TEST(test_graphics_render3d_depth_shared_edge_winding_and_order)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    double storage[17] = {};
    const ft_depth_buffer depth = {storage, 17U};
    const ft_render_triangle reversed[] = {QUAD[1], QUAD[0]};
    uint32_t pass = 0U;

    storage[16] = 123.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(SQUARE));
    while (pass < 2U)
    {
        const ft_render_triangle *triangles = QUAD;

        if (pass != 0U)
            triangles = reversed;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_clear(renderer, depth));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, {}, depth, triangles, 2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        uint32_t index = 0U;

        while (index < 16U)
        {
            uint32_t expected = RED;

            if (index / 4U + index % 4U >= 3U)
                expected = BLUE;
            FT_ASSERT_EQ(expected, frame.pixels[index]);
            FT_ASSERT_DOUBLE_EQ(1.0, storage[index]);
            ++index;
        }
        FT_ASSERT_DOUBLE_EQ(123.0, storage[16]);
        ++pass;
    }
    return (1);
}

FT_TEST(test_graphics_render3d_depth_perspective_and_orthographic_occlusion)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    ft_camera camera;
    double storage[16] = {};
    const ft_depth_buffer depth = {storage, 16U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(SQUARE));
    while (camera.projection <= FT_CAMERA_ORTHOGRAPHIC)
    {
        ft_render_triangle slope = QUAD[0];
        ft_render_triangle flat = QUAD[0];
        uint32_t vertex = 0U;

        flat.color = BLUE;
        while (vertex < 3U)
        {
            flat.vertices[vertex].z = -2.0;
            if (vertex > 0U)
                slope.vertices[vertex].z = -4.0;
            if (camera.projection == FT_CAMERA_PERSPECTIVE)
            {
                flat.vertices[vertex].x *= 2.0;
                flat.vertices[vertex].y *= 2.0;
                slope.vertices[vertex].x *= -slope.vertices[vertex].z;
                slope.vertices[vertex].y *= -slope.vertices[vertex].z;
            }
            ++vertex;
        }
        uint32_t pass = 0U;

        while (pass < 2U)
        {
            const ft_render_triangle commands[] = {flat, slope};

            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_clear(renderer, depth));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, depth, &commands[pass], 1U));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, camera, depth, &commands[1U - pass], 1U));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
            FT_ASSERT_EQ(RED, frame.pixels[0]);
            FT_ASSERT_EQ(BLUE, frame.pixels[2]);
            if (camera.projection == FT_CAMERA_PERSPECTIVE)
            {
                FT_ASSERT_EQ(RED, frame.pixels[1]);
                FT_ASSERT_DOUBLE_EQ(1.6, storage[1]);
            }
            else
            {
                FT_ASSERT_EQ(BLUE, frame.pixels[1]);
                FT_ASSERT_DOUBLE_EQ(2.0, storage[1]);
            }
            FT_ASSERT_DOUBLE_EQ(0.0, storage[15]);
            ++pass;
        }
        ++camera.projection;
    }
    return (1);
}

FT_TEST(test_graphics_render3d_depth_hud_resizing_and_letterbox)
{
    ft_renderer renderer;
    ft_render_frame frame = {};
    double storage[16] = {};
    const ft_depth_buffer depth = {storage, 16U};
    const ft_render_size sizes[] = {{9, 7}, {3, 5}, {4, 4}};
    const uint32_t green = 0xFF00FF00U;
    const ft_sprite_view icon = {&green, 1U, {1, 1}, 1U};
    uint32_t pass = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(SQUARE));
    while (pass < 3U)
    {
        const ft_render_size size = sizes[pass++];

        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 4}, size, size}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U, 7U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_clear(renderer, depth));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render3d_batch(renderer, {}, depth, QUAD, 2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, icon, {0, 0, 1, 1}, {0, 0, 1, 1}));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
        int32_t index = 0;

        while (index < size.width * size.height)
        {
            ft_render_point cell = {};
            uint32_t expected = 7U;

            if (renderer.window_to_canvas({index % size.width, index / size.width}, cell) == FT_ERR_SUCCESS)
            {
                expected = RED;
                if (cell.x + cell.y >= 3)
                    expected = BLUE;
                if (cell.x == 0 && cell.y == 0)
                    expected = green;
                FT_ASSERT_DOUBLE_EQ(1.0, storage[cell.y * 4 + cell.x]);
            }
            FT_ASSERT_EQ(expected, frame.pixels[index]);
            ++index;
        }
    }
    return (1);
}
