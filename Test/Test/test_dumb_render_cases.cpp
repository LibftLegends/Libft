// Compile the owner against a private in-memory display.
#define ft_render_window test_ft_render_window
#define ft_render_get_primary_screen_size test_ft_render_get_primary_screen_size
#define ft_render_platform_create_window test_ft_render_platform_create_window
#define ft_render_platform_destroy_window test_ft_render_platform_destroy_window
#define ft_render_platform_poll_events test_ft_render_platform_poll_events
#define ft_render_platform_present test_ft_render_platform_present
#define ft_render_platform_set_fullscreen test_ft_render_platform_set_fullscreen
#define ft_render_platform_get_primary_screen_size test_ft_render_platform_get_primary_screen_size
#include "../../Modules/Backends/DUMB/backends_dumb_render.cpp"
#undef ft_render_window
#undef ft_render_get_primary_screen_size
#undef ft_render_platform_create_window
#undef ft_render_platform_destroy_window
#undef ft_render_platform_poll_events
#undef ft_render_platform_present
#undef ft_render_platform_set_fullscreen
#undef ft_render_platform_get_primary_screen_size

#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"

namespace
{
struct render_probe
{
    uint32_t pixels[2][6]{};
    int32_t creates{};
    int32_t destroys[2]{};
    int32_t calls{};
    int32_t status = FT_ERR_SUCCESS;
    ft_render_window_desc descriptor{};
    ft_bool fullscreen{};
    ft_render_click click{};
    const uint32_t *source{};
    void *state{};
    ft_render_framebuffer *frame{};
    const ft_render_depth_buffer *depth{};
};

thread_local render_probe display;

int32_t probe_shader(const ft_render_shader_input *, ft_render_shader_output *)
{
    ++display.calls;
    return (FT_ERR_IO);
}

struct render_tracker
{
    test_cma_failure_controller control{};
    ~render_tracker()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};
}

ft_render_platform_result test_ft_render_platform_create_window(void **state,
    ft_render_framebuffer *frame, const ft_render_window_desc &desc)
{
    ++display.calls;
    display.descriptor = desc;
    const auto slot = display.creates++ % 2;
    if (display.status == FT_ERR_SUCCESS)
    {
        *state = display.pixels[slot];
        *frame = {desc.width, desc.height, display.pixels[slot]};
    }
    return {display.status, 0};
}

ft_render_platform_result test_ft_render_platform_destroy_window(void **state,
    ft_render_framebuffer *frame)
{
    ++display.calls;
    if (*state == display.pixels[0])
        ++display.destroys[0];
    if (*state == display.pixels[1])
        ++display.destroys[1];
    *state = ft_nullptr;
    *frame = {};
    return {FT_ERR_SUCCESS, 0};
}

ft_render_platform_result test_ft_render_platform_poll_events(void *state, ft_bool *close,
    ft_render_framebuffer *frame, ft_render_depth_buffer *depth, ft_render_click &click)
{
    click = display.click;
    ++display.calls;
    display.state = state;
    display.frame = frame;
    display.depth = depth;
    *close = FT_TRUE;
    return {display.status, 0};
}

ft_render_platform_result test_ft_render_platform_present(void *state,
    ft_render_framebuffer *frame, const ft_render_depth_buffer *depth, const uint32_t *source)
{
    display.source = source;
    ++display.calls;
    display.state = state;
    display.frame = frame;
    display.depth = depth;
    return {display.status, 0};
}

ft_render_platform_result test_ft_render_platform_set_fullscreen(void *state, ft_bool enabled)
{
    ++display.calls;
    display.state = state;
    display.fullscreen = enabled;
    return {display.status, 0};
}

ft_render_platform_result test_ft_render_platform_get_primary_screen_size(ft_render_screen_size *size)
{
    ++display.calls;
    if (display.status == FT_ERR_SUCCESS)
        *size = {1920, 1080};
    return {display.status, 0};
}

