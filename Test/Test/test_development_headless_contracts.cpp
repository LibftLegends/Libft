#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Headless/headless.hpp"

FT_TEST(test_development_headless_additional_boundaries)
{
    ft_headless_run run{{60,0,0},UINT64_MAX,0,0};
    uint64_t input = 0;
    auto step = [](void *,const ft_simulation_tick &,uint64_t &) noexcept -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, headless_advance(run,&input,1,step,nullptr));
    FT_ASSERT_EQ(UINT64_MAX, run.next);
    return (1);
}

FT_TEST(test_development_headless_retry)
{
    ft_headless_run run{{60,1,2},0,0,0};
    uint64_t inputs[3]{3,1,0};
    uint64_t fail = 1;
    auto step = [](void *context,const ft_simulation_tick &tick,uint64_t &digest) noexcept -> int32_t
    {
        digest += tick.actions.pressed + tick.actions.released;
        if (*static_cast<uint64_t *>(context) == tick.index)
            return (FT_ERR_IO);
        return (0);
    };
    FT_ASSERT_EQ(FT_ERR_IO, headless_advance(run,inputs,3,step,&fail));
    FT_ASSERT_EQ(1U, run.next);
    FT_ASSERT_EQ(3U, run.digest);
    fail = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headless_advance(run,inputs+1,2,step,&fail));
    FT_ASSERT_EQ(6U, run.digest);
    FT_ASSERT_EQ(3U, run.next);
    FT_ASSERT_EQ(0U, run.held);
    return (1);
}

FT_TEST(test_development_headless_invalid)
{
    ft_headless_run run{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, headless_advance(run,nullptr,1,nullptr,nullptr));
    FT_ASSERT_EQ(0U, run.next);
    return (1);
}
