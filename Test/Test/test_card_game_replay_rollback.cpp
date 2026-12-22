#include "test_card_game_replay_fixture.hpp"

#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename Operation>
static int32_t deny_replay_allocation(ft_size_t bytes, Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t status = operation();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(bytes, controller.denied_size);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_card_game_replay_initialize_allocation_retry)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, deny_replay_allocation(
        FT_CARD_GAME_REPLAY_INITIAL_CAPACITY * sizeof(card_game_replay_event), [&]()
    {
        return (owner.initialize(replay_header()));
    }));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(0U, owner._event_capacity);
    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_append_growth_allocation_retry)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    uint32_t index = 0U;
    while (index < FT_CARD_GAME_REPLAY_INITIAL_CAPACITY)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(index + 1U)));
        ++index;
    }
    const auto *storage = owner._events;
    const card_game_replay_event next = replay_event(index + 1U);
    FT_ASSERT_EQ(1, deny_replay_allocation(
        2U * FT_CARD_GAME_REPLAY_INITIAL_CAPACITY * sizeof(card_game_replay_event), [&]()
    {
        return (owner.append(next));
    }));
    FT_ASSERT(owner._events == storage);
    FT_ASSERT_EQ(index, owner.event_count());
    FT_ASSERT_EQ(index, owner._event_capacity);
    card_game_replay_event event{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_event(index - 1U, &event));
    FT_ASSERT_EQ(index, event.sequence);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(next));
    FT_ASSERT_EQ(index + 1U, owner.event_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_event(0U, &event));
    FT_ASSERT_EQ(1U, event.sequence);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_event(index, &event));
    FT_ASSERT_EQ(next.sequence, event.sequence);
    return (1);
}

FT_TEST(test_card_game_replay_serialize_null_output)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint32_t size = 79U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.serialize(ft_nullptr, 512U, &size));
    FT_ASSERT_EQ(79U, size);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_serialize_null_size)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[512]{81U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.serialize(wire, sizeof(wire), ft_nullptr));
    FT_ASSERT_EQ(81U, wire[0]);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_serialize_one_byte_short)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    uint8_t wire[512]{81U};
    uint32_t size = 79U;
    uint32_t required = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialized_size(&required));
    FT_ASSERT(required > 0U && required <= sizeof(wire));
    FT_ASSERT_EQ(FT_ERR_FULL, owner.serialize(wire, required - 1U, &size));
    FT_ASSERT_EQ(79U, size);
    FT_ASSERT_EQ(81U, wire[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.serialize(wire, required, &size));
    FT_ASSERT_EQ(required, size);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_empty_keeps_live_engine)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replay_into(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

FT_TEST(test_card_game_replay_player_view_denied_on_engine)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    card_game_replay view;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.project_player_view(1U, view));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, view.replay_into(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

FT_TEST(test_card_game_replay_record_staging_failure_single)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(1, deny_replay_allocation(1U * sizeof(card_game_command_record), [&]()
    {
        return (owner.replay_into(engine));
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(1U, owner.event_count());
    return (1);
}

FT_TEST(test_card_game_replay_record_staging_failure_multiple)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(1, deny_replay_allocation(2U * sizeof(card_game_command_record), [&]()
    {
        return (owner.replay_into(engine));
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(2U, owner.event_count());
    return (1);
}

FT_TEST(test_card_game_replay_load_file_into_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay source;
    FT_ASSERT_EQ(1, populate_replay(source));
    const char *path = "tmp/replay_destroyed_output.bin";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.save_file(path));
    const int32_t status = owner.load_file(path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_deserialize_into_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay source;
    FT_ASSERT_EQ(1, populate_replay(source));
    uint8_t wire[512]{};
    uint32_t size = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize(wire, sizeof(wire), &size));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.deserialize(wire, size));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_project_into_destroyed)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    card_game_replay source;
    FT_ASSERT_EQ(1, populate_replay(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.project_player_view(1U, owner));
    card_game_replay_header header{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_header(&header));
    FT_ASSERT_EQ(CARD_GAME_REPLAY_PLAYER_VIEW, header.visibility_mode);
    FT_ASSERT_EQ(1U, header.viewer_player_id);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_save_completed_null_path)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_result result{1U, 1U, 79U, 8U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_result(result));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.save_file(ft_nullptr));
    result.final_state_hash = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_result(&result));
    FT_ASSERT_EQ(79U, result.final_state_hash);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_empty_view_still_denied)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    card_game_replay view;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.project_player_view(1U, view));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, view.replay_into(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

FT_TEST(test_card_game_replay_empty_after_turn_keeps_state)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_engine engine;
    uint64_t before = 0U;
    uint64_t after = 0U;
    FT_ASSERT_EQ(1, prepare_replay_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.end_turn());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.replay_into(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_state_hash(&after));
    FT_ASSERT_EQ(before, after);
    return (1);
}

#endif
