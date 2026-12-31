#include "../../Modules/Graphics/Camera2D/camera2d.hpp"
#include "../../Modules/Graphics/Parallax/parallax.hpp"
#include "../../Modules/Graphics/Tilemap/tilemap.hpp"
#include "../../Modules/Graphics/Sprite/sprite.hpp"
#include "../../Modules/Graphics/AnimationController/animation_controller.hpp"
#include "../../Modules/Physics/TileCollision/tile_collision.hpp"
#include "../../Modules/Physics/Platformer/platformer.hpp"
#include "../../Modules/Game/Combat2D/combat2d.hpp"
#include "../../Modules/Game/Projectile/projectile.hpp"
#include "../../Modules/Game/Feedback/feedback.hpp"
#include "../../Modules/Development/AssetPipeline/asset_pipeline.hpp"
#include "../../Modules/Game/Level/level.hpp"
#include "../../Modules/Game/Checkpoint/checkpoint.hpp"
#include <algorithm>
#include <chrono>
#include <cstdio>

static constexpr ft_render_size VIEW = {320, 180};
static constexpr uint32_t SKY = 0xff213454U;
static constexpr uint32_t FLOOR = 0xff308866U;
static constexpr uint32_t COAT = 0xffffb54cU;
static constexpr uint32_t FRAMES = 10000U;

static int32_t draw(ft_renderer &renderer, const ft_sprite_view &atlas, const ft_tilemap &map,
    const ft_sprite_view &hero, ft_render_rect camera, ft_render_point actor, uint32_t tick)
{
    ft_sprite_instance sprites[512] = {};
    ft_size_t count = 0U;
    const ft_parallax_layer sky = {{0, 0, 16, 16}, 0.25, 0.0};
    if (renderer.begin(0U) || parallax_build(camera, &sky, 1U, sprites, 512U, count)
        || render2d_batch(renderer, atlas, sprites, count)
        || tilemap_build(map, camera, tick, sprites, 512U, count)
        || render2d_batch(renderer, atlas, sprites, count)
        || render2d_sprite(renderer, hero, {0, 0, 16, 16},
            {actor.x - camera.x, actor.y - camera.y, 16, 16})
        || renderer.finish())
        return (1);
    ft_render_frame frame = {};
    if (renderer.capture(frame) || frame.pixels[0] != SKY
        || frame.pixels[170 * VIEW.width + 10] != FLOOR)
        return (2);
    const int32_t screen_x = actor.x - camera.x;
    const int32_t screen_y = actor.y - camera.y;
    if (screen_x < 0 || screen_y < 0 || screen_x >= VIEW.width || screen_y >= VIEW.height
        || frame.pixels[screen_y * VIEW.width + screen_x] != COAT)
        return (3);
    return (0);
}

static int32_t encounter(ft_level_session &session, ft_platformer &hero)
{
    ft_checkpoint checkpoint = {};
    ft_fighter target = {{100, 144, 16, 16}, 2U};
    ft_projectile shot = {{hero.body.x, hero.body.y, 4, 4}, 128, 0, 0, 10U};
    ft_projectile_impact contact = {};
    ft_hit_result hit = {};
    ft_feedback effects = {};
    ft_feedback_frame frame = {};
    if (checkpoint_save(session, 1U, 5U, 11U, checkpoint)
        || projectile_step(shot, &target.hurtbox, 1U, contact) || contact.target != 0U
        || shot.ticks || contact.normal_x != -1)
        return (4);
    // Expand the impact into the target by one pixel. Touch alone is not overlap.
    ft_box2d blast = shot.body;
    blast.width += 1;
    if (combat2d_hit(target, {blast, 1U, 2U, 4U, 3, -1}, hit) || !hit.defeated
        || feedback_impact(effects, {2U, 3U, 6U, 0xffffffU, 1U})
        || feedback_step(effects, COAT, frame) || !frame.frozen || frame.burst != 6U
        || level_transition(session, 7U) || session.location.room != 2U)
        return (5);
    uint32_t health = 0U;
    uint64_t progress = 0U;
    if (checkpoint_restore(checkpoint, session, hero, health, progress)
        || health != 5U || progress != 11U || session.location.room != 1U)
        return (6);
    return (0);
}

