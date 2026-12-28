#include <stdint.h>
#include "../../Core/Basic/class_nullptr.hpp"
#include "../Generation/api.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND

#include "voxel_chunk_lifecycle_guard.hpp"

#include "../../Core/Errno/errno.hpp"
#include "../../Core/Errno/errno_internal.hpp"
#include "../../Numerics/RNG/rng.hpp"
#include "../../Game/Terrain/voxel_chunk.hpp"
#include "voxel_chunk_internal.hpp"
#include "../Block/block_registry.hpp"
#include <array>

static int32_t voxel_apply_default_generation_config(
    voxel_generation_config &config) noexcept;
static ft_bool voxel_template_is_valid(
    const voxel_tree_template *tree_template) noexcept;

static int32_t voxel_copy_tree_template(
    const voxel_tree_template &source,
    voxel_tree_template_block *destination_blocks,
    voxel_tree_template *destination) noexcept
{
    if (destination_blocks == ft_nullptr || destination == ft_nullptr
        || source.block_count > VOXEL_MAX_TREE_TEMPLATE_BLOCKS
        || (source.block_count != 0U && source.blocks == ft_nullptr))
        return (FT_ERR_INVALID_ARGUMENT);
    if (source.block_count != 0U)
        ft_memcpy(destination_blocks, source.blocks,
            sizeof(voxel_tree_template_block) * source.block_count);
    destination->blocks = destination_blocks;
    destination->block_count = source.block_count;
    return (FT_ERR_SUCCESS);
}

voxel_biome_definition::voxel_biome_definition() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), profile(),
      surface_block_id(0U), subsurface_block_id(0U), deep_block_id(0U),
      allow_shrubs(FT_FALSE), allow_trees(FT_FALSE),
      allow_snow_caps(FT_FALSE), allow_mountain_ridges(FT_FALSE),
      shrub_chance_percent(0U), tree_chance_percent(0U),
      tree_template_count(0U), tree_template_indices(), tree_template(ft_nullptr)
{
    return ;
}

