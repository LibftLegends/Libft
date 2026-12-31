#include "render3d.hpp"
#include "../Camera/graphics_camera_internal.hpp"
#include "../Renderer/graphics_renderer_internal.hpp"
#include <algorithm>
#include <cmath>

// Eight fractional bits, with headroom for two signed edge products.
static constexpr int64_t SUBPIXELS = 256;
static constexpr int32_t MAX_CANVAS = 4194303;
static constexpr uint32_t MAX_VERTICES = 9U;

struct raster_vertex
{
    int64_t x;
    int64_t y;
    double projected_x;
    double projected_y;
    double depth;
};

struct raster_target
{
    ft_render_layout layout;
    uint32_t *pixels;
    double *depth;
};

static int32_t get_target(ft_renderer &renderer, ft_depth_buffer depth,
    raster_target &target, const char *method) noexcept
{
    ft_render_rect area = {};
    const int32_t status = ft_renderer_access::target(renderer, {}, area, target.pixels, method);

    if (status != FT_ERR_SUCCESS)
        return (status);
    target.layout = ft_renderer_access::raster_layout(renderer);
    const ft_render_size canvas = target.layout.surface.canvas;

    if (depth.values == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (canvas.width > MAX_CANVAS || canvas.height > MAX_CANVAS
        || depth.count > PTRDIFF_MAX / sizeof(double)
        || depth.count < static_cast<ft_size_t>(canvas.width) * static_cast<ft_size_t>(canvas.height))
        return (FT_ERR_OUT_OF_RANGE);
    target.depth = depth.values;
    return (FT_ERR_SUCCESS);
}

int32_t render3d_clear(ft_renderer &renderer, ft_depth_buffer depth) noexcept
{
    raster_target target;
    const int32_t status = get_target(renderer, depth, target, "render3d_clear");

    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_render_size canvas = target.layout.surface.canvas;

    std::fill_n(target.depth, static_cast<ft_size_t>(canvas.width)
        * static_cast<ft_size_t>(canvas.height), 0.0);
    return (FT_ERR_SUCCESS);
}

// Clip in view space before the perspective divide. A convex triangle
// gains at most one vertex per plane.
struct clip_plane
{
    double x;
    double y;
    double z;
    double offset;
};

static double distance_to(const clip_plane &plane, ft_render_position point) noexcept
{
    return (plane.x * point.x + plane.y * point.y + plane.z * point.z + plane.offset);
}

static int32_t clip_polygon(const clip_plane &plane, const ft_render_position *input,
    uint32_t &count, ft_render_position *output) noexcept
{
    uint32_t written = 0U;
    ft_render_position previous = input[count - 1U];
    double before = distance_to(plane, previous);
    uint32_t index = 0U;

    while (index < count)
    {
        const ft_render_position current = input[index++];
        const double after = distance_to(plane, current);

        if (!std::isfinite(before) || !std::isfinite(after))
            return (FT_ERR_OUT_OF_RANGE);
        if ((before < 0.0 && after > 0.0) || (before > 0.0 && after < 0.0))
        {
            // Always interpolate from the inside endpoint to make shared
            // edges independent of the order of the adjacent triangles.
            ft_render_position inside = previous;
            ft_render_position outside = current;
            double positive = before;
            double negative = after;

            if (before < 0.0)
            {
                std::swap(inside, outside);
                std::swap(positive, negative);
            }
            if (!std::isfinite(positive - negative) || written >= MAX_VERTICES)
                return (FT_ERR_OUT_OF_RANGE);
            const double fraction = positive / (positive - negative);
            const double remaining = 1.0 - fraction;

            output[written++] = {inside.x * remaining + outside.x * fraction,
                inside.y * remaining + outside.y * fraction,
                inside.z * remaining + outside.z * fraction};
        }
        if (after >= 0.0)
        {
            if (written >= MAX_VERTICES)
                return (FT_ERR_OUT_OF_RANGE);
            output[written++] = current;
        }
        previous = current;
        before = after;
    }
    count = written;
    return (FT_ERR_SUCCESS);
}

static int32_t project_triangle(const ft_camera_view &view, const ft_render_triangle &triangle,
    raster_vertex *vertices, uint32_t &count) noexcept
{
    if ((triangle.color >> 24U) != 255U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_render_position first[MAX_VERTICES];
    ft_render_position second[MAX_VERTICES];
    uint32_t index = 0U;

    while (index < 3U)
    {
        const int32_t status = camera_to_view(view, triangle.vertices[index], first[index]);

        if (status != FT_ERR_SUCCESS)
            return (status);
        ++index;
    }
    const double horizontal = view.center_x / view.scale;
    const double vertical = view.center_y / view.scale;
    double factor = 1.0;
    double offset = 0.0;

    if (view.camera.projection == FT_CAMERA_ORTHOGRAPHIC)
    {
        factor = 0.0;
        offset = 1.0;
    }
    const clip_plane planes[] = {
        {0.0, 0.0, 1.0, -view.camera.near_plane},
        {0.0, 0.0, -1.0, view.camera.far_plane},
        {1.0, 0.0, horizontal * factor, horizontal * offset},
        {-1.0, 0.0, horizontal * factor, horizontal * offset},
        {0.0, 1.0, vertical * factor, vertical * offset},
        {0.0, -1.0, vertical * factor, vertical * offset}
    };
    ft_render_position *input = first;
    ft_render_position *output = second;

    count = 3U;
    index = 0U;
    while (index < 6U && count >= 3U)
    {
        const int32_t status = clip_polygon(planes[index++], input, count, output);

        if (status != FT_ERR_SUCCESS)
            return (status);
        std::swap(input, output);
    }
    index = 0U;
    while (index < count)
    {
        ft_camera_sample sample = {};

        // Roundoff at a clipping intersection may straddle a depth limit.
        input[index].z = std::clamp(input[index].z, view.camera.near_plane, view.camera.far_plane);
        const int32_t status = camera_to_canvas(view, input[index], sample);

        if (status != FT_ERR_SUCCESS)
            return (status);
        vertices[index] = {
            std::llround(std::clamp(sample.x, 0.0, 2.0 * view.center_x) * SUBPIXELS),
            std::llround(std::clamp(sample.y, 0.0, 2.0 * view.center_y) * SUBPIXELS),
            sample.x, sample.y, sample.depth};
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static int64_t edge(const raster_vertex &start, const raster_vertex &end,
    int64_t column, int64_t row) noexcept
{
    return ((end.x - start.x) * (row - start.y) - (end.y - start.y) * (column - start.x));
}

static int64_t edge_threshold(const raster_vertex &start, const raster_vertex &end) noexcept
{
    if (end.y < start.y || (end.y == start.y && end.x > start.x))
        return (0);
    return (1);
}

static int64_t canvas_cell(int32_t index, int32_t extent, int32_t viewport) noexcept
{
    if (extent == viewport)
        return (index);
    return (static_cast<int64_t>(index) * extent / viewport);
}

static void draw_triangle(const raster_target &target, raster_vertex first, raster_vertex second,
    raster_vertex third, uint32_t color, ft_bool perspective) noexcept
{
    int64_t area = edge(first, second, third.x, third.y);

    if (area == 0)
        return ;
    if (area < 0)
    {
        std::swap(second, third);
        area = -area;
    }
    const int32_t left = static_cast<int32_t>(std::min({first.x, second.x, third.x}) / SUBPIXELS);
    const int32_t top = static_cast<int32_t>(std::min({first.y, second.y, third.y}) / SUBPIXELS);
    const int32_t right = static_cast<int32_t>((std::max({first.x, second.x, third.x})
        + SUBPIXELS - 1) / SUBPIXELS);
    const int32_t bottom = static_cast<int32_t>((std::max({first.y, second.y, third.y})
        + SUBPIXELS - 1) / SUBPIXELS);
    const ft_render_rect bounds = ft_renderer_access::clip(target.layout,
        {left, top, right - left, bottom - top});
    const ft_render_rect viewport = target.layout.viewport;
    const ft_render_size canvas = target.layout.surface.canvas;
    const int64_t threshold_first = edge_threshold(second, third);
    const int64_t threshold_second = edge_threshold(third, first);
    const int64_t threshold_third = edge_threshold(first, second);
    const double minimum = std::min({first.depth, second.depth, third.depth});
    const double maximum = std::max({first.depth, second.depth, third.depth});
    // Coverage uses fixed-point edges, but depth varies over the original
    // projected plane. Quantizing the plane causes seams at small scales.
    const double second_x = second.projected_x - first.projected_x;
    const double second_y = second.projected_y - first.projected_y;
    const double third_x = third.projected_x - first.projected_x;
    const double third_y = third.projected_y - first.projected_y;
    const double determinant = second_x * third_y - third_x * second_y;

    if (std::abs(determinant) < 1e-20)
        return ;
    double weight_first = first.depth / maximum;
    double weight_second = second.depth / maximum;
    double weight_third = third.depth / maximum;

    if (perspective)
    {
        weight_first = minimum / first.depth;
        weight_second = minimum / second.depth;
        weight_third = minimum / third.depth;
    }
    const double gradient_x = ((weight_second - weight_first) * third_y
        - (weight_third - weight_first) * second_y) / determinant;
    const double gradient_y = ((weight_third - weight_first) * second_x
        - (weight_second - weight_first) * third_x) / determinant;
    int32_t row = bounds.y;

    while (row < bounds.y + bounds.height)
    {
        const int64_t cell_y = canvas_cell(row - viewport.y, canvas.height, viewport.height);
        const int64_t sample_y = cell_y * SUBPIXELS + SUBPIXELS / 2;
        uint32_t *line = target.pixels;
        if (line)
            line += static_cast<int64_t>(row) * target.layout.surface.framebuffer.width;
        double *depth_line = target.depth + cell_y * canvas.width;
        int32_t column = bounds.x;

        while (column < bounds.x + bounds.width)
        {
            const int64_t cell_x = canvas_cell(column - viewport.x, canvas.width, viewport.width);
            const int64_t sample_x = cell_x * SUBPIXELS + SUBPIXELS / 2;
            const int64_t first_area = edge(second, third, sample_x, sample_y);
            const int64_t second_area = edge(third, first, sample_x, sample_y);
            const int64_t third_area = area - first_area - second_area;

            if (first_area >= threshold_first && second_area >= threshold_second
                && third_area >= threshold_third)
            {
                double depth = minimum;

                if (maximum > minimum)
                {
                    const double fraction = weight_first
                        + (static_cast<double>(cell_x) + 0.5 - first.projected_x) * gradient_x
                        + (static_cast<double>(cell_y) + 0.5 - first.projected_y) * gradient_y;

                    if (!perspective)
                        depth = maximum * fraction;
                    else if (fraction > 0.0)
                        depth = minimum / fraction;
                    else
                        depth = maximum;
                    depth = std::clamp(depth, minimum, maximum);
                }
                if (depth_line[cell_x] <= 0.0 || depth < depth_line[cell_x])
                {
                    depth_line[cell_x] = depth;
                    if (line)
                        line[column] = color;
                }
            }
            ++column;
        }
        ++row;
    }
    return ;
}

static int32_t raster_batch(raster_target &target, const ft_camera &camera,
    const ft_render_triangle *triangles, ft_size_t count) noexcept
{
    if (!triangles && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_render_triangle))
        return (FT_ERR_OUT_OF_RANGE);
    ft_camera_view view;

    int32_t status = camera_prepare(camera, target.layout.surface.canvas, view);
    if (status != FT_ERR_SUCCESS)
        return (status);
    // Preflight the entire batch before modifying color or depth.
    uint32_t pass = 0U;
    while (pass < 2U)
    {
        if (pass && !target.pixels)
        {
            const ft_render_size size = target.layout.surface.canvas;
            std::fill_n(target.depth, static_cast<ft_size_t>(size.width)
                * static_cast<ft_size_t>(size.height), 0.0);
        }
        ft_size_t index = 0U;

        while (index < count)
        {
            const ft_render_triangle &triangle = triangles[index++];
            raster_vertex vertices[MAX_VERTICES];
            uint32_t vertex_count = 0U;

            status = project_triangle(view, triangle, vertices, vertex_count);
            if (status != FT_ERR_SUCCESS)
                return (status);
            uint32_t vertex = 2U;

            while (pass != 0U && vertex < vertex_count)
            {
                draw_triangle(target, vertices[0], vertices[vertex - 1U], vertices[vertex],
                    triangle.color, camera.projection == FT_CAMERA_PERSPECTIVE);
                ++vertex;
            }
        }
        ++pass;
    }
    return (FT_ERR_SUCCESS);
}

int32_t render3d_batch(ft_renderer &renderer, const ft_camera &camera, ft_depth_buffer depth,
    const ft_render_triangle *triangles, ft_size_t count) noexcept
{
    raster_target target;
    const int32_t status = get_target(renderer, depth, target, "render3d_batch");

    if (status != FT_ERR_SUCCESS || count == 0U)
        return (status);
    return (raster_batch(target, camera, triangles, count));
}

int32_t render3d_depth(const ft_camera &camera, ft_render_size size, ft_depth_buffer depth,
    const ft_render_triangle *triangles, ft_size_t count) noexcept
{
    if (!depth.values || size.width <= 0 || size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (size.width > MAX_CANVAS || size.height > MAX_CANVAS
        || depth.count > PTRDIFF_MAX / sizeof(double)
        || depth.count / static_cast<ft_size_t>(size.width) < static_cast<ft_size_t>(size.height)
        || count > PTRDIFF_MAX / sizeof(ft_render_triangle))
        return (FT_ERR_OUT_OF_RANGE);
    const uintptr_t input = reinterpret_cast<uintptr_t>(triangles);
    const uintptr_t output = reinterpret_cast<uintptr_t>(depth.values);
    if (count && ((input <= output && output - input < count * sizeof(ft_render_triangle))
        || (input > output && input - output < depth.count * sizeof(double))))
        return (FT_ERR_INVALID_ARGUMENT);
    raster_target target = {{{size, size, size}, {0, 0, size.width, size.height}}, nullptr, depth.values};
    return (raster_batch(target, camera, triangles, count));
}
