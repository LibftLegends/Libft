#include "dumb_render_internal.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Concurrency/PThread/pthread_internal.hpp"
#include <new>
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

static int32_t create_recursive_mutex(pt_recursive_mutex **mutex_pointer)
{
    pt_recursive_mutex *created_mutex;
    int32_t initialize_error;

    if (mutex_pointer == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    created_mutex = new (std::nothrow) pt_recursive_mutex();
    if (created_mutex == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    initialize_error = created_mutex->initialize();
    if (initialize_error != FT_ERR_SUCCESS)
    {
        delete created_mutex;
        return (initialize_error);
    }
    *mutex_pointer = created_mutex;
    return (FT_ERR_SUCCESS);
}

static uint32_t destroy_recursive_mutex(pt_recursive_mutex **mutex_pointer)
{
    uint32_t destroy_error;

    if (mutex_pointer == ft_nullptr || *mutex_pointer == ft_nullptr)
        return (FT_ERR_SUCCESS);
    destroy_error = (*mutex_pointer)->destroy();
    delete *mutex_pointer;
    *mutex_pointer = ft_nullptr;
    return (destroy_error);
}

static int32_t lock_ordered_mutexes(pt_recursive_mutex *mutex_left,
    pt_recursive_mutex *mutex_right, pt_recursive_mutex **first_mutex,
    pt_recursive_mutex **second_mutex)
{
    int32_t lock_error;

    if (reinterpret_cast<uintptr_t>(mutex_left)
        <= reinterpret_cast<uintptr_t>(mutex_right))
    {
        *first_mutex = mutex_left;
        *second_mutex = mutex_right;
    }
    else
    {
        *first_mutex = mutex_right;
        *second_mutex = mutex_left;
    }
    lock_error = pt_recursive_mutex_lock_if_not_null(*first_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (*second_mutex == *first_mutex)
        return (FT_ERR_SUCCESS);
    lock_error = pt_recursive_mutex_lock_if_not_null(*second_mutex);
    if (lock_error != FT_ERR_SUCCESS)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(*first_mutex);
        return (lock_error);
    }
    return (FT_ERR_SUCCESS);
}

static void unlock_ordered_mutexes(pt_recursive_mutex *first_mutex,
    pt_recursive_mutex *second_mutex)
{
    if (second_mutex != first_mutex)
        (void)pt_recursive_mutex_unlock_if_not_null(second_mutex);
    (void)pt_recursive_mutex_unlock_if_not_null(first_mutex);
    return ;
}

static int32_t create_depth_buffer(ft_render_depth_buffer *depth_buffer,
    int32_t width, int32_t height)
{
    ft_size_t pixel_count;

    if (depth_buffer == ft_nullptr || width <= 0 || height <= 0)
    {
        return (FT_ERR_INVALID_ARGUMENT);
    }
    depth_buffer->width = 0;
    depth_buffer->height = 0;
    depth_buffer->values = ft_nullptr;
    pixel_count = static_cast<ft_size_t>(width) * static_cast<ft_size_t>(height);
    depth_buffer->values = new (std::nothrow) uint8_t[pixel_count];
    if (depth_buffer->values == ft_nullptr)
    {
        return (FT_ERR_NO_MEMORY);
    }
    ft_memset(depth_buffer->values, 0, pixel_count);
    depth_buffer->width = width;
    depth_buffer->height = height;
    return (FT_ERR_SUCCESS);
}

static void destroy_depth_buffer(ft_render_depth_buffer *depth_buffer)
{
    if (depth_buffer == ft_nullptr)
    {
        return ;
    }
    if (depth_buffer->values != ft_nullptr)
    {
        delete[] depth_buffer->values;
        depth_buffer->values = ft_nullptr;
    }
    depth_buffer->width = 0;
    depth_buffer->height = 0;
    return ;
}

ft_render_screen_size ft_render_get_primary_screen_size(void)
{
    ft_render_platform_result  platform_result;
    ft_render_screen_size      size;

    size.width = 0;
    size.height = 0;

    platform_result = ft_render_platform_get_primary_screen_size(&size);
    if (platform_result.error_code != FT_ERR_SUCCESS)
        return (size);
    
    return (size);
}

ft_render_window::ft_render_window(void)
    : _mutex(ft_nullptr),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED),
      _framebuffer(), _depth_buffer(), _is_initialised(FT_FALSE),
      _should_close(FT_FALSE), _platform_state(ft_nullptr)
{
    this->reset_render_window_runtime();
    return ;
}

ft_render_window::~ft_render_window(void)
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        (void)this->destroy();
    this->reset_render_window_runtime();
    this->_initialised_state = FT_CLASS_STATE_UNINITIALISED;
    return ;
}

