#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_voxel_chunk.hpp"

// GAME-L11-b
FT_TEST(test_game_delta_history_destroyed_destroy)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    return (1);
}

// GAME-L11-c
FT_TEST(test_game_delta_history_destroyed_append)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.append(delta));
    return (1);
}

// GAME-L11-d
FT_TEST(test_game_delta_history_destroyed_get_since)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};
    ft_vector<game_block_delta> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(delta));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.get_since(0U, output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(2U, output[0].revision);
    return (1);
}

// GAME-L11-e
FT_TEST(test_game_delta_history_destroyed_get_oldest_revision)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, owner.get_oldest_revision());
    return (1);
}

// GAME-L11-f
FT_TEST(test_game_delta_history_destroyed_get_latest_revision)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, owner.get_latest_revision());
    return (1);
}

// GAME-L11-g
FT_TEST(test_game_delta_history_destroyed_size)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// GAME-L12-a
FT_TEST(test_game_delta_interest_set_active_destroy)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// GAME-L12-b
FT_TEST(test_game_delta_interest_set_destroyed_destroy)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    return (1);
}

// GAME-L12-c
FT_TEST(test_game_delta_interest_set_destroyed_subscribe)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.subscribe(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-L12-d
FT_TEST(test_game_delta_interest_set_destroyed_size)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// GAME-L12-e
FT_TEST(test_game_delta_interest_set_reuse_reinitialize)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge_snapshot(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// GAME-L13-a
FT_TEST(test_game_delta_channel_active_destroy)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    return (1);
}

// GAME-L13-b
FT_TEST(test_game_delta_channel_destroyed_destroy)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    return (1);
}

// GAME-L13-c
FT_TEST(test_game_delta_channel_destroyed_apply_request)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;
    const game_block_change_request request = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 0U, 42U, 1U, 23U, 3U};
    game_block_delta delta = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    delta.revision = 42U;
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.apply_request(request, delta));
    FT_ASSERT_EQ(42U, delta.revision);
    return (1);
}

// GAME-L13-d
FT_TEST(test_game_delta_channel_destroyed_subscribe)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.subscribe(17U, 0U));
    return (1);
}

// GAME-L13-e
FT_TEST(test_game_delta_channel_reuse_reinitialize)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge_snapshot(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unsubscribe(17U));
    return (1);
}

// GAME-MC02-a
FT_TEST(test_game_delta_history_fresh_append)
{
    game_world_delta_history owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.append(delta));
    return (1);
}

// GAME-MC02-b
FT_TEST(test_game_delta_history_fresh_get_since)
{
    game_world_delta_history owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};
    ft_vector<game_block_delta> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(delta));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.get_since(0U, output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(2U, output[0].revision);
    return (1);
}

// GAME-MC02-c
FT_TEST(test_game_delta_history_fresh_get_oldest_revision)
{
    game_world_delta_history owner;

    FT_ASSERT_EQ(0U, owner.get_oldest_revision());
    return (1);
}

// GAME-MC02-d
FT_TEST(test_game_delta_history_fresh_get_latest_revision)
{
    game_world_delta_history owner;

    FT_ASSERT_EQ(0U, owner.get_latest_revision());
    return (1);
}

// GAME-MC02-e
FT_TEST(test_game_delta_history_fresh_size)
{
    game_world_delta_history owner;

    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// GAME-MC02-f
FT_TEST(test_game_delta_history_active_initialize)
{
    game_world_delta_history owner;
    const game_block_delta retained = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 1U,
        42U, 1U, 1U, 1U, 23U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(retained));
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, owner.initialize(4U));
    FT_ASSERT_EQ(1U, owner.get_latest_revision());
    return (1);
}

// GAME-MC02-g
FT_TEST(test_game_delta_history_fresh_destroy)
{
    game_world_delta_history owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-MC04-a
FT_TEST(test_game_delta_interest_set_fresh_subscribe)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.subscribe(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-MC04-b
FT_TEST(test_game_delta_interest_set_fresh_unsubscribe)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.unsubscribe(17U, 9U, -2, 5));
    return (1);
}

// GAME-MC04-c
FT_TEST(test_game_delta_interest_set_fresh_acknowledge_snapshot)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_snapshot(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-MC04-d
FT_TEST(test_game_delta_interest_set_fresh_acknowledge_revision)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_revision(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-MC04-e
FT_TEST(test_game_delta_interest_set_fresh_collect_live_clients)
{
    game_world_delta_interest_set owner;
    ft_vector<uint64_t> clients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.push_back(92U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.collect_live_clients(9U, -2, 5, clients));
    FT_ASSERT_EQ(1U, clients.size());
    FT_ASSERT_EQ(92U, clients[0]);
    return (1);
}

// GAME-MC04-f
FT_TEST(test_game_delta_interest_set_fresh_is_snapshot_pending)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_FALSE, owner.is_snapshot_pending(17U, 9U, -2, 5));
    return (1);
}

// GAME-MC04-g
FT_TEST(test_game_delta_interest_set_fresh_size)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// GAME-MC04-h
FT_TEST(test_game_delta_interest_set_active_initialize)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, owner.initialize());
    FT_ASSERT_EQ(1U, owner.size());
    return (1);
}

// GAME-MC04-i
FT_TEST(test_game_delta_interest_set_fresh_destroy)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-MC05-a
FT_TEST(test_game_delta_interest_set_destroyed_unsubscribe)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.unsubscribe(17U, 9U, -2, 5));
    return (1);
}

