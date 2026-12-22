#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_vector3_math_la_02_destroy_fresh)
{
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_09_destroy_twice)
{
    vector3 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_16_self_copy)
{
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    return (1);
}

FT_TEST(test_math_vector3_math_la_23_self_rvalue)
{
    vector3 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    return (1);
}

FT_TEST(test_math_vector3_math_la_30_source_move_uninitialised)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_math_la_37_self_move_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_math_la_44_replace_live_copy)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, source.get_z());
    return (1);
}

FT_TEST(test_math_vector3_math_la_58_destroyed_destination_move)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_z());
    return (1);
}

FT_TEST(test_math_vector3_math_la_65_destroyed_source_move)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_75_destroyed_source_copy)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_86_source_rvalue_uninitialised)
{
    vector3 owner;
    vector3 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_math_la_93_self_rvalue_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_math_la_100_self_copy_uninitialised)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector3_math_la_107_self_move_destroyed)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_114_self_rvalue_destroyed)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector3_math_la_121_self_copy_destroyed)
{
    vector3 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
