#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_matrix3_mlag_111_invert_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_112_enable_thread_safety_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_113_enable_thread_safety_receiver_destroyed)
{
    matrix3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_114_disable_thread_safety_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_115_disable_thread_safety_receiver_destroyed)
{
    matrix3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_116_is_thread_safe_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_117_is_thread_safe_receiver_destroyed)
{
    matrix3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_118_get_error_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_119_get_error_str_receiver_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_120_multiply_receiver_uninitialised)
{
    matrix3 owner;
    matrix3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_121_multiply_receiver_destroyed)
{
    matrix3 owner;
    matrix3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_122_multiply_operand_uninitialised)
{
    matrix3 owner;
    matrix3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_123_multiply_operand_destroyed)
{
    matrix3 owner;
    matrix3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_124_transform_receiver_uninitialised)
{
    matrix3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_125_transform_receiver_destroyed)
{
    matrix3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_126_transform_operand_uninitialised)
{
    matrix3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_127_transform_operand_destroyed)
{
    matrix3 owner;
    vector3 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_mlag_161_initialize_receiver_live)
{
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}
