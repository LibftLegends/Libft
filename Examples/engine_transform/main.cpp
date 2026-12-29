#include "../../Modules/Engine/Transform/transform.hpp"
#include <cmath>

int main()
{
    ft_transform_tree tree;
    ft_transform_handle player = {};
    ft_transform_handle lantern = {};
    ft_transform_world world = {};

    if (tree.initialize(2U) != FT_ERR_SUCCESS
        || tree.create(101U, player) != FT_ERR_SUCCESS
        || tree.create(102U, lantern) != FT_ERR_SUCCESS
        || tree.set_local(player, {20.0, 10.0, 0.0, -1.0, 1.0}) != FT_ERR_SUCCESS
        || tree.set_local(lantern, {3.0, 4.0}) != FT_ERR_SUCCESS
        || tree.set_parent(lantern, player) != FT_ERR_SUCCESS
        || tree.get_world(lantern, world) != FT_ERR_SUCCESS)
        return (1);
    // Facing left mirrors the lantern offset.
    if (std::abs(world.position_x - 17.0) > 1e-9 || std::abs(world.position_y - 14.0) > 1e-9)
        return (1);
    // Tilt the same player around X. The lantern's local Y now points along Z.
    ft_transform_local pose;

    if (tree.get_local(player, pose) != FT_ERR_SUCCESS)
        return (1);
    pose.radians_x = 1.5707963267948966;
    pose.position_z = 2.0;
    if (tree.set_local(player, pose) != FT_ERR_SUCCESS
        || tree.get_world(lantern, world) != FT_ERR_SUCCESS
        || std::abs(world.position_x - 17.0) > 1e-9
        || std::abs(world.position_y - 10.0) > 1e-9
        || std::abs(world.position_z - 6.0) > 1e-9)
        return (1);
    if (tree.remove(player) != FT_ERR_SUCCESS
        || tree.get_world(lantern, world) != FT_ERR_SUCCESS
        || std::abs(world.position_x - 3.0) > 1e-9 || std::abs(world.position_y - 4.0) > 1e-9
        || std::abs(world.position_z) > 1e-9)
        return (1);
    return (tree.destroy());
}