voxel_biome_definition::~voxel_biome_definition() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_biome_definition::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_biome_definition::initialize",
            "called while object is already initialised");
    this->profile.surface_height = 0;
    this->profile.height_variation = 0;
    this->profile.topsoil_depth = 0;
    this->surface_block_id = 0U;
    this->subsurface_block_id = 0U;
    this->deep_block_id = 0U;
    this->allow_shrubs = FT_FALSE;
    this->allow_trees = FT_FALSE;
    this->allow_snow_caps = FT_FALSE;
    this->allow_mountain_ridges = FT_FALSE;
    this->shrub_chance_percent = 0U;
    this->tree_chance_percent = 0U;
    this->tree_template_count = 0U;
    ft_memset(this->tree_template_indices, 0,
        sizeof(this->tree_template_indices));
    this->tree_template = ft_nullptr;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::initialize(
    const voxel_biome_definition &other) noexcept
{
    uint32_t index;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_biome_definition::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->profile = other.profile;
    this->surface_block_id = other.surface_block_id;
    this->subsurface_block_id = other.subsurface_block_id;
    this->deep_block_id = other.deep_block_id;
    this->allow_shrubs = other.allow_shrubs;
    this->allow_trees = other.allow_trees;
    this->allow_snow_caps = other.allow_snow_caps;
    this->allow_mountain_ridges = other.allow_mountain_ridges;
    this->shrub_chance_percent = other.shrub_chance_percent;
    this->tree_chance_percent = other.tree_chance_percent;
    this->tree_template_count = other.tree_template_count;
    index = 0U;
    while (index < VOXEL_MAX_BIOME_TREE_TEMPLATES)
    {
        this->tree_template_indices[index]
            = other.tree_template_indices[index];
        index += 1U;
    }
    this->tree_template = other.tree_template;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_biome_definition::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->profile.surface_height = 0;
    this->profile.height_variation = 0;
    this->profile.topsoil_depth = 0;
    this->surface_block_id = 0U;
    this->subsurface_block_id = 0U;
    this->deep_block_id = 0U;
    this->allow_shrubs = FT_FALSE;
    this->allow_trees = FT_FALSE;
    this->allow_snow_caps = FT_FALSE;
    this->allow_mountain_ridges = FT_FALSE;
    this->shrub_chance_percent = 0U;
    this->tree_chance_percent = 0U;
    this->tree_template_count = 0U;
    ft_memset(this->tree_template_indices, 0,
        sizeof(this->tree_template_indices));
    this->tree_template = ft_nullptr;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_biome_definition::move(
    voxel_biome_definition &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_biome_definition::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_biome_definition::set_profile(
    const voxel_biome_profile &value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_profile");
    if (value.height_variation < 0 || value.topsoil_depth < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->profile = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::set_block_palette(uint32_t surface_block,
    uint32_t subsurface_block, uint32_t deep_block) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_block_palette");
    this->surface_block_id = surface_block;
    this->subsurface_block_id = subsurface_block;
    this->deep_block_id = deep_block;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::set_decoration_policy(ft_bool shrubs,
    ft_bool trees, uint32_t shrub_chance, uint32_t tree_chance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_decoration_policy");
    if (shrub_chance > 100U || tree_chance > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->allow_shrubs = shrubs;
    this->allow_trees = trees;
    this->shrub_chance_percent = shrub_chance;
    this->tree_chance_percent = tree_chance;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::set_snow_cap_policy(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_snow_cap_policy");
    this->allow_snow_caps = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::set_mountain_ridge_policy(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_mountain_ridge_policy");
    this->allow_mountain_ridges = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_biome_definition::set_tree_template_override(
    const voxel_tree_template *value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_biome_definition::set_tree_template_override");
    this->tree_template = value;
    return (FT_ERR_SUCCESS);
}

voxel_feature_rule::voxel_feature_rule() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED),
      template_data(ft_nullptr), biome_index(-1), chance_percent(0U),
      minimum_height(0), maximum_height(0), requires_dry_land(FT_FALSE)
{
    return ;
}

voxel_feature_rule::~voxel_feature_rule() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_feature_rule::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_feature_rule::initialize",
            "called while object is already initialised");
    this->template_data = ft_nullptr;
    this->biome_index = -1;
    this->chance_percent = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->requires_dry_land = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_feature_rule::initialize(
    const voxel_feature_rule &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_feature_rule::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->template_data = other.template_data;
    this->biome_index = other.biome_index;
    this->chance_percent = other.chance_percent;
    this->minimum_height = other.minimum_height;
    this->maximum_height = other.maximum_height;
    this->requires_dry_land = other.requires_dry_land;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_feature_rule::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->template_data = ft_nullptr;
    this->biome_index = -1;
    this->chance_percent = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->requires_dry_land = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_feature_rule::move(voxel_feature_rule &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_feature_rule::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_feature_rule::set_template(
    const voxel_tree_template *value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_feature_rule::set_template");
    this->template_data = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_feature_rule::set_biome_range(int32_t biome,
    int32_t minimum, int32_t maximum) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_feature_rule::set_biome_range");
    if (biome < -1 || minimum > maximum)
        return (FT_ERR_INVALID_ARGUMENT);
    this->biome_index = biome;
    this->minimum_height = minimum;
    this->maximum_height = maximum;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_feature_rule::set_chance(uint32_t value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_feature_rule::set_chance");
    if (value > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->chance_percent = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_feature_rule::set_requires_dry_land(ft_bool value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_feature_rule::set_requires_dry_land");
    this->requires_dry_land = value;
    return (FT_ERR_SUCCESS);
}

voxel_ore_rule::voxel_ore_rule() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), block_id(0U),
      minimum_height(0), maximum_height(0), minimum_depth(0),
      maximum_depth(0), vein_size(0U), vein_size_min(0U), vein_size_max(0U),
      veins_per_chunk_min(0U), veins_per_chunk_max(0U),
      chance_percent(0U), allow_ore_replacement(FT_FALSE), enabled(FT_FALSE)
{
    return ;
}

voxel_ore_rule::~voxel_ore_rule() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_ore_rule::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_ore_rule::initialize",
            "called while object is already initialised");
    this->block_id = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->minimum_depth = 0;
    this->maximum_depth = 0;
    this->vein_size = 0U;
    this->vein_size_min = 0U;
    this->vein_size_max = 0U;
    this->veins_per_chunk_min = 0U;
    this->veins_per_chunk_max = 0U;
    this->chance_percent = 0U;
    this->allow_ore_replacement = FT_FALSE;
    this->enabled = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::initialize(const voxel_ore_rule &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_ore_rule::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->block_id = other.block_id;
    this->minimum_height = other.minimum_height;
    this->maximum_height = other.maximum_height;
    this->minimum_depth = other.minimum_depth;
    this->maximum_depth = other.maximum_depth;
    this->vein_size = other.vein_size;
    this->vein_size_min = other.vein_size_min;
    this->vein_size_max = other.vein_size_max;
    this->veins_per_chunk_min = other.veins_per_chunk_min;
    this->veins_per_chunk_max = other.veins_per_chunk_max;
    this->chance_percent = other.chance_percent;
    this->allow_ore_replacement = other.allow_ore_replacement;
    this->enabled = other.enabled;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_ore_rule::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->block_id = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->minimum_depth = 0;
    this->maximum_depth = 0;
    this->vein_size = 0U;
    this->vein_size_min = 0U;
    this->vein_size_max = 0U;
    this->veins_per_chunk_min = 0U;
    this->veins_per_chunk_max = 0U;
    this->chance_percent = 0U;
    this->allow_ore_replacement = FT_FALSE;
    this->enabled = FT_FALSE;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_ore_rule::move(voxel_ore_rule &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_ore_rule::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_ore_rule::set_range(int32_t minimum,
    int32_t maximum) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_range");
    if (minimum > maximum)
        return (FT_ERR_INVALID_ARGUMENT);
    this->minimum_height = minimum;
    this->maximum_height = maximum;
    this->minimum_depth = minimum;
    this->maximum_depth = maximum;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_depth_range(int32_t minimum_depth_value,
    int32_t maximum_depth_value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_depth_range");
    if (minimum_depth_value < 1
        || minimum_depth_value > maximum_depth_value)
        return (FT_ERR_INVALID_ARGUMENT);
    this->minimum_depth = minimum_depth_value;
    this->maximum_depth = maximum_depth_value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_vein(uint32_t size,
    uint32_t chance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_vein");
    if (chance > 100U || (size == 0U && chance != 0U))
        return (FT_ERR_INVALID_ARGUMENT);
    this->vein_size = size;
    this->vein_size_min = size;
    this->vein_size_max = size;
    this->chance_percent = chance;
    if (this->veins_per_chunk_min == 0U
        && this->veins_per_chunk_max == 0U)
    {
        this->veins_per_chunk_min = 1U;
        this->veins_per_chunk_max = 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_vein_size_range(uint32_t minimum_size,
    uint32_t maximum_size) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_vein_size_range");
    if (minimum_size == 0U || minimum_size > maximum_size)
        return (FT_ERR_INVALID_ARGUMENT);
    this->vein_size_min = minimum_size;
    this->vein_size_max = maximum_size;
    this->vein_size = minimum_size;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_frequency_range(uint32_t minimum_veins,
    uint32_t maximum_veins) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_frequency_range");
    if (minimum_veins > maximum_veins)
        return (FT_ERR_INVALID_ARGUMENT);
    this->veins_per_chunk_min = minimum_veins;
    this->veins_per_chunk_max = maximum_veins;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_enabled(ft_bool value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_enabled");
    this->enabled = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_ore_rule::set_ore_replacement(ft_bool value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_ore_rule::set_ore_replacement");
    if (value > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    this->allow_ore_replacement = value;
    return (FT_ERR_SUCCESS);
}

voxel_underground_structure_config::voxel_underground_structure_config()
    noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED),
      enable_ravines(FT_FALSE), enable_cave_rooms(FT_FALSE),
      ravine_chance_percent(0U), cave_room_chance_percent(0U),
      minimum_height(0), maximum_height(0), ravine_width(0U), ravine_depth(0U),
      cave_small_radius(0U), cave_large_radius(0U),
      cave_large_chance_percent(0U), cave_entrance_chance_percent(0U),
      cave_entrance_radius(0U), enable_cavern_rooms(FT_FALSE),
      cavern_room_chance_percent(0U), cavern_room_radius(0U)
{
    return ;
}

voxel_underground_structure_config::~voxel_underground_structure_config()
    noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_underground_structure_config::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_underground_structure_config::initialize",
            "called while object is already initialised");
    this->enable_ravines = FT_FALSE;
    this->enable_cave_rooms = FT_FALSE;
    this->ravine_chance_percent = 0U;
    this->cave_room_chance_percent = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->ravine_width = 0U;
    this->ravine_depth = 0U;
    this->cave_small_radius = 0U;
    this->cave_large_radius = 0U;
    this->cave_large_chance_percent = 0U;
    this->cave_entrance_chance_percent = 0U;
    this->cave_entrance_radius = 0U;
    this->enable_cavern_rooms = FT_FALSE;
    this->cavern_room_chance_percent = 0U;
    this->cavern_room_radius = 0U;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::initialize(
    const voxel_underground_structure_config &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_underground_structure_config::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->enable_ravines = other.enable_ravines;
    this->enable_cave_rooms = other.enable_cave_rooms;
    this->ravine_chance_percent = other.ravine_chance_percent;
    this->cave_room_chance_percent = other.cave_room_chance_percent;
    this->minimum_height = other.minimum_height;
    this->maximum_height = other.maximum_height;
    this->ravine_width = other.ravine_width;
    this->ravine_depth = other.ravine_depth;
    this->cave_small_radius = other.cave_small_radius;
    this->cave_large_radius = other.cave_large_radius;
    this->cave_large_chance_percent = other.cave_large_chance_percent;
    this->cave_entrance_chance_percent = other.cave_entrance_chance_percent;
    this->cave_entrance_radius = other.cave_entrance_radius;
    this->enable_cavern_rooms = other.enable_cavern_rooms;
    this->cavern_room_chance_percent = other.cavern_room_chance_percent;
    this->cavern_room_radius = other.cavern_room_radius;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_underground_structure_config::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->enable_ravines = FT_FALSE;
    this->enable_cave_rooms = FT_FALSE;
    this->ravine_chance_percent = 0U;
    this->cave_room_chance_percent = 0U;
    this->minimum_height = 0;
    this->maximum_height = 0;
    this->ravine_width = 0U;
    this->ravine_depth = 0U;
    this->cave_small_radius = 0U;
    this->cave_large_radius = 0U;
    this->cave_large_chance_percent = 0U;
    this->cave_entrance_chance_percent = 0U;
    this->cave_entrance_radius = 0U;
    this->enable_cavern_rooms = FT_FALSE;
    this->cavern_room_chance_percent = 0U;
    this->cavern_room_radius = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_underground_structure_config::move(
    voxel_underground_structure_config &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_underground_structure_config::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_underground_structure_config::set_enabled(
    ft_bool ravines, ft_bool cave_rooms) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_enabled");
    this->enable_ravines = ravines;
    this->enable_cave_rooms = cave_rooms;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_chances(uint32_t ravine,
    uint32_t cave_room) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_chances");
    if (ravine > 100U || cave_room > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->ravine_chance_percent = ravine;
    this->cave_room_chance_percent = cave_room;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_height_range(
    int32_t minimum, int32_t maximum) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_height_range");
    if (minimum > maximum)
        return (FT_ERR_INVALID_ARGUMENT);
    this->minimum_height = minimum;
    this->maximum_height = maximum;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_shape(uint32_t width,
    uint32_t depth) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_shape");
    this->ravine_width = width;
    this->ravine_depth = depth;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_cave_shape(
    uint32_t small_radius, uint32_t large_radius,
    uint32_t large_chance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_cave_shape");
    if (small_radius == 0U || large_radius < small_radius
        || large_radius > 16U || large_chance > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->cave_small_radius = small_radius;
    this->cave_large_radius = large_radius;
    this->cave_large_chance_percent = large_chance;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_cave_entrances(
    uint32_t chance, uint32_t radius) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_cave_entrances");
    if (chance > 100U || radius == 0U || radius > 8U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->cave_entrance_chance_percent = chance;
    this->cave_entrance_radius = radius;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_underground_structure_config::set_cavern_rooms(
    ft_bool enabled, uint32_t chance, uint32_t radius) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_underground_structure_config::set_cavern_rooms");
    if (enabled == FT_FALSE)
    {
        this->enable_cavern_rooms = FT_FALSE;
        this->cavern_room_chance_percent = 0U;
        this->cavern_room_radius = 0U;
        return (FT_ERR_SUCCESS);
    }
    if (chance > 100U || radius < 5U || radius > 32U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->enable_cavern_rooms = enabled;
    this->cavern_room_chance_percent = chance;
    this->cavern_room_radius = radius;
    return (FT_ERR_SUCCESS);
}

voxel_fluid_config::voxel_fluid_config() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED),
      enable_rivers(FT_FALSE), enable_lakes(FT_FALSE),
      enable_underground_lakes(FT_FALSE), river_noise_scale(0),
      river_width(0), surface_river_depth(0U), lake_noise_scale(0),
      lake_chance_percent(0U), surface_lake_depth(0U),
      underground_lake_chance_percent(0U), underground_lake_minimum_y(0),
      underground_lake_maximum_y(0), underground_lake_depth(0U),
      underground_lake_floor_thickness(0U), underground_lake_roof_thickness(0U)
{
    return ;
}

voxel_fluid_config::~voxel_fluid_config() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_fluid_config::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_fluid_config::initialize",
            "called while object is already initialised");
    this->enable_rivers = FT_FALSE;
    this->enable_lakes = FT_FALSE;
    this->enable_underground_lakes = FT_FALSE;
    this->river_noise_scale = 0;
    this->river_width = 0;
    this->surface_river_depth = 1U;
    this->lake_noise_scale = 0;
    this->lake_chance_percent = 0U;
    this->surface_lake_depth = 1U;
    this->underground_lake_chance_percent = 0U;
    this->underground_lake_minimum_y = 0;
    this->underground_lake_maximum_y = 0;
    this->underground_lake_depth = 0U;
    this->underground_lake_floor_thickness = 0U;
    this->underground_lake_roof_thickness = 0U;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::initialize(
    const voxel_fluid_config &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_fluid_config::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->enable_rivers = other.enable_rivers;
    this->enable_lakes = other.enable_lakes;
    this->enable_underground_lakes = other.enable_underground_lakes;
    this->river_noise_scale = other.river_noise_scale;
    this->river_width = other.river_width;
    this->surface_river_depth = other.surface_river_depth;
    this->lake_noise_scale = other.lake_noise_scale;
    this->lake_chance_percent = other.lake_chance_percent;
    this->surface_lake_depth = other.surface_lake_depth;
    this->underground_lake_chance_percent = other.underground_lake_chance_percent;
    this->underground_lake_minimum_y = other.underground_lake_minimum_y;
    this->underground_lake_maximum_y = other.underground_lake_maximum_y;
    this->underground_lake_depth = other.underground_lake_depth;
    this->underground_lake_floor_thickness = other.underground_lake_floor_thickness;
    this->underground_lake_roof_thickness = other.underground_lake_roof_thickness;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_fluid_config::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->enable_rivers = FT_FALSE;
    this->enable_lakes = FT_FALSE;
    this->enable_underground_lakes = FT_FALSE;
    this->river_noise_scale = 0;
    this->river_width = 0;
    this->surface_river_depth = 0U;
    this->lake_noise_scale = 0;
    this->lake_chance_percent = 0U;
    this->surface_lake_depth = 0U;
    this->underground_lake_chance_percent = 0U;
    this->underground_lake_minimum_y = 0;
    this->underground_lake_maximum_y = 0;
    this->underground_lake_depth = 0U;
    this->underground_lake_floor_thickness = 0U;
    this->underground_lake_roof_thickness = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_fluid_config::move(voxel_fluid_config &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_fluid_config::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_fluid_config::set_enabled(ft_bool rivers,
    ft_bool lakes) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_enabled");
    if ((rivers != FT_FALSE && rivers != FT_TRUE)
        || (lakes != FT_FALSE && lakes != FT_TRUE))
        return (FT_ERR_INVALID_ARGUMENT);
    this->enable_rivers = rivers;
    this->enable_lakes = lakes;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::set_underground_lakes_enabled(ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_underground_lakes_enabled");
    if (enabled != FT_FALSE && enabled != FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    this->enable_underground_lakes = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::set_river_settings(int32_t scale,
    int32_t width) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_river_settings");
    if (scale <= 0 || width < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->river_noise_scale = scale;
    this->river_width = width;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::set_lake_settings(int32_t scale,
    uint32_t chance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_lake_settings");
    if (scale <= 0 || chance > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->lake_noise_scale = scale;
    this->lake_chance_percent = chance;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::set_surface_water_depths(
    uint32_t river_depth, uint32_t lake_depth) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_surface_water_depths");
    if (river_depth == 0U || river_depth > 16U
        || lake_depth == 0U || lake_depth > 16U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->surface_river_depth = river_depth;
    this->surface_lake_depth = lake_depth;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_fluid_config::set_underground_lake_settings(uint32_t chance,
    int32_t minimum_y, int32_t maximum_y, uint32_t depth,
    uint32_t floor_thickness, uint32_t roof_thickness) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_fluid_config::set_underground_lake_settings");
    if (chance > 100U || minimum_y < 1 || maximum_y < minimum_y
        || maximum_y >= GAME_VOXEL_CHUNK_HEIGHT || depth == 0U
        || depth > 8U || floor_thickness == 0U || roof_thickness == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (maximum_y - minimum_y + 1 < static_cast<int32_t>(depth))
        return (FT_ERR_INVALID_ARGUMENT);
    this->underground_lake_chance_percent = chance;
    this->underground_lake_minimum_y = minimum_y;
    this->underground_lake_maximum_y = maximum_y;
    this->underground_lake_depth = depth;
    this->underground_lake_floor_thickness = floor_thickness;
    this->underground_lake_roof_thickness = roof_thickness;
    return (FT_ERR_SUCCESS);
}

voxel_layer_config::voxel_layer_config() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED),
      enable_beaches(FT_FALSE), enable_snow_caps(FT_FALSE), beach_depth(0U),
      underwater_depth(0U), snow_cap_depth(0U), snow_cap_minimum_height(0),
      beach_block_id(0U), underwater_block_id(0U), snow_cap_block_id(0U)
{
    return ;
}

voxel_layer_config::~voxel_layer_config() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_layer_config::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_layer_config::initialize",
            "called while object is already initialised");
    this->enable_beaches = FT_FALSE;
    this->enable_snow_caps = FT_FALSE;
    this->beach_depth = 0U;
    this->underwater_depth = 0U;
    this->snow_cap_depth = 0U;
    this->snow_cap_minimum_height = 0;
    this->beach_block_id = 0U;
    this->underwater_block_id = 0U;
    this->snow_cap_block_id = 0U;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_layer_config::initialize(
    const voxel_layer_config &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_layer_config::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->enable_beaches = other.enable_beaches;
    this->enable_snow_caps = other.enable_snow_caps;
    this->beach_depth = other.beach_depth;
    this->underwater_depth = other.underwater_depth;
    this->snow_cap_depth = other.snow_cap_depth;
    this->snow_cap_minimum_height = other.snow_cap_minimum_height;
    this->beach_block_id = other.beach_block_id;
    this->underwater_block_id = other.underwater_block_id;
    this->snow_cap_block_id = other.snow_cap_block_id;
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_layer_config::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    this->enable_beaches = FT_FALSE;
    this->enable_snow_caps = FT_FALSE;
    this->beach_depth = 0U;
    this->underwater_depth = 0U;
    this->snow_cap_depth = 0U;
    this->snow_cap_minimum_height = 0;
    this->beach_block_id = 0U;
    this->underwater_block_id = 0U;
    this->snow_cap_block_id = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_layer_config::move(voxel_layer_config &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_layer_config::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t voxel_layer_config::set_enabled(ft_bool beaches,
    ft_bool snow_caps) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_layer_config::set_enabled");
    this->enable_beaches = beaches;
    this->enable_snow_caps = snow_caps;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_layer_config::set_depths(uint32_t beach,
    uint32_t underwater, uint32_t snow) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_layer_config::set_depths");
    this->beach_depth = beach;
    this->underwater_depth = underwater;
    this->snow_cap_depth = snow;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_layer_config::set_snowline(
    int32_t minimum_height_value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_layer_config::set_snowline");
    if (minimum_height_value < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->snow_cap_minimum_height = minimum_height_value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_layer_config::set_block_palette(uint32_t beach,
    uint32_t underwater, uint32_t snow) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_layer_config::set_block_palette");
    this->beach_block_id = beach;
    this->underwater_block_id = underwater;
    this->snow_cap_block_id = snow;
    return (FT_ERR_SUCCESS);
}

static void voxel_abort_unknown_block_id(uint32_t block_id,
    const char *method_name) noexcept
{
    char decimal_buffer[10];
    ft_size_t digit_count;
    int32_t write_error;

    write_error = errno_write_stderr("voxel error: method=");
    if (write_error != FT_ERR_SUCCESS)
    {
        su_abort();
        return ;
    }
    write_error = errno_write_stderr(method_name);
    if (write_error != FT_ERR_SUCCESS)
    {
        su_abort();
        return ;
    }
    write_error = errno_write_stderr(" unknown block id=");
    if (write_error != FT_ERR_SUCCESS)
    {
        su_abort();
        return ;
    }
    if (block_id == 0U)
    {
        if (errno_write_stderr("0") != FT_ERR_SUCCESS)
        {
            su_abort();
            return ;
        }
    }
    else
    {
        digit_count = 0;
        while (block_id > 0U && digit_count < sizeof(decimal_buffer))
        {
            decimal_buffer[digit_count] = static_cast<char>('0'
                + (block_id % 10U));
            block_id /= 10U;
            digit_count++;
        }
        while (digit_count > 0U)
        {
            digit_count--;
            if (su_write(2, &decimal_buffer[digit_count], 1U) != 1)
            {
                su_abort();
                return ;
            }
        }
    }
    if (errno_write_stderr("\n") != FT_ERR_SUCCESS)
    {
        su_abort();
        return ;
    }
    su_abort();
    return ;
}

static constexpr voxel_block_metadata VOXEL_BLOCK_REGISTRY[] =
{
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 255U, FT_FALSE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 5U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 6U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 8U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 50U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 5U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 8U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 8U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 6U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, 2U, FT_TRUE},
    {FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 5U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 5U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, FT_TRUE, 4U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, 0U, FT_TRUE,
        FT_FALSE, FT_FALSE, 15U, 1U},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, 0U, FT_TRUE,
        FT_FALSE, FT_FALSE, 15U, 1U},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 1U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 1U, FT_TRUE},
    /* oak planks, cobblestone, glass, torch, hay bale, dirt path */
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 3U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 4U, FT_TRUE},
    {FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, 1U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, FT_TRUE, FT_FALSE, 0U, FT_TRUE,
        FT_FALSE, FT_FALSE, 14U, 0U},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE},
    /* oak, birch and pine saplings */
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_FALSE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    /* flowing water, levels 6 to 1 */
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, FT_FALSE, 0U, FT_TRUE},
    /* flowing lava, levels 2 and 1 */
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, 0U, FT_TRUE,
        FT_FALSE, FT_FALSE, 15U, 1U},
    {FT_FALSE, FT_TRUE, FT_TRUE, FT_TRUE, FT_TRUE, FT_FALSE, 0U, FT_TRUE,
        FT_FALSE, FT_FALSE, 15U, 1U},
    /* bookshelf */
    {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE, FT_TRUE, 2U, FT_TRUE}
};

static_assert(sizeof(VOXEL_BLOCK_REGISTRY)
        / sizeof(VOXEL_BLOCK_REGISTRY[0])
        == static_cast<uint32_t>(VOXEL_BUILTIN_BLOCK_COUNT),
    "voxel metadata must cover every built-in block ID");

static constexpr ft_bool voxel_builtin_can_host_ore_legacy(uint32_t block_id) noexcept
{
    return (block_id == VOXEL_GENERATOR_STONE_BLOCK
        || block_id == VOXEL_GENERATOR_GRANITE_BLOCK
        || block_id == VOXEL_GENERATOR_ANDESITE_BLOCK
        || block_id == VOXEL_GENERATOR_DIORITE_BLOCK
        || block_id == VOXEL_GENERATOR_LIMESTONE_BLOCK
        || block_id == VOXEL_GENERATOR_BASALT_BLOCK);
}

static constexpr ft_bool voxel_builtin_is_ore_legacy(uint32_t block_id) noexcept
{
    return (block_id == VOXEL_GENERATOR_COAL_ORE_BLOCK
        || block_id == VOXEL_GENERATOR_IRON_ORE_BLOCK
        || block_id == VOXEL_GENERATOR_GOLD_ORE_BLOCK
        || block_id == VOXEL_GENERATOR_DIAMOND_ORE_BLOCK
        || block_id == VOXEL_GENERATOR_EMERALD_ORE_BLOCK
        || block_id == VOXEL_GENERATOR_COPPER_ORE_BLOCK);
}

static constexpr uint8_t VOXEL_ORE_HOST_FLAG = 1U;
static constexpr uint8_t VOXEL_ORE_FLAG = 2U;

static constexpr std::array<uint8_t, VOXEL_BUILTIN_BLOCK_COUNT>
voxel_make_builtin_ore_flags() noexcept
{
    std::array<uint8_t, VOXEL_BUILTIN_BLOCK_COUNT> flags{};
    uint32_t block_id = 0U;
    while (block_id < VOXEL_BUILTIN_BLOCK_COUNT)
    {
        const voxel_block_metadata &metadata = VOXEL_BLOCK_REGISTRY[block_id];
        if (metadata.can_host_ore == FT_TRUE || voxel_builtin_can_host_ore_legacy(block_id))
            flags[block_id] |= VOXEL_ORE_HOST_FLAG;
        if (metadata.is_ore == FT_TRUE || voxel_builtin_is_ore_legacy(block_id))
            flags[block_id] |= VOXEL_ORE_FLAG;
        ++block_id;
    }
    return (flags);
}

static constexpr auto VOXEL_BUILTIN_ORE_FLAGS = voxel_make_builtin_ore_flags();

static const voxel_tree_template_block VOXEL_SMALL_OAK_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_PINE_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {-1, 3, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 3, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 3, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 3, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 3, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 3, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 3, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 3, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_CACTUS_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_CACTUS_BLOCK}
};

static const voxel_tree_template_block VOXEL_LARGE_OAK_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-2, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_LARGE_OAK_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-2, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_LARGE_PINE_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 6, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 6, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 6, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 6, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_LARGE_PINE_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {-1, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 8, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

template <ft_size_t BlockCount>
static constexpr voxel_tree_template voxel_builtin_tree_template(
    const voxel_tree_template_block (&blocks)[BlockCount]) noexcept
{
    static_assert(BlockCount <= VOXEL_MAX_TREE_TEMPLATE_BLOCKS,
        "Built-in tree template exceeds owned capacity");
    return (voxel_tree_template{blocks, static_cast<uint32_t>(BlockCount)});
}

static constexpr voxel_tree_template VOXEL_SMALL_OAK_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_SMALL_OAK_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_SMALL_PINE_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_SMALL_PINE_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_SMALL_CACTUS_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_SMALL_CACTUS_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_LARGE_OAK_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_LARGE_OAK_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_LARGE_OAK_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_LARGE_OAK_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_LARGE_PINE_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_LARGE_PINE_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_LARGE_PINE_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_LARGE_PINE_TREE_BLOCKS_VARIANT_1);

/* Biome trees added with the canyon, swamp, sequoia, savanna and island
 * biomes. Templates are capped at 32 blocks, so these are small silhouettes. */
static const voxel_tree_template_block VOXEL_ACACIA_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {-1, 6, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-2, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-2, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-2, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 6, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 7, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 7, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 7, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 7, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_ACACIA_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_BIRCH_LOG_BLOCK},
    {0, 5, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 5, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 5, -2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 5, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 5, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 5, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {3, 5, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 5, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {3, 5, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {-1, 5, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 5, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 5, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {3, 5, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 5, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 5, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 5, 2, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {2, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, 1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK},
    {1, 6, -1, VOXEL_GENERATOR_BIRCH_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_REDWOOD_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 8, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 9, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 10, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 11, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 12, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 13, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {1, 7, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 7, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 7, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 7, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 9, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 9, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 9, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 9, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 11, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 11, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 11, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 11, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 13, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 13, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 13, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 13, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 14, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_REDWOOD_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 8, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 9, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 10, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 11, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 12, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 13, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 14, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 15, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 16, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {1, 10, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 10, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 10, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 10, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 12, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 12, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 12, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 12, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 14, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 14, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 14, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 14, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 17, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SWAMP_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-2, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 5, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-2, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SWAMP_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 0, 1, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 0, -1, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-2, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-2, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_PALM_TREE_BLOCKS[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 5, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 6, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {1, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {3, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 7, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 7, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 7, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 7, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {4, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 6, 3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 6, -3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 8, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_PALM_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 5, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 6, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-2, 7, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 7, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 7, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 7, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 7, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-3, 6, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 6, 3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 6, -3, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 8, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static constexpr voxel_tree_template VOXEL_ACACIA_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_ACACIA_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_ACACIA_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_ACACIA_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_REDWOOD_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_REDWOOD_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_REDWOOD_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_REDWOOD_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_SWAMP_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_SWAMP_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_SWAMP_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_SWAMP_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_PALM_TREE_TEMPLATE =
    voxel_builtin_tree_template(VOXEL_PALM_TREE_BLOCKS);

static constexpr voxel_tree_template VOXEL_PALM_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_PALM_TREE_BLOCKS_VARIANT_1);

static const voxel_tree_template_block VOXEL_SMALL_OAK_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-2, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, -2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 2, 2, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 2, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {2, 2, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_OAK_TREE_BLOCKS_VARIANT_2[] =
{
    {0, 0, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_OAK_LOG_BLOCK},
    {-1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 3, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_OAK_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_OAK_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_PINE_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {-1, 3, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 3, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 3, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 3, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_PINE_TREE_BLOCKS_VARIANT_2[] =
{
    {0, 0, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 4, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {0, 5, 0, VOXEL_GENERATOR_PINE_LOG_BLOCK},
    {-1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {1, 4, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, -1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 4, 1, VOXEL_GENERATOR_PINE_LEAVES_BLOCK},
    {0, 6, 0, VOXEL_GENERATOR_PINE_LEAVES_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_CACTUS_TREE_BLOCKS_VARIANT_1[] =
{
    {0, 0, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {1, 2, 0, VOXEL_GENERATOR_CACTUS_BLOCK}
};

static const voxel_tree_template_block VOXEL_SMALL_CACTUS_TREE_BLOCKS_VARIANT_2[] =
{
    {0, 0, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 1, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 2, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {0, 3, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {-1, 1, 0, VOXEL_GENERATOR_CACTUS_BLOCK},
    {1, 2, 0, VOXEL_GENERATOR_CACTUS_BLOCK}
};

static constexpr voxel_tree_template VOXEL_SMALL_OAK_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_SMALL_OAK_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_SMALL_OAK_TREE_TEMPLATE_VARIANT_2 =
    voxel_builtin_tree_template(VOXEL_SMALL_OAK_TREE_BLOCKS_VARIANT_2);

static constexpr voxel_tree_template VOXEL_SMALL_PINE_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_SMALL_PINE_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_SMALL_PINE_TREE_TEMPLATE_VARIANT_2 =
    voxel_builtin_tree_template(VOXEL_SMALL_PINE_TREE_BLOCKS_VARIANT_2);

static constexpr voxel_tree_template VOXEL_SMALL_CACTUS_TREE_TEMPLATE_VARIANT_1 =
    voxel_builtin_tree_template(VOXEL_SMALL_CACTUS_TREE_BLOCKS_VARIANT_1);

static constexpr voxel_tree_template VOXEL_SMALL_CACTUS_TREE_TEMPLATE_VARIANT_2 =
    voxel_builtin_tree_template(VOXEL_SMALL_CACTUS_TREE_BLOCKS_VARIANT_2);

uint64_t voxel_seed_value(const char *seed_string) noexcept
{
    return (static_cast<uint64_t>(rng_seed_value(seed_string)));
}

static constexpr uint64_t VOXEL_NOISE_X_MULTIPLIER = UINT64_C(0x9E3779B97F4A7C15);
static constexpr uint64_t VOXEL_NOISE_Z_MULTIPLIER = UINT64_C(0xBF58476D1CE4E5B9);

uint64_t voxel_feature_seed(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, uint64_t salt) noexcept
{
    uint64_t feature_seed;

    feature_seed = voxel_mix_u64(seed_value ^ salt
        ^ (static_cast<uint64_t>(static_cast<int64_t>(world_block_x))
            * VOXEL_NOISE_X_MULTIPLIER)
        ^ (static_cast<uint64_t>(static_cast<int64_t>(world_block_z))
            * VOXEL_NOISE_Z_MULTIPLIER));
    return (feature_seed);
}

static double voxel_signed_unit_noise_from_key(uint64_t key) noexcept
{
    const uint64_t mixed_value = voxel_mix_u64(voxel_mix_u64(key));
    return (static_cast<double>(mixed_value >> 11)
        * (1.0 / 9007199254740992.0) * 2.0 - 1.0);
}

double voxel_signed_unit_noise(uint64_t seed_value, int32_t grid_x,
    int32_t grid_z) noexcept
{
    return (voxel_signed_unit_noise_from_key(seed_value
        ^ (static_cast<uint64_t>(grid_x) * VOXEL_NOISE_X_MULTIPLIER)
        ^ (static_cast<uint64_t>(grid_z) * VOXEL_NOISE_Z_MULTIPLIER)));
}

double voxel_value_noise(uint64_t seed_value, int32_t world_block_x,
    int32_t world_block_z, int32_t scale) noexcept
{
    int32_t grid_x = world_block_x / scale;
    int32_t grid_z = world_block_z / scale;
    int32_t local_x = world_block_x % scale;
    int32_t local_z = world_block_z % scale;
    if (local_x < 0)
    {
        --grid_x;
        local_x += scale;
    }
    if (local_z < 0)
    {
        --grid_z;
        local_z += scale;
    }
    const double smooth_x = voxel_smooth_factor(static_cast<double>(local_x) / scale);
    const double smooth_z = voxel_smooth_factor(static_cast<double>(local_z) / scale);
    // Step the unsigned products to share work between corners without overflowing grid indices.
    const uint64_t left = static_cast<uint64_t>(grid_x) * VOXEL_NOISE_X_MULTIPLIER;
    const uint64_t right = left + VOXEL_NOISE_X_MULTIPLIER;
    const uint64_t grid_z_product = static_cast<uint64_t>(grid_z) * VOXEL_NOISE_Z_MULTIPLIER;
    const uint64_t top = seed_value ^ grid_z_product;
    const uint64_t bottom = seed_value ^ (grid_z_product + VOXEL_NOISE_Z_MULTIPLIER);
    const double noise_top = voxel_lerp(voxel_signed_unit_noise_from_key(top ^ left),
        voxel_signed_unit_noise_from_key(top ^ right), smooth_x);
    const double noise_bottom = voxel_lerp(voxel_signed_unit_noise_from_key(bottom ^ left),
        voxel_signed_unit_noise_from_key(bottom ^ right), smooth_x);
    return (voxel_lerp(noise_top, noise_bottom, smooth_z));
}

voxel_biome voxel_pick_biome(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z,
    int32_t biome_zone_width) noexcept
{
    int32_t biome_zone_x;
    int32_t biome_zone_z;
    int64_t biome_selector;
    const int64_t biome_total = static_cast<int64_t>(VOXEL_BIOME_DEFAULT_COUNT);

    biome_zone_x = voxel_floor_div(world_block_x, biome_zone_width);
    biome_zone_z = voxel_floor_div(world_block_z, biome_zone_width);
    biome_selector = static_cast<int64_t>(seed_value
            % VOXEL_BIOME_DEFAULT_COUNT)
        + static_cast<int64_t>(biome_zone_x)
        + static_cast<int64_t>(biome_zone_z);
    biome_selector %= biome_total;
    if (biome_selector < 0)
        biome_selector += biome_total;
    return (static_cast<voxel_biome>(biome_selector));
}

static uint32_t voxel_pick_biome_with_individual_sizes(
    const voxel_generation_config &config, uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z) noexcept
{
    uint32_t biome_index;
    uint32_t best_biome;
    double best_score;

    best_biome = 0U;
    best_score = 1.0e30;
    biome_index = 0U;
    while (biome_index < config.biome_count
        && biome_index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        const int32_t width = voxel_get_biome_zone_width_for_biome(
            config, seed_value, biome_index);
        const int32_t cell_x = voxel_floor_div(world_block_x, width);
        const int32_t cell_z = voxel_floor_div(world_block_z, width);
        const int64_t local_x = world_block_x - static_cast<int64_t>(cell_x) * width;
        const int64_t local_z = world_block_z - static_cast<int64_t>(cell_z) * width;
        const uint64_t site_seed_x = seed_value ^ UINT64_C(0xA24BAED4963EE407)
            ^ ((biome_index + 1U) * UINT64_C(0xD6E8FEB86659FD93));
        const uint64_t site_seed_z = seed_value ^ UINT64_C(0x9FB21C651E98DF25)
            ^ ((biome_index + 1U) * UINT64_C(0x94D049BB133111EB));
        const uint64_t tie_seed = seed_value ^ UINT64_C(0xC6BC279692B5CC83);
        const uint64_t tie_offset_x = biome_index * VOXEL_NOISE_X_MULTIPLIER;
        const uint64_t tie_offset_z = biome_index * VOXEL_NOISE_Z_MULTIPLIER;
        const double normaliser = static_cast<double>(width) * static_cast<double>(width);
        const uint64_t first_product_x = static_cast<uint64_t>(cell_x - 1)
            * VOXEL_NOISE_X_MULTIPLIER;
        uint64_t product_z = static_cast<uint64_t>(cell_z - 1) * VOXEL_NOISE_Z_MULTIPLIER;
        // Use local distances so a neighboring site can extend past the world coordinate limit.
        int64_t center_distance_z = local_z + width - width / 2;
        int32_t neighbour_z = -1;
        while (neighbour_z <= 1)
        {
            uint64_t product_x = first_product_x;
            int64_t center_distance_x = local_x + width - width / 2;
            int32_t neighbour_x = -1;
            while (neighbour_x <= 1)
            {
                const uint64_t site_key = product_x ^ product_z;
                const int32_t jitter_x = static_cast<int32_t>(voxel_signed_unit_noise_from_key(
                    site_seed_x ^ site_key) * static_cast<double>(width) * 0.35);
                const int32_t jitter_z = static_cast<int32_t>(voxel_signed_unit_noise_from_key(
                    site_seed_z ^ site_key) * static_cast<double>(width) * 0.35);
                const double distance_x = static_cast<double>(center_distance_x - jitter_x);
                const double distance_z = static_cast<double>(center_distance_z - jitter_z);
                const double tie_break = (voxel_signed_unit_noise_from_key(tie_seed
                    ^ (product_x + tie_offset_x) ^ (product_z - tie_offset_z)) + 1.0) * 1.0e-6;
                const double score = ((distance_x * distance_x)
                    + (distance_z * distance_z)) / normaliser + tie_break;
                if (score < best_score)
                {
                    best_score = score;
                    best_biome = biome_index;
                }
                product_x += VOXEL_NOISE_X_MULTIPLIER;
                center_distance_x -= width;
                neighbour_x += 1;
            }
            product_z += VOXEL_NOISE_Z_MULTIPLIER;
            center_distance_z -= width;
            neighbour_z += 1;
        }
        biome_index += 1U;
    }
    return (best_biome);
}

uint32_t voxel_surface_block_for_biome(voxel_biome biome) noexcept
{
    if (biome == VOXEL_BIOME_CANYON)
        return (VOXEL_GENERATOR_CANYON_ROCK_BLOCK);
    if (biome == VOXEL_BIOME_SWAMP)
        return (VOXEL_GENERATOR_MUD_BLOCK);
    if (biome == VOXEL_BIOME_SEQUOIA_FOREST)
        return (VOXEL_GENERATOR_PODZOL_BLOCK);
    if (biome == VOXEL_BIOME_SAVANNA)
        return (VOXEL_GENERATOR_COARSE_DIRT_BLOCK);
    if (biome == VOXEL_BIOME_DESERT)
        return (VOXEL_GENERATOR_SAND_BLOCK);
    if (biome == VOXEL_BIOME_SNOW)
        return (VOXEL_GENERATOR_SNOW_BLOCK);
    if (biome == VOXEL_BIOME_MOUNTAINS)
        return (VOXEL_GENERATOR_SLATE_BLOCK);
    return (VOXEL_GENERATOR_GRASS_BLOCK);
}

uint32_t voxel_subsurface_block_for_biome(voxel_biome biome) noexcept
{
    if (biome == VOXEL_BIOME_CANYON)
        return (VOXEL_GENERATOR_CANYON_ROCK_BLOCK);
    if (biome == VOXEL_BIOME_SWAMP)
        return (VOXEL_GENERATOR_CLAY_BLOCK);
    if (biome == VOXEL_BIOME_ISLAND)
        return (VOXEL_GENERATOR_SAND_BLOCK);
    if (biome == VOXEL_BIOME_DESERT)
        return (VOXEL_GENERATOR_CANYON_ROCK_BLOCK);
    if (biome == VOXEL_BIOME_SNOW)
        return (VOXEL_GENERATOR_PERMAFROST_BLOCK);
    if (biome == VOXEL_BIOME_MOUNTAINS)
        return (VOXEL_GENERATOR_ANDESITE_BLOCK);
    return (VOXEL_GENERATOR_DIRT_BLOCK);
}

uint32_t voxel_deep_block_for_biome(voxel_biome biome) noexcept
{
    if (biome == VOXEL_BIOME_CANYON)
        return (VOXEL_GENERATOR_LIMESTONE_BLOCK);
    if (biome == VOXEL_BIOME_MOUNTAINS)
        return (VOXEL_GENERATOR_BASALT_BLOCK);
    if (biome == VOXEL_BIOME_DESERT)
        return (VOXEL_GENERATOR_LIMESTONE_BLOCK);
    if (biome == VOXEL_BIOME_SNOW)
        return (VOXEL_GENERATOR_FROZEN_STONE_BLOCK);
    if (biome == VOXEL_BIOME_HILLS)
        return (VOXEL_GENERATOR_GRANITE_BLOCK);
    return (VOXEL_GENERATOR_STONE_BLOCK);
}

ft_bool voxel_biome_has_shrubs(voxel_biome biome) noexcept
{
    if (biome == VOXEL_BIOME_CANYON || biome == VOXEL_BIOME_SWAMP
        || biome == VOXEL_BIOME_SEQUOIA_FOREST
        || biome == VOXEL_BIOME_SAVANNA || biome == VOXEL_BIOME_ISLAND)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_PLAINS)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_HILLS)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_DESERT)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_biome_has_trees(voxel_biome biome) noexcept
{
    if (biome == VOXEL_BIOME_CANYON || biome == VOXEL_BIOME_SWAMP
        || biome == VOXEL_BIOME_SEQUOIA_FOREST
        || biome == VOXEL_BIOME_SAVANNA || biome == VOXEL_BIOME_ISLAND)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_PLAINS)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_HILLS)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_DESERT)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_SNOW)
        return (FT_TRUE);
    if (biome == VOXEL_BIOME_MOUNTAINS)
        return (FT_TRUE);
    return (FT_FALSE);
}

static uint32_t voxel_normalise_tree_variant(uint32_t variant_index,
    uint32_t variant_count) noexcept
{
    if (variant_count == 0U)
        return (0U);
    return (variant_index % variant_count);
}

const voxel_block_metadata &voxel_get_block_metadata(uint32_t block_id)
    noexcept
{
    if (block_id < static_cast<uint32_t>(VOXEL_BUILTIN_BLOCK_COUNT))
        return (VOXEL_BLOCK_REGISTRY[block_id]);
    const voxel_block_metadata *runtime_metadata =
        voxel_runtime_find_block_metadata(block_id);
    if (runtime_metadata != ft_nullptr)
        return (*runtime_metadata);
    voxel_abort_unknown_block_id(block_id, "voxel_get_block_metadata");
    return (VOXEL_BLOCK_REGISTRY[GAME_VOXEL_AIR_BLOCK]);
}

ft_bool voxel_block_is_known(uint32_t block_id) noexcept
{
    if (block_id < static_cast<uint32_t>(VOXEL_BUILTIN_BLOCK_COUNT))
        return (FT_TRUE);
    return (voxel_runtime_block_is_known(block_id));
}

ft_bool voxel_block_is_solid(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).solid);
}

ft_bool voxel_block_is_transparent(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).transparent);
}

ft_bool voxel_block_is_liquid(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).liquid);
}

ft_bool voxel_block_is_fluid_source(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_WATER_BLOCK_ID
        || block_id == VOXEL_GENERATOR_LAVA_BLOCK_ID)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_flowing_fluid(uint32_t block_id) noexcept
{
    if (voxel_block_is_flowing_water(block_id) == FT_TRUE
        || voxel_block_is_flowing_lava(block_id) == FT_TRUE)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_flowing_water(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_FLOWING_WATER_BLOCK_ID
        || (block_id >= VOXEL_GENERATOR_FLOWING_WATER_6_BLOCK
            && block_id <= VOXEL_GENERATOR_FLOWING_WATER_1_BLOCK))
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_flowing_lava(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_FLOWING_LAVA_BLOCK_ID
        || block_id == VOXEL_GENERATOR_FLOWING_LAVA_2_BLOCK
        || block_id == VOXEL_GENERATOR_FLOWING_LAVA_1_BLOCK)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_water_fluid(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_WATER_BLOCK_ID
        || voxel_block_is_flowing_water(block_id) == FT_TRUE)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_lava_fluid(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_LAVA_BLOCK_ID
        || voxel_block_is_flowing_lava(block_id) == FT_TRUE)
        return (FT_TRUE);
    return (FT_FALSE);
}

uint32_t voxel_fluid_level(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_WATER_BLOCK_ID)
        return (VOXEL_WATER_SOURCE_LEVEL);
    if (block_id == VOXEL_GENERATOR_FLOWING_WATER_BLOCK_ID)
        return (VOXEL_WATER_FLOW_LEVEL_MAXIMUM);
    if (block_id >= VOXEL_GENERATOR_FLOWING_WATER_6_BLOCK
        && block_id <= VOXEL_GENERATOR_FLOWING_WATER_1_BLOCK)
        return (VOXEL_WATER_FLOW_LEVEL_MAXIMUM - 1U
            - (block_id - VOXEL_GENERATOR_FLOWING_WATER_6_BLOCK));
    if (block_id == VOXEL_GENERATOR_LAVA_BLOCK_ID)
        return (VOXEL_LAVA_SOURCE_LEVEL);
    if (block_id == VOXEL_GENERATOR_FLOWING_LAVA_BLOCK_ID)
        return (VOXEL_LAVA_FLOW_LEVEL_MAXIMUM);
    if (block_id == VOXEL_GENERATOR_FLOWING_LAVA_2_BLOCK)
        return (2U);
    if (block_id == VOXEL_GENERATOR_FLOWING_LAVA_1_BLOCK)
        return (1U);
    return (0U);
}

uint32_t voxel_flowing_water_for_level(uint32_t level) noexcept
{
    if (level >= VOXEL_WATER_FLOW_LEVEL_MAXIMUM)
        return (VOXEL_GENERATOR_FLOWING_WATER_BLOCK_ID);
    if (level == 0U)
        return (GAME_VOXEL_AIR_BLOCK);
    return (VOXEL_GENERATOR_FLOWING_WATER_6_BLOCK
        + (VOXEL_WATER_FLOW_LEVEL_MAXIMUM - 1U - level));
}

uint32_t voxel_flowing_lava_for_level(uint32_t level) noexcept
{
    if (level >= VOXEL_LAVA_FLOW_LEVEL_MAXIMUM)
        return (VOXEL_GENERATOR_FLOWING_LAVA_BLOCK_ID);
    if (level == 2U)
        return (VOXEL_GENERATOR_FLOWING_LAVA_2_BLOCK);
    if (level == 1U)
        return (VOXEL_GENERATOR_FLOWING_LAVA_1_BLOCK);
    return (GAME_VOXEL_AIR_BLOCK);
}

ft_bool voxel_block_is_cross_plant(uint32_t block_id) noexcept
{
    if (block_id == VOXEL_GENERATOR_SHRUB_BLOCK
        || block_id == VOXEL_GENERATOR_RED_FLOWER_BLOCK
        || block_id == VOXEL_GENERATOR_YELLOW_FLOWER_BLOCK
        || block_id == VOXEL_GENERATOR_TALL_GRASS_BLOCK
        || block_id == VOXEL_GENERATOR_FERN_BLOCK
        || block_id == VOXEL_GENERATOR_DEAD_BUSH_BLOCK
        || block_id == VOXEL_GENERATOR_RED_MUSHROOM_BLOCK
        || block_id == VOXEL_GENERATOR_BROWN_MUSHROOM_BLOCK
        || block_id == VOXEL_GENERATOR_SEAGRASS_BLOCK
        || block_id == VOXEL_GENERATOR_WHEAT_CROP_IMMATURE_BLOCK
        || block_id == VOXEL_GENERATOR_WHEAT_CROP_MATURE_BLOCK
        || block_id == VOXEL_GENERATOR_PAPER_REED_BLOCK
        || block_id == VOXEL_GENERATOR_PAPER_REED_IMMATURE_BLOCK
        || block_id == VOXEL_GENERATOR_TORCH_BLOCK
        || block_id == VOXEL_GENERATOR_SAPLING_OAK_BLOCK
        || block_id == VOXEL_GENERATOR_SAPLING_BIRCH_BLOCK
        || block_id == VOXEL_GENERATOR_SAPLING_PINE_BLOCK)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool voxel_block_is_replaceable(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).replaceable);
}

ft_bool voxel_block_can_host_ore(uint32_t block_id) noexcept
{
    if (block_id < VOXEL_BUILTIN_BLOCK_COUNT)
        return ((VOXEL_BUILTIN_ORE_FLAGS[block_id] & VOXEL_ORE_HOST_FLAG) != 0U);
    return (voxel_get_block_metadata(block_id).can_host_ore == FT_TRUE);
}

int32_t voxel_get_biome_zone_width(
    const voxel_generation_config &config, uint64_t seed_value) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_get_biome_zone_width");
    int64_t range;

    if (config.enable_biome_size_control == FT_FALSE
        || config.biome_size_min < VOXEL_BIOME_SIZE_MINIMUM
        || config.biome_size_max < config.biome_size_min)
        return (VOXEL_BIOME_ZONE_WIDTH);
    range = static_cast<int64_t>(config.biome_size_max)
        - static_cast<int64_t>(config.biome_size_min) + 1;
    if (range <= 1)
        return (config.biome_size_min);
    return (config.biome_size_min + static_cast<int32_t>(seed_value
        % static_cast<uint64_t>(range)));
}

int32_t voxel_get_biome_zone_width_for_biome(
    const voxel_generation_config &config, uint64_t seed_value,
    uint32_t biome_index) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_get_biome_zone_width_for_biome");
    int32_t minimum_size;
    int32_t maximum_size;
    int64_t range;

    if (config.enable_biome_size_control == FT_FALSE
        || biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (VOXEL_BIOME_ZONE_WIDTH);
    minimum_size = config.biome_size_min;
    maximum_size = config.biome_size_max;
    if (config.biome_size_override_enabled[biome_index] == FT_TRUE)
    {
        minimum_size = config.biome_size_min_by_biome[biome_index];
        maximum_size = config.biome_size_max_by_biome[biome_index];
    }
    if (minimum_size < VOXEL_BIOME_SIZE_MINIMUM
        || maximum_size < minimum_size)
        return (VOXEL_BIOME_ZONE_WIDTH);
    range = static_cast<int64_t>(maximum_size)
        - static_cast<int64_t>(minimum_size) + 1;
    if (range <= 1)
        return (minimum_size);
    return (minimum_size + static_cast<int32_t>((seed_value
        ^ (UINT64_C(0x9E3779B97F4A7C15)
            * static_cast<uint64_t>(biome_index + 1U)))
        % static_cast<uint64_t>(range)));
}

ft_bool voxel_block_is_ore(uint32_t block_id) noexcept
{
    if (block_id < VOXEL_BUILTIN_BLOCK_COUNT)
        return ((VOXEL_BUILTIN_ORE_FLAGS[block_id] & VOXEL_ORE_FLAG) != 0U);
    return (voxel_get_block_metadata(block_id).is_ore == FT_TRUE);
}

ft_bool voxel_block_emits_light(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).light_emitting);
}

uint8_t voxel_block_emitted_light_level(uint32_t block_id) noexcept
{
    const voxel_block_metadata &metadata = voxel_get_block_metadata(block_id);
    if (metadata.emitted_light_level > 15U)
        return (15U);
    if (metadata.light_emitting == FT_TRUE && metadata.emitted_light_level == 0U)
        return (15U);
    return (metadata.emitted_light_level);
}

uint8_t voxel_block_light_attenuation(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).light_attenuation);
}

ft_bool voxel_block_occludes_faces(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).occludes_faces);
}

uint32_t voxel_block_hardness(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).hardness);
}

ft_bool voxel_block_is_breakable(uint32_t block_id) noexcept
{
    return (voxel_get_block_metadata(block_id).breakable);
}

const voxel_tree_template &voxel_small_oak_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 3U);
    if (variant_index == 1U)
        return (VOXEL_SMALL_OAK_TREE_TEMPLATE_VARIANT_1);
    if (variant_index == 2U)
        return (VOXEL_SMALL_OAK_TREE_TEMPLATE_VARIANT_2);
    return (VOXEL_SMALL_OAK_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_small_pine_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 3U);
    if (variant_index == 1U)
        return (VOXEL_SMALL_PINE_TREE_TEMPLATE_VARIANT_1);
    if (variant_index == 2U)
        return (VOXEL_SMALL_PINE_TREE_TEMPLATE_VARIANT_2);
    return (VOXEL_SMALL_PINE_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_small_cactus_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 3U);
    if (variant_index == 1U)
        return (VOXEL_SMALL_CACTUS_TREE_TEMPLATE_VARIANT_1);
    if (variant_index == 2U)
        return (VOXEL_SMALL_CACTUS_TREE_TEMPLATE_VARIANT_2);
    return (VOXEL_SMALL_CACTUS_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_small_oak_tree_template(
    uint32_t variant_index) noexcept
{
    return (voxel_small_oak_tree_template_variant(variant_index));
}

const voxel_tree_template &voxel_small_pine_tree_template(
    uint32_t variant_index) noexcept
{
    return (voxel_small_pine_tree_template_variant(variant_index));
}

const voxel_tree_template &voxel_small_cactus_tree_template(
    uint32_t variant_index) noexcept
{
    return (voxel_small_cactus_tree_template_variant(variant_index));
}

const voxel_tree_template &voxel_large_oak_tree_template(
    uint32_t variant_index) noexcept
{
    return (voxel_large_oak_tree_template_variant(variant_index));
}

const voxel_tree_template &voxel_large_pine_tree_template(
    uint32_t variant_index) noexcept
{
    return (voxel_large_pine_tree_template_variant(variant_index));
}

const voxel_tree_template &voxel_large_oak_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_LARGE_OAK_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_LARGE_OAK_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_large_pine_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_LARGE_PINE_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_LARGE_PINE_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_acacia_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_ACACIA_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_ACACIA_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_redwood_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_REDWOOD_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_REDWOOD_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_swamp_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_SWAMP_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_SWAMP_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_palm_tree_template_variant(
    uint32_t variant_index) noexcept
{
    variant_index = voxel_normalise_tree_variant(variant_index, 2U);
    if (variant_index == 1U)
        return (VOXEL_PALM_TREE_TEMPLATE_VARIANT_1);
    return (VOXEL_PALM_TREE_TEMPLATE);
}

const voxel_tree_template &voxel_tree_template_for_biome(
    voxel_biome biome) noexcept
{
    return (voxel_tree_template_for_biome(biome, 0U));
}

const voxel_tree_template &voxel_tree_template_for_biome(
    voxel_biome biome, uint64_t seed_value) noexcept
{
    uint32_t variant_index;

    variant_index = static_cast<uint32_t>(seed_value % 5U);
    if (biome == VOXEL_BIOME_SAVANNA)
    {
        if (variant_index < 3U)
            return (VOXEL_ACACIA_TREE_TEMPLATE);
        return (VOXEL_ACACIA_TREE_TEMPLATE_VARIANT_1);
    }
    if (biome == VOXEL_BIOME_SEQUOIA_FOREST)
    {
        if (variant_index < 3U)
            return (VOXEL_REDWOOD_TREE_TEMPLATE);
        return (VOXEL_REDWOOD_TREE_TEMPLATE_VARIANT_1);
    }
    if (biome == VOXEL_BIOME_SWAMP)
    {
        if (variant_index < 3U)
            return (VOXEL_SWAMP_TREE_TEMPLATE);
        return (VOXEL_SWAMP_TREE_TEMPLATE_VARIANT_1);
    }
    if (biome == VOXEL_BIOME_ISLAND)
    {
        if (variant_index < 3U)
            return (VOXEL_PALM_TREE_TEMPLATE);
        return (VOXEL_PALM_TREE_TEMPLATE_VARIANT_1);
    }
    if (biome == VOXEL_BIOME_CANYON)
        return (voxel_small_cactus_tree_template(variant_index));
    if (biome == VOXEL_BIOME_DESERT)
        return (voxel_small_cactus_tree_template(variant_index));
    if (biome == VOXEL_BIOME_SNOW)
    {
        if (variant_index < 3U)
            return (voxel_small_pine_tree_template(variant_index));
        return (voxel_large_pine_tree_template(variant_index - 3U));
    }
    if (biome == VOXEL_BIOME_MOUNTAINS)
    {
        if (variant_index < 3U)
            return (voxel_small_pine_tree_template(variant_index));
        return (voxel_large_pine_tree_template(variant_index - 3U));
    }
    if (biome == VOXEL_BIOME_HILLS)
    {
        if (variant_index < 3U)
            return (voxel_small_oak_tree_template(variant_index));
        return (voxel_large_oak_tree_template(variant_index - 3U));
    }
    if (variant_index < 3U)
        return (voxel_small_oak_tree_template(variant_index));
    return (voxel_large_oak_tree_template(variant_index - 3U));
}

voxel_biome voxel_get_biome(int32_t world_block_x, int32_t world_block_z,
    const char *seed_string) noexcept
{
    return (voxel_pick_biome(voxel_seed_value(seed_string), world_block_x,
        world_block_z, VOXEL_BIOME_ZONE_WIDTH));
}

/* Climate-driven biome choice for the built-in biome set. Four smooth noise
 * fields (continentalness, temperature, humidity, relief) pick the biome, so
 * neighbours are plausible: cold next to cold, deserts away from snow, and
 * islands form where the continent noise is low. */
static double voxel_climate_field(uint64_t seed_value, uint64_t salt,
    int32_t world_block_x, int32_t world_block_z, int32_t scale) noexcept
{
    double broad;
    double detail;

    broad = voxel_value_noise(seed_value ^ salt, world_block_x,
        world_block_z, scale);
    detail = voxel_value_noise(seed_value ^ (salt * UINT64_C(0x9E3779B97F4A7C15)),
        world_block_x, world_block_z, scale / 3);
    return (broad + (detail * 0.35));
}

static ft_bool voxel_config_uses_climate_biomes(
    const voxel_generation_config &config) noexcept
{
    uint32_t index;

    /* Only the untouched built-in world: callers that customise the biome
     * count, the size range, or the selector keep the site-based selection. */
    if (config.biome_count != VOXEL_BIOME_DEFAULT_COUNT
        || config.enable_biome_size_control != FT_TRUE
        || config.biome_size_min != VOXEL_BIOME_ZONE_WIDTH
        || config.biome_size_max != VOXEL_BIOME_ZONE_WIDTH)
        return (FT_FALSE);
    index = 0U;
    while (index < config.biome_count)
    {
        if (config.biome_size_override_enabled[index] == FT_TRUE)
            return (FT_FALSE);
        index += 1U;
    }
    return (FT_TRUE);
}

/* 1.0 around the world origin, fading smoothly to 0.0 by 700 blocks out. The
 * origin is where players spawn, so the climate is pulled towards temperate,
 * flat land there: never open sea, snow, desert or mountains at spawn. */
static double voxel_spawn_safety_weight(int32_t world_block_x,
    int32_t world_block_z) noexcept
{
    double distance;
    double fade;

    distance = std::sqrt((static_cast<double>(world_block_x)
            * static_cast<double>(world_block_x))
        + (static_cast<double>(world_block_z)
            * static_cast<double>(world_block_z)));
    fade = (distance - 250.0) / 450.0;
    if (fade <= 0.0)
        return (1.0);
    if (fade >= 1.0)
        return (0.0);
    return (1.0 - voxel_smooth_factor(fade));
}

static uint32_t voxel_select_climate_biome(uint64_t seed_value,
    int32_t world_block_x, int32_t world_block_z) noexcept
{
    double continent;
    double temperature;
    double humidity;
    double relief;
    double spawn_weight;

    spawn_weight = voxel_spawn_safety_weight(world_block_x, world_block_z);
    continent = voxel_climate_field(seed_value, UINT64_C(0x1F83D9ABFB41BD6B),
        world_block_x, world_block_z, 1100) + (spawn_weight * 1.8);
    if (continent < -0.55)
        return (VOXEL_BIOME_ISLAND);
    temperature = voxel_climate_field(seed_value, UINT64_C(0x5BE0CD19137E2179),
        world_block_x, world_block_z, 900) * (1.0 - spawn_weight);
    humidity = voxel_climate_field(seed_value, UINT64_C(0xCBBB9D5DC1059ED8),
        world_block_x, world_block_z, 760) * (1.0 - spawn_weight);
    relief = voxel_climate_field(seed_value, UINT64_C(0x629A292A367CD507),
        world_block_x, world_block_z, 520) * (1.0 - (0.85 * spawn_weight));
    if (relief > 0.45)
    {
        if (temperature > 0.0 && humidity < 0.35)
            return (VOXEL_BIOME_CANYON);
        if (temperature < 0.55)
            return (VOXEL_BIOME_MOUNTAINS);
        return (VOXEL_BIOME_HILLS);
    }
    if (temperature < -0.45)
        return (VOXEL_BIOME_SNOW);
    if (temperature > 0.25)
    {
        if (humidity < -0.15)
            return (VOXEL_BIOME_DESERT);
        if (humidity < 0.30)
            return (VOXEL_BIOME_SAVANNA);
        return (VOXEL_BIOME_SWAMP);
    }
    if (humidity > 0.22)
        return (VOXEL_BIOME_SEQUOIA_FOREST);
    if (relief > 0.05)
        return (VOXEL_BIOME_HILLS);
    return (VOXEL_BIOME_PLAINS);
}

uint32_t voxel_select_biome(const voxel_generation_config &config,
    uint64_t seed_value, int32_t world_block_x, int32_t world_block_z) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_select_biome");
    uint32_t selected;

    if (config.biome_count == 0U)
        return (0U);
    if (config.biome_selector != ft_nullptr)
        selected = config.biome_selector(seed_value, world_block_x,
            world_block_z, config.biome_count, config.biome_selector_user_data);
    else if (voxel_config_uses_climate_biomes(config) == FT_TRUE)
        selected = voxel_select_climate_biome(seed_value, world_block_x,
            world_block_z);
    else if (config.enable_biome_size_control == FT_TRUE)
        selected = voxel_pick_biome_with_individual_sizes(config, seed_value,
            world_block_x, world_block_z);
    else
        selected = static_cast<uint32_t>(voxel_pick_biome(seed_value,
            world_block_x, world_block_z,
            voxel_get_biome_zone_width(config, seed_value)));
    return (selected % config.biome_count);
}

uint32_t voxel_get_biome_index(const voxel_generation_config &config,
    int32_t world_block_x, int32_t world_block_z,
    const char *seed_string) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_get_biome_index");
    return (voxel_select_biome(config, voxel_seed_value(seed_string),
        world_block_x, world_block_z));
}

voxel_generation_config::voxel_generation_config() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), sea_level(0),
      large_noise_scale(0), detail_noise_scale(0), detail_noise_percent(0),
      enable_biome_size_control(FT_FALSE),
      biome_size_min(0), biome_size_max(0),
      biome_size_min_by_biome(), biome_size_max_by_biome(),
      biome_size_override_enabled(),
      water_chance_percent(0U), biome_count(0U), biomes(),
      tree_template_count(0U), tree_templates(), tree_template_blocks(),
      biome_selector(ft_nullptr),
      biome_selector_user_data(ft_nullptr), feature_count(0U), features(),
      ore_rule_count(0U), ores(), underground_structures(), fluids(), layers(),
      enable_biome_transitions(FT_FALSE), biome_transition_noise_scale(0),
      biome_transition_noise_strength(0U), enable_mountain_ridges(FT_FALSE),
      enable_erosion(FT_FALSE), mountain_ridge_scale(0),
      mountain_ridge_strength(0U), erosion_noise_scale(0), erosion_strength(0U),
      allow_cross_chunk_features(FT_FALSE), cross_chunk_block_writer(ft_nullptr),
      cross_chunk_block_writer_user_data(ft_nullptr),
      cross_chunk_block_reader(ft_nullptr),
      cross_chunk_block_reader_user_data(ft_nullptr)
{
    return ;
}

voxel_generation_config::~voxel_generation_config() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_generation_config::initialize() noexcept
{
    uint32_t index;

    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_generation_config::initialize",
            "called while object is already initialised");
    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        this->biomes[index].initialize();
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        this->features[index].initialize();
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_ORE_RULES)
    {
        this->ores[index].initialize();
        index += 1U;
    }
    this->underground_structures.initialize();
    this->fluids.initialize();
    this->layers.initialize();
    if (voxel_apply_default_generation_config(*this)
        != FT_ERR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

static void voxel_rebase_copied_template(
    const voxel_generation_config &source, const voxel_generation_config &destination,
    const voxel_tree_template *source_reference,
    const voxel_tree_template *&destination_reference) noexcept
{
    if (source_reference == ft_nullptr)
        return ;
    const uintptr_t offset = reinterpret_cast<uintptr_t>(source_reference)
        - reinterpret_cast<uintptr_t>(source.tree_templates);
    const uintptr_t index = offset / sizeof(voxel_tree_template);
    if (index < source.tree_template_count && source_reference == &source.tree_templates[index])
        destination_reference = &destination.tree_templates[index];
    return ;
}

int32_t voxel_generation_config::initialize(
    const voxel_generation_config &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_generation_config::initialize",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    this->sea_level = other.sea_level;
    this->large_noise_scale = other.large_noise_scale;
    this->detail_noise_scale = other.detail_noise_scale;
    this->detail_noise_percent = other.detail_noise_percent;
    this->enable_biome_size_control = other.enable_biome_size_control;
    this->biome_size_min = other.biome_size_min;
    this->biome_size_max = other.biome_size_max;
    ft_memcpy(this->biome_size_min_by_biome,
        other.biome_size_min_by_biome,
        sizeof(this->biome_size_min_by_biome));
    ft_memcpy(this->biome_size_max_by_biome,
        other.biome_size_max_by_biome,
        sizeof(this->biome_size_max_by_biome));
    ft_memcpy(this->biome_size_override_enabled,
        other.biome_size_override_enabled,
        sizeof(this->biome_size_override_enabled));
    this->water_chance_percent = other.water_chance_percent;
    this->biome_count = other.biome_count;
    this->tree_template_count = other.tree_template_count;
    this->biome_selector = other.biome_selector;
    this->biome_selector_user_data = other.biome_selector_user_data;
    this->feature_count = other.feature_count;
    this->ore_rule_count = other.ore_rule_count;
    this->underground_structures.initialize(other.underground_structures);
    this->fluids.initialize(other.fluids);
    this->layers.initialize(other.layers);
    this->enable_biome_transitions = other.enable_biome_transitions;
    this->biome_transition_noise_scale = other.biome_transition_noise_scale;
    this->biome_transition_noise_strength =
        other.biome_transition_noise_strength;
    this->enable_mountain_ridges = other.enable_mountain_ridges;
    this->enable_erosion = other.enable_erosion;
    this->mountain_ridge_scale = other.mountain_ridge_scale;
    this->mountain_ridge_strength = other.mountain_ridge_strength;
    this->erosion_noise_scale = other.erosion_noise_scale;
    this->erosion_strength = other.erosion_strength;
    this->allow_cross_chunk_features = other.allow_cross_chunk_features;
    this->cross_chunk_block_writer = other.cross_chunk_block_writer;
    this->cross_chunk_block_writer_user_data = other.cross_chunk_block_writer_user_data;
    this->cross_chunk_block_reader = other.cross_chunk_block_reader;
    this->cross_chunk_block_reader_user_data = other.cross_chunk_block_reader_user_data;
    uint32_t index;

    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        this->biomes[index].initialize(other.biomes[index]);
        voxel_rebase_copied_template(other, *this, other.biomes[index].tree_template,
            this->biomes[index].tree_template);
        index += 1U;
    }
    ft_memcpy(this->tree_templates, other.tree_templates,
        sizeof(this->tree_templates));
    ft_memcpy(this->tree_template_blocks, other.tree_template_blocks,
        sizeof(this->tree_template_blocks));
    index = 0U;
    while (index < this->tree_template_count)
    {
        this->tree_templates[index].blocks =
            this->tree_template_blocks[index];
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        this->features[index].initialize(other.features[index]);
        voxel_rebase_copied_template(other, *this, other.features[index].template_data,
            this->features[index].template_data);
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_ORE_RULES)
    {
        this->ores[index].initialize(other.ores[index]);
        index += 1U;
    }
    this->_initialised_state = other._initialised_state;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_generation_config::destroy() noexcept
{
    uint32_t index;

    if (this->_initialised_state == FT_CLASS_STATE_UNINITIALISED
        || this->_initialised_state == FT_CLASS_STATE_DESTROYED)
        return (FT_ERR_SUCCESS);
    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        this->biomes[index].destroy();
        index += 1U;
    }
    ft_memset(this->tree_templates, 0, sizeof(this->tree_templates));
    ft_memset(this->tree_template_blocks, 0,
        sizeof(this->tree_template_blocks));
    index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        this->features[index].destroy();
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_ORE_RULES)
    {
        this->ores[index].destroy();
        index += 1U;
    }
    this->sea_level = 0;
    this->large_noise_scale = 0;
    this->detail_noise_scale = 0;
    this->detail_noise_percent = 0;
    this->enable_biome_size_control = FT_FALSE;
    this->biome_size_min = 0;
    this->biome_size_max = 0;
    ft_memset(this->biome_size_min_by_biome, 0,
        sizeof(this->biome_size_min_by_biome));
    ft_memset(this->biome_size_max_by_biome, 0,
        sizeof(this->biome_size_max_by_biome));
    ft_memset(this->biome_size_override_enabled, 0,
        sizeof(this->biome_size_override_enabled));
    this->water_chance_percent = 0U;
    this->biome_count = 0U;
    this->tree_template_count = 0U;
    this->biome_selector = ft_nullptr;
    this->biome_selector_user_data = ft_nullptr;
    this->feature_count = 0U;
    this->ore_rule_count = 0U;
    this->underground_structures.destroy();
    this->fluids.destroy();
    this->layers.destroy();
    this->enable_biome_transitions = FT_FALSE;
    this->biome_transition_noise_scale = 0;
    this->biome_transition_noise_strength = 0U;
    this->enable_mountain_ridges = FT_FALSE;
    this->enable_erosion = FT_FALSE;
    this->mountain_ridge_scale = 0;
    this->mountain_ridge_strength = 0U;
    this->erosion_noise_scale = 0;
    this->erosion_strength = 0U;
    this->allow_cross_chunk_features = FT_FALSE;
    this->cross_chunk_block_writer = ft_nullptr;
    this->cross_chunk_block_writer_user_data = ft_nullptr;
    this->cross_chunk_block_reader = ft_nullptr;
    this->cross_chunk_block_reader_user_data = ft_nullptr;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_generation_config::move(
    voxel_generation_config &other) noexcept
{
    int32_t error_code;

    error_code = this->initialize(other);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_generation_config::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

static int32_t voxel_apply_default_generation_config(
    voxel_generation_config &config) noexcept
{
    uint32_t index;

    config.sea_level = VOXEL_GENERATOR_SEA_LEVEL;
    config.large_noise_scale = 32;
    config.detail_noise_scale = 8;
    config.detail_noise_percent = 50;
    config.enable_biome_size_control = FT_TRUE;
    config.biome_size_min = VOXEL_BIOME_ZONE_WIDTH;
    config.biome_size_max = VOXEL_BIOME_ZONE_WIDTH;
    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        config.biome_size_min_by_biome[index] = config.biome_size_min;
        config.biome_size_max_by_biome[index] = config.biome_size_max;
        config.biome_size_override_enabled[index] = FT_FALSE;
        index += 1U;
    }
    config.water_chance_percent = 0U;
    config.biome_count = VOXEL_BIOME_DEFAULT_COUNT;
    config.tree_template_count = 21U;
    voxel_copy_tree_template(voxel_small_oak_tree_template_variant(0U),
        config.tree_template_blocks[0], &config.tree_templates[0]);
    voxel_copy_tree_template(voxel_small_oak_tree_template_variant(1U),
        config.tree_template_blocks[1], &config.tree_templates[1]);
    voxel_copy_tree_template(voxel_small_oak_tree_template_variant(2U),
        config.tree_template_blocks[2], &config.tree_templates[2]);
    voxel_copy_tree_template(voxel_small_pine_tree_template_variant(0U),
        config.tree_template_blocks[3], &config.tree_templates[3]);
    voxel_copy_tree_template(voxel_small_pine_tree_template_variant(1U),
        config.tree_template_blocks[4], &config.tree_templates[4]);
    voxel_copy_tree_template(voxel_small_pine_tree_template_variant(2U),
        config.tree_template_blocks[5], &config.tree_templates[5]);
    voxel_copy_tree_template(voxel_small_cactus_tree_template_variant(0U),
        config.tree_template_blocks[6], &config.tree_templates[6]);
    voxel_copy_tree_template(voxel_small_cactus_tree_template_variant(1U),
        config.tree_template_blocks[7], &config.tree_templates[7]);
    voxel_copy_tree_template(voxel_small_cactus_tree_template_variant(2U),
        config.tree_template_blocks[8], &config.tree_templates[8]);
    voxel_copy_tree_template(voxel_large_oak_tree_template_variant(0U),
        config.tree_template_blocks[9], &config.tree_templates[9]);
    voxel_copy_tree_template(voxel_large_oak_tree_template_variant(1U),
        config.tree_template_blocks[10], &config.tree_templates[10]);
    voxel_copy_tree_template(voxel_large_pine_tree_template_variant(0U),
        config.tree_template_blocks[11], &config.tree_templates[11]);
    voxel_copy_tree_template(voxel_large_pine_tree_template_variant(1U),
        config.tree_template_blocks[12], &config.tree_templates[12]);
    voxel_copy_tree_template(VOXEL_ACACIA_TREE_TEMPLATE,
        config.tree_template_blocks[13], &config.tree_templates[13]);
    voxel_copy_tree_template(VOXEL_ACACIA_TREE_TEMPLATE_VARIANT_1,
        config.tree_template_blocks[14], &config.tree_templates[14]);
    voxel_copy_tree_template(VOXEL_REDWOOD_TREE_TEMPLATE,
        config.tree_template_blocks[15], &config.tree_templates[15]);
    voxel_copy_tree_template(VOXEL_REDWOOD_TREE_TEMPLATE_VARIANT_1,
        config.tree_template_blocks[16], &config.tree_templates[16]);
    voxel_copy_tree_template(VOXEL_SWAMP_TREE_TEMPLATE,
        config.tree_template_blocks[17], &config.tree_templates[17]);
    voxel_copy_tree_template(VOXEL_SWAMP_TREE_TEMPLATE_VARIANT_1,
        config.tree_template_blocks[18], &config.tree_templates[18]);
    voxel_copy_tree_template(VOXEL_PALM_TREE_TEMPLATE,
        config.tree_template_blocks[19], &config.tree_templates[19]);
    voxel_copy_tree_template(VOXEL_PALM_TREE_TEMPLATE_VARIANT_1,
        config.tree_template_blocks[20], &config.tree_templates[20]);
    config.biome_selector = ft_nullptr;
    config.biome_selector_user_data = ft_nullptr;
    config.ore_rule_count = 18U;
    config.ores[0].block_id = VOXEL_GENERATOR_COAL_ORE_BLOCK;
    config.ores[0].set_range(8, 120);
    config.ores[0].set_vein(8U, 12U);
    config.ores[0].set_enabled(FT_TRUE);
    config.ores[1].block_id = VOXEL_GENERATOR_IRON_ORE_BLOCK;
    config.ores[1].set_range(4, 80);
    config.ores[1].set_vein(6U, 8U);
    config.ores[1].set_enabled(FT_TRUE);
    config.ores[2].block_id = VOXEL_GENERATOR_GOLD_ORE_BLOCK;
    config.ores[2].set_range(4, 48);
    config.ores[2].set_vein(4U, 4U);
    config.ores[2].set_enabled(FT_TRUE);
    config.ores[3].block_id = VOXEL_GENERATOR_COPPER_ORE_BLOCK;
    config.ores[3].set_range(16, 90);
    config.ores[3].set_vein(6U, 10U);
    config.ores[3].set_enabled(FT_TRUE);
    config.ores[4].block_id = VOXEL_GENERATOR_DIAMOND_ORE_BLOCK;
    config.ores[4].set_range(4, 24);
    config.ores[4].set_vein(3U, 2U);
    config.ores[4].set_enabled(FT_TRUE);
    config.ores[5].block_id = VOXEL_GENERATOR_EMERALD_ORE_BLOCK;
    config.ores[5].set_range(8, 36);
    config.ores[5].set_vein(2U, 2U);
    config.ores[5].set_enabled(FT_TRUE);
    config.ores[6].block_id = VOXEL_GENERATOR_DIORITE_BLOCK;
    config.ores[6].set_range(4, 55);
    config.ores[6].set_vein(10U, 14U);
    config.ores[6].set_enabled(FT_TRUE);
    config.ores[7].block_id = VOXEL_GENERATOR_GRAVEL_BLOCK;
    config.ores[7].set_range(20, 55);
    config.ores[7].set_vein(10U, 14U);
    config.ores[7].set_enabled(FT_TRUE);
    config.ores[8].block_id = VOXEL_GENERATOR_CLAY_BLOCK;
    config.ores[8].set_range(40, 60);
    config.ores[8].set_vein(6U, 10U);
    config.ores[8].set_enabled(FT_TRUE);
    config.ores[9].block_id = VOXEL_GENERATOR_MOSSY_STONE_BLOCK;
    config.ores[9].set_range(8, 55);
    config.ores[9].set_vein(5U, 6U);
    config.ores[9].set_enabled(FT_TRUE);
    config.ores[10].block_id = VOXEL_GENERATOR_CRACKED_STONE_BLOCK;
    config.ores[10].set_range(4, 40);
    config.ores[10].set_vein(5U, 6U);
    config.ores[10].set_enabled(FT_TRUE);
    config.ores[11].block_id = VOXEL_GENERATOR_OBSIDIAN_BLOCK;
    config.ores[11].set_range(4, 16);
    config.ores[11].set_vein(2U, 2U);
    config.ores[11].set_enabled(FT_TRUE);
    config.ores[12].block_id = VOXEL_GENERATOR_QUARTZ_BLOCK;
    config.ores[12].set_range(4, 48);
    config.ores[12].set_vein(4U, 5U);
    config.ores[12].set_enabled(FT_TRUE);
    config.ores[13].block_id = VOXEL_GENERATOR_AMETHYST_BLOCK;
    config.ores[13].set_range(4, 32);
    config.ores[13].set_vein(3U, 2U);
    config.ores[13].set_enabled(FT_TRUE);
    config.ores[14].block_id = VOXEL_GENERATOR_VOLCANIC_ROCK_BLOCK;
    config.ores[14].set_range(4, 24);
    config.ores[14].set_vein(4U, 3U);
    config.ores[14].set_enabled(FT_TRUE);
    config.ores[15].block_id = VOXEL_GENERATOR_FROST_CRYSTAL_BLOCK;
    config.ores[15].set_range(4, 32);
    config.ores[15].set_vein(3U, 2U);
    config.ores[15].set_enabled(FT_TRUE);
    config.ores[16].block_id = VOXEL_GENERATOR_SHIMMER_STONE_BLOCK;
    config.ores[16].set_range(4, 40);
    config.ores[16].set_vein(4U, 3U);
    config.ores[16].set_enabled(FT_TRUE);
    config.ores[17].block_id = VOXEL_GENERATOR_AMBER_BLOCK;
    config.ores[17].set_range(4, 36);
    config.ores[17].set_vein(3U, 2U);
    config.ores[17].set_enabled(FT_TRUE);
    config.underground_structures.set_enabled(FT_TRUE, FT_TRUE);
    config.underground_structures.set_chances(4U, 3U);
    config.underground_structures.set_height_range(8, 120);
    config.underground_structures.set_shape(2U, 20U);
    config.underground_structures.set_cave_shape(2U, 3U, 20U);
    config.underground_structures.set_cave_entrances(8U, 1U);
    config.underground_structures.set_cavern_rooms(FT_FALSE, 0U, 0U);
    config.fluids.set_enabled(FT_TRUE, FT_TRUE);
    config.fluids.set_underground_lakes_enabled(FT_TRUE);
    config.fluids.set_river_settings(96, 3);
    config.fluids.set_lake_settings(48, 4U);
    config.fluids.set_underground_lake_settings(4U, 8, 96, 1U, 1U, 1U);
    config.layers.set_enabled(FT_TRUE, FT_TRUE);
    config.layers.set_depths(3U, 2U, 2U);
    config.layers.set_snowline(84);
    config.layers.set_block_palette(VOXEL_GENERATOR_SAND_BLOCK,
        VOXEL_GENERATOR_SAND_BLOCK, VOXEL_GENERATOR_SNOW_BLOCK);
    config.enable_biome_transitions = FT_TRUE;
    config.biome_transition_noise_scale = 8;
    config.biome_transition_noise_strength = 35U;
    config.enable_mountain_ridges = FT_TRUE;
    config.enable_erosion = FT_TRUE;
    config.mountain_ridge_scale = 48;
    config.mountain_ridge_strength = 8U;
    config.erosion_noise_scale = 24;
    config.erosion_strength = 3U;
    config.allow_cross_chunk_features = FT_TRUE;
    config.cross_chunk_block_writer = ft_nullptr;
    config.cross_chunk_block_writer_user_data = ft_nullptr;
    config.cross_chunk_block_reader = ft_nullptr;
    config.cross_chunk_block_reader_user_data = ft_nullptr;
    index = 0U;
    while (index < config.biome_count)
    {
        voxel_biome biome = static_cast<voxel_biome>(index);
        config.biomes[index].profile = voxel_get_biome_profile(biome);
        config.biomes[index].surface_block_id = voxel_surface_block_for_biome(biome);
        config.biomes[index].subsurface_block_id = voxel_subsurface_block_for_biome(biome);
        config.biomes[index].deep_block_id = voxel_deep_block_for_biome(biome);
        config.biomes[index].allow_shrubs = voxel_biome_has_shrubs(biome);
        config.biomes[index].allow_trees = voxel_biome_has_trees(biome);
        config.biomes[index].allow_snow_caps = FT_FALSE;
        if (biome == VOXEL_BIOME_SNOW || biome == VOXEL_BIOME_MOUNTAINS)
            config.biomes[index].allow_snow_caps = FT_TRUE;
        config.biomes[index].allow_mountain_ridges = FT_FALSE;
        if (biome == VOXEL_BIOME_HILLS || biome == VOXEL_BIOME_MOUNTAINS)
            config.biomes[index].allow_mountain_ridges = FT_TRUE;
        config.biomes[index].shrub_chance_percent = 6U;
        config.biomes[index].tree_chance_percent = 18U;
        config.biomes[index].tree_template_count = 0U;
        while (config.biomes[index].tree_template_count
            < VOXEL_MAX_BIOME_TREE_TEMPLATES)
        {
            config.biomes[index].tree_template_indices[
                config.biomes[index].tree_template_count] = 0U;
            config.biomes[index].tree_template_count += 1U;
        }
        config.biomes[index].tree_template = ft_nullptr;
        config.biome_size_min_by_biome[index] = config.biome_size_min;
        config.biome_size_max_by_biome[index] = config.biome_size_max;
        config.biome_size_override_enabled[index] = FT_FALSE;
        index += 1U;
    }
    config.biomes[VOXEL_BIOME_PLAINS].tree_template_count = 5U;
    config.biomes[VOXEL_BIOME_HILLS].tree_template_count = 5U;
    config.biomes[VOXEL_BIOME_DESERT].tree_template_count = 3U;
    config.biomes[VOXEL_BIOME_SNOW].tree_template_count = 5U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_count = 5U;
    index = 0U;
    while (index < 5U)
    {
        config.biomes[VOXEL_BIOME_PLAINS].tree_template_indices[index] = index;
        config.biomes[VOXEL_BIOME_HILLS].tree_template_indices[index] = index;
        index += 1U;
    }
    config.biomes[VOXEL_BIOME_SNOW].tree_template_indices[0] = 3U;
    config.biomes[VOXEL_BIOME_SNOW].tree_template_indices[1] = 4U;
    config.biomes[VOXEL_BIOME_SNOW].tree_template_indices[2] = 5U;
    config.biomes[VOXEL_BIOME_SNOW].tree_template_indices[3] = 11U;
    config.biomes[VOXEL_BIOME_SNOW].tree_template_indices[4] = 12U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_indices[0] = 3U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_indices[1] = 4U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_indices[2] = 5U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_indices[3] = 11U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_template_indices[4] = 12U;
    index = 0U;
    while (index < 3U)
    {
        config.biomes[VOXEL_BIOME_DESERT].tree_template_indices[index]
            = index + 6U;
        index += 1U;
    }
    /* Tree density per biome. Plains are open grass with the odd tree, hills
     * and swamps carry more, deserts only a few cacti. */
    config.biomes[VOXEL_BIOME_PLAINS].tree_chance_percent = 10U;
    config.biomes[VOXEL_BIOME_HILLS].tree_chance_percent = 24U;
    config.biomes[VOXEL_BIOME_DESERT].tree_chance_percent = 6U;
    config.biomes[VOXEL_BIOME_SNOW].tree_chance_percent = 22U;
    config.biomes[VOXEL_BIOME_MOUNTAINS].tree_chance_percent = 14U;
    /* Canyon: sparse cacti on the plateau. */
    config.biomes[VOXEL_BIOME_CANYON].tree_template_count = 3U;
    index = 0U;
    while (index < 3U)
    {
        config.biomes[VOXEL_BIOME_CANYON].tree_template_indices[index]
            = index + 6U;
        index += 1U;
    }
    config.biomes[VOXEL_BIOME_CANYON].tree_chance_percent = 3U;
    config.biomes[VOXEL_BIOME_CANYON].shrub_chance_percent = 5U;
    /* Swamp: broad, low trees with plenty of ground cover. */
    config.biomes[VOXEL_BIOME_SWAMP].tree_template_count = 2U;
    config.biomes[VOXEL_BIOME_SWAMP].tree_template_indices[0] = 17U;
    config.biomes[VOXEL_BIOME_SWAMP].tree_template_indices[1] = 18U;
    config.biomes[VOXEL_BIOME_SWAMP].tree_chance_percent = 24U;
    config.biomes[VOXEL_BIOME_SWAMP].shrub_chance_percent = 16U;
    /* Sequoia forest: dense, tall conifers. */
    config.biomes[VOXEL_BIOME_SEQUOIA_FOREST].tree_template_count = 2U;
    config.biomes[VOXEL_BIOME_SEQUOIA_FOREST].tree_template_indices[0] = 15U;
    config.biomes[VOXEL_BIOME_SEQUOIA_FOREST].tree_template_indices[1] = 16U;
    config.biomes[VOXEL_BIOME_SEQUOIA_FOREST].tree_chance_percent = 72U;
    config.biomes[VOXEL_BIOME_SEQUOIA_FOREST].shrub_chance_percent = 10U;
    /* Savanna: a few flat-topped acacias in open grass. */
    config.biomes[VOXEL_BIOME_SAVANNA].tree_template_count = 2U;
    config.biomes[VOXEL_BIOME_SAVANNA].tree_template_indices[0] = 13U;
    config.biomes[VOXEL_BIOME_SAVANNA].tree_template_indices[1] = 14U;
    config.biomes[VOXEL_BIOME_SAVANNA].tree_chance_percent = 5U;
    config.biomes[VOXEL_BIOME_SAVANNA].shrub_chance_percent = 40U;
    /* Island: palms on the beaches and interior. */
    config.biomes[VOXEL_BIOME_ISLAND].tree_template_count = 2U;
    config.biomes[VOXEL_BIOME_ISLAND].tree_template_indices[0] = 19U;
    config.biomes[VOXEL_BIOME_ISLAND].tree_template_indices[1] = 20U;
    config.biomes[VOXEL_BIOME_ISLAND].tree_chance_percent = 16U;
    config.biomes[VOXEL_BIOME_ISLAND].shrub_chance_percent = 6U;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_default_generation_config(
    voxel_generation_config &config) noexcept
{
    return (config.initialize());
}

template <uint32_t RequiredReferences>
static ft_bool voxel_generation_config_has_template_references(
    const voxel_generation_config &config, uint32_t template_index) noexcept
{
    const voxel_tree_template *const tree_template = &config.tree_templates[template_index];
    uint32_t reference_count = 0U;
    uint32_t index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        if (config.biomes[index].tree_template == tree_template
            && ++reference_count == RequiredReferences)
            return (FT_TRUE);
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        if (config.features[index].template_data == tree_template
            && ++reference_count == RequiredReferences)
            return (FT_TRUE);
        index += 1U;
    }
    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        uint32_t biome_template_index = 0U;
        while (biome_template_index < config.biomes[index].tree_template_count)
        {
            if (config.biomes[index].tree_template_indices[
                    biome_template_index] == template_index
                && ++reference_count == RequiredReferences)
                return (FT_TRUE);
            biome_template_index += 1U;
        }
        index += 1U;
    }
    return (FT_FALSE);
}

int32_t voxel_generation_config::set_sea_level(int32_t value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_sea_level");
    this->sea_level = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_noise_scales(int32_t large_scale,
    int32_t detail_scale, int32_t detail_percent) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_noise_scales");
    if (large_scale <= 0 || detail_scale <= 0 || detail_percent < 0
        || detail_percent > 100)
        return (FT_ERR_INVALID_ARGUMENT);
    this->large_noise_scale = large_scale;
    this->detail_noise_scale = detail_scale;
    this->detail_noise_percent = detail_percent;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_size_range(
    int32_t minimum_size, int32_t maximum_size) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_size_range");
    if (minimum_size < VOXEL_BIOME_SIZE_MINIMUM
        || maximum_size < minimum_size
        || maximum_size > VOXEL_BIOME_SIZE_MAXIMUM)
        return (FT_ERR_INVALID_ARGUMENT);
    this->biome_size_min = minimum_size;
    this->biome_size_max = maximum_size;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_size_control_enabled(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_size_control_enabled");
    if (enabled != FT_FALSE && enabled != FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    this->enable_biome_size_control = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_size_range_for_biome(
    uint32_t biome_index, int32_t minimum_size,
    int32_t maximum_size) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_size_range_for_biome");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES
        || minimum_size < VOXEL_BIOME_SIZE_MINIMUM
        || maximum_size < minimum_size
        || maximum_size > VOXEL_BIOME_SIZE_MAXIMUM)
        return (FT_ERR_INVALID_ARGUMENT);
    this->biome_size_min_by_biome[biome_index] = minimum_size;
    this->biome_size_max_by_biome[biome_index] = maximum_size;
    this->biome_size_override_enabled[biome_index] = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_size_override_enabled(
    uint32_t biome_index, ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_size_override_enabled");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES
        || (enabled != FT_FALSE && enabled != FT_TRUE))
        return (FT_ERR_INVALID_ARGUMENT);
    this->biome_size_override_enabled[biome_index] = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_water_chance_percent(
    uint32_t value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_water_chance_percent");
    if (value > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->water_chance_percent = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_count(uint32_t value) noexcept
{
    uint32_t index;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_count");
    if (value == 0U || value > VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    index = this->biome_count;
    while (index < value)
    {
        if (this->biome_size_min_by_biome[index] == 0
            && this->biome_size_max_by_biome[index] == 0)
        {
            this->biome_size_min_by_biome[index] = this->biome_size_min;
            this->biome_size_max_by_biome[index] = this->biome_size_max;
            this->biome_size_override_enabled[index] = FT_FALSE;
        }
        index += 1U;
    }
    this->biome_count = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_selector(
    voxel_biome_selector selector, void *user_data) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_selector");
    this->biome_selector = selector;
    this->biome_selector_user_data = user_data;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_cross_chunk_writer(
    voxel_cross_chunk_block_writer writer, void *user_data) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_cross_chunk_writer");
    this->cross_chunk_block_writer = writer;
    this->cross_chunk_block_writer_user_data = user_data;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_cross_chunk_reader(
    voxel_cross_chunk_block_reader reader, void *user_data) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_cross_chunk_reader");
    this->cross_chunk_block_reader = reader;
    this->cross_chunk_block_reader_user_data = user_data;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome(uint32_t biome_index,
    const voxel_biome_definition &biome) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome");
    voxel_lifecycle_guard::require_active(biome, "voxel_generation_config::set_biome");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].initialize(biome));
}

int32_t voxel_generation_config::set_biome_profile(uint32_t biome_index,
    const voxel_biome_profile &profile) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_profile");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].set_profile(profile));
}

int32_t voxel_generation_config::set_biome_height_profile(
    uint32_t biome_index, int32_t surface_height, int32_t height_variation,
    int32_t topsoil_depth) noexcept
{
    voxel_biome_profile profile;

    profile.surface_height = surface_height;
    profile.height_variation = height_variation;
    profile.topsoil_depth = topsoil_depth;
    return (this->set_biome_profile(biome_index, profile));
}

int32_t voxel_generation_config::set_biome_block_palette(
    uint32_t biome_index, uint32_t surface_block, uint32_t subsurface_block,
    uint32_t deep_block) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_block_palette");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].set_block_palette(surface_block,
        subsurface_block, deep_block));
}

int32_t voxel_generation_config::set_biome_decoration_policy(
    uint32_t biome_index, ft_bool shrubs, ft_bool trees,
    uint32_t shrub_chance, uint32_t tree_chance) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_decoration_policy");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].set_decoration_policy(shrubs, trees,
        shrub_chance, tree_chance));
}

int32_t voxel_generation_config::set_biome_snow_caps_enabled(
    uint32_t biome_index, ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_snow_caps_enabled");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].set_snow_cap_policy(enabled));
}

int32_t voxel_generation_config::set_biome_mountain_ridges_enabled(
    uint32_t biome_index, ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_mountain_ridges_enabled");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->biomes[biome_index].set_mountain_ridge_policy(enabled));
}

int32_t voxel_generation_config::set_biome_tree_template_override(
    uint32_t biome_index, const voxel_tree_template *value) noexcept
{
    int32_t error_code;
    uint32_t template_index;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_tree_template_override");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    if (value == ft_nullptr)
    {
        template_index = 0U;
        while (template_index < this->tree_template_count)
        {
            if (this->biomes[biome_index].tree_template
                == &this->tree_templates[template_index])
            {
                if (!voxel_generation_config_has_template_references<2U>(
                        *this, template_index))
                    return (voxel_generation_config_remove_tree_template(
                        *this, template_index));
                return (this->biomes[biome_index]
                    .set_tree_template_override(value));
            }
            template_index += 1U;
        }
        return (this->biomes[biome_index].set_tree_template_override(value));
    }
    if (voxel_template_is_valid(value) == FT_FALSE)
        return (FT_ERR_INVALID_ARGUMENT);
    template_index = 0U;
    while (template_index < this->tree_template_count)
    {
        if (this->biomes[biome_index].tree_template
            == &this->tree_templates[template_index])
        {
            if (voxel_tree_templates_equal(*value, this->tree_templates[template_index]) == FT_TRUE)
                return (FT_ERR_SUCCESS);
            if (voxel_generation_config_has_template_references<2U>(*this, template_index))
                break ;
            error_code = voxel_copy_tree_template(*value,
                    this->tree_template_blocks[template_index],
                    &this->tree_templates[template_index]);
            if (error_code != FT_ERR_SUCCESS)
                return (error_code);
            this->biomes[biome_index].tree_template =
                &this->tree_templates[template_index];
            return (FT_ERR_SUCCESS);
        }
        template_index += 1U;
    }
    if (this->tree_template_count >= VOXEL_MAX_TREE_TEMPLATES)
        return (FT_ERR_FULL);
    error_code = voxel_copy_tree_template(*value,
            this->tree_template_blocks[this->tree_template_count],
            &this->tree_templates[this->tree_template_count]);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    this->biomes[biome_index].tree_template =
        &this->tree_templates[this->tree_template_count];
    this->tree_template_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_feature(uint32_t feature_index,
    const voxel_feature_rule &feature) noexcept
{
    int32_t error_code;
    uint32_t template_index;
    const voxel_tree_template *old_template;
    ft_bool copy_template = FT_TRUE;

    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_feature");
    voxel_lifecycle_guard::require_active(feature, "voxel_generation_config::set_feature");
    if (feature_index >= VOXEL_MAX_FEATURE_RULES)
        return (FT_ERR_OUT_OF_RANGE);
    old_template = this->features[feature_index].template_data;
    if (feature.template_data == ft_nullptr && old_template != ft_nullptr)
    {
        template_index = 0U;
        while (template_index < this->tree_template_count)
        {
            if (old_template == &this->tree_templates[template_index])
                break ;
            template_index += 1U;
        }
        if (template_index < this->tree_template_count)
        {
            this->features[feature_index].template_data = ft_nullptr;
            if (!voxel_generation_config_has_template_references<1U>(*this, template_index))
            {
                error_code = voxel_generation_config_remove_tree_template(
                    *this, template_index);
                if (error_code != FT_ERR_SUCCESS)
                    return (error_code);
            }
        }
    }
    if (feature.template_data != ft_nullptr)
    {
        if (voxel_template_is_valid(feature.template_data) == FT_FALSE)
            return (FT_ERR_INVALID_ARGUMENT);
        template_index = 0U;
        while (template_index < this->tree_template_count)
        {
            if (this->features[feature_index].template_data
                == &this->tree_templates[template_index])
                break ;
            template_index += 1U;
        }
        if (template_index < this->tree_template_count)
        {
            if (voxel_tree_templates_equal(*feature.template_data, this->tree_templates[template_index]) == FT_TRUE)
                copy_template = FT_FALSE;
            else if (voxel_generation_config_has_template_references<2U>(
                    *this, template_index))
                template_index = this->tree_template_count;
        }
        if (template_index >= this->tree_template_count)
        {
            if (this->tree_template_count >= VOXEL_MAX_TREE_TEMPLATES)
                return (FT_ERR_FULL);
            template_index = this->tree_template_count;
        }
    }
    else
        template_index = this->tree_template_count;
    if (feature.template_data != ft_nullptr && copy_template == FT_TRUE)
    {
        error_code = voxel_copy_tree_template(*feature.template_data,
            this->tree_template_blocks[template_index],
            &this->tree_templates[template_index]);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
    }
    error_code = this->features[feature_index].initialize(feature);
    if (error_code != FT_ERR_SUCCESS)
        return (error_code);
    if (feature.template_data != ft_nullptr)
    {
        this->features[feature_index].template_data =
            &this->tree_templates[template_index];
        if (template_index == this->tree_template_count)
            this->tree_template_count += 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_ore_rule(uint32_t ore_index,
    const voxel_ore_rule &ore) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_ore_rule");
    voxel_lifecycle_guard::require_active(ore, "voxel_generation_config::set_ore_rule");
    if (ore_index >= VOXEL_MAX_ORE_RULES)
        return (FT_ERR_OUT_OF_RANGE);
    return (this->ores[ore_index].initialize(ore));
}

int32_t voxel_generation_config::set_underground_structures(
    const voxel_underground_structure_config &value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_underground_structures");
    voxel_lifecycle_guard::require_active(value, "voxel_generation_config::set_underground_structures");
    return (this->underground_structures.initialize(value));
}

int32_t voxel_generation_config::set_fluids(
    const voxel_fluid_config &value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_fluids");
    voxel_lifecycle_guard::require_active(value, "voxel_generation_config::set_fluids");
    return (this->fluids.initialize(value));
}

int32_t voxel_generation_config::set_layers(
    const voxel_layer_config &value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_layers");
    voxel_lifecycle_guard::require_active(value, "voxel_generation_config::set_layers");
    return (this->layers.initialize(value));
}

int32_t voxel_generation_config::set_feature_count(uint32_t value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_feature_count");
    if (value > VOXEL_MAX_FEATURE_RULES)
        return (FT_ERR_OUT_OF_RANGE);
    this->feature_count = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_ore_rule_count(uint32_t value) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_ore_rule_count");
    if (value > VOXEL_MAX_ORE_RULES)
        return (FT_ERR_OUT_OF_RANGE);
    this->ore_rule_count = value;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_transitions_enabled(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_transitions_enabled");
    this->enable_biome_transitions = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_biome_transition_settings(
    int32_t noise_scale, uint32_t noise_strength) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_biome_transition_settings");
    if (noise_scale <= 0 || noise_strength > 100U)
        return (FT_ERR_INVALID_ARGUMENT);
    this->biome_transition_noise_scale = noise_scale;
    this->biome_transition_noise_strength = noise_strength;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_mountain_ridges_enabled(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_mountain_ridges_enabled");
    this->enable_mountain_ridges = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_erosion_enabled(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_erosion_enabled");
    this->enable_erosion = enabled;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_mountain_ridge_settings(
    int32_t scale, uint32_t strength) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_mountain_ridge_settings");
    if (scale <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->mountain_ridge_scale = scale;
    this->mountain_ridge_strength = strength;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_erosion_settings(
    int32_t scale, uint32_t strength) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_erosion_settings");
    if (scale <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    this->erosion_noise_scale = scale;
    this->erosion_strength = strength;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config::set_cross_chunk_features_enabled(
    ft_bool enabled) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_config::set_cross_chunk_features_enabled");
    this->allow_cross_chunk_features = enabled;
    return (FT_ERR_SUCCESS);
}

static void voxel_signature_add(uint64_t &signature,
    uint64_t value) noexcept
{
    signature ^= value;
    signature = voxel_mix_u64(signature);
    return ;
}

static void voxel_signature_add_template(uint64_t &signature,
    const voxel_tree_template *tree_template) noexcept
{
    uint32_t index;

    if (tree_template == ft_nullptr)
    {
        voxel_signature_add(signature, 0U);
        return ;
    }
    if (tree_template->blocks == ft_nullptr && tree_template->block_count != 0U)
    {
        voxel_signature_add(signature, UINT64_MAX);
        return ;
    }
    voxel_signature_add(signature, 1U);
    voxel_signature_add(signature, tree_template->block_count);
    index = 0U;
    while (index < tree_template->block_count)
    {
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(tree_template->blocks[index].offset_x)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(tree_template->blocks[index].offset_y)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(tree_template->blocks[index].offset_z)));
        voxel_signature_add(signature,
            tree_template->blocks[index].block_id);
        index += 1U;
    }
    return ;
}

static uint32_t voxel_configuration_signature(
    const voxel_generation_config &config, ft_bool cross_chunk_features,
    ft_bool has_cross_chunk_writer) noexcept
{
    uint64_t signature;
    uint32_t index;
    uint32_t biome_template_index;

    signature = UINT64_C(0x5445525241494E31);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(config.sea_level));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.large_noise_scale));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.detail_noise_scale));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.detail_noise_percent));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(config.enable_biome_size_control);
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.biome_size_min));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.biome_size_max));
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(config.water_chance_percent);
    signature = voxel_mix_u64(signature);
    signature ^= static_cast<uint64_t>(config.biome_count);
    index = 0U;
    while (index < config.biome_count && index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
            config.biome_size_min_by_biome[index]));
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
            config.biome_size_max_by_biome[index]));
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(
            config.biome_size_override_enabled[index]);
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
            config.biomes[index].profile.surface_height));
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
            config.biomes[index].profile.height_variation));
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
            config.biomes[index].profile.topsoil_depth));
        signature = voxel_mix_u64(signature);
        signature ^= static_cast<uint64_t>(config.biomes[index].surface_block_id);
        signature ^= static_cast<uint64_t>(config.biomes[index].subsurface_block_id)
            << 8;
        signature ^= static_cast<uint64_t>(config.biomes[index].deep_block_id)
            << 16;
        signature ^= static_cast<uint64_t>(config.biomes[index].shrub_chance_percent)
            << 24;
        signature ^= static_cast<uint64_t>(config.biomes[index].tree_chance_percent)
            << 32;
        signature = voxel_mix_u64(signature);
        index += 1U;
    }
    signature ^= static_cast<uint64_t>(config.ore_rule_count) << 7;
    index = 0U;
    while (index < config.ore_rule_count && index < VOXEL_MAX_ORE_RULES)
    {
        signature ^= static_cast<uint64_t>(config.ores[index].block_id)
            + static_cast<uint64_t>(config.ores[index].enabled) * 17U
            + static_cast<uint64_t>(config.ores[index].chance_percent) * 31U
            + static_cast<uint64_t>(config.ores[index]
                .allow_ore_replacement) * 43U;
        signature = voxel_mix_u64(signature);
        index += 1U;
    }
    signature ^= static_cast<uint64_t>(config.enable_biome_transitions);
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.biome_transition_noise_scale)) << 12;
    signature ^= static_cast<uint64_t>(config.biome_transition_noise_strength)
        << 20;
    signature ^= static_cast<uint64_t>(config.enable_mountain_ridges) << 1;
    signature ^= static_cast<uint64_t>(config.enable_erosion) << 2;
    signature ^= static_cast<uint64_t>(config.fluids.enable_rivers) << 3;
    signature ^= static_cast<uint64_t>(config.fluids.enable_lakes) << 4;
    signature ^= static_cast<uint64_t>(config.fluids.enable_underground_lakes) << 5;
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.fluids.river_noise_scale)) << 9;
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.fluids.river_width)) << 13;
    signature = voxel_mix_u64(signature ^ static_cast<uint64_t>(
        config.fluids.surface_river_depth));
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.fluids.lake_noise_scale)) << 17;
    signature ^= static_cast<uint64_t>(config.fluids.lake_chance_percent)
        << 21;
    signature = voxel_mix_u64(signature ^ static_cast<uint64_t>(
        config.fluids.surface_lake_depth));
    signature ^= static_cast<uint64_t>(config.fluids.underground_lake_chance_percent)
        << 27;
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.fluids.underground_lake_minimum_y)) << 31;
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.fluids.underground_lake_maximum_y)) << 37;
    signature ^= static_cast<uint64_t>(config.fluids.underground_lake_depth) << 43;
    signature ^= static_cast<uint64_t>(config.fluids.underground_lake_floor_thickness) << 47;
    signature ^= static_cast<uint64_t>(config.fluids.underground_lake_roof_thickness) << 51;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .enable_ravines) << 5;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .enable_cave_rooms) << 6;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .ravine_chance_percent) << 22;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_room_chance_percent) << 26;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .ravine_width) << 30;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .ravine_depth) << 34;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_small_radius) << 38;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_large_radius) << 42;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_large_chance_percent) << 46;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_entrance_chance_percent) << 50;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cave_entrance_radius) << 54;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .enable_cavern_rooms) << 5;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cavern_room_chance_percent) << 11;
    signature ^= static_cast<uint64_t>(config.underground_structures
        .cavern_room_radius) << 18;
    signature ^= static_cast<uint64_t>(config.layers.enable_beaches) << 38;
    signature ^= static_cast<uint64_t>(config.layers.enable_snow_caps) << 39;
    signature ^= static_cast<uint64_t>(config.layers.beach_depth) << 40;
    signature ^= static_cast<uint64_t>(config.layers.underwater_depth) << 44;
    signature ^= static_cast<uint64_t>(config.layers.snow_cap_depth) << 48;
    signature ^= static_cast<uint64_t>(static_cast<uint32_t>(
        config.layers.snow_cap_minimum_height)) << 52;
    signature ^= static_cast<uint64_t>(cross_chunk_features) << 7;
    signature ^= static_cast<uint64_t>(has_cross_chunk_writer) << 8;
    voxel_signature_add(signature, static_cast<uint64_t>(
        config.biome_selector != ft_nullptr));
    index = 0U;
    while (index < config.biome_count && index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.biomes[index].allow_shrubs));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.biomes[index].allow_trees));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.biomes[index].allow_snow_caps));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.biomes[index].allow_mountain_ridges));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.biomes[index].tree_template_count));
        biome_template_index = 0U;
        while (biome_template_index
            < config.biomes[index].tree_template_count)
        {
            voxel_signature_add(signature, static_cast<uint64_t>(
                config.biomes[index].tree_template_indices[
                    biome_template_index]));
            biome_template_index += 1U;
        }
        voxel_signature_add_template(signature,
            config.biomes[index].tree_template);
        index += 1U;
    }
    voxel_signature_add(signature, static_cast<uint64_t>(
        config.tree_template_count));
    index = 0U;
    while (index < config.tree_template_count)
    {
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.tree_templates[index].block_count));
        voxel_signature_add_template(signature,
            &config.tree_templates[index]);
        index += 1U;
    }
    index = 0U;
    while (index < config.ore_rule_count && index < VOXEL_MAX_ORE_RULES)
    {
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(config.ores[index].minimum_height)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(config.ores[index].maximum_height)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.ores[index].vein_size));
        index += 1U;
    }
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.underground_structures.minimum_height)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.underground_structures.maximum_height)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.layers.beach_block_id)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.layers.underwater_block_id)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.layers.snow_cap_block_id)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.mountain_ridge_scale)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        config.mountain_ridge_strength));
    voxel_signature_add(signature, static_cast<uint64_t>(
        static_cast<uint32_t>(config.erosion_noise_scale)));
    voxel_signature_add(signature, static_cast<uint64_t>(
        config.erosion_strength));
    voxel_signature_add(signature, static_cast<uint64_t>(config.feature_count));
    index = 0U;
    while (index < config.feature_count && index < VOXEL_MAX_FEATURE_RULES)
    {
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(config.features[index].biome_index)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.features[index].chance_percent));
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(config.features[index].minimum_height)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            static_cast<uint32_t>(config.features[index].maximum_height)));
        voxel_signature_add(signature, static_cast<uint64_t>(
            config.features[index].requires_dry_land));
        voxel_signature_add_template(signature,
            config.features[index].template_data);
        index += 1U;
    }
    voxel_signature_add(signature, static_cast<uint64_t>(has_cross_chunk_writer));
    signature = voxel_mix_u64(signature);
    return (static_cast<uint32_t>(signature ^ (signature >> 32)));
}

