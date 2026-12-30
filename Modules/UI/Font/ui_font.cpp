#include "font.hpp"
#include "../../Core/Basic/utf8.hpp"

static int32_t validate_font(const ft_bitmap_font &font) noexcept
{
    if (font.glyphs == nullptr || font.count == 0U || font.spacing < 0
        || font.line_gap < 0 || font.atlas.size.width <= 0 || font.atlas.size.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (font.count > 0x110000U)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;

    while (index < font.count)
    {
        const ft_bitmap_glyph &glyph = font.glyphs[index];
        const ft_render_rect source = glyph.source;

        if (glyph.code_point > 0x10FFFFU
            || (glyph.code_point >= 0xD800U && glyph.code_point <= 0xDFFFU)
            || (index != 0U && glyph.code_point <= font.glyphs[index - 1U].code_point)
            || source.width <= 0 || source.height <= 0
            || source.height != font.glyphs[0].source.height)
            return (FT_ERR_INVALID_ARGUMENT);
        if (source.x < 0 || source.y < 0 || source.x > font.atlas.size.width - source.width
            || source.y > font.atlas.size.height - source.height)
            return (FT_ERR_OUT_OF_RANGE);
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static const ft_bitmap_glyph *find_glyph(const ft_bitmap_font &font, uint32_t code_point) noexcept
{
    ft_size_t first = 0U;
    ft_size_t end = font.count;

    while (first < end)
    {
        const ft_size_t middle = first + (end - first) / 2U;
        const ft_bitmap_glyph &glyph = font.glyphs[middle];

        if (glyph.code_point == code_point)
            return (&glyph);
        if (glyph.code_point < code_point)
            first = middle + 1U;
        else
            end = middle;
    }
    return (nullptr);
}

static int32_t draw_mask(ft_renderer &renderer, const ft_sprite_view &atlas,
    ft_render_rect source, ft_render_rect target, int32_t scale, uint32_t ink) noexcept
{
    int32_t row = 0;
    while (row < source.height)
    {
        int32_t column = 0;
        while (column < source.width)
        {
            const ft_size_t offset = static_cast<ft_size_t>(source.y + row) * atlas.stride
                + static_cast<ft_size_t>(source.x + column);
            const uint32_t alpha = ((atlas.pixels[offset] >> 24U) * (ink >> 24U) + 127U) / 255U;
            if (alpha)
            {
                const uint32_t pixel = (ink & 0xFFFFFFU) | (alpha << 24U);
                const ft_sprite_view image = {&pixel, 1U, {1, 1}, 1U};
                const int32_t status = render2d_sprite(renderer, image, {0, 0, 1, 1},
                    {target.x + column * scale, target.y + row * scale, scale, scale});
                if (status != FT_ERR_SUCCESS)
                    return (status);
            }
            ++column;
        }
        ++row;
    }
    return (FT_ERR_SUCCESS);
}

// Measure and draw use the same cursor. The first pass checks every glyph
// and extent before the second pass changes any pixels.
static int32_t walk_text(const ft_bitmap_font &font, const char *text, ft_size_t length,
    int32_t scale, ft_render_size &size, ft_renderer *renderer, ft_render_point origin,
    const uint32_t *ink = nullptr) noexcept
{
    const int64_t height = font.glyphs[0].source.height;
    const int64_t limit = INT32_MAX / scale;
    int64_t column = 0;
    int64_t row = 0;
    ft_size_t index = 0U;

    size = {};
    if (length == 0U)
        return (FT_ERR_SUCCESS);
    if (height > limit)
        return (FT_ERR_OUT_OF_RANGE);
    while (index < length)
    {
        uint32_t code_point = 0U;
        int32_t status = ft_utf8_next(text, length, &index, &code_point, nullptr);

        if (status != FT_ERR_SUCCESS)
            return (status);
        if (code_point == '\n')
        {
            column = 0;
            row += height + font.line_gap;
            if (row + height > limit)
                return (FT_ERR_OUT_OF_RANGE);
            continue ;
        }
        const ft_bitmap_glyph *glyph = find_glyph(font, code_point);

        if (glyph == nullptr)
            return (FT_ERR_NOT_FOUND);
        if (column != 0)
            column += font.spacing;
        if (column + glyph->source.width > limit)
            return (FT_ERR_OUT_OF_RANGE);
        if (renderer != nullptr)
        {
            const ft_render_rect destination = {
                static_cast<int32_t>(origin.x + column * scale),
                static_cast<int32_t>(origin.y + row * scale),
                glyph->source.width * scale, glyph->source.height * scale};

            if (ink)
                status = draw_mask(*renderer, font.atlas, glyph->source, destination, scale, *ink);
            else
                status = render2d_sprite(*renderer, font.atlas, glyph->source, destination);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
        column += glyph->source.width;
        if (column * scale > size.width)
            size.width = static_cast<int32_t>(column * scale);
    }
    size.height = static_cast<int32_t>((row + height) * scale);
    return (FT_ERR_SUCCESS);
}

int32_t ui_font_measure(const ft_bitmap_font &font, const char *text,
    ft_size_t length, int32_t scale, ft_render_size &output) noexcept
{
    if ((text == nullptr && length != 0U) || scale <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (length > PTRDIFF_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    int32_t status = validate_font(font);
    ft_render_size size = {};

    if (status != FT_ERR_SUCCESS)
        return (status);
    status = walk_text(font, text, length, scale, size, nullptr, {});
    if (status == FT_ERR_SUCCESS)
        output = size;
    return (status);
}

static int32_t draw_label(ft_renderer &renderer, const ft_bitmap_font &font,
    const char *text, ft_size_t length, int32_t scale, ft_render_point origin,
    const uint32_t *ink) noexcept
{
    // A zero-area draw checks the open frame and pixel storage even for blank lines.
    int32_t status = render2d_sprite(renderer, font.atlas, {0, 0, 1, 1}, {});
    ft_render_size size = {};

    if (status != FT_ERR_SUCCESS)
        return (status);
    status = ui_font_measure(font, text, length, scale, size);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (static_cast<int64_t>(origin.x) + size.width - 1 > INT32_MAX
        || static_cast<int64_t>(origin.y) + size.height - 1 > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    return (walk_text(font, text, length, scale, size, &renderer, origin, ink));
}

int32_t ui_font_draw(ft_renderer &renderer, const ft_bitmap_font &font,
    const char *text, ft_size_t length, int32_t scale, ft_render_point origin) noexcept
{
    return (draw_label(renderer, font, text, length, scale, origin, nullptr));
}

int32_t ui_font_draw_mask(ft_renderer &renderer, const ft_bitmap_font &font,
    const char *text, ft_size_t length, int32_t scale, ft_render_point origin,
    uint32_t ink) noexcept
{
    return (draw_label(renderer, font, text, length, scale, origin, &ink));
}
