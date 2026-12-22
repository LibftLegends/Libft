#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/matrix.hpp"

FT_TEST(test_template_matrix_tmx_g01u_enable_thread_safety_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g01d_enable_thread_safety_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g02u_is_thread_safe_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g02d_is_thread_safe_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g03u_lock_uninitialised)
{
    ft_matrix<int32_t> owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g03d_lock_destroyed)
{
    ft_matrix<int32_t> owner;
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.lock(&acquired);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g04u_unlock_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g04d_unlock_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g05u_init_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.init(1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g05d_init_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.init(1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g06u_at_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.at(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g06d_at_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.at(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g07u_at_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_matrix<int32_t> &>(owner).at(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g07d_at_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)static_cast<const ft_matrix<int32_t> &>(owner).at(0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g08u_rows_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.rows();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g08d_rows_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.rows();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g09u_cols_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cols();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g09d_cols_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cols();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g10u_add_uninitialised)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g10d_add_destroyed)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g11u_add_uninitialised)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.add(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g11d_add_destroyed)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.add(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g12u_multiply_uninitialised)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g12d_multiply_destroyed)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g13u_multiply_uninitialised)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.multiply(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g13d_multiply_destroyed)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(1, 1));
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)peer.multiply(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g14u_transpose_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transpose();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g14d_transpose_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transpose();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g15u_determinant_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.determinant();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g15d_determinant_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.determinant();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g16u_clear_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g16d_clear_destroyed)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g17u_get_error_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_g18u_get_error_str_uninitialised)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
