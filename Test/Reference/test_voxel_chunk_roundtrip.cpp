#include "../../Modules/Voxel/Block/types.hpp"
#include "../../Modules/Voxel/Mesh/mesh.hpp"
#include "../../Modules/Memory/Buffer/byte_buffer.hpp"

static ft_bool check_cube(const chunk_mesh &mesh, int32_t x, int32_t y, int32_t z)
{
    if (!mesh.has_occupied_bounds || mesh.vertices.size() != 24U
        || mesh.indices.size() != 36U || mesh.solid_indices.size() != 36U
        || mesh.water_indices.size() != 0U)
        return (FT_FALSE);
    uint32_t corners[6] = {};
    ft_size_t index = 0U;
    while (index < mesh.vertices.size())
    {
        const chunk_mesh_vertex &vertex = mesh.vertices[index++];
        const int32_t dx = vertex.coordinate_x - x;
        const int32_t dy = vertex.coordinate_y - y;
        const int32_t dz = vertex.coordinate_z - z;
        if (vertex.block_id != VOXEL_GENERATOR_STONE_BLOCK || vertex.face >= 6U
            || dx < 0 || dy < 0 || dz < 0 || dx > 1 || dy > 1 || dz > 1)
            return (FT_FALSE);
        corners[vertex.face] |= 1U << (dx + 2 * dy + 4 * dz);
    }
    if (corners[CHUNK_MESH_FACE_WEST] != 0x55U || corners[CHUNK_MESH_FACE_EAST] != 0xaaU
        || corners[CHUNK_MESH_FACE_DOWN] != 0x33U || corners[CHUNK_MESH_FACE_UP] != 0xccU
        || corners[CHUNK_MESH_FACE_NORTH] != 0x0fU || corners[CHUNK_MESH_FACE_SOUTH] != 0xf0U)
        return (FT_FALSE);
    index = 0U;
    while (index < mesh.indices.size())
    {
        if (mesh.indices[index] >= mesh.vertices.size()
            || mesh.indices[index] != mesh.solid_indices[index])
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

static ft_bool round_trip(chunk_mesh &mesh, int32_t x, int32_t y, int32_t z)
{
    game_voxel_chunk source;
    game_voxel_chunk restored;
    ft_byte_buffer buffer;
    uint32_t block = 0U;

    if (source.initialize() != FT_ERR_SUCCESS || buffer.initialize() != FT_ERR_SUCCESS
        || source.write_block(x, y, z, VOXEL_GENERATOR_STONE_BLOCK) != FT_ERR_SUCCESS
        || source.serialize(buffer) != FT_ERR_SUCCESS || source.destroy() != FT_ERR_SUCCESS
        || restored.initialize() != FT_ERR_SUCCESS || restored.deserialize(buffer) != FT_ERR_SUCCESS
        || buffer.destroy() != FT_ERR_SUCCESS || restored.read_block(x, y, z, &block) != FT_ERR_SUCCESS
        || block != VOXEL_GENERATOR_STONE_BLOCK)
        return (FT_FALSE);
    if (chunk_mesh_generate_from_chunk(mesh, restored) != FT_ERR_SUCCESS
        || restored.destroy() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (check_cube(mesh, x, y, z));
}

int main()
{
    chunk_mesh mesh;
    int32_t corner = 0;

    if (chunk_mesh_initialize(mesh) != FT_ERR_SUCCESS)
        return (1);
    while (corner < 8)
    {
        if (!round_trip(mesh, (corner & 1) * (GAME_VOXEL_CHUNK_WIDTH - 1),
                ((corner >> 1) & 1) * (GAME_VOXEL_CHUNK_HEIGHT - 1),
                ((corner >> 2) & 1) * (GAME_VOXEL_CHUNK_DEPTH - 1)))
            return (2 + corner);
        ++corner;
    }
    if (!round_trip(mesh, 5, 37, 9))
        return (10);
    if (chunk_mesh_destroy(mesh) != FT_ERR_SUCCESS)
        return (11);
    return (0);
}
