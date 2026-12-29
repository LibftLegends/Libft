#include "../../Modules/Engine/Input/input.hpp"
#include <cstdio>

// Independent dense table. Each control owns a set of actions and one level.
constexpr uint32_t CONTROL_COUNT = 12U;
constexpr uint32_t ACTION_COUNT = 8U;
constexpr uint32_t STEPS = 100000U;

struct input_model
{
    uint64_t mapping[CONTROL_COUNT];
    ft_bool down[CONTROL_COUNT];
    ft_simulation_actions pending;
    ft_simulation_actions observed;
};

static uint32_t next_value(uint32_t &seed)
{
    seed = seed * 1664525U + 1013904223U;
    return (seed >> 8U);
}

static int32_t observe(void *context, const ft_simulation_tick &tick) noexcept
{
    static_cast<input_model *>(context)->observed = tick.actions;
    return (FT_ERR_SUCCESS);
}

static ft_bool matches(ft_simulation_actions left, ft_simulation_actions right)
{
    return (left.held == right.held && left.pressed == right.pressed
        && left.released == right.released);
}

static int32_t change(ft_input &input, input_model &model, uint32_t &seed)
{
    const uint32_t control = next_value(seed) % CONTROL_COUNT;
    const uint32_t action = next_value(seed) % ACTION_COUNT;
    const uint64_t mask = 1ULL << action;
    const ft_input_control key = {FT_INPUT_KEYBOARD, 0U, control};
    const uint32_t operation = next_value(seed) % 8U;

    if (operation < 2U)
    {
        model.mapping[control] |= mask;
        return (input.bind(key, action));
    }
    if (operation == 2U)
    {
        const int32_t status = input.unbind(key, action);

        if ((model.mapping[control] & mask) == 0U)
        {
            if (status != FT_ERR_NOT_FOUND)
                return (FT_ERR_INVALID_STATE);
            return (FT_ERR_SUCCESS);
        }
        model.mapping[control] &= ~mask;
        if (model.mapping[control] == 0U)
            model.down[control] = FT_FALSE;
        return (status);
    }
    if (operation == 3U)
    {
        uint32_t codes[CONTROL_COUNT];
        uint32_t count = 0U;
        uint32_t index = 0U;

        while (index < CONTROL_COUNT)
        {
            const ft_bool held = (next_value(seed) & 1U) != 0U;

            model.down[index] = held && model.mapping[index] != 0U;
            if (held)
                codes[count++] = index;
            ++index;
        }
        return (input.sample(FT_INPUT_KEYBOARD, 0U, codes, count));
    }
    const ft_bool down = operation < 6U;

    model.down[control] = down && model.mapping[control] != 0U;
    return (input.feed({key, down}));
}

static int32_t check_step(ft_input &input, ft_simulation &clock,
    input_model &model, uint32_t &seed)
{
    uint32_t index = 0U;
    uint64_t held = 0U;

    if (change(input, model, seed) != FT_ERR_SUCCESS)
        return (1);
    while (index < CONTROL_COUNT)
    {
        if (model.down[index])
            held |= model.mapping[index];
        ++index;
    }
    const uint64_t changed = held ^ model.pending.held;

    model.pending.pressed |= changed & held;
    model.pending.released |= changed & model.pending.held;
    model.pending.held = held;
    if (!matches(input.pending(), model.pending))
        return (2);
    if (next_value(seed) % 5U == 0U)
    {
        if (input.submit(clock) != FT_ERR_SUCCESS || clock.step() != FT_ERR_SUCCESS
            || !matches(model.observed, model.pending))
            return (3);
        model.pending = {held, 0U, 0U};
        if (!matches(input.pending(), model.pending))
            return (4);
    }
    return (0);
}

int main()
{
    ft_input input;
    ft_simulation clock;
    ft_simulation_callbacks callbacks = {};
    input_model model = {};
    uint32_t seed = 193U;
    uint32_t index = 0U;

    callbacks.update = observe;
    if (input.initialize() != FT_ERR_SUCCESS
        || clock.initialize({60U, seed, 1U}, callbacks, &model) != FT_ERR_SUCCESS)
        return (1);
    while (index < STEPS)
    {
        const int32_t failure = check_step(input, clock, model, seed);

        if (failure != 0)
        {
            std::fprintf(stderr, "Input mismatch at step %u, check %d\n", index, failure);
            return (failure);
        }
        ++index;
    }
    return (0);
}
