#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/open_dir.hpp"
#include "../../Modules/Errno/errno.hpp"

FT_TEST(test_file_create_directory_reports_missing_parent_failure)
{
    filesystem_fixture fixture;
    FT_ASSERT(fixture.create());
    FT_ASSERT(!std::filesystem::exists(fixture.leaf));
    FT_ASSERT_EQ(FT_ERR_IO, file_create_directory(fixture.nested, 0700));
    FT_ASSERT(!std::filesystem::exists(fixture.leaf));
    return (1);
}
