#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// BHS-01
FT_TEST(test_basic_bhs_01_member_pointer)
{
    struct sample
    {
        int32_t value;
    };
    int32_t sample::*member = ft_nullptr;
    FT_ASSERT(member == nullptr);
    return (1);
}

// BHS-02
FT_TEST(test_basic_bhs_02_function_pointer)
{
    int32_t (*callback)(int32_t) = ft_nullptr;
    FT_ASSERT(callback == nullptr);
    return (1);
}