// GAME-MC05-b
FT_TEST(test_game_delta_interest_set_destroyed_acknowledge_snapshot)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_snapshot(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-MC05-c
FT_TEST(test_game_delta_interest_set_destroyed_acknowledge_revision)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_revision(17U, 9U, -2, 5, 0U));
    return (1);
}

// GAME-MC05-d
FT_TEST(test_game_delta_interest_set_destroyed_collect_live_clients)
{
    game_world_delta_interest_set owner;
    ft_vector<uint64_t> clients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.push_back(92U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.collect_live_clients(9U, -2, 5, clients));
    FT_ASSERT_EQ(1U, clients.size());
    FT_ASSERT_EQ(92U, clients[0]);
    return (1);
}

// GAME-MC05-e
FT_TEST(test_game_delta_interest_set_destroyed_is_snapshot_pending)
{
    game_world_delta_interest_set owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 9U, -2, 5, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_snapshot_pending(17U, 9U, -2, 5));
    return (1);
}

// GAME-MC06-a
FT_TEST(test_game_delta_channel_fresh_apply_request)
{
    game_world_delta_channel owner;
    const game_block_change_request request = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 2U, 9U, -2, 5, 0U, 0U, 42U, 1U, 23U, 3U};
    game_block_delta delta = {};

    delta.revision = 42U;
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.apply_request(request, delta));
    FT_ASSERT_EQ(42U, delta.revision);
    return (1);
}

// GAME-MC06-b
FT_TEST(test_game_delta_channel_fresh_subscribe)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.subscribe(17U, 0U));
    return (1);
}

// GAME-MC06-c
FT_TEST(test_game_delta_channel_fresh_unsubscribe)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.unsubscribe(17U));
    return (1);
}

// GAME-MC06-d
FT_TEST(test_game_delta_channel_fresh_acknowledge_snapshot)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_snapshot(17U, 0U));
    return (1);
}

// GAME-MC06-e
FT_TEST(test_game_delta_channel_fresh_acknowledge_revision)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_revision(17U, 0U));
    return (1);
}

// GAME-MC06-f
FT_TEST(test_game_delta_channel_fresh_collect_live_clients)
{
    game_world_delta_channel owner;
    ft_vector<uint64_t> clients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.push_back(92U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.collect_live_clients(clients));
    FT_ASSERT_EQ(1U, clients.size());
    FT_ASSERT_EQ(92U, clients[0]);
    return (1);
}

// GAME-MC06-g
FT_TEST(test_game_delta_channel_fresh_recover_from)
{
    game_world_delta_channel owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};
    ft_vector<game_block_delta> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(delta));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.recover_from(0U, output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(2U, output[0].revision);
    return (1);
}

// GAME-MC06-h
FT_TEST(test_game_delta_channel_fresh_serialize_snapshot)
{
    game_world_delta_channel owner;
    ft_byte_buffer output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append_u32_le(42U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.serialize_snapshot(output));
    FT_ASSERT_EQ(4U, output.size());
    return (1);
}

// GAME-MC06-i
FT_TEST(test_game_delta_channel_fresh_get_revision)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(0U, owner.get_revision());
    return (1);
}

// GAME-MC06-j
FT_TEST(test_game_delta_channel_active_initialize)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unsubscribe(17U));
    return (1);
}

// GAME-MC06-k
FT_TEST(test_game_delta_channel_fresh_destroy)
{
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    return (1);
}

// GAME-MC07-a
FT_TEST(test_game_delta_channel_destroyed_unsubscribe)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.unsubscribe(17U));
    return (1);
}

// GAME-MC07-b
FT_TEST(test_game_delta_channel_destroyed_acknowledge_snapshot)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_snapshot(17U, 0U));
    return (1);
}

// GAME-MC07-c
FT_TEST(test_game_delta_channel_destroyed_acknowledge_revision)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.acknowledge_revision(17U, 0U));
    return (1);
}

// GAME-MC07-d
FT_TEST(test_game_delta_channel_destroyed_collect_live_clients)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;
    ft_vector<uint64_t> clients;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clients.push_back(92U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.collect_live_clients(clients));
    FT_ASSERT_EQ(1U, clients.size());
    FT_ASSERT_EQ(92U, clients[0]);
    return (1);
}

// GAME-MC07-e
FT_TEST(test_game_delta_channel_destroyed_recover_from)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;
    const game_block_delta delta = {
        GAME_WORLD_DELTA_PROTOCOL_VERSION, 1U, 3U, 9U, -2, 5, 1U, 2U,
        42U, 1U, 2U, 1U, 23U, 3U};
    ft_vector<game_block_delta> output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(delta));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.recover_from(0U, output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(2U, output[0].revision);
    return (1);
}

// GAME-MC07-f
FT_TEST(test_game_delta_channel_destroyed_serialize_snapshot)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;
    ft_byte_buffer output;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append_u32_le(42U));
    FT_ASSERT_EQ(FT_ERR_NOT_INITIALISED, owner.serialize_snapshot(output));
    FT_ASSERT_EQ(4U, output.size());
    return (1);
}

// GAME-MC07-g
FT_TEST(test_game_delta_channel_destroyed_get_revision)
{
    game_voxel_chunk chunk;
    game_world_delta_channel owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, chunk.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(chunk, 9U, -2, 5, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.subscribe(17U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, owner.get_revision());
    return (1);
}
