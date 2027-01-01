#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/EntityStreaming/entity_streaming.hpp"

static int32_t actor_transfer_probe(void *context, const ft_world_actor &, uint64_t &state) noexcept
{
    state++;
    return (*static_cast<int32_t *>(context));
}

FT_TEST(test_engine_entity_streaming_retry)
{
    ft_region_slot slot{};
    ft_region_pool pool{&slot, 1, {}};
    ft_world_actor actor{12, {}, 2, FT_FALSE};
    int32_t status = FT_ERR_IO;
    ft_actor_set actors{&actor, 1, &status, actor_transfer_probe, actor_transfer_probe};
    ft_world_edit edit{};
    ft_world_journal journal{&edit, 1, 0};
    ft_region_window target{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_sync(actors, pool, &target, journal, 2));
    target.radius.z = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_sync(actors, pool, &target, journal, 1));
    target = {{2,0,0},{},{-2,0,0}};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(0, actor.active);
    slot.phase.store(FT_REGION_RESIDENT);
    FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(2U, actor.state);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(3U, actor.state);
    FT_ASSERT_EQ(1, actor.active);
    journal.capacity = 0;
    FT_ASSERT_EQ(FT_ERR_FULL, actor_sync(actors, pool, nullptr, journal, 0));
    journal.capacity = 1;
    status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, nullptr, journal, 0));
    FT_ASSERT_EQ(1, actor.active);
    FT_ASSERT_EQ(0U, journal.count);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, nullptr, journal, 0));
    FT_ASSERT_EQ(4U, edit.value);
    FT_ASSERT_EQ(0, actor.active);
    actor.state = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(5U, actor.state);
    return (1);
}