// DRW-R01
FT_TEST(test_dumb_window_fresh_depth_buffer)
{
    display = {};
    test_ft_render_window owner;
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.depth_buffer();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R02
FT_TEST(test_dumb_window_fresh_shade)
{
    display = {};
    test_ft_render_window owner;
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shade(probe_shader, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R03
FT_TEST(test_dumb_window_destroyed_initialize)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(desc);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R04
FT_TEST(test_dumb_window_destroyed_shutdown)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.shutdown();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R05
FT_TEST(test_dumb_window_destroyed_poll_events)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.poll_events();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R06
FT_TEST(test_dumb_window_destroyed_present)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.present();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R07
FT_TEST(test_dumb_window_destroyed_framebuffer)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.framebuffer();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R08
FT_TEST(test_dumb_window_destroyed_depth_buffer)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.depth_buffer();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R09
FT_TEST(test_dumb_window_destroyed_clear)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.clear(3U);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R10
FT_TEST(test_dumb_window_destroyed_put_pixel)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.put_pixel(0, 0, 3U);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R11
FT_TEST(test_dumb_window_destroyed_shade)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shade(probe_shader, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R12
FT_TEST(test_dumb_window_destroyed_set_fullscreen)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_fullscreen(FT_FALSE);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R13
FT_TEST(test_dumb_window_destroyed_enable_thread_safety)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R14
FT_TEST(test_dumb_window_destroyed_disable_thread_safety)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R15
FT_TEST(test_dumb_window_destroyed_is_thread_safe)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R16
FT_TEST(test_dumb_window_destroyed_should_close)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.should_close();
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R17
FT_TEST(test_dumb_window_copy_fresh_source)
{
    display = {};
    test_ft_render_window owner;
    test_ft_render_window source;
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R18
FT_TEST(test_dumb_window_move_init_fresh_source)
{
    display = {};
    test_ft_render_window owner;
    test_ft_render_window source;
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(static_cast<test_ft_render_window &&>(source));
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-R19
FT_TEST(test_dumb_window_move_fresh_source)
{
    display = {};
    test_ft_render_window owner;
    test_ft_render_window source;
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    return (1);
}

// DRW-O01
FT_TEST(test_dumb_window_invalid_width)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    desc.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(desc));
    FT_ASSERT_EQ(0, display.creates);
    return (1);
}

// DRW-O02
FT_TEST(test_dumb_window_invalid_height)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    desc.height = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(desc));
    FT_ASSERT_EQ(0, display.creates);
    return (1);
}

// DRW-O03
FT_TEST(test_dumb_window_invalid_title)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    desc.title = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(desc));
    FT_ASSERT_EQ(0, display.creates);
    return (1);
}

// DRW-O04
FT_TEST(test_dumb_window_descriptor_depth)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    FT_ASSERT_EQ(1, display.creates);
    FT_ASSERT_EQ(desc.width, display.descriptor.width);
    FT_ASSERT_EQ(desc.height, display.descriptor.height);
    FT_ASSERT(desc.title == display.descriptor.title);
    FT_ASSERT_EQ(desc.flags, display.descriptor.flags);
    FT_ASSERT(owner._is_initialised);
    FT_ASSERT(owner._platform_state == display.pixels[0]);
    FT_ASSERT(owner.framebuffer().pixels == display.pixels[0]);
    FT_ASSERT_EQ(3, owner.depth_buffer().width);
    FT_ASSERT_EQ(2, owner.depth_buffer().height);
    FT_ASSERT(owner.depth_buffer().values);
    int32_t index = 0;
    while (index < 6)
    {
        FT_ASSERT_EQ(0, owner.depth_buffer().values[index]);
        ++index;
    }
    owner.shutdown();
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// DRW-O05
FT_TEST(test_dumb_window_create_error)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    display.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(desc));
    FT_ASSERT_EQ(1, display.creates);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    return (1);
}

// DRW-O06
FT_TEST(test_dumb_window_poll_events_error)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    display.status = FT_ERR_IO;
    owner._shade_active = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.poll_events());
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    owner._shade_active = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.poll_events());
    FT_ASSERT(display.frame == &owner._framebuffer && display.depth == &owner._depth_buffer);
    FT_ASSERT(display.state == display.pixels[0]);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// DRW-O07