int32_t ft_render_window::initialize(void)
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(this->_initialised_state, "ft_render_window::initialize",
            "called while object is already initialised");
        return (FT_ERR_INVALID_STATE);
    }
    this->_framebuffer.width = 0;
    this->_framebuffer.height = 0;
    this->_framebuffer.pixels = ft_nullptr;
    this->_depth_buffer.width = 0;
    this->_depth_buffer.height = 0;
    this->_depth_buffer.values = ft_nullptr;
    this->_is_initialised = FT_FALSE;
    this->_should_close = FT_FALSE;
    this->_platform_state = ft_nullptr;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::initialize(const ft_render_window &other)
{
    uint32_t destroy_error;
    int32_t lock_error;
    pt_recursive_mutex *first_mutex;
    pt_recursive_mutex *second_mutex;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state,
            "ft_render_window::initialize(const ft_render_window &) source",
            "called with uninitialised source object");
        return (FT_ERR_INVALID_STATE);
    }
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        {
            destroy_error = this->destroy();
            if (destroy_error != FT_ERR_SUCCESS)
                return (destroy_error);
        }
        this->_framebuffer.width = 0;
        this->_framebuffer.height = 0;
        this->_framebuffer.pixels = ft_nullptr;
        destroy_depth_buffer(&this->_depth_buffer);
        this->_is_initialised = FT_FALSE;
        this->_should_close = FT_FALSE;
        this->_platform_state = ft_nullptr;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    if (other._initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state,
            "ft_render_window::initialize(const ft_render_window &) source",
            "called with source object that is not initialised");
        return (FT_ERR_INVALID_STATE);
    }
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_error = this->destroy();
        if (destroy_error != FT_ERR_SUCCESS)
            return (destroy_error);
    }
    if (this->initialize() != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_INVALID_STATE);
    }
    lock_error = lock_ordered_mutexes(this->_mutex, other._mutex,
        &first_mutex, &second_mutex);
    if (lock_error != FT_ERR_SUCCESS)
    {
        (void)this->destroy();
        return (lock_error);
    }
    if (other._is_initialised == FT_TRUE)
    {
        unlock_ordered_mutexes(first_mutex, second_mutex);
        (void)this->destroy();
        return (FT_ERR_INVALID_OPERATION);
    }
    this->_should_close = other._should_close;
    unlock_ordered_mutexes(first_mutex, second_mutex);
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::initialize(ft_render_window &&other)
{
    uint32_t initialization_error;
    uint32_t move_error;
    uint32_t destroy_error;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state,
            "ft_render_window::initialize(ft_render_window &&) source",
            "called with uninitialised source object");
        return (FT_ERR_INVALID_STATE);
    }
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (other._shade_active == FT_TRUE)
        return (FT_ERR_INVALID_OPERATION);
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        {
            destroy_error = this->destroy();
            if (destroy_error != FT_ERR_SUCCESS)
                return (destroy_error);
        }
        this->_framebuffer.width = 0;
        this->_framebuffer.height = 0;
        this->_framebuffer.pixels = ft_nullptr;
        destroy_depth_buffer(&this->_depth_buffer);
        this->_is_initialised = FT_FALSE;
        this->_should_close = FT_FALSE;
        this->_platform_state = ft_nullptr;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    if (other._initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state,
            "ft_render_window::initialize(ft_render_window &&) source",
            "called with source object that is not initialised");
        return (FT_ERR_INVALID_STATE);
    }
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_error = this->destroy();
        if (destroy_error != FT_ERR_SUCCESS)
            return (destroy_error);
    }
    initialization_error = this->initialize();
    if (initialization_error != FT_ERR_SUCCESS)
        return (initialization_error);
    move_error = this->move(other);
    if (move_error != FT_ERR_SUCCESS)
    {
        (void)this->destroy();
        return (move_error);
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::destroy(void)
{
    uint32_t disable_error;

    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    if (this->_shade_active == FT_TRUE)
        return (FT_ERR_INVALID_OPERATION);
    disable_error = this->disable_thread_safety();
    if (this->_is_initialised == FT_TRUE)
        this->shutdown();
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (disable_error);
}

int32_t ft_render_window::move(ft_render_window &other)
{
    int32_t lock_error;
    int32_t destroy_error;
    pt_recursive_mutex *first_mutex;
    pt_recursive_mutex *second_mutex;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "ft_render_window::move source",
            "called with uninitialised source object");
        return (FT_ERR_INVALID_STATE);
    }
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_shade_active == FT_TRUE || other._shade_active == FT_TRUE)
        return (FT_ERR_INVALID_OPERATION);
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
            return (this->destroy());
        this->_framebuffer.width = 0;
        this->_framebuffer.height = 0;
        this->_framebuffer.pixels = ft_nullptr;
        destroy_depth_buffer(&this->_depth_buffer);
        this->_is_initialised = FT_FALSE;
        this->_should_close = FT_FALSE;
        this->_platform_state = ft_nullptr;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    if (other._initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        errno_abort_lifecycle(other._initialised_state, "ft_render_window::move source",
            "called with source object that is not initialised");
        return (FT_ERR_INVALID_STATE);
    }
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        destroy_error = this->destroy();
        if (destroy_error != FT_ERR_SUCCESS)
            return (destroy_error);
    }
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
    {
        if (this->initialize() != FT_ERR_SUCCESS)
            return (FT_ERR_INVALID_STATE);
    }
    lock_error = lock_ordered_mutexes(this->_mutex, other._mutex,
        &first_mutex, &second_mutex);
    if (lock_error != FT_ERR_SUCCESS)
    {
        (void)this->destroy();
        return (lock_error);
    }
    this->_framebuffer = other._framebuffer;
    this->_depth_buffer = other._depth_buffer;
    this->_is_initialised = other._is_initialised;
    this->_should_close = other._should_close;
    this->_platform_state = other._platform_state;
    other._framebuffer.width = 0;
    other._framebuffer.height = 0;
    other._framebuffer.pixels = ft_nullptr;
    other._depth_buffer.width = 0;
    other._depth_buffer.height = 0;
    other._depth_buffer.values = ft_nullptr;
    other._is_initialised = FT_FALSE;
    other._should_close = FT_FALSE;
    other._platform_state = ft_nullptr;
    unlock_ordered_mutexes(first_mutex, second_mutex);
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::initialize(const ft_render_window_desc &desc)
{
    int32_t                   lock_status;
    ft_render_platform_result platform_result;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::initialize(desc)");
    lock_status = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_status != FT_ERR_SUCCESS)
        return (lock_status);
    if (this->_is_initialised == FT_TRUE)
    {
        errno_abort_lifecycle(this->_initialised_state, "ft_render_window::initialize(desc)",
            "called while render window is already initialised");
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_STATE);
    }
    if (this->_shade_active == FT_TRUE)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_OPERATION);
    }
    if (desc.width <= 0 || desc.height <= 0 || desc.title == ft_nullptr)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    platform_result = ft_render_platform_create_window(
        &this->_platform_state,
        &this->_framebuffer,
        desc
    );
    if (platform_result.error_code != FT_ERR_SUCCESS)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        (void)destroy_recursive_mutex(&this->_mutex);
        this->reset_render_window_runtime();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (platform_result.error_code);
    }
    if (create_depth_buffer(&this->_depth_buffer, this->_framebuffer.width,
            this->_framebuffer.height) != FT_ERR_SUCCESS)
    {
        (void)ft_render_platform_destroy_window(
            &this->_platform_state,
            &this->_framebuffer
        );
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        (void)destroy_recursive_mutex(&this->_mutex);
        this->reset_render_window_runtime();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_NO_MEMORY);
    }
    this->_is_initialised = FT_TRUE;
    this->_should_close = FT_FALSE;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (FT_ERR_SUCCESS);
}

