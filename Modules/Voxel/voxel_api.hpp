#ifndef VOXEL_API_HPP
# define VOXEL_API_HPP

#ifdef GAME_USE_VOXEL_REGION_BACKEND

# include "voxel_generation.hpp"
# include "../Memory/Buffer/byte_buffer.hpp"

class game_voxel_region;

int32_t voxel_default_generation_config(
    voxel_generation_config &config) noexcept;
int32_t voxel_generation_config_add_tree_template(
    voxel_generation_config &config,
    const voxel_tree_template &tree_template,
    uint32_t *template_index_out) noexcept;
int32_t voxel_generation_config_remove_tree_template(
    voxel_generation_config &config, uint32_t template_index) noexcept;
int32_t voxel_generation_config_clear_tree_templates(
    voxel_generation_config &config) noexcept;
int32_t voxel_generation_config_assign_tree_template_to_biome(
    voxel_generation_config &config, uint32_t biome_index,
    uint32_t template_index) noexcept;
int32_t voxel_generation_config_remove_tree_template_from_biome(
    voxel_generation_config &config, uint32_t biome_index,
    uint32_t template_index) noexcept;
const voxel_tree_template *voxel_generation_config_get_tree_template(
    const voxel_generation_config &config, uint32_t template_index) noexcept;
uint32_t voxel_generation_config_signature(
    const voxel_generation_config &config) noexcept;
ft_bool voxel_generation_config_is_valid(
    const voxel_generation_config &config) noexcept;
int32_t voxel_generation_context_initialize(
    voxel_generation_context &context,
    const voxel_generation_config &config) noexcept;
ft_bool voxel_generation_context_is_initialised(
    const voxel_generation_context &context) noexcept;
int32_t voxel_generation_config_serialize(
    const voxel_generation_config &config, ft_byte_buffer &buffer) noexcept;
int32_t voxel_generation_config_deserialize(
    voxel_generation_config &config, ft_byte_buffer &buffer) noexcept;
int32_t voxel_generation_config_save_file(const char *file_path,
    const voxel_generation_config &config) noexcept;
int32_t voxel_generation_config_load_file(const char *file_path,
    voxel_generation_config &config) noexcept;
uint32_t voxel_select_biome(const voxel_generation_config &config,
    uint64_t seed_value, int32_t world_block_x, int32_t world_block_z) noexcept;
int32_t voxel_get_biome_zone_width(
    const voxel_generation_config &config, uint64_t seed_value) noexcept;
int32_t voxel_get_biome_zone_width_for_biome(
    const voxel_generation_config &config, uint64_t seed_value,
    uint32_t biome_index) noexcept;
uint32_t voxel_get_biome_index(const voxel_generation_config &config,
    int32_t world_block_x, int32_t world_block_z,
    const char *seed_string = ft_nullptr) noexcept;

voxel_biome voxel_get_biome(int32_t world_block_x, int32_t world_block_z,
    const char *seed_string = ft_nullptr) noexcept;
voxel_biome_profile voxel_get_biome_profile(voxel_biome biome) noexcept;

// Keep runtime blocks registered while reading borrowed metadata or use a block handle.
const voxel_block_metadata &voxel_get_block_metadata(
    uint32_t block_id) noexcept;
ft_bool voxel_block_is_known(uint32_t block_id) noexcept;
ft_bool voxel_block_is_solid(uint32_t block_id) noexcept;
ft_bool voxel_block_is_transparent(uint32_t block_id) noexcept;
ft_bool voxel_block_is_liquid(uint32_t block_id) noexcept;
ft_bool voxel_block_is_fluid_source(uint32_t block_id) noexcept;
ft_bool voxel_block_is_flowing_water(uint32_t block_id) noexcept;
ft_bool voxel_block_is_flowing_lava(uint32_t block_id) noexcept;
/* Source or flowing, of either fluid. */
ft_bool voxel_block_is_water_fluid(uint32_t block_id) noexcept;
ft_bool voxel_block_is_lava_fluid(uint32_t block_id) noexcept;
/* How much fluid a block holds: sources are 8 (water) and 4 (lava), flowing
 * water 7 down to 1, flowing lava 3 down to 1, anything else 0. */
uint32_t voxel_fluid_level(uint32_t block_id) noexcept;
uint32_t voxel_flowing_water_for_level(uint32_t level) noexcept;
uint32_t voxel_flowing_lava_for_level(uint32_t level) noexcept;
/* Plants drawn as two crossed quads instead of a cube. */
ft_bool voxel_block_is_cross_plant(uint32_t block_id) noexcept;
/* The most blocks a grown tree has. */
# define VOXEL_GROWN_TREE_CAPACITY 800U
/* The blocks of the tree a sapling grows into, as offsets from the sapling's
 * own cell (the first trunk block is at 0, 0, 0), built by the same code that
 * plants the world's trees. The seed varies height, girth and crown, so each
 * sapling grows a different tree. Oak saplings sometimes make a big oak.
 * FT_ERR_INVALID_ARGUMENT for a block that is not a sapling. */