uint32_t voxel_generation_config_signature(
    const voxel_generation_config &config) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_signature");
    return (voxel_configuration_signature(config, config.allow_cross_chunk_features,
        config.cross_chunk_block_writer != ft_nullptr));
}

static ft_bool voxel_template_is_valid(
    const voxel_tree_template *tree_template) noexcept
{
    uint32_t index;

    if (tree_template == ft_nullptr)
        return (FT_TRUE);
    if (tree_template->blocks == ft_nullptr && tree_template->block_count != 0U)
        return (FT_FALSE);
    index = 0U;
    while (index < tree_template->block_count)
    {
        if (voxel_block_is_known(tree_template->blocks[index].block_id)
            == FT_FALSE)
            return (FT_FALSE);
        index += 1U;
    }
    return (FT_TRUE);
}

int32_t voxel_generation_config_add_tree_template(
    voxel_generation_config &config,
    const voxel_tree_template &tree_template,
    uint32_t *template_index_out) noexcept
{
    uint32_t template_index;

    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_add_tree_template");
    if (template_index_out == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (voxel_template_is_valid(&tree_template) == FT_FALSE)
        return (FT_ERR_INVALID_ARGUMENT);
    if (config.tree_template_count >= VOXEL_MAX_TREE_TEMPLATES)
        return (FT_ERR_FULL);
    template_index = config.tree_template_count;
    if (voxel_copy_tree_template(tree_template,
            config.tree_template_blocks[template_index],
            &config.tree_templates[template_index]) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    config.tree_template_count += 1U;
    *template_index_out = template_index;
    return (FT_ERR_SUCCESS);
}

static const voxel_tree_template *voxel_rebase_removed_template(
    const voxel_generation_config &config, const voxel_tree_template *reference,
    uint32_t removed_index) noexcept
{
    // References to external templates stay as they are.
    const uintptr_t offset = reinterpret_cast<uintptr_t>(reference)
        - reinterpret_cast<uintptr_t>(config.tree_templates);
    const uintptr_t index = offset / sizeof(voxel_tree_template);
    if (index > removed_index && index < config.tree_template_count
        && reference == &config.tree_templates[index])
        return (&config.tree_templates[index - 1U]);
    return (reference);
}

int32_t voxel_generation_config_remove_tree_template(
    voxel_generation_config &config, uint32_t template_index) noexcept
{
    uint32_t index;
    uint32_t biome_index;
    uint32_t biome_template_index;
    uint32_t kept_count;
    uint32_t old_template_index;
    uint32_t feature_index;

    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_remove_tree_template");
    if (template_index >= config.tree_template_count
        || config.tree_template_count > VOXEL_MAX_TREE_TEMPLATES)
        return (FT_ERR_OUT_OF_RANGE);
    feature_index = 0U;
    while (feature_index < VOXEL_MAX_FEATURE_RULES)
    {
        if (config.features[feature_index].template_data
            == &config.tree_templates[template_index])
            return (FT_ERR_INVALID_OPERATION);
        feature_index += 1U;
    }
    biome_index = 0U;
    while (biome_index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        if (config.biomes[biome_index].tree_template
            == &config.tree_templates[template_index])
            config.biomes[biome_index].tree_template = ft_nullptr;
        else
            config.biomes[biome_index].tree_template = voxel_rebase_removed_template(
                config, config.biomes[biome_index].tree_template, template_index);
        kept_count = 0U;
        biome_template_index = 0U;
        while (biome_template_index
            < config.biomes[biome_index].tree_template_count)
        {
            old_template_index = config.biomes[biome_index]
                .tree_template_indices[biome_template_index];
            if (old_template_index != template_index)
            {
                if (old_template_index > template_index)
                    old_template_index -= 1U;
                config.biomes[biome_index]
                    .tree_template_indices[kept_count] = old_template_index;
                kept_count += 1U;
            }
            biome_template_index += 1U;
        }
        config.biomes[biome_index].tree_template_count = kept_count;
        biome_index += 1U;
    }
    feature_index = 0U;
    while (feature_index < VOXEL_MAX_FEATURE_RULES)
    {
        config.features[feature_index].template_data = voxel_rebase_removed_template(
            config, config.features[feature_index].template_data, template_index);
        feature_index += 1U;
    }
    const uint32_t moved_count = config.tree_template_count - template_index - 1U;
    if (moved_count != 0U)
        ft_memmove(&config.tree_template_blocks[template_index],
            &config.tree_template_blocks[template_index + 1U],
            moved_count * sizeof(config.tree_template_blocks[0]));
    index = template_index;
    while (index + 1U < config.tree_template_count)
    {
        config.tree_templates[index] = config.tree_templates[index + 1U];
        config.tree_templates[index].blocks = config.tree_template_blocks[index];
        index += 1U;
    }
    config.tree_template_count -= 1U;
    config.tree_templates[config.tree_template_count].blocks = ft_nullptr;
    config.tree_templates[config.tree_template_count].block_count = 0U;
    ft_memset(config.tree_template_blocks[config.tree_template_count], 0,
        sizeof(config.tree_template_blocks[config.tree_template_count]));
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config_clear_tree_templates(
    voxel_generation_config &config) noexcept
{
    uint32_t index;

    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_clear_tree_templates");
    index = 0U;
    while (index < VOXEL_MAX_FEATURE_RULES)
    {
        if (config.features[index].template_data != ft_nullptr)
            return (FT_ERR_INVALID_OPERATION);
        index += 1U;
    }
    config.tree_template_count = 0U;
    index = 0U;
    while (index < VOXEL_MAX_TREE_TEMPLATES)
    {
        config.tree_templates[index].blocks = ft_nullptr;
        config.tree_templates[index].block_count = 0U;
        index += 1U;
    }
    ft_memset(config.tree_template_blocks, 0, sizeof(config.tree_template_blocks));
    index = 0U;
    while (index < VOXEL_MAX_CUSTOM_BIOMES)
    {
        config.biomes[index].tree_template_count = 0U;
        config.biomes[index].tree_template = ft_nullptr;
        index += 1U;
    }
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config_assign_tree_template_to_biome(
    voxel_generation_config &config, uint32_t biome_index,
    uint32_t template_index) noexcept
{
    uint32_t index;

    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_assign_tree_template_to_biome");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES
        || template_index >= config.tree_template_count)
        return (FT_ERR_OUT_OF_RANGE);
    index = 0U;
    while (index < config.biomes[biome_index].tree_template_count)
    {
        if (config.biomes[biome_index].tree_template_indices[index]
            == template_index)
            return (FT_ERR_ALREADY_EXISTS);
        index += 1U;
    }
    if (index >= VOXEL_MAX_BIOME_TREE_TEMPLATES)
        return (FT_ERR_FULL);
    config.biomes[biome_index].tree_template_indices[index] = template_index;
    config.biomes[biome_index].tree_template_count += 1U;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_config_remove_tree_template_from_biome(
    voxel_generation_config &config, uint32_t biome_index,
    uint32_t template_index) noexcept
{
    uint32_t index;
    uint32_t kept_count;

    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_remove_tree_template_from_biome");
    if (biome_index >= VOXEL_MAX_CUSTOM_BIOMES)
        return (FT_ERR_OUT_OF_RANGE);
    kept_count = 0U;
    index = 0U;
    while (index < config.biomes[biome_index].tree_template_count)
    {
        if (config.biomes[biome_index].tree_template_indices[index]
            != template_index)
        {
            config.biomes[biome_index].tree_template_indices[kept_count]
                = config.biomes[biome_index].tree_template_indices[index];
            kept_count += 1U;
        }
        index += 1U;
    }
    if (kept_count == config.biomes[biome_index].tree_template_count)
        return (FT_ERR_NOT_FOUND);
    config.biomes[biome_index].tree_template_count = kept_count;
    return (FT_ERR_SUCCESS);
}

const voxel_tree_template *voxel_generation_config_get_tree_template(
    const voxel_generation_config &config, uint32_t template_index) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_get_tree_template");
    if (template_index >= config.tree_template_count)
        return (ft_nullptr);
    return (&config.tree_templates[template_index]);
}

static ft_bool voxel_config_template_reference_is_valid(
    const voxel_generation_config &config, const voxel_tree_template *reference) noexcept
{
    if (reference == ft_nullptr)
        return (FT_TRUE);
    const uintptr_t offset = reinterpret_cast<uintptr_t>(reference)
        - reinterpret_cast<uintptr_t>(config.tree_templates);
    const uintptr_t index = offset / sizeof(voxel_tree_template);
    // The caller has already validated each active owned template.
    if (index < config.tree_template_count && reference == &config.tree_templates[index])
        return (FT_TRUE);
    return (voxel_template_is_valid(reference));
}

ft_bool voxel_generation_config_is_valid(
    const voxel_generation_config &config) noexcept
{
    voxel_lifecycle_guard::require_active(config, "voxel_generation_config_is_valid");
    uint32_t index;
    uint32_t biome_template_index;

    if (config.biome_count == 0U || config.biome_count > VOXEL_MAX_CUSTOM_BIOMES
        || (config.enable_biome_size_control != FT_FALSE
            && config.enable_biome_size_control != FT_TRUE)
        || config.tree_template_count > VOXEL_MAX_TREE_TEMPLATES
        || config.feature_count > VOXEL_MAX_FEATURE_RULES
        || config.ore_rule_count > VOXEL_MAX_ORE_RULES
        || config.large_noise_scale <= 0 || config.detail_noise_scale <= 0
        || config.detail_noise_percent < 0 || config.detail_noise_percent > 100
        || config.biome_size_min < VOXEL_BIOME_SIZE_MINIMUM
        || config.biome_size_max < config.biome_size_min
        || config.biome_size_max > VOXEL_BIOME_SIZE_MAXIMUM
        || config.water_chance_percent > 100
        || config.biome_transition_noise_scale <= 0
        || config.biome_transition_noise_strength > 100U
        || config.fluids.river_noise_scale <= 0
        || config.fluids.lake_noise_scale <= 0
        || config.fluids.river_width < 0
        || config.fluids.surface_river_depth == 0U
        || config.fluids.surface_river_depth > 16U
        || config.fluids.lake_chance_percent > 100
        || config.fluids.surface_lake_depth == 0U
        || config.fluids.surface_lake_depth > 16U
        || (config.fluids.enable_rivers != FT_FALSE
            && config.fluids.enable_rivers != FT_TRUE)
        || (config.fluids.enable_lakes != FT_FALSE
            && config.fluids.enable_lakes != FT_TRUE)
        || (config.fluids.enable_underground_lakes != FT_FALSE
            && config.fluids.enable_underground_lakes != FT_TRUE)
        || config.fluids.underground_lake_chance_percent > 100U
        || (config.fluids.enable_underground_lakes == FT_TRUE
            && (config.fluids.underground_lake_minimum_y < 1
                || config.fluids.underground_lake_maximum_y
                    < config.fluids.underground_lake_minimum_y
                || config.fluids.underground_lake_maximum_y
                    >= GAME_VOXEL_CHUNK_HEIGHT
                || config.fluids.underground_lake_depth == 0U
                || config.fluids.underground_lake_depth > 8U
                || config.fluids.underground_lake_maximum_y
                    - config.fluids.underground_lake_minimum_y + 1
                    < static_cast<int32_t>(config.fluids.underground_lake_depth)
                || config.fluids.underground_lake_floor_thickness == 0U
                || config.fluids.underground_lake_roof_thickness == 0U))
        || config.underground_structures.ravine_chance_percent > 100
        || config.underground_structures.cave_room_chance_percent > 100
        || config.underground_structures.minimum_height
            > config.underground_structures.maximum_height
        || config.underground_structures.cave_small_radius == 0U
        || config.underground_structures.cave_large_radius
            < config.underground_structures.cave_small_radius
        || config.underground_structures.cave_large_radius > 16U
        || config.underground_structures.cave_large_chance_percent > 100U
        || config.underground_structures.cave_entrance_chance_percent > 100U
        || config.underground_structures.cave_entrance_radius == 0U
        || config.underground_structures.cave_entrance_radius > 8U
        || config.underground_structures.cavern_room_chance_percent > 100U
        || (config.underground_structures.enable_cavern_rooms == FT_TRUE
            && (config.underground_structures.cavern_room_radius < 5U
                || config.underground_structures.cavern_room_radius > 32U))
        || (config.underground_structures.enable_cavern_rooms == FT_FALSE
            && (config.underground_structures.cavern_room_chance_percent != 0U
                || config.underground_structures.cavern_room_radius != 0U))
        || config.mountain_ridge_scale <= 0
        || config.erosion_noise_scale <= 0)
        return (FT_FALSE);
    index = 0U;
    while (index < config.tree_template_count)
    {
        if (voxel_template_is_valid(&config.tree_templates[index])
            == FT_FALSE)
            return (FT_FALSE);
        index += 1U;
    }
    if (config.layers.snow_cap_minimum_height < 0)
        return (FT_FALSE);
    index = 0U;
    while (index < config.biome_count)
    {
        if (config.biome_size_min_by_biome[index]
                < VOXEL_BIOME_SIZE_MINIMUM
            || config.biome_size_max_by_biome[index]
                < config.biome_size_min_by_biome[index]
            || config.biome_size_max_by_biome[index]
                > VOXEL_BIOME_SIZE_MAXIMUM
            || (config.biome_size_override_enabled[index] != FT_FALSE
                && config.biome_size_override_enabled[index] != FT_TRUE))
            return (FT_FALSE);
        if (config.biomes[index].is_initialised() == FT_FALSE
            || config.biomes[index].profile.height_variation < 0
            || config.biomes[index].profile.topsoil_depth < 0
            || config.biomes[index].shrub_chance_percent > 100
            || config.biomes[index].tree_chance_percent > 100
            || config.biomes[index].tree_template_count
                > VOXEL_MAX_BIOME_TREE_TEMPLATES
            || voxel_block_is_known(config.biomes[index].surface_block_id)
                == FT_FALSE
            || voxel_block_is_known(config.biomes[index].subsurface_block_id)
                == FT_FALSE
            || voxel_block_is_known(config.biomes[index].deep_block_id)
                == FT_FALSE
            || voxel_config_template_reference_is_valid(config,
                config.biomes[index].tree_template)
                == FT_FALSE)
            return (FT_FALSE);
        biome_template_index = 0U;
        while (biome_template_index
            < config.biomes[index].tree_template_count)
        {
            if (config.biomes[index].tree_template_indices[
                    biome_template_index] >= config.tree_template_count)
                return (FT_FALSE);
            biome_template_index += 1U;
        }
        index += 1U;
    }
    index = 0U;
    while (index < config.ore_rule_count)
    {
        if (config.ores[index].is_initialised() == FT_FALSE
            || voxel_block_is_known(config.ores[index].block_id) == FT_FALSE
            || config.ores[index].minimum_height
                > config.ores[index].maximum_height
            || config.ores[index].minimum_height < 0
            || config.ores[index].maximum_height >= GAME_VOXEL_CHUNK_HEIGHT
            || config.ores[index].vein_size == 0U
            || config.ores[index].chance_percent > 100U)
            return (FT_FALSE);
        index += 1U;
    }
    if (voxel_block_is_known(config.layers.beach_block_id) == FT_FALSE
        || voxel_block_is_known(config.layers.underwater_block_id)
            == FT_FALSE
        || voxel_block_is_known(config.layers.snow_cap_block_id)
            == FT_FALSE)
        return (FT_FALSE);
    index = 0U;
    while (index < config.feature_count)
    {
        if (config.features[index].is_initialised() == FT_FALSE
            || config.features[index].chance_percent > 100
            || config.features[index].biome_index < -1
            || config.features[index].biome_index >=
                static_cast<int32_t>(config.biome_count)
            || config.features[index].minimum_height
                > config.features[index].maximum_height
            || voxel_config_template_reference_is_valid(config,
                config.features[index].template_data)
                == FT_FALSE)
            return (FT_FALSE);
        index += 1U;
    }
    if (config.underground_structures.is_initialised() == FT_FALSE
        || config.fluids.is_initialised() == FT_FALSE
        || config.layers.is_initialised() == FT_FALSE)
        return (FT_FALSE);
    return (FT_TRUE);
}

voxel_generation_context::voxel_generation_context() noexcept
    : _config(), _configuration_signature(0U), _region_configuration_signature(0U),
      _initialised_state(FT_CLASS_STATE_UNINITIALISED)
{
    return ;
}

voxel_generation_context::~voxel_generation_context() noexcept
{
    this->destroy();
    return ;
}

int32_t voxel_generation_context::initialize(
    const voxel_generation_config &config) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "voxel_generation_context::initialize",
            "called while object is already initialised");
    if (config.is_initialised() == FT_FALSE)
        errno_abort_lifecycle(config._initialised_state,
            "voxel_generation_context::initialize", "inactive configuration");
    if (voxel_generation_config_is_valid(config) == FT_FALSE)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_config.initialize(config) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_configuration_signature = voxel_generation_config_signature(
        this->_config);
    this->_region_configuration_signature = this->_configuration_signature;
    if (this->_config.allow_cross_chunk_features != FT_TRUE
        || this->_config.cross_chunk_block_writer == ft_nullptr)
        this->_region_configuration_signature = voxel_configuration_signature(
            this->_config, FT_TRUE, FT_TRUE);
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t voxel_generation_context::destroy() noexcept
{
    this->_config.destroy();
    this->_configuration_signature = 0U;
    this->_region_configuration_signature = 0U;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t voxel_generation_context::move(
    voxel_generation_context &other) noexcept
{
    int32_t error_code;

    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "voxel_generation_context::move",
            "called with uninitialised source object");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        this->destroy();
    if (other._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    error_code = this->initialize(other._config);
    if (error_code != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(error_code));
    other.destroy();
    return (FT_ERR_SUCCESS);
}

ft_bool voxel_generation_context::is_initialised() const noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        return (FT_TRUE);
    return (FT_FALSE);
}

const voxel_generation_config &voxel_generation_context::config() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_context::config");
    return (this->_config);
}

uint32_t voxel_generation_context::configuration_signature() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_context::configuration_signature");
    return (this->_configuration_signature);
}

