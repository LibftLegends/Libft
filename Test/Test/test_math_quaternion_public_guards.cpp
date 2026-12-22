#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_quaternion_mlag_169_initialize_receiver_live)
{
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_01_get_w_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_w();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_02_get_x_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_03_get_y_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_04_get_z_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_05_get_w_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_w();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_06_get_x_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_07_get_y_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_08_get_z_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_09_add_receiver_uninitialised)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_10_add_operand_uninitialised)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_11_add_receiver_destroyed)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_12_add_operand_destroyed)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_13_multiply_receiver_uninitialised)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_14_multiply_operand_uninitialised)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_15_multiply_receiver_destroyed)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_16_multiply_operand_destroyed)
{
    quaternion owner;
    quaternion operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_17_conjugate_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.conjugate();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_18_conjugate_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.conjugate();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_19_length_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_20_length_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_21_normalize_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_22_enable_thread_safety_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_23_enable_thread_safety_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_24_disable_thread_safety_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_25_disable_thread_safety_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_26_is_thread_safe_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_27_is_thread_safe_receiver_destroyed)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_28_get_error_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_qg_29_get_error_str_receiver_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}
