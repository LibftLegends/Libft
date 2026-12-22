#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

FT_TEST(test_cpp_class_bng_84_assign_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.assign("1");
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_02_assign_base_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign_base("1", 10);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_03_assign_base_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.assign_base("1", 10);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_04_append_digit_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_digit('1');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_05_append_digit_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_digit('1');
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_06_append_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append("1");
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_07_append_unsigned_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_unsigned(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_08_append_unsigned_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.append_unsigned(7);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_09_trim_leading_zeros_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.trim_leading_zeros();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_10_trim_leading_zeros_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.trim_leading_zeros();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_11_reduce_to_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reduce_to(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_12_reduce_to_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reduce_to(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_13_clear_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_14_clear_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_17_empty_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.empty();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_19_is_negative_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_negative();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_21_is_positive_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_positive();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_23_to_string_base_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.to_string_base(10);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_24_to_string_base_owner_destroyed)
{
    ft_big_number owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.to_string_base(10);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_25_enable_thread_safety_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_27_disable_thread_safety_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_29_is_thread_safe_owner_uninitialised)
{
    ft_big_number owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_31_add_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left + right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_32_add_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left + right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_33_add_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left + right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_34_add_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left + right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_35_subtract_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left - right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_36_subtract_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left - right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_37_subtract_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left - right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_38_subtract_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left - right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_39_multiply_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left * right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_40_multiply_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left * right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_41_multiply_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left * right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_42_multiply_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left * right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_43_divide_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left / right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_44_divide_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left / right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_45_divide_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left / right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_46_divide_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left / right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_47_remainder_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left % right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_48_remainder_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left % right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_49_remainder_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left % right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_50_remainder_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left % right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_51_equal_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left == right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_52_equal_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left == right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_53_equal_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left == right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_54_equal_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left == right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_55_unequal_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left != right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_56_unequal_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left != right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_57_unequal_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left != right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_58_unequal_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left != right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_59_less_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left < right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_60_less_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left < right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_61_less_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left < right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_62_less_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left < right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_63_less_equal_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left <= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_64_less_equal_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left <= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_65_less_equal_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left <= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_66_less_equal_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left <= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_67_greater_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left > right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_68_greater_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left > right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_69_greater_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left > right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_70_greater_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left > right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_71_greater_equal_left_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left >= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_72_greater_equal_left_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.initialize());
    right.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, right.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(left));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left >= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_73_greater_equal_right_uninitialised)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left >= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_74_greater_equal_right_destroyed)
{
    ft_big_number left;
    ft_big_number right;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.initialize());
    left.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, left.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(right));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(left >= right);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_75_mod_pow_base_uninitialised)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_76_mod_pow_base_destroyed)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(base));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_77_mod_pow_exponent_uninitialised)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_78_mod_pow_exponent_destroyed)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.initialize());
    modulus.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, modulus.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(exponent));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_79_mod_pow_modulus_uninitialised)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}

FT_TEST(test_cpp_class_bng_80_mod_pow_modulus_destroyed)
{
    ft_big_number base;
    ft_big_number exponent;
    ft_big_number modulus;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.initialize());
    base.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.initialize());
    exponent.assign("3");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, exponent.get_error());
    FT_ASSERT_EQ(1, test_guard_destroy(modulus));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)base.mod_pow(exponent, modulus);
        return ;
    }));
    return (1);
}
