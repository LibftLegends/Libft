#ifndef LANTERNS_GAME_HPP
# define LANTERNS_GAME_HPP

#include "../ui_layout/menu.hpp"
#include "../../Modules/Engine/Input/input.hpp"
#include "../../Modules/Engine/Scene/scene.hpp"

enum lantern_action : uint32_t
{
    UP, DOWN, LEFT, RIGHT, ACCEPT, BACK, CLICK_PLAY, CLICK_EXIT, ACTION_COUNT
};

constexpr uint64_t MENU_SCENE = 1U;
constexpr uint64_t FIELD_SCENE = 2U;

struct lantern_game
{
    ft_renderer *renderer;
    ft_ui_item buttons[2];
    ft_render_point player;
    ft_render_point target;
    uint32_t collected;
    uint32_t wins;
    ft_bool exiting;
    ft_bool exit_selected;
};

int32_t lantern_open_menu(lantern_game &game, ft_scene_manager &scenes) noexcept;
int32_t lantern_start(lantern_game &game, ft_scene_manager &scenes,
    ft_input &input, ft_simulation &simulation, uint64_t seed) noexcept;
int32_t lantern_sample(ft_input &input, uint64_t held) noexcept;
int32_t lantern_click(const lantern_game &game, ft_input &input,
    ft_render_point point) noexcept;

#endif
