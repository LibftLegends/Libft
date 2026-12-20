#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_quaternion_math_la_07_destroy_fresh)
{
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_14_destroy_twice)
{
    quaternion owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_21_self_copy)
{
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_math_la_28_self_rvalue)
{
    quaternion owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_math_la_35_source_move_uninitialised)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_math_la_49_replace_live_copy)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, source.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_math_la_56_replace_live_rvalue)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source.get_w());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_math_la_63_destroyed_destination_move)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_w());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(1.0, source.get_w());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_z());
    return (1);
}

FT_TEST(test_math_quaternion_math_la_70_destroyed_source_move)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_74_destroyed_source_rvalue)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_91_source_rvalue_uninitialised)
{
    quaternion owner;
    quaternion source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_math_la_98_self_rvalue_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_math_la_105_self_copy_uninitialised)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_quaternion_math_la_112_self_move_destroyed)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_119_self_rvalue_destroyed)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_quaternion_math_la_126_self_copy_destroyed)
{
    quaternion owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
