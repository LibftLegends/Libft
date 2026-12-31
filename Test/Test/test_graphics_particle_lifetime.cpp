#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Particle/particle.hpp"

FT_TEST(test_graphics_particle_survivors_0)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 1;
    slots[1].remaining = 1;
    slots[2].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_1)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[1].remaining = 1;
    slots[2].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(9, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_2)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 1;
    slots[2].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(22U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(11, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(7, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(7, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_3)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(9, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(22U, slots[1].color);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].position.x);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].position.y);
    FT_ASSERT_DOUBLE_EQ(11, slots[1].position.z);
    FT_ASSERT_DOUBLE_EQ(7, slots[1].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[1].velocity.y);
    FT_ASSERT_DOUBLE_EQ(7, slots[1].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[1].remaining);
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_4)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 1;
    slots[1].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(33U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(10, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(10, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(13, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(5, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_5)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[1].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(9, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(33U, slots[1].color);
    FT_ASSERT_DOUBLE_EQ(10, slots[1].position.x);
    FT_ASSERT_DOUBLE_EQ(10, slots[1].position.y);
    FT_ASSERT_DOUBLE_EQ(13, slots[1].position.z);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].velocity.x);
    FT_ASSERT_DOUBLE_EQ(5, slots[1].velocity.y);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[1].remaining);
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_6)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(22U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(8, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(11, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(7, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(7, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(33U, slots[1].color);
    FT_ASSERT_DOUBLE_EQ(10, slots[1].position.x);
    FT_ASSERT_DOUBLE_EQ(10, slots[1].position.y);
    FT_ASSERT_DOUBLE_EQ(13, slots[1].position.z);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].velocity.x);
    FT_ASSERT_DOUBLE_EQ(5, slots[1].velocity.y);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[1].remaining);
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_survivors_7)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {2, -2, 0}));
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].position.y);
    FT_ASSERT_DOUBLE_EQ(9, slots[0].position.z);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.x);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].velocity.y);
    FT_ASSERT_DOUBLE_EQ(6, slots[0].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].remaining);
    FT_ASSERT_EQ(22U, slots[1].color);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].position.x);
    FT_ASSERT_DOUBLE_EQ(8, slots[1].position.y);
    FT_ASSERT_DOUBLE_EQ(11, slots[1].position.z);
    FT_ASSERT_DOUBLE_EQ(7, slots[1].velocity.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[1].velocity.y);
    FT_ASSERT_DOUBLE_EQ(7, slots[1].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[1].remaining);
    FT_ASSERT_EQ(33U, slots[2].color);
    FT_ASSERT_DOUBLE_EQ(10, slots[2].position.x);
    FT_ASSERT_DOUBLE_EQ(10, slots[2].position.y);
    FT_ASSERT_DOUBLE_EQ(13, slots[2].position.z);
    FT_ASSERT_DOUBLE_EQ(8, slots[2].velocity.x);
    FT_ASSERT_DOUBLE_EQ(5, slots[2].velocity.y);
    FT_ASSERT_DOUBLE_EQ(8, slots[2].velocity.z);
    FT_ASSERT_DOUBLE_EQ(3, slots[2].remaining);
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 10, {}));
    FT_ASSERT_EQ(0U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, {{}, {}, 1, 77U}));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(77U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_full)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(33U, slots[2].color);
    particles.count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(1U, particles.count);
    FT_ASSERT_EQ(33U, slots[0].color);
    slots[2].color = 88U;
    FT_ASSERT_EQ(33U, slots[0].color);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 0, {1, 2, 3}));
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(3, slots[0].position.x);
    return (1);
}

FT_TEST(test_graphics_particle_empty)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    particles = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 0, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(0U, particles.count);
    return (1);
}