int main()
{
    using clock_type = std::chrono::steady_clock;
    const char floor_row[] = "1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1";
    uint32_t cells[32] = {};
    uint32_t pixels[64 * 16] = {};
    uint32_t index = 0U;
    while (index < 64U * 16U)
    {
        pixels[index] = COAT;
        if (index % 64U < 16U)
            pixels[index] = SKY;
        else if (index % 64U < 32U)
            pixels[index] = FLOOR;
        else if (index / 64U == 5U && index % 16U == 11U)
            pixels[index] = SKY;
        ++index;
    }
    const ft_sprite_view atlas = {pixels, 1024U, {64, 16}, 64U};
    ft_render_rect slices[4] = {};
    ft_size_t count = 0U;
    ft_tile_layer layer = {};
    if (asset_slice(atlas, {{16, 16}}, slices, 4U, count) || count != 4U
        || asset_import_csv(floor_row, sizeof(floor_row) - 1U, 1U, cells, 32U, layer))
        return (7);
    layer.origin = {0, 160};
    const ft_tile_definition ground = {slices[1]};
    const ft_tilemap map = {{16, 16}, &ground, 1U, &layer, 1U};
    const ft_level_spawn spawn = {1U, {32, 144}};
    const ft_level_exit door = {7U, 2U, 1U};
    const ft_level_room rooms[] = {{1U, {0, 0, 512, 180}, &spawn, 1U, &door, 1U, &map},
        {2U, {0, 0, 512, 180}, &spawn, 1U, nullptr, 0U, &map}};
    ft_level_session session = {};
    ft_platformer hero = {{32, 144, 16, 16}};
    if (level_load({1U, 1U, rooms, 2U}, 1U, 1U, session))
        return (8);
    const int32_t status = encounter(session, hero);
    if (status)
        return (status);
    const ft_collision_tile floor = {{0, 160, 512, 16}, FT_TILE_SOLID};
    ft_camera2d camera = {level_current(session)->bounds, VIEW, 0, 0, 0.25};
    const ft_animation_frame frames[] = {{slices[2], 5U}, {slices[3], 5U}};
    const ft_animation_transition run = {1U, 1U, {2U, frames, 2U, FT_TRUE}, 8U};
    ft_sprite_animation animation;
    ft_renderer renderer;
    if (animation.initialize({1U, frames, 1U, FT_TRUE})
        || renderer.initialize({VIEW, VIEW, VIEW}))
        return (9);
    double timings[FRAMES] = {};
    uint32_t tick = 0U;
    int32_t heading = 1;
    uint32_t jumps = 0U;
    while (tick < FRAMES + 100U)
    {
        const auto start = clock_type::now();
        if (hero.body.x >= 460.0)
            heading = -1;
        if (hero.body.x <= 32.0)
            heading = 1;
        ft_tile_motion motion = {};
        ft_animation_event event = {};
        ft_render_rect view = {};
        const ft_bool jump = tick % 60U == 0U;
        if (platformer_step(hero, {}, {heading, 0, jump, FT_FALSE}, &floor, 1U, motion)
            || animation_controller_step(animation, &run, 1U, 1U, event)
            || camera2d_step(camera, hero.body.x + 8.0, hero.body.y, view))
            return (10);
        if (jump && hero.vy < 0.0)
            ++jumps;
        uint32_t scratch[256] = {};
        ft_sprite_view transformed = {};
        ft_render_point pivot = {};
        if (sprite_bake(atlas, {animation.state().source, {8, 8}, 0.0,
                static_cast<ft_bool>(heading < 0), FT_FALSE}, scratch, 256U, transformed, pivot))
            return (11);
        const ft_render_point position = {static_cast<int32_t>(hero.body.x) + 8 - pivot.x,
            static_cast<int32_t>(hero.body.y) + 8 - pivot.y};
        const int32_t result = draw(renderer, atlas, *level_current(session)->map,
            transformed, view, position, tick);
        if (result)
            return (result);
        if (tick >= 100U)
            timings[tick - 100U] = std::chrono::duration<double, std::milli>(
                clock_type::now() - start).count();
        ++tick;
    }
    if (jumps != 169U || animation.destroy() || renderer.destroy())
        return (12);
    std::sort(timings, timings + FRAMES);
    std::printf("Platformer: %u jumps, %u measured frames, ms p50 %.4f p95 %.4f p99 %.4f max %.4f\n",
        jumps, FRAMES, timings[4999], timings[9499], timings[9899], timings[9999]);
    return (0);
}
