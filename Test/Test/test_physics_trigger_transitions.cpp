#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Trigger/trigger.hpp"
#include <limits>
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_physics_trigger_first)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(2U, trigger.count);
    FT_ASSERT_EQ(0U, events[0].id);
    FT_ASSERT_EQ(17U, events[1].id);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[1].action);
    return (1);
}

FT_TEST(test_physics_trigger_unchanged)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(2U, trigger.count);
    return (1);
}

FT_TEST(test_physics_trigger_clear)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, {}, nullptr, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(0U, trigger.count);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[0].action);
    return (1);
}

FT_TEST(test_physics_trigger_disable)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    trigger.enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(0U, trigger.count);
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[1].action);
    return (1);
}

FT_TEST(test_physics_trigger_repeat_disable)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    trigger.enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_trigger_enable)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    trigger.enabled = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    trigger.enabled = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[1].action);
    return (1);
}

FT_TEST(test_physics_trigger_move)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    trigger.area = boxes[2];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(1U, trigger.count);
    FT_ASSERT_EQ(SIZE_MAX, members[0]);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[0].action);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[1].action);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[2].action);
    return (1);
}

FT_TEST(test_physics_trigger_reindex)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes + 1U, 2U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids + 1U, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(0U, events[0].id);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[0].action);
    FT_ASSERT_EQ(17U, members[0]);
    return (1);
}

FT_TEST(test_physics_trigger_replace)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    ids[0] = 4U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(0U, events[0].id);
    FT_ASSERT_EQ(4U, events[1].id);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[1].action);
    return (1);
}

FT_TEST(test_physics_trigger_interleave)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    ids[0] = 1U;
    ids[1] = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(4U, count);
    FT_ASSERT_EQ(0U, events[0].id);
    FT_ASSERT_EQ(1U, events[1].id);
    FT_ASSERT_EQ(3U, events[2].id);
    FT_ASSERT_EQ(17U, events[3].id);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[3].action);
    return (1);
}

FT_TEST(test_physics_trigger_allocation)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    cma_set_alloc_limit(1U);
    const int32_t status = physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_trigger_zero_results)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, nullptr, 0U, count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

FT_TEST(test_physics_trigger_reset)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    trigger.count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    return (1);
}

FT_TEST(test_physics_trigger_depart)
{
    ft_physics_body boxes[3] = {{{0, 0, 0}, {1, 1, 1}}, {{2, 0, 0}, {1, 1, 1}},
        {{5, 0, 0}, {1, 1, 1}}};
    ft_spatial_node nodes[3];
    ft_spatial_partition scene;
    ft_size_t ids[3] = {0U, 17U, SIZE_MAX};
    ft_size_t members[3] = {};
    ft_size_t scratch[3] = {};
    ft_trigger_event events[6] = {};
    ft_size_t count = 0U;
    ft_physics_trigger trigger = {boxes[0], members, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U,
        events, 6U, count));
    boxes[1].center.y = 5;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_partition_build(boxes, 3U, nodes, 3U, scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(17U, events[0].id);
    FT_ASSERT_EQ(FT_TRIGGER_LEAVE, events[0].action);
    return (1);
}
