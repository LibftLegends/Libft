#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/shared_ptr.hpp"

FT_TEST(test_template_shared_ptr_shr_g01u_dereference)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g01d_dereference)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g02u_dereference)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT((*static_cast<const ft_sharedptr<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g02d_dereference)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*static_cast<const ft_sharedptr<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g03u_arrow)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g03d_arrow)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g04u_arrow)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g04d_arrow)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).operator->() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g05u_subscript)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT(owner[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g05d_subscript)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g06u_subscript)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner)[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g06d_subscript)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner)[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g07u_get)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.get() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g07d_get)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.get() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g08u_get)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).get() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g08d_get)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).get() == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g09u_retained_visit)
{
    ft_sharedptr<int32_t> owner;
    ft_bool visited = FT_FALSE;

    FT_ASSERT(owner.visit_retained([&](auto &) noexcept
    {
        visited = FT_TRUE;
        return ;
    }) == FT_ERR_INVALID_STATE);
    FT_ASSERT_EQ(FT_FALSE, visited);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g09d_retained_visit)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool visited = FT_FALSE;

    FT_ASSERT(owner.visit_retained([&](auto &) noexcept
    {
        visited = FT_TRUE;
        return ;
    }) == FT_ERR_INVALID_STATE);
    FT_ASSERT_EQ(FT_FALSE, visited);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g10u_retained_visit)
{
    ft_sharedptr<int32_t> owner;
    ft_bool visited = FT_FALSE;

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).visit_retained([&](auto &) noexcept
    {
        visited = FT_TRUE;
        return ;
    }) == FT_ERR_INVALID_STATE);
    FT_ASSERT_EQ(FT_FALSE, visited);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g10d_retained_visit)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool visited = FT_FALSE;

    FT_ASSERT(static_cast<const ft_sharedptr<int32_t> &>(owner).visit_retained([&](auto &) noexcept
    {
        visited = FT_TRUE;
        return ;
    }) == FT_ERR_INVALID_STATE);
    FT_ASSERT_EQ(FT_FALSE, visited);
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g11u_count)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.use_count() == 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g11d_count)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.use_count() == 0);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g12u_unique)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.unique() == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g12d_unique)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(owner.unique() == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g13u_conversion)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_g13d_conversion)
{
    ft_sharedptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_sharedptr<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, peer.get_error());
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_l14_initialize)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_l15_initialize)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_l21_move)
{
    ft_sharedptr<int32_t> owner;
    ft_sharedptr<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_shared_ptr_shr_l22_move)
{
    ft_sharedptr<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}
