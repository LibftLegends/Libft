#ifndef VOXEL_SCRIPTING_BRIDGE_HPP
# define VOXEL_SCRIPTING_BRIDGE_HPP

#include "../Block/config.hpp"
#include "../../Game/Terrain/voxel_chunk.hpp"
#include "../../Core/CPP_class/class_string.hpp"
#include "../../Game/Session/scripting_bridge.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND

int32_t voxel_script_register_api(game_script_bridge &bridge) noexcept;
int32_t voxel_script_execute(game_script_bridge &bridge,
    const ft_string &script, game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, voxel_generation_config &config,
    const char *asset_root) noexcept;

#endif

#endif
