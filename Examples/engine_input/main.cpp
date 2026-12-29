#include "../../Modules/Engine/Input/input.hpp"

constexpr uint32_t GAME_ACTION_CONFIRM = 0U;
constexpr ft_input_control KEY_ENTER = {FT_INPUT_KEYBOARD, 0U, 13U};
constexpr ft_input_control PRIMARY = {FT_INPUT_MOUSE, 0U, 1U};

static int32_t update_menu(void *context, const ft_simulation_tick &tick) noexcept
{
    uint32_t &confirmations = *static_cast<uint32_t *>(context);

    if ((tick.actions.pressed & (1ULL << GAME_ACTION_CONFIRM)) != 0U)
        ++confirmations;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_input input;
    ft_simulation clock;
    ft_simulation_callbacks callbacks = {};
    uint32_t confirmations = 0U;
    const uint32_t held[] = {KEY_ENTER.code};

    callbacks.update = update_menu;
    if (input.initialize() != FT_ERR_SUCCESS
        || clock.initialize({60U, 1U, 1U}, callbacks, &confirmations) != FT_ERR_SUCCESS)
        return (1);
    if (input.bind(KEY_ENTER, GAME_ACTION_CONFIRM) != FT_ERR_SUCCESS
        || input.bind(PRIMARY, GAME_ACTION_CONFIRM) != FT_ERR_SUCCESS)
        return (2);
    // A click ends before the first tick. Three catch-up ticks consume it once.
    if (input.feed({PRIMARY, FT_TRUE}) != FT_ERR_SUCCESS
        || input.feed({PRIMARY, FT_FALSE}) != FT_ERR_SUCCESS
        || input.submit(clock) != FT_ERR_SUCCESS
        || clock.advance(50000000U, 3U) != FT_ERR_SUCCESS
        || confirmations != 1U)
        return (3);
    // A polled key activates the same action and stays held for two ticks.
    if (input.sample(FT_INPUT_KEYBOARD, 0U, held, 1U) != FT_ERR_SUCCESS
        || input.submit(clock) != FT_ERR_SUCCESS
        || clock.step() != FT_ERR_SUCCESS || clock.step() != FT_ERR_SUCCESS
        || confirmations != 2U)
        return (4);
    return (0);
}
