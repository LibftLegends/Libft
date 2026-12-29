#include "../../Modules/Engine/Scene/scene.hpp"
#include <new>

constexpr uint64_t MENU = 1U;
constexpr uint64_t LEVEL = 2U;

struct game_scene
{
    uint64_t id;
    uint64_t updates;
};

static int32_t create_scene(void *, uint64_t scene_id, void *&output) noexcept
{
    if (scene_id != MENU && scene_id != LEVEL)
        return (FT_ERR_NOT_FOUND);
    output = new (std::nothrow) game_scene{scene_id, 0U};
    if (output == nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

static void release_scene(void *, void *scene) noexcept
{
    delete static_cast<game_scene *>(scene);
    return ;
}

static int32_t update_scene(void *, void *scene, const ft_simulation_tick &tick,
    uint64_t &requested_id) noexcept
{
    game_scene &current = *static_cast<game_scene *>(scene);

    ++current.updates;
    if (current.id == MENU && (tick.actions.pressed & 1U) != 0U)
        requested_id = LEVEL;
    return (FT_ERR_SUCCESS);
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    return (static_cast<ft_scene_manager *>(context)->update(tick));
}

static int32_t commit(void *context, const ft_simulation_tick &) noexcept
{
    return (static_cast<ft_scene_manager *>(context)->commit());
}

int main()
{
    ft_scene_manager manager;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = update;
    callbacks.commit = commit;
    if (manager.initialize({create_scene, release_scene, update_scene, nullptr}, nullptr)
        != FT_ERR_SUCCESS || manager.request(MENU) != FT_ERR_SUCCESS
        || manager.commit() != FT_ERR_SUCCESS)
        return (1);
    if (simulation.initialize({60U, 42U, 1U}, callbacks, &manager) != FT_ERR_SUCCESS
        || simulation.step() != FT_ERR_SUCCESS || manager.active_id() != MENU)
        return (1);
    if (simulation.submit({0U, 1U, 1U}) != FT_ERR_SUCCESS
        || simulation.step() != FT_ERR_SUCCESS || manager.active_id() != LEVEL)
        return (1);
    if (manager.request(99U) != FT_ERR_SUCCESS || manager.commit() != FT_ERR_NOT_FOUND
        || manager.active_id() != LEVEL || manager.cancel() != FT_ERR_SUCCESS)
        return (1);
    if (simulation.destroy() != FT_ERR_SUCCESS || manager.destroy() != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
