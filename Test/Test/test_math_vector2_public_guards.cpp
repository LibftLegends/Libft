#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_vector2_mlag_001_get_x_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_x();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_002_get_y_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_003_get_y_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_y();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_004_length_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_005_length_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.length();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_006_normalize_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_007_normalize_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.normalize();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_008_enable_thread_safety_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_009_enable_thread_safety_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_010_disable_thread_safety_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_011_disable_thread_safety_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_012_is_thread_safe_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_013_is_thread_safe_receiver_destroyed)
{
    vector2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_014_get_error_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_015_get_error_str_receiver_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_016_add_receiver_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_017_add_receiver_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_018_add_operand_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_019_add_operand_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_020_subtract_receiver_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_021_subtract_receiver_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_022_subtract_operand_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_023_subtract_operand_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.subtract(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_024_dot_receiver_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_025_dot_receiver_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_026_dot_operand_uninitialised)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_027_dot_operand_destroyed)
{
    vector2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dot(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_mlag_145_initialize_receiver_live)
{
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0);
        return ;
    }));
    return (1);
}
