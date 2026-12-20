#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Math/math.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_math_vector4_math_la_03_destroy_fresh)
{
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_10_destroy_twice)
{
    vector4 owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_17_self_copy)
{
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_w());
    return (1);
}

FT_TEST(test_math_vector4_math_la_24_self_rvalue)
{
    vector4 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_w());
    return (1);
}

FT_TEST(test_math_vector4_math_la_31_source_move_uninitialised)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_math_la_38_self_move_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_math_la_45_replace_live_copy)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, source.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, source.get_w());
    return (1);
}

FT_TEST(test_math_vector4_math_la_52_replace_live_rvalue)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_z());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_w());
    return (1);
}

FT_TEST(test_math_vector4_math_la_59_destroyed_destination_move)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2.0, 3.0, 4.0, 5.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, owner.get_x());
    FT_ASSERT_DOUBLE_EQ(3.0, owner.get_y());
    FT_ASSERT_DOUBLE_EQ(4.0, owner.get_z());
    FT_ASSERT_DOUBLE_EQ(5.0, owner.get_w());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_x());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_y());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_z());
    FT_ASSERT_DOUBLE_EQ(0.0, source.get_w());
    return (1);
}

FT_TEST(test_math_vector4_math_la_66_destroyed_source_move)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_72_destroyed_source_rvalue)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_87_source_rvalue_uninitialised)
{
    vector4 owner;
    vector4 source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_math_la_94_self_rvalue_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_math_la_101_self_copy_uninitialised)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_math_vector4_math_la_108_self_move_destroyed)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_115_self_rvalue_destroyed)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_math_vector4_math_la_122_self_copy_destroyed)
{
    vector4 owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
