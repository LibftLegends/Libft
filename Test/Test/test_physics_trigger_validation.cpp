#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Trigger/trigger.hpp"
#include <limits>

FT_TEST(test_physics_trigger_invalid_ids)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, nullptr, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_scratch)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, nullptr, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_events)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, nullptr, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_members)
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
    trigger.members = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_same)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, members, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_partial)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, members + 1U, 2U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_input)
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
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, ids, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_unsorted)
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
    ids[0] = 23U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_duplicate)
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
    ids[1] = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_bad_count)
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
    trigger.count = 4U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_bad_state)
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
    members[0] = 20U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_missing_scene)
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
    scene.nodes = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_invalid_area)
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
    trigger.area.half_extent.x = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_large)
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
    scene.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_oversize)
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
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, physics_trigger_update(trigger, scene, ids, scratch, SIZE_MAX, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_workspace)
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
    FT_ASSERT_EQ(FT_ERR_FULL, physics_trigger_update(trigger, scene, ids, scratch, 1U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_invalid_member_full)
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
    trigger.area.half_extent.x = 8;
    trigger.capacity = 2U;
    FT_ASSERT_EQ(FT_ERR_FULL, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(17U, members[1]);
    return (1);
}

FT_TEST(test_physics_trigger_short)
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
    FT_ASSERT_EQ(FT_ERR_FULL, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 2U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(2U, trigger.count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(0U, members[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(1U, trigger.count);
    return (1);
}

FT_TEST(test_physics_trigger_measure)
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
    FT_ASSERT_EQ(FT_ERR_FULL, physics_trigger_update(trigger, scene, ids, scratch, 3U, nullptr, 0U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(2U, trigger.count);
    FT_ASSERT_EQ(FT_TRIGGER_ENTER, events[0].action);
    FT_ASSERT_EQ(0U, members[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, physics_trigger_update(trigger, scene, ids, scratch, 3U, events, 6U, count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(1U, trigger.count);
    return (1);
}
