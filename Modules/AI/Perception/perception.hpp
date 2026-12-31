#ifndef FT_AI_PERCEPTION_HPP
# define FT_AI_PERCEPTION_HPP

#include "../../Physics/Raycast/raycast.hpp"

struct ft_ai_sensor
{
    ft_physics_vector origin;
    ft_physics_vector forward;
    double range;
    double minimum_cosine;
};

struct ft_ai_target
{
    uint64_t id;
    ft_physics_vector position;
    uint64_t layers = UINT64_MAX;
};

struct ft_ai_observation
{
    uint64_t id;
    double distance;
    ft_physics_vector position;
};

int32_t ai_perceive(const ft_ai_sensor &sensor, uint64_t mask,
    const ft_ai_target *targets, ft_size_t count, const geometry_aabb3 *walls,
    ft_size_t wall_count, ft_ai_observation &nearest) noexcept;

#endif
