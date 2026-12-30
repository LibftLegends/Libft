#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/UI/Accessibility/accessibility.hpp"

FT_TEST(test_ui_accessibility_defaults)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_actions(settings, 15U, actions));
    FT_ASSERT_EQ(15U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_ignored)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_actions(settings, 32U, actions));
    FT_ASSERT_EQ(0U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_aliases)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.back |= 64U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_actions(settings, 72U, actions));
    FT_ASSERT_EQ(FT_UI_BACK, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_maximum)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.next = 1ULL << 63U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_actions(settings, settings.next | 4U, actions));
    FT_ASSERT_EQ(FT_UI_NEXT | FT_UI_ACCEPT, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_swap)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.next = 1U;
    settings.previous = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(FT_UI_NEXT, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_previous_zero)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.previous = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_previous_next)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.previous |= settings.next;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_previous_accept)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.previous |= settings.accept;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_previous_back)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.previous |= settings.back;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_next_zero)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.next = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_next_accept)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.next |= settings.accept;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_next_back)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.next |= settings.back;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_accept_zero)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.accept = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_accept_back)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.accept |= settings.back;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}

FT_TEST(test_ui_accessibility_back_zero)
{
    ft_ui_accessibility settings;
    uint64_t actions = 99U;
    settings.back = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ui_accessible_actions(settings, 1U, actions));
    FT_ASSERT_EQ(99U, actions);
    return (1);
}