FT_TEST(test_dumb_window_present_error)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    display.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.present());
    FT_ASSERT(display.state == display.pixels[0]);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// DRW-O08
FT_TEST(test_dumb_window_set_fullscreen_error)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    display.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.set_fullscreen(FT_TRUE));
    FT_ASSERT(display.state == display.pixels[0]);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    FT_ASSERT(display.fullscreen);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    return (1);
}

// DRW-O09
FT_TEST(test_dumb_window_depth_failure_retry)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    render_tracker tracker;
    test_ft_render_window owner;
    auto &control = tracker.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(control,
        TEST_CMA_FAILURE_ALLOCATE, control.allocation_attempts + 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(desc));
    FT_ASSERT_EQ(6U, control.denied_size);
    FT_ASSERT_EQ(1, display.destroys[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    return (1);
}

// DRW-O10
FT_TEST(test_dumb_window_already_open)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    const auto calls = display.calls;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(desc);
        return ;
    }));
    FT_ASSERT_EQ(calls, display.calls);
    FT_ASSERT_EQ(1, display.creates);
    return (1);
}

// DRW-O11
FT_TEST(test_dumb_window_open_lock)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    render_tracker tracker;
    test_ft_render_window owner;
    auto &control = tracker.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto attempts = control.allocation_attempts;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.initialize(desc);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, display.creates);
    FT_ASSERT_EQ(attempts, control.allocation_attempts);
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    return (1);
}

// DRW-O12
FT_TEST(test_dumb_window_shutdown_reopen)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    owner.shutdown();
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    FT_ASSERT_EQ(1, display.destroys[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    FT_ASSERT_EQ(2, display.creates);
    return (1);
}

// DRW-O13
FT_TEST(test_dumb_window_shutdown_closed)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.shutdown();
    FT_ASSERT_EQ(0, display.calls);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// DRW-O14
FT_TEST(test_dumb_window_close_event)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    FT_ASSERT(!owner.should_close());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.poll_events());
    FT_ASSERT(owner.should_close());
    FT_ASSERT(display.state == display.pixels[0]);
    return (1);
}

// DRW-O15
FT_TEST(test_dumb_window_present_buffers)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    auto *depth = owner.depth_buffer().values;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.present());
    FT_ASSERT(display.frame == &owner.framebuffer());
    FT_ASSERT(display.depth == &owner.depth_buffer());
    FT_ASSERT(display.state == display.pixels[0]);
    FT_ASSERT(depth);
    FT_ASSERT(depth == owner.depth_buffer().values);
    FT_ASSERT(owner.framebuffer().pixels == display.pixels[0]);
    FT_ASSERT(owner._platform_state == display.pixels[0]);
    return (1);
}

// DRW-O16
FT_TEST(test_dumb_window_screen_success)
{
    display = {};
    const auto size = test_ft_render_get_primary_screen_size();
    FT_ASSERT_EQ(1, display.calls);
    FT_ASSERT_EQ(1920, size.width);
    FT_ASSERT_EQ(1080, size.height);
    return (1);
}

// DRW-O17
FT_TEST(test_dumb_window_screen_error)
{
    display = {};
    display.status = FT_ERR_IO;
    const auto size = test_ft_render_get_primary_screen_size();
    FT_ASSERT_EQ(1, display.calls);
    FT_ASSERT_EQ(0, size.width);
    FT_ASSERT_EQ(0, size.height);
    return (1);
}

// DRW-O18
FT_TEST(test_dumb_window_copy_open)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    auto *depth = owner.depth_buffer().values;
    test_ft_render_window dest;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, dest.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, dest._initialised_state);
    FT_ASSERT(!dest._mutex);
    FT_ASSERT(depth);
    FT_ASSERT(depth == owner.depth_buffer().values);
    FT_ASSERT(owner.framebuffer().pixels == display.pixels[0]);
    FT_ASSERT(owner._platform_state == display.pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.present());
    return (1);
}

