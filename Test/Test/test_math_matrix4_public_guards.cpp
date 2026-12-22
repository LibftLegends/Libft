#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"

FT_TEST(test_math_matrix4_mlag_128_invert_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_129_invert_receiver_destroyed)
{
    matrix4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.invert();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_130_enable_thread_safety_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_131_enable_thread_safety_receiver_destroyed)
{
    matrix4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_132_disable_thread_safety_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_133_disable_thread_safety_receiver_destroyed)
{
    matrix4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_134_is_thread_safe_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_135_is_thread_safe_receiver_destroyed)
{
    matrix4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_thread_safe();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_136_get_error_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_137_get_error_str_receiver_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error_str();
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_138_multiply_receiver_uninitialised)
{
    matrix4 owner;
    matrix4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_139_multiply_operand_uninitialised)
{
    matrix4 owner;
    matrix4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_140_multiply_operand_destroyed)
{
    matrix4 owner;
    matrix4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.multiply(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_141_transform_receiver_uninitialised)
{
    matrix4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_142_transform_receiver_destroyed)
{
    matrix4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operand.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_143_transform_operand_uninitialised)
{
    matrix4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_144_transform_operand_destroyed)
{
    matrix4 owner;
    vector4 operand;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(operand));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.transform(operand);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_mlag_165_initialize_receiver_live)
{
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0);
        return ;
    }));
    return (1);
}
