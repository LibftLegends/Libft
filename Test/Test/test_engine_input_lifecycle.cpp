#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

FT_TEST(test_engine_input_restart_clears_bindings_and_pending_edges)
{
    ft_input input;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 1U};

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, input._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(key, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    input.release_all();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, input._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(0U, input.pending().held);
    FT_ASSERT_EQ(0U, input.pending().pressed);
    FT_ASSERT_EQ(0U, input.pending().released);
    return (1);
}

FT_TEST(test_engine_input_move_preserves_edges_and_replaces_destination)
{
    ft_input source;
    ft_input destination;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, 7U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.bind(key, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.bind(key, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.feed({key, FT_TRUE}));
    source.release_all();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.feed({key, FT_TRUE}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(2U, destination.pending().held);
    FT_ASSERT_EQ(2U, destination.pending().released);
    FT_ASSERT_EQ(2U, destination.pending().pressed);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unbind(key, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.feed({key, FT_FALSE}));
    FT_ASSERT_EQ(0U, destination.pending().held);
    return (1);
}

FT_TEST(test_engine_input_move_destroyed_source_and_restart)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.bind({FT_INPUT_TOUCH, 0U, 2U}, 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination._count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(destination));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    return (1);
}
