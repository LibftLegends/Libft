#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <sys/types.h>
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"

FT_TEST(test_file_get_permissions_reports_existing_file)
{
    const char *file_path;
    mode_t permissions;

    file_path = "test_file_get_permissions_value.txt";
    (void)file_delete(file_path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(file_path, "x", 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_file_set_permissions(file_path, 6, 4, 0, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_get_permissions(file_path, &permissions));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(0600, permissions & 0600);
#else
    FT_ASSERT_EQ(0640, permissions & 0777);
#endif
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(file_path));
    return (1);
}
