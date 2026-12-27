#include "test_printf_descriptor_probe.hpp"
#include "test_printf_stream_probe.hpp"

static int32_t (*const custom_bounded)(char *, ft_size_t, const char *, ...) = pf_snprintf;
static int32_t (*const custom_fd)(int32_t, const char *, ...) = pf_printf_fd;
static int32_t (*const custom_file)(FILE *, const char *, ...) = ft_fprintf;

enum class custom_mode { normal, reject, deny, remove, raise };

struct custom_probe
{
    custom_mode mode = custom_mode::normal;
    const char *payload = "context";
    uint32_t calls = 0U;
    test_cma_failure_controller *memory = ft_nullptr;
    ft_size_t attempts = 0U;
    ft_bool stable = FT_FALSE;
    int32_t append_status = FT_ERR_SUCCESS;
    ft_bool installed = FT_FALSE;

    static int32_t format(va_list *, ft_string &output, void *context)
    {
        custom_probe &probe = *static_cast<custom_probe *>(context);
        ++probe.calls;
        if (probe.mode == custom_mode::reject)
        {
            (void)output.append("discard");
            return (FT_ERR_IO);
        }
        if (probe.mode == custom_mode::raise)
            throw custom_mode::raise;
        if (probe.mode == custom_mode::remove
            && pf_unregister_custom_specifier('Q') != FT_ERR_SUCCESS)
            return (FT_ERR_INTERNAL);
        if (probe.mode != custom_mode::deny)
            return (output.append(probe.payload));
        test_cma_failure_controller &memory = *probe.memory;
        const ft_size_t before = memory.allocation_attempts;
        const ft_size_t live = memory.allocation_slots;
        if (test_cma_failure_controller_fail_next(memory, TEST_CMA_FAILURE_ALLOCATE)
            != FT_ERR_SUCCESS)
            return (FT_ERR_INTERNAL);
        probe.append_status = output.append(probe.payload);
        probe.attempts = memory.allocation_attempts - before;
        probe.stable = memory.allocation_slots == live;
        return (probe.append_status);
    }

    ft_bool install(custom_mode behavior = custom_mode::normal)
    {
        mode = behavior;
        installed = pf_register_custom_specifier('Q', format, this) == FT_ERR_SUCCESS;
        return (installed);
    }

    void reset()
    {
        if (installed)
            (void)pf_unregister_custom_specifier('Q');
        installed = FT_FALSE;
    }

    ~custom_probe()
    {
        reset();
    }
};

// PFC-01
FT_TEST(test_printf_positional_custom_rejected)
{
    custom_probe probe;
    FT_ASSERT(probe.install());
    char output[32] = {};
    FT_ASSERT_EQ(-1, custom_bounded(output, sizeof(output), "%1$Q", 5));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PFC-02
FT_TEST(test_printf_file_custom_error)
{
    stream_probe stream;
    FT_ASSERT(stream.file != ft_nullptr);
    custom_probe probe;
    FT_ASSERT(probe.install(custom_mode::reject));
    const int32_t status = custom_file(stream.file, "pre%Q");
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(stream.contains("pre"));
    return (1);
}

// PFC-03
FT_TEST(test_printf_file_custom_context)
{
    stream_probe stream;
    FT_ASSERT(stream.file != ft_nullptr);
    custom_probe probe;
    FT_ASSERT(probe.install(custom_mode::normal));
    const int32_t status = custom_file(stream.file, "pre%Q");
    FT_ASSERT_EQ(10, status);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT(stream.contains("precontext"));
    return (1);
}

// PFC-04
FT_TEST(test_printf_custom_denial_bounded)
{
    char text[] = "XXXXXXXXG";
    custom_probe probe;
    printf_allocator fixture;
    int32_t before = -9;
    int32_t after = -8;
    FT_ASSERT(probe.install(custom_mode::deny));
    probe.memory = &fixture.memory;
    FT_ASSERT(fixture.begin());
    const int32_t status = custom_bounded(text, 8U, "pre%n%Q%n", &before, &after);
    const ft_size_t remaining = fixture.memory.allocation_slots;
    const ft_size_t denied = fixture.memory.denied_size;
    const int32_t cleanup = test_cma_failure_controller_end(fixture.memory);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.attempts);
    FT_ASSERT(denied > 0U);
    FT_ASSERT(probe.stable);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, probe.append_status);
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(3, before);
    FT_ASSERT_EQ(-8, after);
    FT_ASSERT_EQ('\0', text[0]);
    FT_ASSERT_EQ('G', text[8]);
    return (1);
}

// PFC-05
FT_TEST(test_printf_custom_denial_descriptor)
{
    descriptor_probe descriptor;
    custom_probe probe;
    printf_allocator fixture;
    int32_t before = -9;
    int32_t after = -8;
    FT_ASSERT(probe.install(custom_mode::deny));
    probe.memory = &fixture.memory;
    FT_ASSERT(fixture.begin());
    const int32_t status = custom_fd(1, "pre%n%Q%n", &before, &after);
    const ft_size_t remaining = fixture.memory.allocation_slots;
    const ft_size_t denied = fixture.memory.denied_size;
    const int32_t cleanup = test_cma_failure_controller_end(fixture.memory);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.attempts);
    FT_ASSERT(denied > 0U);
    FT_ASSERT(probe.stable);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, probe.append_status);
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(3, before);
    FT_ASSERT_EQ(-8, after);
    FT_ASSERT(descriptor.matches("pre", 3U));
    return (1);
}

