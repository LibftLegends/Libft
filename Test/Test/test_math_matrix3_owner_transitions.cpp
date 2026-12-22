#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_matrix3_math_la_12_destroy_twice)
{
    matrix3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_19_self_copy)
{
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][2]);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_26_self_rvalue)
{
    matrix3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][2]);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_33_source_move_uninitialised)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_math_la_40_self_move_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_math_la_47_replace_live_copy)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, source._m[2][2]);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_54_replace_live_rvalue)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[2][2]);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_61_destroyed_destination_move)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[2][2]);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_68_destroyed_source_move)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_73_destroyed_source_rvalue)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_89_source_rvalue_uninitialised)
{
    matrix3 owner;
    matrix3 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_math_la_96_self_rvalue_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_math_la_103_self_copy_uninitialised)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix3_math_la_110_self_move_destroyed)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_117_self_rvalue_destroyed)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix3_math_la_124_self_copy_destroyed)
{
    matrix3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
