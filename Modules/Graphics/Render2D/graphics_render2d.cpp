#include "render2d.hpp"
#include <cstring>
#include "../Renderer/graphics_renderer_internal.hpp"

static int32_t validate_image(const ft_sprite_view &image) noexcept
{
    if (image.pixels == nullptr || image.size.width <= 0 || image.size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_size_t width = static_cast<ft_size_t>(image.size.width);

    if (image.stride < width)
        return (FT_ERR_INVALID_ARGUMENT);
    if (image.count > PTRDIFF_MAX / sizeof(uint32_t) || image.count < width
        || static_cast<ft_size_t>(image.size.height - 1) > (image.count - width) / image.stride)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static int32_t validate_source(const ft_sprite_view &image, ft_render_rect source) noexcept
{
    if (source.width <= 0 || source.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (source.x < 0 || source.y < 0 || source.x > image.size.width - source.width
        || source.y > image.size.height - source.height)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static uint32_t source_over(uint32_t source, uint32_t background) noexcept
{
    const uint32_t alpha = source >> 24U;

    if (alpha == 0U)
        return (background);
    if (alpha == 255U || (background >> 24U) == 0U)
        return (source);
    if ((background >> 24U) == 255U)
    {
        const uint32_t inverse = 255U - alpha;
        const uint32_t red = ((source >> 16U) & 255U) * alpha
            + ((background >> 16U) & 255U) * inverse;
        const uint32_t green = ((source >> 8U) & 255U) * alpha
            + ((background >> 8U) & 255U) * inverse;
        const uint32_t blue = (source & 255U) * alpha + (background & 255U) * inverse;

        return (0xFF000000U | (((red + 127U) / 255U) << 16U)
            | (((green + 127U) / 255U) << 8U) | ((blue + 127U) / 255U));
    }
    const uint32_t foreground_weight = alpha * 255U;
    const uint32_t background_weight = (background >> 24U) * (255U - alpha);
    const uint32_t total = foreground_weight + background_weight;
    uint32_t result = ((total + 127U) / 255U) << 24U;
    uint32_t shift = 0U;

    while (shift < 24U)
    {
        const uint32_t channel = ((source >> shift) & 255U) * foreground_weight
            + ((background >> shift) & 255U) * background_weight;

        result |= ((channel + total / 2U) / total) << shift;
        shift += 8U;
    }
    return (result);
}

// Map through whole canvas cells first, exactly as pointer hit testing does.
static ft_size_t sample_offset(int32_t pixel, int32_t viewport, int32_t canvas,
    int32_t origin, int32_t extent, int32_t samples) noexcept
{
    const int64_t cell = static_cast<int64_t>(pixel) * canvas / viewport;

    if (samples == extent)
        return (static_cast<ft_size_t>(cell - origin));
    return (static_cast<ft_size_t>((cell - origin) * samples / extent));
}

// Invert both floor divisions in sample_offset. The first cell of the
// next texel and its first visible pixel both round up.
static int32_t sample_end(ft_size_t sample, ft_render_rect destination,
    int32_t samples, ft_render_rect viewport, int32_t canvas_width) noexcept
{
    const int64_t next_cell = destination.x
        + ((static_cast<int64_t>(sample) + 1) * destination.width + samples - 1) / samples;

    if (next_cell >= canvas_width)
        return (viewport.x + viewport.width);
    return (viewport.x + static_cast<int32_t>(
        (next_cell * viewport.width + canvas_width - 1) / canvas_width));
}

static void draw_span(uint32_t *output, int32_t first, int32_t end, uint32_t color) noexcept
{
    const uint32_t alpha = color >> 24U;

    if (alpha == 0U)
        return ;
    if (alpha == 255U)
    {
        while (first < end)
            output[first++] = color;
        return ;
    }
    while (first < end)
    {
        const uint32_t background = output[first];
        const uint32_t blended = source_over(color, background);

        output[first++] = blended;
        while (first < end && output[first] == background)
            output[first++] = blended;
    }
    return ;
}

static void draw_native(const ft_sprite_view &image, ft_render_rect source,
    uint32_t *pixels, ft_size_t stride, ft_render_rect area) noexcept
{
    int32_t row = 0;

    while (row < area.height)
    {
        const uint32_t *line = image.pixels
            + static_cast<ft_size_t>(source.y + row) * image.stride + source.x;
        uint32_t *output = pixels + static_cast<ft_size_t>(area.y + row) * stride + area.x;
        int32_t column = 0;

        while (column < area.width)
        {
            output[column] = source_over(line[column], output[column]);
            ++column;
        }
        ++row;
    }
    return ;
}

// Small minified sprites reuse the same source columns on every row.
// The clipped region guarantees that each offset falls inside the tile.
static constexpr int32_t COLUMN_LIMIT = 64;

static void draw_small(const ft_render_layout &layout, uint32_t *pixels,
    const ft_sprite_view &image, ft_render_rect source, ft_render_rect destination,
    ft_render_rect area) noexcept
{
    const ft_render_rect viewport = layout.viewport;
    const ft_render_size canvas = layout.surface.canvas;
    const ft_size_t stride = static_cast<ft_size_t>(layout.surface.framebuffer.width);
    ft_size_t columns[COLUMN_LIMIT];
    int32_t column = 0;

    while (column < area.width)
    {
        columns[column] = sample_offset(area.x + column - viewport.x, viewport.width,
            canvas.width, destination.x, destination.width, source.width);
        ++column;
    }
    int32_t row = area.y;

    while (row < area.y + area.height)
    {
        const ft_size_t sample_row = static_cast<ft_size_t>(source.y)
            + sample_offset(row - viewport.y, viewport.height, canvas.height,
                destination.y, destination.height, source.height);
        const uint32_t *line = image.pixels + sample_row * image.stride + source.x;
        uint32_t *output = pixels + static_cast<ft_size_t>(row) * stride + area.x;

        column = 0;
        while (column < area.width)
        {
            output[column] = source_over(line[columns[column]], output[column]);
            ++column;
        }
        ++row;
    }
    return ;
}

static void draw_sprite(const ft_render_layout &layout, uint32_t *pixels,
    const ft_sprite_view &image, ft_render_rect source, ft_render_rect destination,
    ft_render_rect area) noexcept
{
    const ft_render_rect viewport = layout.viewport;
    const ft_render_size canvas = layout.surface.canvas;
    const ft_size_t stride = static_cast<ft_size_t>(layout.surface.framebuffer.width);
    if (viewport.width == canvas.width && viewport.height == canvas.height
        && source.width == destination.width && source.height == destination.height)
    {
        source.x += area.x - viewport.x - destination.x;
        source.y += area.y - viewport.y - destination.y;
        draw_native(image, source, pixels, stride, area);
        return ;
    }
    if (area.width <= COLUMN_LIMIT && area.height > 1)
    {
        draw_small(layout, pixels, image, source, destination, area);
        return ;
    }
    int32_t row = area.y;

    while (row < area.y + area.height)
    {
        const ft_size_t sample_row = static_cast<ft_size_t>(source.y)
            + sample_offset(row - viewport.y, viewport.height, canvas.height,
                destination.y, destination.height, source.height);
        const uint32_t *line = image.pixels + sample_row * image.stride + source.x;
        uint32_t *output = pixels + static_cast<ft_size_t>(row) * stride;
        int32_t column = area.x;

        while (column < area.x + area.width)
        {
            const ft_size_t sample = sample_offset(column - viewport.x, viewport.width,
                canvas.width, destination.x, destination.width, source.width);

            if (area.width / source.width >= 4)
            {
                const int32_t end = sample_end(sample, destination, source.width,
                    viewport, canvas.width);

                draw_span(output, column, end, line[sample]);
                column = end;
            }
            else
            {
                output[column] = source_over(line[sample], output[column]);
                ++column;
            }
        }
        ++row;
    }
    return ;
}

int32_t render2d_sprite(ft_renderer &renderer, const ft_sprite_view &image,
    ft_render_rect source, ft_render_rect destination) noexcept
{
    ft_render_rect area = {};
    uint32_t *pixels = nullptr;
    int32_t status = ft_renderer_access::target(renderer, destination, area,
        pixels, "render2d_sprite");

    if (status != FT_ERR_SUCCESS)
        return (status);
    status = validate_image(image);
    if (status == FT_ERR_SUCCESS)
        status = validate_source(image, source);
    if (status != FT_ERR_SUCCESS || area.width == 0 || area.height == 0)
        return (status);
    draw_sprite(ft_renderer_access::raster_layout(renderer), pixels, image, source,
        destination, area);
    return (FT_ERR_SUCCESS);
}


// Keep a bounded, call-local description of repeated native tiles. Each
// row skips transparent margins and copies its first opaque run verbatim.
// Any further runs and holes still use the ordinary source-over operation.
static constexpr int32_t TILE_LIMIT = 128;
static constexpr uint32_t CACHE_LIMIT = 4U;

struct sprite_row
{
    uint8_t first;
    uint8_t opaque;
    uint8_t after;
    uint8_t end;
};

struct sprite_tile
{
    ft_render_rect source;
    uint32_t hits;
    sprite_row rows[TILE_LIMIT];
};

static void describe_tile(const ft_sprite_view &image, sprite_tile &tile) noexcept
{
    const ft_render_rect source = tile.source;
    int32_t row = 0;

    while (row < source.height)
    {
        const uint32_t *line = image.pixels
            + static_cast<ft_size_t>(source.y + row) * image.stride + source.x;
        sprite_row &span = tile.rows[row];

        span.first = 0U;
        span.end = static_cast<uint8_t>(source.width);
        while (span.first < span.end && (line[span.first] >> 24U) == 0U)
            ++span.first;
        while (span.end > span.first && (line[span.end - 1U] >> 24U) == 0U)
            --span.end;
        span.opaque = span.first;
        while (span.opaque < span.end && (line[span.opaque] >> 24U) != 255U)
            ++span.opaque;
        span.after = span.opaque;
        while (span.after < span.end && (line[span.after] >> 24U) == 255U)
            ++span.after;
        ++row;
    }
    return ;
}

static const sprite_tile *repeated_tile(sprite_tile *cache, uint32_t &used,
    const ft_sprite_view &image, ft_render_rect source) noexcept
{
    uint32_t index = 0U;

    while (index < used)
    {
        sprite_tile &tile = cache[index++];

        if (tile.source.x != source.x || tile.source.y != source.y
            || tile.source.width != source.width || tile.source.height != source.height)
            continue ;
        if (tile.hits < 3U && ++tile.hits == 3U)
            describe_tile(image, tile);
        if (tile.hits == 3U)
            return (&tile);
        return (nullptr);
    }
    if (used < CACHE_LIMIT)
    {
        cache[used].source = source;
        cache[used++].hits = 1U;
    }
    return (nullptr);
}

static uint8_t clipped_column(int32_t column, int32_t left, int32_t width) noexcept
{
    if (column <= left)
        return (0U);
    if (column >= left + width)
        return (static_cast<uint8_t>(width));
    return (static_cast<uint8_t>(column - left));
}

static void draw_tile(const ft_sprite_view &image, const sprite_tile &tile,
    uint32_t *pixels, const ft_render_layout &layout, ft_render_rect destination,
    ft_render_rect area) noexcept
{
    const ft_size_t stride = static_cast<ft_size_t>(layout.surface.framebuffer.width);
    const int32_t top = area.y - layout.viewport.y - destination.y;
    const int32_t left = area.x - layout.viewport.x - destination.x;
    int32_t row = 0;

    while (row < area.height)
    {
        sprite_row span = tile.rows[top + row];
        const uint32_t *line = image.pixels
            + static_cast<ft_size_t>(tile.source.y + top + row) * image.stride + tile.source.x + left;
        uint32_t *output = pixels + static_cast<ft_size_t>(area.y + row) * stride + area.x;

        if (area.width != destination.width)
        {
            span.first = clipped_column(span.first, left, area.width);
            span.opaque = clipped_column(span.opaque, left, area.width);
            span.after = clipped_column(span.after, left, area.width);
            span.end = clipped_column(span.end, left, area.width);
        }
        int32_t column = span.first;

        while (column < span.opaque)
        {
            output[column] = source_over(line[column], output[column]);
            ++column;
        }
        if (span.after > span.opaque)
            std::memcpy(output + span.opaque, line + span.opaque,
                (span.after - span.opaque) * sizeof(uint32_t));
        column = span.after;
        while (column < span.end)
        {
            output[column] = source_over(line[column], output[column]);
            ++column;
        }
        ++row;
    }
    return ;
}

int32_t render2d_batch(ft_renderer &renderer, const ft_sprite_view &image,
    const ft_sprite_instance *instances, ft_size_t count) noexcept
{
    ft_render_rect area = {};
    uint32_t *pixels = nullptr;
    int32_t status = ft_renderer_access::target(renderer, {}, area, pixels, "render2d_batch");

    if (status != FT_ERR_SUCCESS || count == 0U)
        return (status);
    if (instances == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_sprite_instance))
        return (FT_ERR_OUT_OF_RANGE);
    status = validate_image(image);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_size_t index = 0U;

    // Reject a bad tail command before altering any pixels.
    while (index < count)
    {
        const ft_sprite_instance &instance = instances[index++];

        if (instance.destination.width < 0 || instance.destination.height < 0)
            return (FT_ERR_INVALID_ARGUMENT);
        status = validate_source(image, instance.source);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    const ft_render_layout layout = ft_renderer_access::raster_layout(renderer);

    sprite_tile cache[CACHE_LIMIT];
    uint32_t used = 0U;
    const ft_bool native = layout.viewport.width == layout.surface.canvas.width
        && layout.viewport.height == layout.surface.canvas.height;

    index = 0U;
    while (index < count)
    {
        const ft_sprite_instance &instance = instances[index++];

        area = ft_renderer_access::clip(layout, instance.destination);
        if (area.width == 0 || area.height == 0)
            continue ;
        const sprite_tile *tile = nullptr;

        if (native && count >= 16U && instance.source.width >= 16
            && instance.source.width <= TILE_LIMIT && instance.source.height <= TILE_LIMIT
            && instance.source.width == instance.destination.width
            && instance.source.height == instance.destination.height)
            tile = repeated_tile(cache, used, image, instance.source);
        if (tile != nullptr)
            draw_tile(image, *tile, pixels, layout, instance.destination, area);
        else
            draw_sprite(layout, pixels, image, instance.source, instance.destination, area);
    }
    return (FT_ERR_SUCCESS);
}
