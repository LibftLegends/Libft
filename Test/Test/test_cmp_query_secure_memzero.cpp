#include "../test_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>


// CSY-24
FT_TEST(test_cmp_query_wipe_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cmp_secure_memzero(ft_nullptr, 3U));
    return (1);
}

// CSY-25
FT_TEST(test_cmp_query_wipe_empty)
{
    int8_t bytes[] = {-8, 4, -1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_secure_memzero(bytes, 0U));
    FT_ASSERT_EQ(-8, bytes[0]);
    FT_ASSERT_EQ(4, bytes[1]);
    FT_ASSERT_EQ(-1, bytes[2]);
    return (1);
}
