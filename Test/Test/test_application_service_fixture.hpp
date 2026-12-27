#pragma once
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Application/application.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/Template/vector.hpp"

namespace
{
struct auth_database
{
    ft_string path;
    ft_string root;
    ft_string name;

    int32_t prepare(const char *contents =
        "{\"kv_store\":{\"application/auth/users/fixture-user\":\"record\"}}")
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_service", "json", &path));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), contents, std::strlen(contents)));
        return (1);
    }

    ~auth_database()
    {
        if (path.is_initialised() && !path.empty())
            (void)file_delete(path.c_str());
    }
};
}
