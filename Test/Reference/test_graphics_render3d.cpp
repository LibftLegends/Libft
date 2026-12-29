#include "../../Modules/Graphics/Render3D/render3d.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cinttypes>

// The two triangles lie on depth = 3 + x/4 + y/8. Their outer edges
// extend beyond the frustum, with one corner behind the viewer.
static constexpr ft_render_position CORNERS[] = {
    {-20.0, -20.0, 4.5}, {20.0, -20.0, -5.5},
    {20.0, 20.0, -10.5}, {-20.0, 20.0, -0.5}};
static constexpr uint32_t COLOR = 0xFF6983BDU;
static constexpr uint32_t BACKGROUND = 0xFF192B3BU;
static constexpr uint32_t BORDER = 0xFF654321U;

static int32_t check_frame(const ft_render_frame &frame, const ft_camera &camera,
    const double *depth, int32_t height)
{
    const ft_render_size size = frame.layout.surface.framebuffer;
    const int32_t span = std::min(size.height, size.width / 3);
    const int32_t left = (size.width - 3 * span) / 2;
    const int32_t top = (size.height - span) / 2;
    int32_t row = 0;

    while (row < size.height)
    {
        int32_t column = 0;

        while (column < size.width)
        {
            uint32_t expected = BORDER;
            double actual_depth = 0.0;
            double expected_depth = 0.0;

            if (column >= left && column < left + 3 * span && row >= top && row < top + span)
            {
                const int32_t cell_x = (column - left) * height / span;
                const int32_t cell_y = (row - top) * height / span;
                const double horizontal = (2.0 * cell_x + 1.0) / height - 3.0;
                const double vertical = 1.0 - (2.0 * cell_y + 1.0) / height;
                const double slope = horizontal * 0.25 + vertical * 0.125;

                expected = BACKGROUND;
                actual_depth = depth[cell_y * 3 * height + cell_x];
                // Solve the plane equation along the cell-center ray.
                if (std::abs(slope) < 0.25)
                {
                    expected = COLOR;
                    expected_depth = 3.0 + slope;
                    if (camera.projection == FT_CAMERA_PERSPECTIVE)
                        expected_depth = 3.0 / (1.0 - slope);
                }
            }
            if (frame.pixels[row * size.width + column] != expected
                || !std::isfinite(actual_depth) || std::abs(actual_depth - expected_depth) > 1e-8)
            {
                std::fprintf(stderr, "Mismatch at %" PRId32 ",%" PRId32 " in %" PRId32
                    "x%" PRId32 " projection %" PRIu32 " depth %.10g expected %.10g\n",
                    column, row, size.width, size.height, camera.projection, actual_depth, expected_depth);
                return (1);
            }
            ++column;
        }
        ++row;
    }
    return (0);
}

int main()
{
    ft_renderer renderer;
    static double values[3 * 128 * 128];
    const ft_depth_buffer depth = {values, 3U * 128U * 128U};
    ft_render_triangle triangles[] = {
        {{CORNERS[0], CORNERS[1], CORNERS[2]}, COLOR},
        {{CORNERS[0], CORNERS[2], CORNERS[3]}, COLOR}};
    ft_camera camera;

    if (renderer.initialize({{3, 1}, {}, {}}) != FT_ERR_SUCCESS)
        return (1);
    while (camera.projection <= FT_CAMERA_ORTHOGRAPHIC)
    {
        camera.near_plane = 2.4;
        camera.far_plane = 4.0;
        if (camera.projection == FT_CAMERA_ORTHOGRAPHIC)
        {
            camera.near_plane = 2.75;
            camera.far_plane = 3.25;
        }
        int32_t height = 2;

        while (height <= 128)
        {
            const ft_render_size canvas = {3 * height, height};
            const ft_render_size sizes[] = {canvas, {3 * height + 5, height},
                {6 * height, 2 * height + 7}, {3 * height / 2, height / 2},
                {3 * (height + 1), height + 1}};
            ft_size_t index = 0U;

            while (index < sizeof(sizes) / sizeof(sizes[0]))
            {
                const ft_render_size size = sizes[index++];
                ft_render_frame frame = {};

                std::swap(triangles[0], triangles[1]);
                std::swap(triangles[0].vertices[0], triangles[0].vertices[1]);
                if (renderer.resize({canvas, size, size}) != FT_ERR_SUCCESS
                    || renderer.begin(BACKGROUND, BORDER) != FT_ERR_SUCCESS
                    || render3d_clear(renderer, depth) != FT_ERR_SUCCESS
                    || render3d_batch(renderer, camera, depth, triangles, 2U) != FT_ERR_SUCCESS
                    || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS
                    || check_frame(frame, camera, values, height) != 0)
                    return (1);
            }
            height += 2;
        }
        ++camera.projection;
    }
    return (renderer.destroy());
}
