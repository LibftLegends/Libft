#ifndef FT_PHYSICS_TRIGGER_HPP
# define FT_PHYSICS_TRIGGER_HPP

#include "../SpatialPartition/spatial_partition.hpp"

enum ft_trigger_action : uint8_t
{
    FT_TRIGGER_ENTER,
    FT_TRIGGER_LEAVE
};

struct ft_trigger_event
{
    ft_size_t id;
    ft_trigger_action action;
};

struct ft_physics_trigger
{
    ft_physics_body area;
    ft_size_t *members;
    ft_size_t capacity;
    ft_size_t count = 0U;
    ft_bool enabled = FT_TRUE;
};

int32_t physics_trigger_update(ft_physics_trigger &trigger, const ft_spatial_partition &scene,
    const ft_size_t *ids, ft_size_t *scratch, ft_size_t capacity, ft_trigger_event *events,
    ft_size_t event_capacity, ft_size_t &event_count) noexcept;

#endif