void ft_render_window::shutdown(void)
{
    int32_t                    lock_error;
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::shutdown");
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return ;
    if (this->_is_initialised != FT_FALSE)
    {
        (void)ft_render_platform_destroy_window(
            &this->_platform_state,
            &this->_framebuffer
        );

        this->_platform_state = ft_nullptr;
        this->_framebuffer.width = 0;
        this->_framebuffer.height = 0;
        this->_framebuffer.pixels = ft_nullptr;
        destroy_depth_buffer(&this->_depth_buffer);

        this->_is_initialised = FT_FALSE;
        this->_should_close = FT_TRUE;
    }
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return ;
}

int32_t ft_render_window::poll_events(void)
{
    ft_render_click ignored = {};

    return (this->poll_events(ignored));
}

int32_t ft_render_window::poll_events(ft_render_click &click)
{
    ft_render_click pending = {};
    ft_render_platform_result  platform_result;
    int32_t                    lock_error;
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::poll_events");
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (this->_is_initialised == FT_FALSE)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_NOT_INITIALISED);
    }
    if (this->_shade_active)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_STATE);
    }
    platform_result = ft_render_platform_poll_events(this->_platform_state,
        &this->_should_close, &this->_framebuffer, &this->_depth_buffer, pending);
    if (platform_result.error_code == FT_ERR_SUCCESS)
        click = pending;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (platform_result.error_code);
}

