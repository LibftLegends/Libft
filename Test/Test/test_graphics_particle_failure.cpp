#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Particle/particle.hpp"
#include <limits>

FT_TEST(test_graphics_particle_null)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    particles.data = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_short)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    particles.capacity = 2U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_oversized)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    particles.capacity = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_invalid_position_x)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].position.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_position_y)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].position.y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_position_z)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].position.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_velocity_x)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_velocity_y)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.y = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_velocity_z)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.z = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_invalid_remaining)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].remaining = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_DOUBLE_EQ(1, slots[0].position.x);
    FT_ASSERT_DOUBLE_EQ(4, slots[0].remaining);
    particles.count = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_emit(particles, slots[2]));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_emit(particles, slots[0]));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    return (1);
}

FT_TEST(test_graphics_particle_zero)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].remaining = 0;
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_expired)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].remaining = -1;
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_negative)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, -1, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_nan)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, std::numeric_limits<double>::quiet_NaN(), {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_overflow_x)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.x = std::numeric_limits<double>::max();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_step(particles, 2, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_gravity_x)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    ft_render_position gravity = {};
    gravity.x = std::numeric_limits<double>::infinity();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, gravity));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_overflow_y)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.y = std::numeric_limits<double>::max();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_step(particles, 2, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_gravity_y)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    ft_render_position gravity = {};
    gravity.y = std::numeric_limits<double>::infinity();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, gravity));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_overflow_z)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    slots[2].velocity.z = std::numeric_limits<double>::max();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, particle_step(particles, 2, {}));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}

FT_TEST(test_graphics_particle_gravity_z)
{
    ft_particle slots[] = {{{1, 2, 3}, {4, 5, 6}, 4, 11U},
        {{2, 3, 4}, {5, 6, 7}, 4, 22U}, {{3, 4, 5}, {6, 7, 8}, 4, 33U}};
    ft_particles particles = {slots, 3U, 3U};

    ft_render_position gravity = {};
    gravity.z = std::numeric_limits<double>::infinity();
    slots[0].remaining = 0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, particle_step(particles, 1, gravity));
    FT_ASSERT_EQ(3U, particles.count);
    FT_ASSERT_EQ(11U, slots[0].color);
    FT_ASSERT_DOUBLE_EQ(0.5, slots[0].remaining);
    FT_ASSERT_DOUBLE_EQ(2, slots[1].position.x);
    slots[2] = slots[1];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, particle_step(particles, 1, {}));
    FT_ASSERT_EQ(2U, particles.count);
    FT_ASSERT_EQ(22U, slots[0].color);
    return (1);
}
