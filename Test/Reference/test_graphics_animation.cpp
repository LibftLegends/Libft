#include "../../Modules/Graphics/Animation/animation.hpp"
#include <cstdio>
#include <random>

static constexpr ft_animation_frame FRAMES[] = {
    {{4, 1, 2, 3}, 1U}, {{9, 3, 5, 6}, 3U}, {{7, 0, 1, 2}, 2U}, {{3, 4, 2, 1}, 5U}
};
static constexpr ft_animation_clip CLIPS[] = {
    {}, {1U, FRAMES, 4U, FT_TRUE}, {2U, FRAMES + 1, 2U, FT_FALSE}
};
// Spell out the expected frame at each tick, including the held end pose.
static constexpr uint32_t POSES[][12] = {
    {}, {0, 1, 1, 1, 2, 2, 3, 3, 3, 3, 3}, {0, 0, 0, 1, 1, 1}
};
static constexpr uint32_t LENGTH[] = {0, 11, 5};

struct reference_player
{
    uint32_t active;
    uint32_t next;
    uint32_t tick;
    ft_bool paused;
};

static void step(reference_player &model)
{
    if (model.paused || model.tick == LENGTH[model.active])
        return ;
    ++model.tick;
    if (model.tick == LENGTH[model.active] && (model.next || model.active == 1U))
    {
        if (model.next)
            model.active = model.next;
        model.next = 0U;
        model.tick = 0U;
    }
    return ;
}

static ft_bool matches(const reference_player &model, ft_animation_state state)
{
    const uint32_t pose = POSES[model.active][model.tick];
    const ft_render_rect rect = CLIPS[model.active].frames[pose].source;

    return (state.clip_id == model.active && state.next_id == model.next
        && state.tick == model.tick && state.duration == LENGTH[model.active]
        && state.frame == pose && state.paused == model.paused
        && state.finished == (model.tick == LENGTH[model.active])
        && state.source.x == rect.x && state.source.y == rect.y
        && state.source.width == rect.width && state.source.height == rect.height);
}

int main()
{
    std::mt19937_64 random(87621U);
    reference_player model = {1U, 0U, 0U, FT_FALSE};
    ft_sprite_animation player;
    uint32_t index = 0U;

    if (player.initialize(CLIPS[1]) != FT_ERR_SUCCESS)
        return (1);
    while (index < 100000U)
    {
        const uint64_t action = random() % 12U;
        const uint32_t clip = 1U + static_cast<uint32_t>(random() % 2U);
        int32_t expected = FT_ERR_SUCCESS;
        int32_t actual;

        if (action == 0U)
        {
            actual = player.play(CLIPS[clip]);
            model = {clip, 0U, 0U, FT_FALSE};
        }
        else if (action <= 2U)
        {
            actual = player.queue(CLIPS[clip]);
            if (model.tick == LENGTH[model.active])
                expected = FT_ERR_INVALID_STATE;
            else if (model.next)
                expected = FT_ERR_ALREADY_EXISTS;
            else
                model.next = clip;
        }
        else if (action == 3U)
        {
            actual = player.cancel_transition();
            model.next = 0U;
        }
        else if (action == 4U)
        {
            model.paused = static_cast<ft_bool>(!model.paused);
            actual = player.set_paused(model.paused);
        }
        else if (action == 5U)
        {
            const uint32_t tick = static_cast<uint32_t>(random() % 13U);
            actual = player.seek(tick);
            if (tick >= LENGTH[model.active])
                expected = FT_ERR_OUT_OF_RANGE;
            else
                model.tick = tick;
        }
        else
        {
            uint64_t elapsed = random() % 41U;
            actual = player.advance(elapsed);
            while (elapsed > 0U)
            {
                step(model);
                --elapsed;
            }
        }
        if (actual != expected || !matches(model, player.state()))
        {
            std::fprintf(stderr, "Animation mismatch at operation %u\n", index);
            return (1);
        }
        ++index;
    }
    std::puts("100000 animation operations matched the tick model.");
    return (0);
}