int32_t ft_render_window::present(void)
{
    return (this->present_internal(nullptr));
}

int32_t ft_render_window::present_pixels(const ft_render_pixel_view &source)
{
    return (this->present_internal(&source));
}

int32_t ft_render_window::present_internal(const ft_render_pixel_view *source)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::present");
    int32_t status = pt_recursive_mutex_lock_if_not_null(this->_mutex);

    if (status != FT_ERR_SUCCESS)
        return (status);
    const uint32_t *pixels = this->_framebuffer.pixels;

    if (!this->_is_initialised)
        status = FT_ERR_NOT_INITIALISED;
    else if (source != nullptr)
    {
        pixels = source->pixels;
        if (pixels == nullptr || source->width <= 0 || source->height <= 0)
            status = FT_ERR_INVALID_ARGUMENT;
        else if (source->width != this->_framebuffer.width
            || source->height != this->_framebuffer.height
            || source->count < static_cast<ft_size_t>(source->width)
                * static_cast<ft_size_t>(source->height))
            status = FT_ERR_OUT_OF_RANGE;
    }
    if (status == FT_ERR_SUCCESS)
        status = ft_render_platform_present(this->_platform_state, &this->_framebuffer,
            &this->_depth_buffer, pixels).error_code;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (status);
}

ft_render_framebuffer &ft_render_window::framebuffer(void)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::framebuffer");
    return (this->_framebuffer);
}

ft_render_depth_buffer &ft_render_window::depth_buffer(void)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::depth_buffer");
    return (this->_depth_buffer);
}

int32_t ft_render_window::clear(uint32_t color)
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::clear");
    const int32_t lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (this->_is_initialised == FT_FALSE)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_NOT_INITIALISED);
    }
    const int32_t width = this->_framebuffer.width;
    const int32_t height = this->_framebuffer.height;
    if (width <= 0 || height <= 0)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_SUCCESS);
    }
    uint32_t *pixels = this->_framebuffer.pixels;
    if (pixels == ft_nullptr)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_STATE);
    }
    const ft_size_t pixel_count = static_cast<ft_size_t>(width) * static_cast<ft_size_t>(height);
    if (pixel_count > SIZE_MAX / sizeof(*pixels))
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_OUT_OF_RANGE);
    }

    const uint32_t color_byte = color & 0xFFU;
    if (color == color_byte * 0x01010101U)
        (void)ft_memset(pixels, static_cast<int32_t>(color_byte), pixel_count * sizeof(*pixels));
    else
    {
        ft_size_t index = 0;
        while (pixel_count - index >= 4U)
        {
            pixels[index] = color;
            pixels[index + 1U] = color;
            pixels[index + 2U] = color;
            pixels[index + 3U] = color;
            index += 4U;
        }
        while (index < pixel_count)
        {
            pixels[index] = color;
            ++index;
        }
    }
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::put_pixel(int32_t coordinate_x, int32_t coordinate_y,
    uint32_t color)
{
    int32_t lock_error;
    int32_t width;
    int32_t height;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::put_pixel");
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (this->_is_initialised == FT_FALSE)
    {
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_NOT_INITIALISED);
    }
    width = this->_framebuffer.width;
    height = this->_framebuffer.height;
    if (coordinate_x < 0 || coordinate_y < 0
        || coordinate_x >= width || coordinate_y >= height)
    {
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_ARGUMENT);
    }
    if (this->_framebuffer.pixels == ft_nullptr)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_STATE);
    }
    const ft_size_t index = static_cast<ft_size_t>(coordinate_y) * static_cast<ft_size_t>(width)
        + static_cast<ft_size_t>(coordinate_x);
    this->_framebuffer.pixels[index] = color;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::shade(ft_render_fragment_shader shader,
    void *user_data)
{
    ft_render_shader_input       input;
    ft_render_shader_output      output;
    int32_t                      index_width;
    int32_t                      index_height;
    int32_t                      shader_error;
    int32_t                      lock_error;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::shade");
    if (shader == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (this->_is_initialised == FT_FALSE)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_NOT_INITIALISED);
    }
    if (this->_framebuffer.pixels == ft_nullptr
        || this->_depth_buffer.values == ft_nullptr
        || this->_framebuffer.width != this->_depth_buffer.width
        || this->_framebuffer.height != this->_depth_buffer.height)
    {
        (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_INVALID_STATE);
    }
    const int32_t width = this->_framebuffer.width;
    const int32_t height = this->_framebuffer.height;
    input.width = width;
    input.height = height;
    input.user_data = user_data;
    uint32_t *const pixels = this->_framebuffer.pixels;
    uint8_t *const depth_values = this->_depth_buffer.values;
    const ft_bool was_shading = this->_shade_active;
    this->_shade_active = FT_TRUE;
    shader_error = FT_ERR_SUCCESS;
    ft_size_t index = 0U;
    index_height = 0;
    while (index_height < height && shader_error == FT_ERR_SUCCESS)
    {
        index_width = 0;
        while (index_width < width)
        {
            input.coordinate_x = index_width;
            input.coordinate_y = index_height;
            input.current_color = pixels[index];
            input.current_depth = depth_values[index];
            output.color = input.current_color;
            output.depth = input.current_depth;
            output.write_depth = FT_FALSE;
            try
            {
                shader_error = shader(&input, &output);
            }
            catch (...)
            {
                this->_shade_active = was_shading;
                (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
                throw;
            }
            if (shader_error != FT_ERR_SUCCESS)
                break ;
            const int32_t dimension_changes = (this->_framebuffer.width ^ width)
                | (this->_framebuffer.height ^ height)
                | (this->_depth_buffer.width ^ width)
                | (this->_depth_buffer.height ^ height);
            if (this->_framebuffer.pixels != pixels
                || this->_depth_buffer.values != depth_values
                || dimension_changes != 0)
            {
                shader_error = FT_ERR_INVALID_STATE;
                break ;
            }
            pixels[index] = output.color;
            if (output.write_depth == FT_TRUE)
                depth_values[index] = output.depth;
            ++index;
            index_width = index_width + 1;
        }
        index_height = index_height + 1;
    }
    this->_shade_active = was_shading;
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (shader_error);
}

