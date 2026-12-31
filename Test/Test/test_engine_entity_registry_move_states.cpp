#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

enum registry_state
{
    REG_FRESH, REG_DESTROYED, REG_FAILED, REG_EMPTY, REG_LIVE, REG_PENDING
};

static int32_t prepare(ft_entity_registry &registry, registry_state state, ft_entity_handle &handle)
{
    if (state == REG_FRESH)
        return (1);
    if (state == REG_FAILED)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, registry.initialize(0U));
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.initialize(2U));
    if (state == REG_DESTROYED)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.destroy());
        return (1);
    }
    if (state != REG_EMPTY)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.create(10U, handle));
    if (state == REG_PENDING)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, registry.defer_remove(handle));
    return (1);
}

static int32_t verify_move(registry_state from, registry_state to)
{
    ft_entity_registry source;
    ft_entity_registry destination;
    ft_entity_handle original = {};
    ft_entity_handle old = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(1, prepare(source, from, original));
    FT_ASSERT_EQ(1, prepare(destination, to, old));
    if (from == REG_FRESH)
    {
        const auto slots = destination._slots;
        const auto state = destination._initialised_state;
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        FT_ASSERT_EQ(state, destination._initialised_state);
        FT_ASSERT(slots == destination._slots);
        if (to >= REG_LIVE)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.resolve(old, id));
            FT_ASSERT_EQ(10U, id);
        }
        return (1);
    }
    const auto slots = source._slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == nullptr);
    FT_ASSERT(destination._slots == slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.resolve(original, id));
    if (from < REG_EMPTY)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.resolve(old, id));
    if (from >= REG_LIVE)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.resolve(original, id));
        FT_ASSERT_EQ(10U, id);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.commit());
    if (from == REG_LIVE)
        FT_ASSERT_EQ(1U, destination.size());
    else
        FT_ASSERT_EQ(0U, destination.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(0U, destination.size());
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_fresh_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_FRESH, REG_PENDING));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_destroyed_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_DESTROYED, REG_PENDING));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_failed_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_FAILED, REG_PENDING));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_empty_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_EMPTY, REG_PENDING));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_live_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_LIVE, REG_PENDING));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_fresh)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_FRESH));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_destroyed)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_DESTROYED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_failed)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_FAILED));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_empty)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_EMPTY));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_live)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_LIVE));
    return (1);
}

FT_TEST(test_engine_entity_registry_move_pending_to_pending)
{
    FT_ASSERT_EQ(1, verify_move(REG_PENDING, REG_PENDING));
    return (1);
}
