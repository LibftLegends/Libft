#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_vector2_math_la_01_destroy_fresh)
{
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector2_math_la_15_self_copy)
{
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    return (1);
}

FT_TEST(test_math_vector2_math_la_22_self_rvalue)
{
    vector2 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    return (1);
}

FT_TEST(test_math_vector2_math_la_29_source_move_uninitialised)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_math_la_36_self_move_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_math_la_43_replace_live_copy)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, source.get_y());
    return (1);
}

FT_TEST(test_math_vector2_math_la_50_replace_live_rvalue)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    return (1);
}

FT_TEST(test_math_vector2_math_la_57_destroyed_destination_move)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    return (1);
}

FT_TEST(test_math_vector2_math_la_64_destroyed_source_move)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector2_math_la_71_destroyed_source_rvalue)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector2_math_la_85_source_rvalue_uninitialised)
{
    vector2 owner;
    vector2 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_math_la_92_self_rvalue_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_math_la_99_self_copy_uninitialised)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector2_math_la_106_self_move_destroyed)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector2_math_la_113_self_rvalue_destroyed)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector2_math_la_120_self_copy_destroyed)
{
    vector2 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
