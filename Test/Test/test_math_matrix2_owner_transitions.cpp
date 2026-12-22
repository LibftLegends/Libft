#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_matrix2_math_la_04_destroy_fresh)
{
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_11_destroy_twice)
{
    matrix2 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_18_self_copy)
{
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][1]);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_25_self_rvalue)
{
    matrix2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][1]);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_32_source_move_uninitialised)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_math_la_39_self_move_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_math_la_46_replace_live_copy)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, source._m[1][1]);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_53_replace_live_rvalue)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_60_destroyed_destination_move)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_67_destroyed_source_move)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_76_destroyed_source_copy)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_88_source_rvalue_uninitialised)
{
    matrix2 owner;
    matrix2 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_math_la_95_self_rvalue_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_math_la_102_self_copy_uninitialised)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix2_math_la_109_self_move_destroyed)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_116_self_rvalue_destroyed)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix2_math_la_123_self_copy_destroyed)
{
    matrix2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
