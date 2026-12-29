#include "graphics_renderer_internal.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include <new>
#include <cstring>

static ft_bool same_size(ft_render_size left, ft_render_size right) noexcept
{
    return (left.width == right.width && left.height == right.height);
}

static ft_bool valid_size(ft_render_size size) noexcept
{
    return ((size.width > 0 && size.height > 0)
        || (size.width == 0 && size.height == 0));
}

static int32_t scale_down(int32_t value, int32_t target, int32_t source) noexcept
{
    return (static_cast<int32_t>(static_cast<int64_t>(value) * target / source));
}

// First framebuffer pixel whose inverse mapping reaches this canvas boundary.
static int32_t boundary(int64_t value, int32_t target, int32_t source) noexcept
{
    if (value <= 0)
        return (0);
    if (value >= source)
        return (target);
    if (target == source)
        return (static_cast<int32_t>(value));
    return (static_cast<int32_t>((value * target + source - 1) / source));
}

static ft_render_rect fit(ft_render_size canvas, ft_render_size framebuffer) noexcept
{
    ft_render_rect viewport = {0, 0, framebuffer.width, framebuffer.height};

    if (static_cast<int64_t>(framebuffer.width) * canvas.height
        > static_cast<int64_t>(framebuffer.height) * canvas.width)
    {
        viewport.width = scale_down(framebuffer.height, canvas.width, canvas.height);
        if (viewport.width == 0)
            viewport.width = 1;
        viewport.x = (framebuffer.width - viewport.width) / 2;
    }
    else
    {
        viewport.height = scale_down(framebuffer.width, canvas.height, canvas.width);
        if (viewport.height == 0)
            viewport.height = 1;
        viewport.y = (framebuffer.height - viewport.height) / 2;
    }
    return (viewport);
}

ft_renderer::ft_renderer() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _layout{}, _storage(ft_nullptr),
      _front(ft_nullptr), _back(ft_nullptr), _number(0U), _drawing(FT_FALSE),
      _presenting(FT_FALSE), _present(ft_nullptr), _context(ft_nullptr)
{
    return ;
}

ft_renderer::~ft_renderer() noexcept
{
    (void)this->destroy();
    return ;
}

void ft_renderer::reset() noexcept
{
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    this->_layout = {};
    this->_storage = ft_nullptr;
    this->_front = ft_nullptr;
    this->_back = ft_nullptr;
    this->_number = 0U;
    this->_drawing = FT_FALSE;
    this->_presenting = FT_FALSE;
    this->_present = ft_nullptr;
    this->_context = ft_nullptr;
    return ;
}

int32_t ft_renderer::configure(const ft_render_surface &surface) noexcept
{
    const ft_render_size framebuffer = surface.framebuffer;
    const ft_render_surface previous = this->_layout.surface;

    if (surface.canvas.width <= 0 || surface.canvas.height <= 0
        || !valid_size(surface.window) || !valid_size(framebuffer))
        return (FT_ERR_INVALID_ARGUMENT);
    if (same_size(previous.canvas, surface.canvas) && same_size(previous.window, surface.window)
        && same_size(previous.framebuffer, framebuffer))
        return (FT_ERR_SUCCESS);
    ft_render_rect viewport = {};
    uint32_t *replacement = ft_nullptr;

    if (surface.window.width != 0 && framebuffer.width != 0)
    {
        const uint64_t area = static_cast<uint64_t>(framebuffer.width)
            * static_cast<uint64_t>(framebuffer.height);

        if (area > PTRDIFF_MAX / (2U * sizeof(uint32_t)))
            return (FT_ERR_OUT_OF_RANGE);
        void *storage = cma_malloc(area * 2U * sizeof(uint32_t));

        if (storage == ft_nullptr)
            return (FT_ERR_NO_MEMORY);
        replacement = new (storage) uint32_t[area * 2U];
        viewport = fit(surface.canvas, framebuffer);
    }
    if (this->_storage != ft_nullptr)
        cma_free(this->_storage);
    this->_storage = replacement;
    this->_back = replacement;
    this->_front = ft_nullptr;
    this->_layout = {surface, viewport};
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::initialize(const ft_render_surface &surface,
    ft_render_present present, void *context) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_renderer::initialize",
            "already initialised");
    const int32_t status = this->configure(surface);

    if (status != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (status);
    }
    this->_present = present;
    this->_context = context;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::destroy() noexcept
{
    if (this->_presenting)
        return (FT_ERR_INVALID_STATE);
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    if (this->_storage != ft_nullptr)
        cma_free(this->_storage);
    this->reset();
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::move(ft_renderer &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_renderer::move",
            "uninitialised source");
    if (this->_presenting || other._presenting)
        return (FT_ERR_INVALID_STATE);
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();

    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_layout = other._layout;
    this->_storage = other._storage;
    this->_front = other._front;
    this->_back = other._back;
    this->_number = other._number;
    this->_drawing = other._drawing;
    this->_present = other._present;
    this->_context = other._context;
    other.reset();
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::resize(const ft_render_surface &surface) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::resize");
    if (this->_drawing || this->_presenting)
        return (FT_ERR_INVALID_STATE);
    return (this->configure(surface));
}

