#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Input/Touch/touch.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_input_touch_swap)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    contacts[0].id = UINT64_MAX;
    contacts[1].id = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_lift)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 1U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, nullptr, 0U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_overlap)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    regions[1].canvas.x = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_two_actions)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    contacts[1].window = {6, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_shared)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    contacts[0].window = {6, 0};
    contacts[1].window.x = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_bars)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    contacts[0].window.x = 1;
    contacts[1].window.x = 10;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_bottom)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    contacts[0].window.y = 4;
    contacts[1].window.y = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_above_region)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    regions[0].canvas.y = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_negative_origin)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    regions[0].canvas = {-1, -1, 2, 2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_overflow)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    regions[0].canvas = {INT32_MIN, 0, INT32_MAX, 2};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_isolation)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 2U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_suspended)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 4}, {}, {}}));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, nullptr, 0U, nullptr, 0U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_capacity)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    ft_touch_contact many[FT_TOUCH_CONTACTS] = {};
    ft_touch_region zones[FT_INPUT_BINDINGS] = {};
    uint32_t index = 0U;
    while (index < FT_TOUCH_CONTACTS)
    {
        many[index] = {index, contacts[0].window};
        ++index;
    }
    index = 0U;
    while (index < FT_INPUT_BINDINGS)
        zones[index++] = regions[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, many, FT_TOUCH_CONTACTS, zones, FT_INPUT_BINDINGS));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_contacts)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_touch_sample(input, 1U, renderer, nullptr, 1U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_regions)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_touch_sample(input, 1U, renderer, contacts, 2U, nullptr, 1U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_many_contacts)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, input_touch_sample(input, 1U, renderer, contacts, 33U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_many_regions)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 129U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_renderer_fresh)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    ft_renderer other;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, other, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_touch_renderer_destroyed)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    ft_renderer other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize({{4, 4}, {}, {}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, other, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_touch_renderer_moved)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    ft_renderer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_touch_duplicate)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    contacts[1].id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    contacts[1].id = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_zero_width)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    regions[1].canvas.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    regions[1].canvas.width = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_negative_height)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    regions[1].canvas.height = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    regions[1].canvas.height = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_disconnect_and_recover)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_TOUCH, 1U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_move_and_reuse)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(1ULL, owner.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_destroy_and_rebind)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_TOUCH, 1U, 11U}, 63U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_touch_fresh_aborts)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_touch_destroyed_aborts)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_touch_moved_aborts)
{
    ft_input input;
    ft_renderer renderer;
    ft_touch_contact contacts[2] = {{0U, {3, 0}}, {UINT64_MAX, {2, 1}}};
    ft_touch_region regions[2] = {{{0, 0, 2, 2}, 10U}, {{2, 0, 2, 2}, 11U}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_touch_sample(input, 1U, renderer, contacts, 2U, regions, 2U);
        return ;
    }));
    return (1);
}
