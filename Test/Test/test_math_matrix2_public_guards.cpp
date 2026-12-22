#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_matrix2_mlag_094_invert_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_095_invert_receiver_destroyed)
{
    matrix2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_096_enable_thread_safety_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_097_enable_thread_safety_receiver_destroyed)
{
    matrix2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_098_disable_thread_safety_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_099_disable_thread_safety_receiver_destroyed)
{
    matrix2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_100_is_thread_safe_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_101_is_thread_safe_receiver_destroyed)
{
    matrix2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_102_get_error_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_103_get_error_str_receiver_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_104_multiply_receiver_uninitialised)
{
    matrix2 owner;
    matrix2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_105_multiply_receiver_destroyed)
{
    matrix2 owner;
    matrix2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_106_multiply_operand_uninitialised)
{
    matrix2 owner;
    matrix2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_107_multiply_operand_destroyed)
{
    matrix2 owner;
    matrix2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_108_transform_receiver_uninitialised)
{
    matrix2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_109_transform_operand_uninitialised)
{
    matrix2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_110_transform_operand_destroyed)
{
    matrix2 owner;
    vector2 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_mlag_157_initialize_receiver_live)
{
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}
