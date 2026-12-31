#include "asset_pipeline.hpp"
#include <algorithm>

int32_t asset_slice(const ft_sprite_view &sheet, ft_sheet_grid grid,
    ft_render_rect *frames, ft_size_t capacity, ft_size_t &written) noexcept
{
    const int32_t status = render2d_validate_image(sheet);
    if (status)
        return (status);
    if (!frames || grid.frame.width <= 0 || grid.frame.height <= 0
        || grid.gap.x < 0 || grid.gap.y < 0 || grid.margin.x < 0 || grid.margin.y < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    const int64_t width = sheet.size.width - 2LL * grid.margin.x + grid.gap.x;
    const int64_t height = sheet.size.height - 2LL * grid.margin.y + grid.gap.y;
    const int64_t column_step = static_cast<int64_t>(grid.frame.width) + grid.gap.x;
    const int64_t row_step = static_cast<int64_t>(grid.frame.height) + grid.gap.y;
    if (width < column_step || height < row_step || width % column_step || height % row_step)
        return (FT_ERR_INVALID_ARGUMENT);
    if (capacity > PTRDIFF_MAX / sizeof(*frames)
        || capacity / static_cast<ft_size_t>(width / column_step) < static_cast<ft_size_t>(height / row_step))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    int64_t row = 0;
    while (row < height)
    {
        int64_t column = 0;
        while (column < width)
        {
            frames[index++] = {static_cast<int32_t>(column + grid.margin.x),
                static_cast<int32_t>(row + grid.margin.y), grid.frame.width, grid.frame.height};
            column += column_step;
        }
        row += row_step;
    }
    written = index;
    return (FT_ERR_SUCCESS);
}

static void spaces(const char *text, ft_size_t length, ft_size_t &index) noexcept
{
    while (index < length && (text[index] == ' ' || text[index] == '\t'))
        ++index;
    return ;
}

static int32_t parse_layer(const char *text, ft_size_t length, uint32_t max_id,
    uint32_t *cells, ft_size_t capacity, ft_tile_layer &result) noexcept
{
    ft_size_t index = 0U;
    ft_size_t used = 0U;
    ft_render_size grid = {};
    while (index < length)
    {
        int32_t columns = 0;
        while (true)
        {
            spaces(text, length, index);
            if (index >= length || text[index] < '0' || text[index] > '9')
                return (FT_ERR_INVALID_ARGUMENT);
            uint32_t id = 0U;
            while (index < length && text[index] >= '0' && text[index] <= '9')
            {
                const uint32_t digit = static_cast<uint32_t>(text[index++] - '0');
                if (id > (UINT32_MAX - digit) / 10U)
                    return (FT_ERR_OUT_OF_RANGE);
                id = id * 10U + digit;
            }
            if (id > max_id || used >= capacity || columns == INT32_MAX)
                return (FT_ERR_OUT_OF_RANGE);
            if (cells)
                cells[used] = id;
            ++used;
            ++columns;
            spaces(text, length, index);
            if (index == length || text[index] != ',')
                break ;
            ++index;
        }
        if (grid.width && grid.width != columns)
            return (FT_ERR_INVALID_ARGUMENT);
        if (grid.height == INT32_MAX)
            return (FT_ERR_OUT_OF_RANGE);
        grid.width = columns;
        ++grid.height;
        if (index < length)
        {
            if (text[index] == '\r')
                ++index;
            if (index >= length || text[index++] != '\n')
                return (FT_ERR_INVALID_ARGUMENT);
        }
    }
    result = {cells, used, grid};
    return (FT_ERR_SUCCESS);
}

int32_t asset_import_csv(const char *text, ft_size_t length, uint32_t max_id,
    uint32_t *cells, ft_size_t capacity, ft_tile_layer &layer) noexcept
{
    if (!text || !length || !cells)
        return (FT_ERR_INVALID_ARGUMENT);
    if (length > PTRDIFF_MAX || capacity > PTRDIFF_MAX / sizeof(*cells))
        return (FT_ERR_OUT_OF_RANGE);
    const uintptr_t input_address = reinterpret_cast<uintptr_t>(text);
    const uintptr_t output_address = reinterpret_cast<uintptr_t>(cells);
    if ((input_address <= output_address && output_address - input_address < length) || (output_address < input_address && input_address - output_address < capacity * sizeof(*cells)))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_tile_layer staged = {};
    const int32_t status = parse_layer(text, length, max_id, nullptr, capacity, staged);
    if (status)
        return (status);
    return (parse_layer(text, length, max_id, cells, capacity, layer));
}