ft_render_layout ft_renderer::layout() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::layout");
    return (this->_layout);
}

uint32_t ft_renderer::capabilities() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::capabilities");
    uint32_t features = FT_RENDER_FILL | FT_RENDER_READBACK;

    if (this->_present != ft_nullptr)
        features |= FT_RENDER_PRESENT;
    return (features);
}

int32_t ft_renderer::require(uint32_t features) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::require");
    if ((features & ~this->capabilities()) != 0U)
        return (FT_ERR_UNSUPPORTED_TYPE);
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::window_to_canvas(ft_render_point point, ft_render_point &output) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::window_to_canvas");
    const ft_render_surface &surface = this->_layout.surface;
    const ft_render_rect viewport = this->_layout.viewport;

    if (this->_storage == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (point.x < 0 || point.y < 0 || point.x >= surface.window.width
        || point.y >= surface.window.height)
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t column = scale_down(point.x, surface.framebuffer.width,
        surface.window.width) - viewport.x;
    const int32_t row = scale_down(point.y, surface.framebuffer.height,
        surface.window.height) - viewport.y;

    if (column < 0 || row < 0 || column >= viewport.width || row >= viewport.height)
        return (FT_ERR_OUT_OF_RANGE);
    output = {scale_down(column, surface.canvas.width, viewport.width),
        scale_down(row, surface.canvas.height, viewport.height)};
    return (FT_ERR_SUCCESS);
}

static void paint(uint32_t *pixels, int32_t stride, ft_render_rect area,
    uint32_t color) noexcept
{
    int32_t row = area.y;

    while (row < area.y + area.height)
    {
        uint32_t *line = pixels + static_cast<ft_size_t>(row) * static_cast<ft_size_t>(stride);
        int32_t column = area.x;

        while (column < area.x + area.width)
            line[column++] = color;
        ++row;
    }
    return ;
}

// A magnified canvas repeats whole pixels even at fractional zoom.
// Compose each cell once, then expand the completed viewport in place.
static ft_bool magnified(const ft_render_layout &layout) noexcept
{
    const ft_render_size canvas = layout.surface.canvas;
    const ft_render_rect viewport = layout.viewport;

    return (viewport.width >= canvas.width && viewport.height >= canvas.height
        && (viewport.width > canvas.width || viewport.height > canvas.height));
}

ft_render_layout ft_renderer_access::raster_layout(const ft_renderer &renderer) noexcept
{
    ft_render_layout layout = renderer._layout;

    if (magnified(layout))
    {
        layout.viewport.width = layout.surface.canvas.width;
        layout.viewport.height = layout.surface.canvas.height;
    }
    return (layout);
}

static void expand_row(const uint32_t *source, uint32_t *line,
    int32_t width, int32_t output_width) noexcept
{
    const int32_t scale = output_width / width;
    int32_t column = 0;

    // When source and destination coincide, work backwards to avoid
    // overwriting unread cells. The remainder tracks floor(x * width / output_width).
    if (source == line || output_width % width != 0)
    {
        int32_t remaining = output_width;
        int32_t sample = width - 1;
        int32_t remainder = output_width - width;

        while (remaining > 0)
        {
            line[--remaining] = source[sample];
            remainder -= width;
            if (remainder < 0)
            {
                remainder += output_width;
                --sample;
            }
        }
        return ;
    }
    if (scale == 2)
    {
        while (column < width)
        {
            line[2 * column] = source[column];
            line[2 * column + 1] = source[column];
            ++column;
        }
        return ;
    }
    while (column < width)
    {
        int32_t offset = 0;

        while (offset < scale)
        {
            line[column * scale + offset] = source[column];
            ++offset;
        }
        ++column;
    }
    return ;
}