// DRW-O19
FT_TEST(test_dumb_window_move_open)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    render_tracker tracker;
    test_ft_render_window owner;
    auto &control = tracker.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    auto *depth = owner.depth_buffer().values;
    test_ft_render_window dest;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(desc));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.move(owner));
    FT_ASSERT_EQ(1, display.destroys[1]);
    FT_ASSERT_EQ(0, display.destroys[0]);
    FT_ASSERT(depth);
    FT_ASSERT(depth == dest.depth_buffer().values);
    FT_ASSERT(dest.framebuffer().pixels == display.pixels[0]);
    FT_ASSERT(dest._platform_state == display.pixels[0]);
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, display.destroys[0]);
    FT_ASSERT_EQ(1, display.destroys[1]);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    return (1);
}

// DRW-O20
FT_TEST(test_dumb_window_initialize_source_lock)
{
    display = {};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    test_ft_render_window dest;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = dest.initialize(owner);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, dest._initialised_state);
    FT_ASSERT(!dest._mutex);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner._platform_state);
    FT_ASSERT(!owner._framebuffer.pixels);
    FT_ASSERT(!owner._depth_buffer.values);
    FT_ASSERT(!owner._is_initialised);
    return (1);
}

// DRW-O21
FT_TEST(test_dumb_window_move_source_lock)
{
    display = {};
    ft_render_window_desc desc{3, 2, "probe", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    auto *depth = owner.depth_buffer().values;
    test_ft_render_window dest;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = dest.move(owner);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, dest._initialised_state);
    FT_ASSERT(!dest._mutex);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(depth);
    FT_ASSERT(depth == owner.depth_buffer().values);
    FT_ASSERT(owner.framebuffer().pixels == display.pixels[0]);
    FT_ASSERT(owner._platform_state == display.pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.present());
    return (1);
}

// DRW-O22
FT_TEST(test_dumb_window_mutex_failure_object)
{
    display = {};
    render_tracker tracker;
    test_ft_render_window owner;
    auto &control = tracker.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(control,
        TEST_CMA_FAILURE_ALLOCATE, control.allocation_attempts + 1U));
    const auto result = owner.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(live, control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// DRW-O23
FT_TEST(test_dumb_window_mutex_failure_native)
{
    display = {};
    render_tracker tracker;
    test_ft_render_window owner;
    auto &control = tracker.control;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex);
    FT_ASSERT_EQ(live, control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

FT_TEST(test_dumb_window_click_publishes_only_on_success)
{
    display = {};
    const ft_render_window_desc desc = {3, 2, "click", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    ft_render_click click = {FT_TRUE, 9, 8};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.poll_events(click));
    FT_ASSERT_EQ(9, click.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    display.click = {FT_TRUE, 2, 1};
    display.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.poll_events(click));
    FT_ASSERT_EQ(9, click.x);
    FT_ASSERT_EQ(8, click.y);
    display.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.poll_events(click));
    FT_ASSERT_EQ(FT_TRUE, click.pressed);
    FT_ASSERT_EQ(2, click.x);
    FT_ASSERT_EQ(1, click.y);
    display.click = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.poll_events(click));
    FT_ASSERT_EQ(FT_FALSE, click.pressed);
    FT_ASSERT_EQ(0, click.x);
    FT_ASSERT_EQ(0, click.y);
    return (1);
}

FT_TEST(test_dumb_window_present_pixels_validation_and_retry)
{
    display = {};
    const ft_render_window_desc desc = {3, 2, "pixels", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    test_ft_render_window owner;
    const uint32_t image[6] = {0xFF010203U};
    const ft_render_pixel_view view = {image, 6U, 3, 2};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.present_pixels(view));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(desc));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int32_t calls = display.calls;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.present_pixels({nullptr, 6U, 3, 2}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.present_pixels({image, 6U, 3, 0}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.present_pixels({image, 5U, 3, 2}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.present_pixels({image, 6U, 2, 3}));
    FT_ASSERT_EQ(calls, display.calls);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    display.status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, owner.present_pixels(view));
    FT_ASSERT(display.source == image);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    display.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.present_pixels(view));
    FT_ASSERT(display.source == image);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.present());
    FT_ASSERT(display.source == owner.framebuffer().pixels);
    FT_ASSERT_EQ(0U, owner._mutex->_lock_depth.load());
    return (1);
}
