#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Mesh/upload.hpp"
#include <cfloat>

FT_TEST(test_graphics_mesh_upload_retry)
{
    ft_render_position vertices[3]{};
    uint32_t indices[3]{0,1,3};
    ft_mesh_view mesh{vertices,3,indices,3};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_validate_upload(mesh));
    indices[2] = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mesh_validate_upload(mesh));
    vertices[2].x = DBL_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_validate_upload(mesh));
    mesh.index_count = static_cast<ft_size_t>(UINT32_MAX);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, mesh_validate_upload(mesh));
    mesh.index_count = 2;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_validate_upload(mesh));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, mesh_validate_upload({}));
    return (1);
}
