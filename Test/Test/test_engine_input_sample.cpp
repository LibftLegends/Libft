#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

static void sample_fresh(ft_input &input)
{
    (void)input.sample(FT_INPUT_MOUSE, 0U, ft_nullptr, 0U);
    return ;
}

static void sample_destroyed(ft_input &input)
{
    (void)input.initialize();
    (void)input.destroy();
    (void)input.sample(FT_INPUT_MOUSE, 0U, ft_nullptr, 0U);
    return ;
}

FT_TEST(test_engine_input_sample_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        sample_fresh));
    return (1);
}

FT_TEST(test_engine_input_sample_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        sample_destroyed));
    return (1);
}

FT_TEST(test_engine_input_sample_key_handoff_has_no_release)
{
    ft_input input;
    const uint32_t first[] = {7U};
    const uint32_t next[] = {99U, 9U, 9U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 7U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 9U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 9U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_KEYBOARD, 1U, first, 1U));
    FT_ASSERT_EQ(1U, input.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_KEYBOARD, 1U, next, 3U));
    FT_ASSERT_EQ(5U, input.pending().held);
    FT_ASSERT_EQ(5U, input.pending().pressed);
    FT_ASSERT_EQ(0U, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_KEYBOARD, 1U, next, 0U));
    FT_ASSERT_EQ(5U, input.pending().released);
    FT_ASSERT_EQ(0U, input.pending().held);
    return (1);
}

FT_TEST(test_engine_input_sample_rejects_bad_span_and_device_without_mutation)
{
    ft_input input;
    const uint32_t code = 4U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 0U, code}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_MOUSE, 0U, &code, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.sample(FT_INPUT_MOUSE, 0U, ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input.sample(
        static_cast<ft_input_device>(4U), 0U, &code, 1U));
    FT_ASSERT_EQ(1U, input.pending().held);
    FT_ASSERT_EQ(0U, input.pending().released);
    return (1);
}

FT_TEST(test_engine_input_sample_isolates_all_device_families_and_instances)
{
    ft_input input;
    const uint32_t code = UINT32_MAX;
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    while (index < 4U)
    {
        const ft_input_device device = static_cast<ft_input_device>(index);

        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({device, UINT32_MAX, code}, index));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(device, UINT32_MAX, &code, 1U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(device, 0U, ft_nullptr, 0U));
        FT_ASSERT_EQ((1U << (index + 1U)) - 1U, input.pending().held);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.sample(FT_INPUT_TOUCH, UINT32_MAX, ft_nullptr, 0U));
    FT_ASSERT_EQ(7U, input.pending().held);
    FT_ASSERT_EQ(8U, input.pending().released);
    return (1);
}
