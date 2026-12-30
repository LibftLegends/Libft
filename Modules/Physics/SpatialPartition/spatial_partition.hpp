#ifndef FT_PHYSICS_SPATIAL_PARTITION_HPP
# define FT_PHYSICS_SPATIAL_PARTITION_HPP

#include "../Collision/collision.hpp"

struct ft_spatial_node
{
    ft_physics_body body;
    ft_size_t index;
    ft_physics_vector lower;
    ft_physics_vector upper;
};

struct ft_spatial_partition
{
    const ft_spatial_node *nodes = nullptr;
    ft_size_t count = 0U;
};

struct ft_spatial_pair
{
    ft_size_t first;
    ft_size_t second;
};

int32_t physics_partition_build(const ft_physics_body *bodies, ft_size_t count,
    ft_spatial_node *storage, ft_size_t capacity, ft_spatial_partition &output) noexcept;
int32_t physics_partition_query(const ft_spatial_partition &partition,
    const ft_physics_body &area, ft_size_t *indices, ft_size_t capacity, ft_size_t &count) noexcept;
int32_t physics_partition_near(const ft_spatial_partition &partition,
    ft_physics_vector point, double radius, ft_size_t *indices, ft_size_t capacity,
    ft_size_t &count) noexcept;
int32_t physics_partition_pairs(const ft_spatial_partition &partition,
    ft_spatial_pair *pairs, ft_size_t capacity, ft_size_t &count) noexcept;

#endif
