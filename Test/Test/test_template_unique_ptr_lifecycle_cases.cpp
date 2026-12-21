#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/unique_ptr.hpp"

FT_TEST(test_template_unique_ptr_up_g01u_dereference)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g01d_dereference)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*owner).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g02u_dereference)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT((*static_cast<const ft_uniqueptr<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g02d_dereference)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT((*static_cast<const ft_uniqueptr<int32_t> &>(owner)).get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g03u_arrow)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(owner.operator->() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g03d_arrow)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner.operator->() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g04u_arrow)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner).operator->() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g04d_arrow)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner).operator->() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g05u_subscript)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(owner[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g05d_subscript)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g06u_subscript)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner)[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g06d_subscript)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner)[0].get_error() == FT_ERR_INVALID_STATE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g07u_get)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(owner.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g07d_get)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner.get() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g08u_get)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner).get() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g08d_get)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(static_cast<const ft_uniqueptr<int32_t> &>(owner).get() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g09u_release)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(owner.release() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g09d_release)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(owner.release() == ft_nullptr);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g11u_conversion)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_g11d_conversion)
{
    ft_uniqueptr<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT(static_cast<ft_bool>(owner) == FT_FALSE);
    return (1);
}

FT_TEST(test_template_unique_ptr_up_l01_get_error)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unique_ptr_up_l02_get_error_str)
{
    ft_uniqueptr<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