static void expand_canvas(uint32_t *pixels, const ft_render_layout &layout) noexcept
{
    if (!magnified(layout))
        return ;
    const ft_render_size canvas = layout.surface.canvas;
    const ft_render_rect viewport = layout.viewport;
    const ft_size_t stride = static_cast<ft_size_t>(layout.surface.framebuffer.width);
    const ft_size_t bytes = static_cast<ft_size_t>(viewport.width) * sizeof(uint32_t);
    uint32_t *origin = pixels + static_cast<ft_size_t>(viewport.y) * stride + viewport.x;
    int32_t row = canvas.height;
    int32_t end = viewport.height;

    // Write the last row of each vertical run first, then duplicate it
    // upwards. Every destination is at or below its source.
    while (row > 0)
    {
        --row;
        const int32_t first = boundary(row, viewport.height, canvas.height);
        const uint32_t *source = origin + static_cast<ft_size_t>(row) * stride;
        uint32_t *line = origin + static_cast<ft_size_t>(--end) * stride;

        expand_row(source, line, canvas.width, viewport.width);
        while (end > first)
        {
            --end;
            std::memcpy(origin + static_cast<ft_size_t>(end) * stride, line, bytes);
        }
    }
    return ;
}

int32_t ft_renderer::begin(uint32_t background, uint32_t border) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::begin");
    if (this->_drawing || this->_presenting || this->_back == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (this->_number == UINT64_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_render_size size = this->_layout.surface.framebuffer;
    const ft_render_rect viewport = this->_layout.viewport;

    if (viewport.width != size.width)
    {
        const int32_t right = viewport.x + viewport.width;

        paint(this->_back, size.width, {0, 0, viewport.x, size.height}, border);
        paint(this->_back, size.width, {right, 0, size.width - right, size.height}, border);
    }
    else if (viewport.height != size.height)
    {
        const int32_t bottom = viewport.y + viewport.height;

        paint(this->_back, size.width, {0, 0, size.width, viewport.y}, border);
        paint(this->_back, size.width, {0, bottom, size.width, size.height - bottom}, border);
    }
    paint(this->_back, size.width, ft_renderer_access::raster_layout(*this).viewport, background);
    this->_drawing = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

ft_render_rect ft_renderer_access::clip(const ft_render_layout &layout,
    ft_render_rect rectangle) noexcept
{
    const ft_render_rect viewport = layout.viewport;
    const ft_render_size canvas = layout.surface.canvas;
    const int32_t left = boundary(rectangle.x, viewport.width, canvas.width);
    const int32_t top = boundary(rectangle.y, viewport.height, canvas.height);
    const int32_t right = boundary(static_cast<int64_t>(rectangle.x) + rectangle.width,
        viewport.width, canvas.width);
    const int32_t bottom = boundary(static_cast<int64_t>(rectangle.y) + rectangle.height,
        viewport.height, canvas.height);

    return (ft_render_rect{viewport.x + left, viewport.y + top, right - left, bottom - top});
}

int32_t ft_renderer_access::target(ft_renderer &renderer, ft_render_rect rectangle,
    ft_render_rect &area, uint32_t *&pixels, const char *method) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(renderer._initialised_state, method);
    if (!renderer._drawing || renderer._presenting)
        return (FT_ERR_INVALID_STATE);
    if (rectangle.width < 0 || rectangle.height < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    area = ft_renderer_access::clip(ft_renderer_access::raster_layout(renderer), rectangle);
    pixels = renderer._back;
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::fill(ft_render_rect rectangle, uint32_t color) noexcept
{
    ft_render_rect area = {};
    uint32_t *pixels = ft_nullptr;
    const int32_t status = ft_renderer_access::target(*this, rectangle, area,
        pixels, "ft_renderer::fill");

    if (status != FT_ERR_SUCCESS)
        return (status);
    paint(pixels, this->_layout.surface.framebuffer.width, area, color);
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::finish() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::finish");
    if (!this->_drawing || this->_presenting)
        return (FT_ERR_INVALID_STATE);
    this->_drawing = FT_FALSE;
    const ft_render_size size = this->_layout.surface.framebuffer;
    expand_canvas(this->_back, this->_layout);
    const ft_render_frame frame = {this->_layout, this->_back, this->_number + 1U};

    if (this->_present != ft_nullptr)
    {
        this->_presenting = FT_TRUE;
        const int32_t status = this->_present(this->_context, frame);
        this->_presenting = FT_FALSE;
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    this->_front = this->_back;
    this->_back = this->_storage;
    if (this->_front == this->_storage)
        this->_back += static_cast<ft_size_t>(size.width) * static_cast<ft_size_t>(size.height);
    ++this->_number;
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::cancel() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::cancel");
    if (!this->_drawing || this->_presenting)
        return (FT_ERR_INVALID_STATE);
    this->_drawing = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

int32_t ft_renderer::capture(ft_render_frame &output) const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_renderer::capture");
    if (this->_front == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    output = {this->_layout, this->_front, this->_number};
    return (FT_ERR_SUCCESS);
}
