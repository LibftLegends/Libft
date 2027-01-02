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

FT_TEST(test_engine_entity_streaming_index)
{
    ft_world_actor roster[3] = {{8, {}, 2, 0}, {8, {}, 3, 0}, {12, {3,0,0}, 4, 1}};
    ft_actor_link links[3]{};
    int32_t result = 0;
    ft_actor_set actors{roster, 3, &result, actor_transfer_probe, actor_transfer_probe};
    ft_size_t position = 7;
    FT_ASSERT_EQ(FT_ERR_FULL, actor_index(actors, links, 2));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, actor_index(actors, links, 3));
    roster[1].id = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_index(actors, links, 3));
    roster[1].id = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, links, 3));
    FT_ASSERT_EQ(1U, actors.active_count);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, actor_find(actors, 42, position));
    FT_ASSERT_EQ(7U, position);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_find(actors, UINT64_MAX, position));
    FT_ASSERT_EQ(1U, position);
    ft_region_slot slot{};
    slot.phase.store(FT_REGION_RESIDENT);
    ft_region_pool pool{&slot, 1, {}};
    ft_region_window target{};
    ft_world_edit edits[3]{};
    ft_world_journal journal{edits, 3, 0};
    result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(1U, actors.active_count);
    result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 1));
    FT_ASSERT_EQ(3U, actors.active_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_relocate(actors, UINT64_MAX, {-1,0,0}));
    result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, &target, journal, 0));
    FT_ASSERT_EQ(3U, actors.active_count);
    result = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, 0));
    FT_ASSERT_EQ(1U, actors.active_count);
    FT_ASSERT_EQ(1U, roster[0].active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, nullptr, journal, 0));
    FT_ASSERT_EQ(0U, actors.active_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, nullptr, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_relocate(actors, 12, {}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, actor_relocate(actors, 7, {}));
    return (1);
}

FT_TEST(test_engine_entity_streaming_lookup_storage)
{
    ft_world_actor roster[2] = {{8, {}, 5, FT_FALSE}, {9, {}, 7, FT_TRUE}};
    ft_actor_link links[2]{};
    int32_t result = FT_ERR_SUCCESS;
    ft_actor_set actors{roster, 2, &result, actor_transfer_probe, actor_transfer_probe};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_find(actors, 8, roster[1].id));
    FT_ASSERT_EQ(9U, roster[1].id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, links, 2));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_find(actors, 8, actors.active_count));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_find(actors, 8, links[0].active_index));
    FT_ASSERT_EQ(1U, actors.active_count);
    FT_ASSERT_EQ(1U, links[0].active_index);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_index(actors,
            reinterpret_cast<ft_actor_link *>(roster), 2));
    FT_ASSERT(actors.links == links);
    ft_size_t position = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_find(actors, 9, position));
    FT_ASSERT_EQ(1U, position);
    return (1);
}

struct actor_retry_counts
{
    uint32_t successes[3];
    uint32_t calls;
};

static int32_t fail_second_transfer(void *context, const ft_world_actor &actor,
    uint64_t &state) noexcept
{
    actor_retry_counts &counts = *static_cast<actor_retry_counts *>(context);
    ++state;
    if (++counts.calls == 2)
        return (FT_ERR_IO);
    ++counts.successes[actor.id - 1];
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_entity_streaming_partial_commit)
{
    uint32_t indexed = 0;
    while (indexed <= 1)
    {
        ft_region_slot slot{};
        slot.phase.store(FT_REGION_RESIDENT);
        ft_region_pool pool{&slot, 1, {}};
        ft_region_window target{};
        ft_world_actor roster[3] = {{1, {}, 0, 0}, {2, {}, 0, 0}, {3, {}, 0, 0}};
        ft_actor_link links[3]{};
        actor_retry_counts counts{};
        ft_actor_set actors{roster, 3, &counts, fail_second_transfer, fail_second_transfer};
        ft_world_edit edits[3]{};
        ft_world_journal journal{edits, 3, 0};
        if (indexed)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, links, 3));
        FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, &target, journal, FT_TRUE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, FT_TRUE));
        FT_ASSERT_EQ(4U, counts.calls);
        counts.calls = 0;
        FT_ASSERT_EQ(FT_ERR_IO, actor_sync(actors, pool, nullptr, journal, FT_FALSE));
        FT_ASSERT_EQ(1U, journal.count);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, nullptr, journal, FT_FALSE));
        FT_ASSERT_EQ(4U, counts.calls);
        FT_ASSERT_EQ(3U, journal.count);
        FT_ASSERT_EQ(0U, actors.active_count);
        ft_size_t index = 0;
        while (index < 3)
        {
            FT_ASSERT_EQ(2U, counts.successes[index]);
            FT_ASSERT_EQ(0U, roster[index].active);
            roster[index++].state = 99;
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, FT_TRUE));
        index = 0;
        while (index < 3)
        {
            FT_ASSERT_EQ(3U, counts.successes[index]);
            FT_ASSERT_EQ(3U, roster[index].state);
            FT_ASSERT_EQ(1U, roster[index].active);
            ++index;
        }
        ++indexed;
    }
    return (1);
}

FT_TEST(test_engine_entity_streaming_invalid_active_list)
{
    ft_region_slot slot{};
    slot.phase.store(FT_REGION_RESIDENT);
    ft_region_pool pool{&slot, 1, {}};
    ft_region_window target{};
    ft_world_actor actor{1, {}, 5, FT_FALSE};
    ft_actor_link link{};
    actor_retry_counts counts{};
    ft_actor_set actors{&actor, 1, &counts, fail_second_transfer, fail_second_transfer};
    ft_world_edit edit{};
    ft_world_journal journal{&edit, 1, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, &link, 1));
    actors.active_count = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, actor_sync(actors, pool, nullptr, journal, FT_FALSE));
    actors.active_count = 1;
    link.active_index = 1;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, actor_sync(actors, pool, nullptr, journal, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, actor_sync(actors, pool, &target, journal, FT_TRUE));
    FT_ASSERT_EQ(0U, counts.calls);
    FT_ASSERT_EQ(0U, journal.count);
    FT_ASSERT_EQ(5U, actor.state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_index(actors, &link, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, actor_sync(actors, pool, &target, journal, FT_TRUE));
    FT_ASSERT_EQ(1U, counts.calls);
    FT_ASSERT_EQ(6U, actor.state);
    return (1);
}
