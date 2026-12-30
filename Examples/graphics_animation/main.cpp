#include "fox.hpp"
#include "valley.hpp"
#include <cstdio>

static int32_t render_loop(std::FILE *output)
{
    static uint32_t cells[288U * 22U] = {};
    static landscape scene = {};
    const ft_sprite_view atlas = {cells, 288U * 22U, {288, 22}, 288U};
    const ft_sprite_view background = {scene, WIDTH * HEIGHT, {WIDTH, HEIGHT}, WIDTH};
    const ft_render_rect screen = {0, 0, WIDTH, HEIGHT};
    ft_renderer renderer;
    ft_sprite_animation player;
    int32_t tick = 0;

    make_atlas(cells);
    if (renderer.initialize({{WIDTH, HEIGHT}, {WIDTH, HEIGHT}, {WIDTH, HEIGHT}})
            != FT_ERR_SUCCESS || player.initialize(RUN) != FT_ERR_SUCCESS)
        return (1);
    while (tick < 120)
    {
        if (tick == 24 && player.queue(JUMP) != FT_ERR_SUCCESS)
            return (1);
        if (tick == 36 && player.queue(RUN) != FT_ERR_SUCCESS)
            return (1);
        int32_t lift = 0;
        uint64_t expected = RUN.id;
        int32_t phase = tick % 12;

        if (tick >= 36 && tick < 60)
        {
            expected = JUMP.id;
            phase = tick - 36;
            lift = phase * (24 - phase) / 3;
        }
        const ft_animation_state state = player.state();
        if (state.clip_id != expected || state.tick != static_cast<uint64_t>(phase))
            return (1);
        // Start clean so a gap cannot inherit pixels from the previous frame.
        box(scene, 0, 0, WIDTH, HEIGHT, 0U);
        backdrop(scene);
        foreground(scene, tick);
        box(scene, 103 + lift / 5, 150, 42 - lift * 2 / 5, 2, 0xFF51243FU);
        ft_render_frame frame = {};

        if (renderer.begin(0U) != FT_ERR_SUCCESS
            || render2d_sprite(renderer, background, screen, screen) != FT_ERR_SUCCESS
            || player.draw(renderer, atlas, {92, 106 - lift, 64, 44}) != FT_ERR_SUCCESS
            || renderer.finish() != FT_ERR_SUCCESS || renderer.capture(frame) != FT_ERR_SUCCESS)
            return (1);
        if (frame.pixels[(132 - lift) * WIDTH + 124] != COAT[3])
            return (1);
        int32_t pixel = 0;
        while (pixel < WIDTH * HEIGHT)
        {
            if ((frame.pixels[pixel] >> 24) != 255U)
                return (1);
            ++pixel;
        }
        if (output && std::fwrite(frame.pixels, sizeof(uint32_t), WIDTH * HEIGHT,
                output) != WIDTH * HEIGHT)
            return (1);
        if (player.advance(1U) != FT_ERR_SUCCESS)
            return (1);
        ++tick;
    }
    const ft_animation_state state = player.state();
    if (state.clip_id != RUN.id || state.tick != 0U || state.next_id != 0U)
        return (1);
    return (0);
}

int main(int argc, char **argv)
{
    std::FILE *output = nullptr;

    if (argc > 2)
        return (1);
    if (argc == 2)
    {
        output = std::fopen(argv[1], "wbx");
        if (!output)
            return (1);
    }
    int32_t result = render_loop(output);
    if (output && std::fclose(output) != 0)
        result = 1;
    if (result == 0)
        std::puts("Verified 120 frames of run, jump and return to run.");
    return (result);
}
