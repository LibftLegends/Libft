#include "game.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"
#include <new>

static int32_t create(void *, uint64_t identifier, void *&output) noexcept
{
    if (identifier != MENU_SCENE && identifier != FIELD_SCENE)
        return (FT_ERR_NOT_FOUND);
    output = new (std::nothrow) uint64_t(identifier);
    if (output == nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

static void release(void *, void *scene) noexcept
{
    delete static_cast<uint64_t *>(scene);
    return ;
}

static ft_render_point target(uint64_t seed, uint32_t collected) noexcept
{
    const ft_render_point positions[] = {{130, 23}, {30, 67}, {30, 23}, {130, 67}};

    return (positions[(seed + collected) % 4U]);
}

static int32_t move_axis(int32_t value, uint64_t held, lantern_action decrease,
    lantern_action increase, int32_t maximum) noexcept
{
    if (held & (1ULL << decrease))
        --value;
    if (held & (1ULL << increase))
        ++value;
    if (value < 8)
        return (8);
    if (value > maximum)
        return (maximum);
    return (value);
}

static int32_t update_scene(void *context, void *scene, const ft_simulation_tick &tick,
    uint64_t &requested) noexcept
{
    lantern_game &game = *static_cast<lantern_game *>(context);
    const uint64_t pressed = tick.actions.pressed;
    const uint64_t held = tick.actions.held;

    if (*static_cast<const uint64_t *>(scene) == MENU_SCENE)
    {
        if (pressed & (1ULL << UP))
            game.exit_selected = FT_FALSE;
        if (pressed & (1ULL << DOWN))
            game.exit_selected = FT_TRUE;
        if (pressed & (1ULL << CLICK_PLAY))
            game.exit_selected = FT_FALSE;
        if (pressed & (1ULL << CLICK_EXIT))
            game.exit_selected = FT_TRUE;
        const uint64_t activate = (1ULL << ACCEPT) | (1ULL << CLICK_PLAY) | (1ULL << CLICK_EXIT);

        if ((pressed & (1ULL << BACK)) || ((pressed & activate) && game.exit_selected))
            game.exiting = FT_TRUE;
        else if (pressed & activate)
        {
            game.player = {80, 45};
            game.collected = 0U;
            game.target = target(tick.config.seed, 0U);
            requested = FIELD_SCENE;
        }
        return (FT_ERR_SUCCESS);
    }
    if (pressed & (1ULL << BACK))
    {
        requested = MENU_SCENE;
        return (FT_ERR_SUCCESS);
    }
    game.player.x = move_axis(game.player.x, held, LEFT, RIGHT, 152);
    game.player.y = move_axis(game.player.y, held, UP, DOWN, 82);
    if (game.player.x >= game.target.x - 4 && game.player.x <= game.target.x + 4
        && game.player.y >= game.target.y - 4 && game.player.y <= game.target.y + 4)
    {
        ++game.collected;
        if (game.collected == 3U)
        {
            ++game.wins;
            requested = MENU_SCENE;
        }
        else
            game.target = target(tick.config.seed, game.collected);
    }
    return (FT_ERR_SUCCESS);
}

static int32_t draw_field(ft_renderer &renderer, const lantern_game &game) noexcept
{
    constexpr uint32_t GOLD = 0xFFFFDC7CU;
    constexpr uint32_t MINT = 0xFF69E3B2U;
    static constexpr uint32_t LIGHT[] = {0U, GOLD, 0U, GOLD, 0xFFFFFFFFU, GOLD, 0U, GOLD, 0U};
    static constexpr uint32_t SHIP[] = {0U, MINT, 0U, MINT, 0xFFFFFFFFU, MINT, MINT, 0U, MINT};
    const ft_render_rect source = {0, 0, 3, 3};
    int32_t status = renderer.begin(0xFF101628U, 0xFF080B18U);

    if (status != FT_ERR_SUCCESS)
        return (status);
    status = renderer.fill({4, 4, 152, 82}, 0xFF202C47U);
    uint32_t index = 0U;

    while (status == FT_ERR_SUCCESS && index < 3U)
    {
        uint32_t color = 0xFF465878U;

        if (index < game.collected)
            color = GOLD;
        status = renderer.fill({72 + static_cast<int32_t>(index) * 6, 1, 4, 2}, color);
        ++index;
    }
    if (status == FT_ERR_SUCCESS)
        status = render2d_sprite(renderer, {LIGHT, 9U, {3, 3}, 3U}, source,
            {game.target.x - 3, game.target.y - 3, 6, 6});
    if (status == FT_ERR_SUCCESS)
        status = render2d_sprite(renderer, {SHIP, 9U, {3, 3}, 3U}, source,
            {game.player.x - 3, game.player.y - 3, 6, 6});
    if (status != FT_ERR_SUCCESS)
    {
        (void)renderer.cancel();
        return (status);
    }
    return (renderer.finish());
}

static int32_t present(void *context, const void *scene) noexcept
{
    lantern_game &game = *static_cast<lantern_game *>(context);

    if (*static_cast<const uint64_t *>(scene) == FIELD_SCENE)
        return (draw_field(*game.renderer, game));
    return (draw_buttons(*game.renderer, game.buttons, game.exit_selected));
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    return (static_cast<ft_scene_manager *>(context)->update(tick));
}

static int32_t commit(void *context, const ft_simulation_tick &) noexcept
{
    return (static_cast<ft_scene_manager *>(context)->commit());
}

int32_t lantern_open_menu(lantern_game &game, ft_scene_manager &scenes) noexcept
{
    int32_t status = scenes.initialize({create, release, update_scene, present}, &game);

    if (status == FT_ERR_SUCCESS)
        status = scenes.request(MENU_SCENE);
    if (status == FT_ERR_SUCCESS)
        status = scenes.commit();
    return (status);
}

int32_t lantern_start(lantern_game &game, ft_scene_manager &scenes,
    ft_input &input, ft_simulation &simulation, uint64_t seed) noexcept
{
    ft_simulation_callbacks callbacks = {};
    int32_t status = lantern_open_menu(game, scenes);

    callbacks.update = update;
    callbacks.commit = commit;
    if (status == FT_ERR_SUCCESS)
        status = input.initialize();
    uint32_t action = 0U;

    while (status == FT_ERR_SUCCESS && action < ACTION_COUNT)
    {
        ft_input_device device = FT_INPUT_KEYBOARD;

        if (action >= CLICK_PLAY)
            device = FT_INPUT_MOUSE;
        status = input.bind({device, 0U, action}, action);
        ++action;
    }
    if (status == FT_ERR_SUCCESS)
        status = simulation.initialize({60U, seed, 1U}, callbacks, &scenes);
    return (status);
}

int32_t lantern_sample(ft_input &input, uint64_t held) noexcept
{
    uint32_t codes[CLICK_PLAY] = {};
    uint32_t action = 0U;
    ft_size_t count = 0U;

    while (action < CLICK_PLAY)
    {
        if (held & (1ULL << action))
            codes[count++] = action;
        ++action;
    }
    return (input.sample(FT_INPUT_KEYBOARD, 0U, codes, count));
}

int32_t lantern_click(const lantern_game &game, ft_input &input,
    ft_render_point point) noexcept
{
    ft_size_t index = 0U;
    int32_t status = ui_layout_hit(*game.renderer, point, game.buttons, 2U, index);

    if (status == FT_ERR_NOT_FOUND || status == FT_ERR_OUT_OF_RANGE)
        return (FT_ERR_SUCCESS);
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_input_control control = {FT_INPUT_MOUSE, 0U, CLICK_PLAY};

    if (index == 1U)
        control.code = CLICK_EXIT;
    status = input.feed({control, FT_TRUE});
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (input.feed({control, FT_FALSE}));
}
