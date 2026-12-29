#include "../../Modules/Physics/Character/character.hpp"
#include <algorithm>
#include <cmath>
#include <cinttypes>
#include <cstdio>

static uint32_t next_sample(uint32_t &seed)
{
    seed = seed * 1664525U + 1013904223U;
    return (seed >> 8U);
}

static double speed(uint32_t &seed)
{
    constexpr double SPEEDS[] = {0, 1, 2, 3, 4, 5, 6, 10, 12, 15, 20, 30, 60};
    const double value = SPEEDS[next_sample(seed) % 13U];

    if (next_sample(seed) % 2U != 0U)
        return (-value);
    return (value);
}

// All coordinates are integers and every nonzero speed divides 60.
// A face crossing is exactly on a 1/60 tick boundary. Sample the center
// of each open interval with coordinates multiplied by 120.
static ft_bool penetrates(ft_physics_vector origin, ft_physics_vector delta, int32_t sample)
{
    const double horizontal = origin.x * 120.0 + sample * delta.x;
    const double vertical = origin.y * 120.0 + sample * delta.y;
    const double depth = origin.z * 120.0 + sample * delta.z;

    return (std::abs(horizontal) < 4.0 * 120.0 && std::abs(vertical) < 7.0 * 120.0
        && std::abs(depth) < 5.0 * 120.0);
}

static ft_bool check_sweep(const geometry_aabb3 &box, uint32_t &seed)
{
    const ft_physics_vector origin = {static_cast<double>(next_sample(seed) % 25U) - 12.0,
        static_cast<double>(next_sample(seed) % 25U) - 12.0,
        static_cast<double>(next_sample(seed) % 25U) - 12.0};
    const ft_physics_vector delta = {speed(seed), speed(seed), speed(seed)};
    ft_physics_contact hit = {};
    const int32_t status = physics_sweep_box({origin, {1.0, 2.0, 1.0}}, delta, &box, 1U, hit);

    if (penetrates(origin, delta, 0))
        return (status == FT_ERR_INVALID_STATE);
    if (status != FT_ERR_SUCCESS)
        return (FT_FALSE);
    int32_t interval = 0;

    while (interval <= 60 && !penetrates(origin, delta, 2 * interval + 1))
        ++interval;
    const ft_bool blocked = std::abs(hit.normal.x) + std::abs(hit.normal.y) + std::abs(hit.normal.z) > 0.0;
    const double fraction = static_cast<double>(std::min(interval, 60)) / 60.0;

    return (blocked == (interval <= 60) && std::abs(hit.fraction - fraction) < 1e-12
        && std::abs(hit.center.x - origin.x - fraction * delta.x) < 1e-12
        && std::abs(hit.center.y - origin.y - fraction * delta.y) < 1e-12
        && std::abs(hit.center.z - origin.z - fraction * delta.z) < 1e-12);
}

static ft_bool check_room(const geometry_aabb3 *walls, uint32_t &seed, ft_physics_body &body)
{
    const ft_physics_vector delta = {speed(seed) / 3.0, speed(seed) / 5.0, speed(seed) / 7.0};
    ft_character_motion motion = {};
    const ft_physics_vector expected = {std::clamp(body.center.x + delta.x, -9.0, 9.0),
        std::clamp(body.center.y + delta.y, -8.0, 8.0), std::clamp(body.center.z + delta.z, -9.0, 9.0)};

    if (physics_move_character(body, delta, walls, 6U, motion) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    body.center = motion.center;
    return (std::abs(motion.center.x - expected.x) < 1e-12
        && std::abs(motion.center.y - expected.y) < 1e-12
        && std::abs(motion.center.z - expected.z) < 1e-12);
}

int main()
{
    geometry_aabb3 box;
    geometry_aabb3 walls[6];
    ft_physics_body player = {{}, {1.0, 2.0, 1.0}};
    uint32_t seed = 42U;
    uint32_t index = 0U;

    if (box.minimum.initialize(-3.0, -5.0, -4.0) != FT_ERR_SUCCESS
        || box.maximum.initialize(3.0, 5.0, 4.0) != FT_ERR_SUCCESS)
        return (1);
    while (index < 6U)
    {
        double lower[] = {-30.0, -30.0, -30.0};
        double upper[] = {30.0, 30.0, 30.0};

        if (index % 2U == 0U)
            lower[index / 2U] = 10.0;
        else
            upper[index / 2U] = -10.0;
        if (walls[index].minimum.initialize(lower[0], lower[1], lower[2]) != FT_ERR_SUCCESS
            || walls[index].maximum.initialize(upper[0], upper[1], upper[2]) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    index = 0U;
    while (index < 100000U)
    {
        if (!check_sweep(box, seed))
        {
            std::fprintf(stderr, "Sweep mismatch at %" PRIu32 "\n", index);
            return (1);
        }
        if (!check_room(walls, seed, player))
        {
            std::fprintf(stderr, "Room mismatch at %" PRIu32 "\n", index);
            return (1);
        }
        ++index;
    }
    std::puts("100000 sweeps and 100000 room movements matched");
    return (0);
}