uint32_t voxel_generation_context::region_configuration_signature() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "voxel_generation_context::region_configuration_signature");
    return (this->_region_configuration_signature);
}

int32_t voxel_generation_context_initialize(
    voxel_generation_context &context,
    const voxel_generation_config &config) noexcept
{
    return (context.initialize(config));
}

ft_bool voxel_generation_context_is_initialised(
    const voxel_generation_context &context) noexcept
{
    return (context.is_initialised());
}

voxel_biome_profile voxel_get_biome_profile(voxel_biome biome) noexcept
{
    voxel_biome_profile biome_profile;

    if (biome == VOXEL_BIOME_HILLS)
    {
        biome_profile.surface_height = 80;
        biome_profile.height_variation = 8;
        biome_profile.topsoil_depth = 4;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_DESERT)
    {
        biome_profile.surface_height = 78;
        biome_profile.height_variation = 4;
        biome_profile.topsoil_depth = 5;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_CANYON)
    {
        /* Plateau; the terracing and gorges are shaped in generation. */
        biome_profile.surface_height = 96;
        biome_profile.height_variation = 5;
        biome_profile.topsoil_depth = 6;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_SWAMP)
    {
        /* Just above sea level so only the low spots flood into pools. */
        biome_profile.surface_height = 73;
        biome_profile.height_variation = 3;
        biome_profile.topsoil_depth = 3;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_SEQUOIA_FOREST)
    {
        biome_profile.surface_height = 88;
        biome_profile.height_variation = 9;
        biome_profile.topsoil_depth = 4;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_SAVANNA)
    {
        biome_profile.surface_height = 79;
        biome_profile.height_variation = 3;
        biome_profile.topsoil_depth = 3;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_ISLAND)
    {
        /* Sea floor; islands are lifted out of it in generation. */
        biome_profile.surface_height = 56;
        biome_profile.height_variation = 3;
        biome_profile.topsoil_depth = 3;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_SNOW)
    {
        biome_profile.surface_height = 84;
        biome_profile.height_variation = 6;
        biome_profile.topsoil_depth = 4;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_MOUNTAINS)
    {
        biome_profile.surface_height = 100;
        biome_profile.height_variation = 14;
        biome_profile.topsoil_depth = 2;
        return (biome_profile);
    }
    if (biome == VOXEL_BIOME_PLAINS)
    {
        /* Kept clear of sea level (72) so dips do not turn into puddles. */
        biome_profile.surface_height = 79;
        biome_profile.height_variation = 2;
        biome_profile.topsoil_depth = 3;
        return (biome_profile);
    }
    biome_profile.surface_height = VOXEL_GENERATOR_SURFACE_HEIGHT;
    biome_profile.height_variation = 2;
    biome_profile.topsoil_depth = 3;
    return (biome_profile);
}

