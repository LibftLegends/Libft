#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_canvas_resolve_fresh_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.resolve(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_resolve_destroyed_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.resolve(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_canvas_resolve_failed_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.resolve(source);
        return ;
    }));
    return (1);
}
