#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_vector3_mlag_028_get_x_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_029_get_x_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_030_get_y_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_031_get_y_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_032_get_z_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_033_get_z_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_z();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_034_get_components_receiver_uninitialised)
{
    vector3 owner;
    double first;
    double second;
    double third;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_components(first, second, third);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_035_get_components_receiver_destroyed)
{
    vector3 owner;
    double first;
    double second;
    double third;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_components(first, second, third);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_036_length_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_037_normalize_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_038_normalize_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_039_enable_thread_safety_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_040_enable_thread_safety_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_041_disable_thread_safety_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_042_disable_thread_safety_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_043_is_thread_safe_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_044_is_thread_safe_receiver_destroyed)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_045_get_error_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_046_get_error_str_receiver_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_047_add_receiver_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_048_add_receiver_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_049_add_operand_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_050_add_operand_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_051_subtract_receiver_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_052_subtract_receiver_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_053_subtract_operand_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_054_subtract_operand_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_055_dot_receiver_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_056_dot_receiver_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_057_dot_operand_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_058_dot_operand_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_059_cross_receiver_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cross(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_060_cross_receiver_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cross(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_061_cross_operand_uninitialised)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cross(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_062_cross_operand_destroyed)
{
    vector3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.cross(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_mlag_149_initialize_receiver_live)
{
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}