ft_bool voxel_can_place_tree_template(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    const voxel_tree_template &tree_template) noexcept
{
    if (tree_template.blocks == ft_nullptr)
        return (FT_FALSE);
    ft_bool locked = FT_FALSE;
    ft_bool can_place = FT_TRUE;
    uint32_t block_index = 0U;
    while (block_index < tree_template.block_count)
    {
        const voxel_tree_template_block &block = tree_template.blocks[block_index];
        const int64_t target_x = static_cast<int64_t>(local_origin_x) + block.offset_x;
        const int64_t target_y = static_cast<int64_t>(local_origin_y) + block.offset_y;
        const int64_t target_z = static_cast<int64_t>(local_origin_z) + block.offset_z;
        if (static_cast<uint64_t>(target_x) >= GAME_VOXEL_CHUNK_WIDTH
            || static_cast<uint64_t>(target_y) >= GAME_VOXEL_CHUNK_HEIGHT
            || static_cast<uint64_t>(target_z) >= GAME_VOXEL_CHUNK_DEPTH)
        {
            can_place = FT_FALSE;
            break ;
        }
        if (!locked)
        {
            errno_abort_if_uninitialised_or_destroyed(chunk._initialised_state,
                "game_voxel_chunk::read_block");
            if (chunk._access_lock == ft_nullptr)
            {
                game_voxel_chunk::set_error(FT_ERR_INVALID_STATE);
                return (FT_FALSE);
            }
            const int32_t lock_error = pt_rwlock_strategy_rdlock(chunk._access_lock);
            if (lock_error != FT_ERR_SUCCESS)
            {
                game_voxel_chunk::set_error(lock_error);
                return (FT_FALSE);
            }
            locked = FT_TRUE;
        }
        uint32_t block_id;
        if (chunk.read_block_locked(static_cast<int32_t>(target_x), static_cast<int32_t>(target_y),
                static_cast<int32_t>(target_z), &block_id) != FT_ERR_SUCCESS
            || voxel_block_is_replaceable(block_id) == FT_FALSE)
        {
            can_place = FT_FALSE;
            break ;
        }
        block_index += 1;
    }
    if (locked)
        (void)pt_rwlock_strategy_rdunlock(chunk._access_lock);
    return (can_place);
}

