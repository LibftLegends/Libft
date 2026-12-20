#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_matrix4_math_la_06_destroy_fresh)
{
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_13_destroy_twice)
{
    matrix4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_20_self_copy)
{
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, owner._m[3][3]);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_27_self_rvalue)
{
    matrix4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, owner._m[3][3]);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_34_source_move_uninitialised)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_math_la_41_self_move_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_math_la_48_replace_live_copy)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, owner._m[3][3]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, source._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, source._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, source._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, source._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, source._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, source._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, source._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, source._m[3][3]);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_55_replace_live_rvalue)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, owner._m[3][3]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[3][3]);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_62_destroyed_destination_move)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(3.0, owner._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(4.0, owner._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(5.0, owner._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(6.0, owner._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(7.0, owner._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(8.0, owner._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(9.0, owner._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(10.0, owner._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(11.0, owner._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(12.0, owner._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(13.0, owner._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(14.0, owner._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(15.0, owner._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(16.0, owner._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(17.0, owner._m[3][3]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[0][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[0][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][0]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[1][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[1][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][1]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[2][2]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[2][3]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][0]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][1]);
    FT_ASSERT_DOUBLE_EQ(0.0, source._m[3][2]);
    FT_ASSERT_DOUBLE_EQ(1.0, source._m[3][3]);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_69_destroyed_source_move)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_77_destroyed_source_copy)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_90_source_rvalue_uninitialised)
{
    matrix4 owner;
    matrix4 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_math_la_97_self_rvalue_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_math_la_104_self_copy_uninitialised)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_matrix4_math_la_111_self_move_destroyed)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_118_self_rvalue_destroyed)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_matrix4_math_la_125_self_copy_destroyed)
{
    matrix4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
