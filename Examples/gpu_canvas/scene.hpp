#pragma once

#include "../graphics_animation/fox.hpp"
#include "../graphics_animation/valley.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"

static int32_t draw_fox(ft_gpu_canvas &canvas, ft_sprite_animation &player,
    int32_t tick, ft_renderer *reference) noexcept
{
    static uint32_t cells[288U * 22U] = {};
    static landscape scene = {};
    const ft_sprite_view atlas = {cells, 288U * 22U, {288, 22}, 288U};
    const ft_sprite_view background = {scene, WIDTH * HEIGHT, {WIDTH, HEIGHT}, WIDTH};
    const ft_render_rect screen = {0, 0, WIDTH, HEIGHT};

    if (tick == 0)
        make_atlas(cells);
    if ((tick == 24 && player.queue(JUMP)) || (tick == 36 && player.queue(RUN)))
        return (1);
    int32_t lift = 0;
    if (tick >= 36 && tick < 60)
        lift = (tick - 36) * (60 - tick) / 3;
    box(scene, 0, 0, WIDTH, HEIGHT, 0U);
    backdrop(scene);
    foreground(scene, tick);
    box(scene, 103 + lift / 5, 150, 42 - lift * 2 / 5, 2, 0xFF51243FU);
    const ft_sprite_instance valley = {screen, screen};
    const ft_sprite_instance fox = {player.state().source, {92, 106 - lift, 64, 44}};

    if (canvas.clear(0U) || canvas.upload(background) || canvas.draw(&valley, 1U)
        || canvas.upload(atlas) || canvas.draw(&fox, 1U))
        return (2);
    if (reference)
    {
        static landscape pixels = {};
        ft_render_frame frame = {};
        if (reference->begin(0U) || render2d_sprite(*reference, background, screen, screen)
            || player.draw(*reference, atlas, fox.destination) || reference->finish()
            || reference->capture(frame) || canvas.capture(pixels, WIDTH * HEIGHT))
            return (3);
        int32_t index = 0;
        while (index < WIDTH * HEIGHT)
        {
            if (pixels[index] != frame.pixels[index])
                return (4);
            ++index;
        }
    }
    return (player.advance(1U));
}
