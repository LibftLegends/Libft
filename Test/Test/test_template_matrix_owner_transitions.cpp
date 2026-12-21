#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/matrix.hpp"

FT_TEST(test_template_matrix_tmx_l01_initialize_twice)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_l02_initialize_live_with_argument)
{
    ft_matrix<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_matrix_tmx_l03_destroy_fresh_then_initialize)
{
    ft_matrix<int32_t> owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

FT_TEST(test_template_matrix_tmx_l13_uninitialised_source)
{
    ft_matrix<int32_t> owner;
    ft_matrix<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}
