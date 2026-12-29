#ifndef TEST_ENGINE_SCENE_HELPERS_HPP
# define TEST_ENGINE_SCENE_HELPERS_HPP

#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Scene/scene.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include <new>

struct scene_probe
{
    ft_scene_manager *manager;
    ft_scene_manager *incoming;
    uint64_t *active;
    uint64_t releases[16];
    uint64_t visible[16];
    uint64_t pending[16];
    char events[16];
    ft_size_t event_count;
    ft_size_t released;
    uint64_t request;
    uint64_t presented;
    uint64_t updated;
    uint64_t tick;
    uint64_t pressed;
    int32_t creation_status;
    int32_t update_status;
    int32_t present_status;
    ft_bool empty;
    ft_bool alias;
    ft_bool violation;
};

static void observe_scene(scene_probe &probe, char event) noexcept
{
    const ft_size_t index = probe.event_count++;

    if (index >= 16U)
    {
        probe.violation = FT_TRUE;
        return ;
    }
    probe.events[index] = event;
    if (probe.manager == nullptr)
        return ;
    ft_scene_manager &manager = *probe.manager;
    ft_scene_manager other;

    probe.visible[index] = manager.active_id();
    probe.pending[index] = manager.pending_id();
    if (manager.request(9U) != FT_ERR_INVALID_STATE
        || manager.cancel() != FT_ERR_INVALID_STATE
        || manager.commit() != FT_ERR_INVALID_STATE
        || manager.update({}) != FT_ERR_INVALID_STATE
        || manager.present() != FT_ERR_INVALID_STATE
        || manager.destroy() != FT_ERR_INVALID_STATE
        || manager.move(manager) != FT_ERR_INVALID_STATE
        || other.move(manager) != FT_ERR_INVALID_STATE
        || other.initialize(manager._callbacks, &probe) != FT_ERR_SUCCESS
        || manager.move(other) != FT_ERR_INVALID_STATE)
        probe.violation = FT_TRUE;
    if (probe.incoming != nullptr && (probe.incoming->destroy() != FT_ERR_INVALID_STATE
        || probe.incoming->commit() != FT_ERR_INVALID_STATE))
        probe.violation = FT_TRUE;
    return ;
}

static int32_t create_scene(void *context, uint64_t scene_id, void *&scene) noexcept
{
    scene_probe &probe = *static_cast<scene_probe *>(context);

    observe_scene(probe, 'C');
    if (scene != nullptr)
        probe.violation = FT_TRUE;
    if (probe.alias)
        scene = probe.active;
    else if (!probe.empty)
    {
        scene = new (std::nothrow) uint64_t(scene_id);
        if (scene == nullptr)
            return (FT_ERR_NO_MEMORY);
        if (probe.creation_status == FT_ERR_SUCCESS)
            probe.active = static_cast<uint64_t *>(scene);
    }
    return (probe.creation_status);
}

static void release_scene(void *context, void *scene) noexcept
{
    scene_probe &probe = *static_cast<scene_probe *>(context);
    uint64_t *value = static_cast<uint64_t *>(scene);

    observe_scene(probe, 'R');
    if (probe.released < 16U)
        probe.releases[probe.released++] = *value;
    if (probe.active == value)
        probe.active = nullptr;
    delete value;
    return ;
}

static int32_t update_scene(void *context, void *scene, const ft_simulation_tick &tick,
    uint64_t &requested_id) noexcept
{
    scene_probe &probe = *static_cast<scene_probe *>(context);

    observe_scene(probe, 'U');
    probe.updated = *static_cast<uint64_t *>(scene);
    probe.tick = tick.index;
    probe.pressed = tick.actions.pressed;
    if (requested_id != 0U)
        probe.violation = FT_TRUE;
    requested_id = probe.request;
    return (probe.update_status);
}

static int32_t present_scene(void *context, const void *scene) noexcept
{
    scene_probe &probe = *static_cast<scene_probe *>(context);

    observe_scene(probe, 'P');
    probe.presented = *static_cast<const uint64_t *>(scene);
    return (probe.present_status);
}

static constexpr ft_scene_callbacks SCENE_CALLBACKS = {
    create_scene, release_scene, update_scene, present_scene
};

#endif