int32_t ft_render_window::set_fullscreen(ft_bool enabled)
{
    ft_render_platform_result  platform_result;
    int32_t                    lock_error;
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::set_fullscreen");
    lock_error = pt_recursive_mutex_lock_if_not_null(this->_mutex);
    if (lock_error != FT_ERR_SUCCESS)
        return (lock_error);
    if (this->_is_initialised == FT_FALSE)
    {
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (FT_ERR_NOT_INITIALISED);
    }
    platform_result = ft_render_platform_set_fullscreen(
        this->_platform_state,
        enabled
    );
    if (platform_result.error_code != FT_ERR_SUCCESS)
    {
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
        return (platform_result.error_code);
    }
    (void)pt_recursive_mutex_unlock_if_not_null(this->_mutex);
    return (FT_ERR_SUCCESS);
}

ft_bool ft_render_window::should_close(void) const
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::should_close");
    return (this->_should_close);
}

void ft_render_window::reset_render_window_runtime(void) noexcept
{
    this->_framebuffer.width = 0;
    this->_framebuffer.height = 0;
    this->_framebuffer.pixels = ft_nullptr;
    destroy_depth_buffer(&this->_depth_buffer);
    this->_is_initialised = FT_FALSE;
    this->_should_close = FT_FALSE;
    this->_platform_state = ft_nullptr;
    return ;
}

int32_t ft_render_window::prepare_thread_safety(void) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::prepare_thread_safety");
    if (this->_mutex)
        return (FT_ERR_SUCCESS);
    if (this->_shade_active == FT_TRUE)
        return (FT_ERR_INVALID_OPERATION);
    pt_recursive_mutex *mutex_pointer = ft_nullptr;
    int32_t mutex_error;

    mutex_error = create_recursive_mutex(&mutex_pointer);
    if (mutex_error != FT_ERR_SUCCESS)
        return (mutex_error);
    this->_mutex = mutex_pointer;
    return (FT_ERR_SUCCESS);
}

int32_t ft_render_window::teardown_thread_safety(void) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::teardown_thread_safety");
    if (this->_shade_active == FT_TRUE && this->_mutex != ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    return (destroy_recursive_mutex(&this->_mutex));
}

int32_t ft_render_window::enable_thread_safety() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::enable_thread_safety");
    return (this->prepare_thread_safety());
}

int32_t ft_render_window::disable_thread_safety() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::disable_thread_safety");
    return (this->teardown_thread_safety());
}

ft_bool ft_render_window::is_thread_safe() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_render_window::is_thread_safe");
    return (this->_mutex != ft_nullptr);
}