// PFC-06
FT_TEST(test_printf_custom_denial_stream)
{
    stream_probe stream;
    FT_ASSERT(stream.file != ft_nullptr);
    custom_probe probe;
    printf_allocator fixture;
    int32_t before = -9;
    int32_t after = -8;
    FT_ASSERT(probe.install(custom_mode::deny));
    probe.memory = &fixture.memory;
    FT_ASSERT(fixture.begin());
    const int32_t status = custom_file(stream.file, "pre%n%Q%n", &before, &after);
    const ft_size_t remaining = fixture.memory.allocation_slots;
    const ft_size_t denied = fixture.memory.denied_size;
    const int32_t cleanup = test_cma_failure_controller_end(fixture.memory);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.attempts);
    FT_ASSERT(denied > 0U);
    FT_ASSERT(probe.stable);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, probe.append_status);
    FT_ASSERT_EQ(-1, status);
    FT_ASSERT_EQ(3, before);
    FT_ASSERT_EQ(-8, after);
    FT_ASSERT(stream.contains("pre"));
    return (1);
}

// PFC-07
FT_TEST(test_printf_unregister_absent)
{
    custom_probe probe;
    FT_ASSERT(probe.install());
    FT_ASSERT(!pf_has_custom_specifier('R'));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pf_unregister_custom_specifier('R'));
    FT_ASSERT(!pf_has_custom_specifier('R'));
    char text[12] = {};
    FT_ASSERT_EQ(7, custom_bounded(text, sizeof(text), "%Q"));
    FT_ASSERT_EQ(0, std::memcmp(text, "context", 8U));
    FT_ASSERT_EQ(1U, probe.calls);
    return (1);
}

// PFC-08
FT_TEST(test_printf_custom_self_removal)
{
    custom_probe probe;
    FT_ASSERT(probe.install(custom_mode::remove));
    char text[12] = {};
    FT_ASSERT_EQ(7, custom_bounded(text, sizeof(text), "%Q"));
    FT_ASSERT_EQ(0, std::memcmp(text, "context", 8U));
    FT_ASSERT(!pf_has_custom_specifier('Q'));
    FT_ASSERT_EQ(2, custom_bounded(text, sizeof(text), "%Q"));
    FT_ASSERT_EQ(0, std::memcmp(text, "%Q", 3U));
    FT_ASSERT_EQ(1U, probe.calls);
    return (1);
}

static int32_t try_custom(ft_string &output, ft_bool *handled, int32_t specifier, ...)
{
    va_list args;
    va_start(args, specifier);
    const int32_t result = pf_try_format_custom_specifier(static_cast<char>(specifier),
        &args, output, handled);
    va_end(args);
    return (result);
}

// PFC-09
FT_TEST(test_printf_custom_null_handled)
{
    custom_probe probe;
    FT_ASSERT(probe.install());
    ft_string output;
    const uint8_t initial = output.get_lifecycle_state();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, try_custom(output, ft_nullptr, 'Q'));
    FT_ASSERT_EQ(initial, output.get_lifecycle_state());
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PFC-10
FT_TEST(test_printf_custom_null_arguments)
{
    custom_probe probe;
    FT_ASSERT(probe.install());
    ft_string output;
    const uint8_t initial = output.get_lifecycle_state();
    ft_bool handled = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, pf_try_format_custom_specifier('Q', ft_nullptr, output, &handled));
    FT_ASSERT(!handled);
    FT_ASSERT_EQ(initial, output.get_lifecycle_state());
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PFC-11
FT_TEST(test_printf_custom_missing_handler)
{
    custom_probe probe;
    FT_ASSERT(probe.install());
    ft_string output;
    const uint8_t initial = output.get_lifecycle_state();
    FT_ASSERT(!pf_has_custom_specifier('R'));
    ft_bool handled = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, try_custom(output, &handled, 'R'));
    FT_ASSERT(!handled);
    FT_ASSERT_EQ(initial, output.get_lifecycle_state());
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PFC-12
FT_TEST(test_printf_custom_prefix_failed)
{
    descriptor_probe descriptor;
    descriptor.fail_on = 1U;
    custom_probe probe;
    FT_ASSERT(probe.install());
    FT_ASSERT_EQ(-1, custom_fd(1, "pre%Q"));
    FT_ASSERT_EQ(1U, descriptor.calls);
    FT_ASSERT_EQ(3U, descriptor.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(descriptor.rejected, "pre", 3U));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// Supplemental
FT_TEST(test_printf_throwing_custom_recovery)
{
    custom_probe probe;
    FT_ASSERT(probe.install(custom_mode::raise));
    char text[16] = {};
    int32_t sentinel = -6;
    FT_ASSERT_EQ(-1, custom_bounded(text, sizeof(text), "%d%Q%n", 3, &sentinel));
    FT_ASSERT_EQ(-6, sentinel);
    FT_ASSERT_EQ(1U, probe.calls);
    probe.mode = custom_mode::normal;
    FT_ASSERT_EQ(8, custom_bounded(text, sizeof(text), "%d%Q%n", 5, &sentinel));
    FT_ASSERT_EQ(8, sentinel);
    FT_ASSERT_EQ(0, std::memcmp(text, "5context", 9U));
    FT_ASSERT_EQ(2U, probe.calls);
    return (1);
}
