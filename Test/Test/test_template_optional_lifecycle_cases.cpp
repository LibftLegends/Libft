#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/optional.hpp"

FT_TEST(test_template_optional_opt_g05u_dereference)
{
    ft_optional<int32_t> owner;

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g05d_dereference)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g06u_dereference)
{
    ft_optional<int32_t> owner;

    FT_ASSERT((*static_cast<const ft_optional<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g06d_dereference)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*static_cast<const ft_optional<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g07u_arrow)
{
    ft_optional<int32_t> owner;
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g07d_arrow)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g08u_arrow)
{
    ft_optional<int32_t> owner;
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_optional<int32_t> &>(owner).operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g08d_arrow)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_optional<int32_t> &>(owner).operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g09u_conversion)
{
    ft_optional<int32_t> owner;
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g09d_conversion)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_optional<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_optional_opt_g10u_enable_thread_safety)
{
    ft_optional<int32_t> owner;

    FT_ASSERT(owner.enable_thread_safety() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g10d_enable_thread_safety)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner.enable_thread_safety() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g11u_disable_thread_safety)
{
    ft_optional<int32_t> owner;

    FT_ASSERT(owner.disable_thread_safety() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_optional_opt_g11d_disable_thread_safety)
{
    ft_optional<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner.disable_thread_safety() == FT_ERR_SUCCESS);
    return (1);
}