int32_t voxel_grow_tree(uint32_t sapling_block_id, uint64_t seed,
    voxel_tree_template_block *blocks_out, uint32_t capacity,
    uint32_t *count_out) noexcept;
ft_bool voxel_block_is_flowing_fluid(uint32_t block_id) noexcept;
ft_bool voxel_block_is_replaceable(uint32_t block_id) noexcept;
ft_bool voxel_block_can_host_ore(uint32_t block_id) noexcept;
ft_bool voxel_block_is_ore(uint32_t block_id) noexcept;
ft_bool voxel_block_emits_light(uint32_t block_id) noexcept;
uint8_t voxel_block_emitted_light_level(uint32_t block_id) noexcept;
uint8_t voxel_block_light_attenuation(uint32_t block_id) noexcept;
ft_bool voxel_block_occludes_faces(uint32_t block_id) noexcept;
uint32_t voxel_block_hardness(uint32_t block_id) noexcept;
ft_bool voxel_block_is_breakable(uint32_t block_id) noexcept;
int32_t voxel_register_block(const voxel_block_registration &registration,
    uint32_t *block_id_out) noexcept;
int32_t voxel_unregister_block(uint32_t block_id) noexcept;
int32_t voxel_register_block_from_root(
    const voxel_block_registration &registration, const char *asset_root,
    uint32_t *block_id_out) noexcept;
// Runtime names and asset views are borrowed and require synchronization with unregister.
const char *voxel_get_block_name(uint32_t block_id) noexcept;
int32_t voxel_find_block_id_by_name(const char *name,
    uint32_t *block_id_out) noexcept;
const char *voxel_get_block_asset_path(uint32_t block_id,
    voxel_block_asset_face face) noexcept;
const uint8_t *voxel_get_block_asset_data(uint32_t block_id,
    voxel_block_asset_face face, ft_size_t *size_out) noexcept;

uint32_t voxel_surface_block_for_biome(voxel_biome biome) noexcept;
uint32_t voxel_subsurface_block_for_biome(voxel_biome biome) noexcept;
uint32_t voxel_deep_block_for_biome(voxel_biome biome) noexcept;
ft_bool voxel_biome_has_shrubs(voxel_biome biome) noexcept;
ft_bool voxel_biome_has_trees(voxel_biome biome) noexcept;
const voxel_tree_template &voxel_small_oak_tree_template(
    uint32_t variant_index = 0U) noexcept;
const voxel_tree_template &voxel_small_pine_tree_template(
    uint32_t variant_index = 0U) noexcept;
const voxel_tree_template &voxel_small_cactus_tree_template(
    uint32_t variant_index = 0U) noexcept;
const voxel_tree_template &voxel_large_oak_tree_template(
    uint32_t variant_index = 0U) noexcept;
const voxel_tree_template &voxel_large_pine_tree_template(
    uint32_t variant_index = 0U) noexcept;
const voxel_tree_template &voxel_small_oak_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_small_pine_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_small_cactus_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_large_oak_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_large_pine_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_acacia_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_redwood_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_swamp_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_palm_tree_template_variant(
    uint32_t variant_index) noexcept;
const voxel_tree_template &voxel_tree_template_for_biome(
    voxel_biome biome) noexcept;
const voxel_tree_template &voxel_tree_template_for_biome(
    voxel_biome biome, uint64_t seed_value) noexcept;
ft_bool voxel_can_place_tree_template(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    const voxel_tree_template &tree_template) noexcept;
// Checks every target before writing. A failed write can leave earlier blocks placed.
int32_t voxel_place_tree_template(game_voxel_chunk &chunk,
    int32_t local_origin_x, int32_t local_origin_y, int32_t local_origin_z,
    const voxel_tree_template &tree_template) noexcept;

int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    const char *seed_string = ft_nullptr) noexcept;
int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string = ft_nullptr) noexcept;
int32_t voxel_generate_chunk(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &config) noexcept;
int32_t voxel_generate_chunk_with_context(game_voxel_chunk &chunk,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string,
    const voxel_generation_context &context) noexcept;
int32_t voxel_generate_chunk_with_stage_mask(
    game_voxel_chunk &chunk, int32_t world_block_origin_x,
    int32_t world_block_origin_z, const char *seed_string,
    const voxel_generation_config &config, uint32_t stage_mask) noexcept;
int32_t voxel_generate_chunk_at_world_coordinate(game_voxel_chunk &chunk,
    const voxel_world_chunk_coordinate &coordinate,
    const char *seed_string, const voxel_generation_config &config) noexcept;
int32_t voxel_generate_chunk_in_region(game_voxel_region &region,
    int32_t world_block_origin_x, int32_t world_block_origin_z,
    const char *seed_string, const voxel_generation_config &config) noexcept;
int32_t voxel_generate_chunk_in_region_with_context(
    game_voxel_region &region, int32_t world_block_origin_x,
    int32_t world_block_origin_z, const char *seed_string,
    const voxel_generation_context &context) noexcept;

#endif

#endif
