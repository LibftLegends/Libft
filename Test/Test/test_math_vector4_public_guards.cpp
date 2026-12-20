#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_vector4_mlag_063_get_x_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_064_get_x_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_065_get_y_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_066_get_y_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_067_get_z_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_068_get_z_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_069_get_w_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_w();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_070_get_w_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_w();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_071_length_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_072_length_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_073_normalize_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_074_normalize_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_075_enable_thread_safety_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_076_enable_thread_safety_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_077_disable_thread_safety_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_078_disable_thread_safety_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_079_is_thread_safe_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_080_is_thread_safe_receiver_destroyed)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_081_get_error_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_082_get_error_str_receiver_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_083_add_receiver_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_084_add_receiver_destroyed)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_085_add_operand_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_086_add_operand_destroyed)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_087_subtract_receiver_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_088_subtract_receiver_destroyed)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_089_subtract_operand_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_090_subtract_operand_destroyed)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_091_dot_receiver_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_092_dot_operand_uninitialised)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_093_dot_operand_destroyed)
{
    vector4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_mlag_153_initialize_receiver_live)
{
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}
