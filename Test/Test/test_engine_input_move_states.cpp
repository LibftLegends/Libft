#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

static int32_t prepare_input(ft_input &input, uint32_t state, uint32_t action)
{
    if (state == FT_CLASS_STATE_UNINITIALISED)
        return (FT_ERR_SUCCESS);
    int32_t status = input.initialize();
    const ft_input_control key = {FT_INPUT_KEYBOARD, 7U, 1U};

    if (status == FT_ERR_SUCCESS)
        status = input.bind(key, action);
    if (status == FT_ERR_SUCCESS)
        status = input.feed({key, FT_TRUE});
    if (status == FT_ERR_SUCCESS && state == FT_CLASS_STATE_DESTROYED)
        status = input.destroy();
    return (status);
}

FT_TEST(test_engine_input_move_initialised_into_uninitialised)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_INITIALISED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_UNINITIALISED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().held);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().pressed);
    destination.release_all();
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

FT_TEST(test_engine_input_move_destroyed_into_uninitialised)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_DESTROYED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_UNINITIALISED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

static void move_fresh_to_uninitialised(ft_input &source)
{
    ft_input destination;

    if (prepare_input(destination, FT_CLASS_STATE_UNINITIALISED, 0U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_input_move_fresh_into_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        move_fresh_to_uninitialised));
    return (1);
}

FT_TEST(test_engine_input_move_initialised_into_destroyed)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_INITIALISED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_DESTROYED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().held);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().pressed);
    destination.release_all();
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

FT_TEST(test_engine_input_move_destroyed_into_destroyed)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_DESTROYED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_DESTROYED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

static void move_fresh_to_destroyed(ft_input &source)
{
    ft_input destination;

    if (prepare_input(destination, FT_CLASS_STATE_DESTROYED, 0U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_input_move_fresh_into_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        move_fresh_to_destroyed));
    return (1);
}

FT_TEST(test_engine_input_move_initialised_into_initialised)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_INITIALISED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_INITIALISED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().held);
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().pressed);
    destination.release_all();
    FT_ASSERT_EQ(1ULL << 63U, destination.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

FT_TEST(test_engine_input_move_destroyed_into_initialised)
{
    ft_input source;
    ft_input destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(source, FT_CLASS_STATE_DESTROYED, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_input(destination, FT_CLASS_STATE_INITIALISED, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending().pressed);
    FT_ASSERT_EQ(0U, source._count);
    return (1);
}

static void move_fresh_to_initialised(ft_input &source)
{
    ft_input destination;

    if (prepare_input(destination, FT_CLASS_STATE_INITIALISED, 0U) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_input_move_fresh_into_initialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_input>(
        move_fresh_to_initialised));
    return (1);
}
