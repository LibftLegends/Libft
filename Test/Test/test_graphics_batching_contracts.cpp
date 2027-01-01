#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Batching/batching.hpp"

FT_TEST(test_graphics_batching_additional_boundaries)
{
    ft_batch_item item{0,{{},{0,0,1,1}}};
    ft_sprite_instance buffer{};
    ft_size_t cursor = 0;
    auto submit = [](void *,uint64_t,const ft_sprite_instance *,ft_size_t) noexcept -> int32_t
    {
        return (0);
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, batch_visible(&item,1,{0,0,1,1},&buffer,1,submit,nullptr,cursor));
    FT_ASSERT_EQ(0U, cursor);
    return (1);
}

FT_TEST(test_graphics_batching_order)
{
    ft_batch_item items[4] = {{1,{{},{0,0,1,1}}},{2,{{},{10,0,1,1}}},{1,{{},{2,0,1,1}}},{2,{{},{3,0,1,1}}}};
    ft_sprite_instance buffer[4]{};
    ft_size_t cursor = 0;
    uint64_t calls = 0;
    auto submit = [](void *context, uint64_t atlas, const ft_sprite_instance *, ft_size_t count) noexcept -> int32_t
    {
        uint64_t &record = *static_cast<uint64_t *>(context);
        record = record * 100 + atlas * 10 + count;
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, batch_visible(items,4,{0,0,10,10},buffer,4,submit,&calls,cursor));
    FT_ASSERT_EQ(1221U, calls);
    FT_ASSERT_EQ(4U, cursor);
    return (1);
}

FT_TEST(test_graphics_batching_resume)
{
    ft_batch_item item{1,{{},{0,0,1,1}}};
    ft_sprite_instance buffer{};
    ft_size_t cursor = 0;
    int32_t status = FT_ERR_IO;
    auto submit = [](void *context, uint64_t, const ft_sprite_instance *, ft_size_t) noexcept -> int32_t
    {
        return (*static_cast<int32_t *>(context));
    };
    FT_ASSERT_EQ(FT_ERR_IO, batch_visible(&item,1,{0,0,1,1},&buffer,1,submit,&status,cursor));
    FT_ASSERT_EQ(0U, cursor);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, batch_visible(&item,1,{0,0,1,1},&buffer,1,submit,&status,cursor));
    FT_ASSERT_EQ(1U, cursor);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, batch_visible(&item,1,{0,0,1,1},&buffer,0,submit,&status,cursor));
    return (1);
}
