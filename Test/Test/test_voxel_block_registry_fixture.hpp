#ifndef TEST_VOXEL_BLOCK_REGISTRY_FIXTURE_HPP
# define TEST_VOXEL_BLOCK_REGISTRY_FIXTURE_HPP

#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_block_registry.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>

struct voxel_registry_fixture
{
    voxel_block_registration registration = {};
    uint32_t identifier = UINT32_MAX;
    ft_bool owns_directory = FT_FALSE;

    voxel_registry_fixture()
    {
        voxel_runtime_reset_for_tests();
        registration.name = "test:registry_probe";
        registration.metadata.solid = FT_TRUE;
        registration.metadata.hardness = 17U;
        registration.metadata.breakable = FT_TRUE;
        uint32_t index = 0U;
        while (index < VOXEL_BLOCK_ASSET_FACE_COUNT)
        {
            registration.asset_paths[index] = "voxel_probe/face.bin";
            index++;
        }
    }

    ~voxel_registry_fixture()
    {
        voxel_runtime_reset_for_tests();
        if (owns_directory)
        {
            std::remove("voxel_probe/face.bin");
            std::remove("voxel_probe/west.bin");
            std::error_code error;
            std::filesystem::remove("voxel_probe", error);
        }
    }

    ft_bool write_face(const char *path, ft_size_t size = 4U)
    {
        if (!owns_directory)
        {
            std::error_code error;
            if (!std::filesystem::create_directory("voxel_probe", error))
                return (FT_FALSE);
            owns_directory = FT_TRUE;
        }
        uint8_t bytes[1025] = { 0x41, 0x00, 0xff, 0x42 };
        if (size > sizeof(bytes))
            return (FT_FALSE);
        std::FILE *stream = std::fopen(path, "wb");
        if (!stream)
            return (FT_FALSE);
        const auto written = std::fwrite(bytes, 1U, size, stream);
        if (std::fclose(stream) != 0 || written != size)
            return (FT_FALSE);
        return (FT_TRUE);
    }

    ft_bool prepare()
    {
        return (write_face("voxel_probe/face.bin"));
    }

    int32_t publish()
    {
        return (voxel_register_block(registration, &identifier));
    }

    ft_bool unpublished() const
    {
        uint32_t output = UINT32_MAX;
        return (identifier == UINT32_MAX
            && voxel_find_block_id_by_name(registration.name, &output) == FT_ERR_NOT_FOUND
            && output == UINT32_MAX);
    }

    ft_bool matches(voxel_block_asset_face face, ft_size_t expected_size = 4U) const
    {
        uint32_t output = UINT32_MAX;
        ft_size_t size = 0U;
        const char *path = voxel_get_block_asset_path(identifier, face);
        const uint8_t *bytes = voxel_get_block_asset_data(identifier, face, &size);
        return (identifier == VOXEL_BUILTIN_BLOCK_COUNT
            && voxel_find_block_id_by_name(registration.name, &output) == FT_ERR_SUCCESS
            && output == identifier && voxel_block_hardness(identifier) == 17U
            && voxel_block_is_solid(identifier) == FT_TRUE
            && path && std::strcmp(path, registration.asset_paths[face]) == 0
            && bytes && size == expected_size && std::memcmp(bytes, "A\0\xff" "B", 4U) == 0);
    }
};

#endif