int32_t voxel_place_tree_template(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    const voxel_tree_template &tree_template) noexcept
{
    if (tree_template.blocks == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    if (tree_template.block_count == 0U)
        return (FT_ERR_SUCCESS);
    if (tree_template.block_count <= VOXEL_MAX_TREE_TEMPLATE_BLOCKS)
    {
        game_voxel_generated_block blocks[VOXEL_MAX_TREE_TEMPLATE_BLOCKS];
        for (uint32_t index = 0U; index < tree_template.block_count; ++index)
        {
            const voxel_tree_template_block &block = tree_template.blocks[index];
            const int64_t x = static_cast<int64_t>(local_origin_x) + block.offset_x;
            const int64_t y = static_cast<int64_t>(local_origin_y) + block.offset_y;
            const int64_t z = static_cast<int64_t>(local_origin_z) + block.offset_z;
            if (static_cast<uint64_t>(x) >= GAME_VOXEL_CHUNK_WIDTH
                || static_cast<uint64_t>(y) >= GAME_VOXEL_CHUNK_HEIGHT
                || static_cast<uint64_t>(z) >= GAME_VOXEL_CHUNK_DEPTH)
                return (FT_ERR_INVALID_OPERATION);
            blocks[index] = {static_cast<int32_t>(x), static_cast<int32_t>(y),
                static_cast<int32_t>(z), block.block_id};
        }
        return (chunk.apply_player_blocks_if(blocks, tree_template.block_count,
            voxel_block_is_replaceable));
    }
    if (voxel_can_place_tree_template(chunk, local_origin_x, local_origin_y,
            local_origin_z, tree_template) == FT_FALSE)
        return (FT_ERR_INVALID_OPERATION);
    uint32_t block_index;
    block_index = 0;
    while (block_index < tree_template.block_count)
    {
        const voxel_tree_template_block &block = tree_template.blocks[block_index];
        const int32_t error_code = chunk.write_block(local_origin_x + block.offset_x,
            local_origin_y + block.offset_y, local_origin_z + block.offset_z, block.block_id);
        if (error_code != FT_ERR_SUCCESS)
            return (error_code);
        block_index += 1;
    }
    return (FT_ERR_SUCCESS);
}

#endif
