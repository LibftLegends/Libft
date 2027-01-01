#include "../../Modules/Graphics/Batching/batching.hpp"
#include <chrono>
#include <cstdio>

struct batch_stats
{
    int32_t next;
    uint32_t submissions;
};

static int32_t check_visible(void *context, uint64_t atlas, const ft_sprite_instance *items,
    ft_size_t count) noexcept
{
    batch_stats &stats = *static_cast<batch_stats *>(context);
    stats.submissions++;
    ft_size_t index = 0;
    while (index < count)
    {
        if (items[index++].destination.x != stats.next
            || atlas != static_cast<uint64_t>(1 + stats.next / 64))
            return (FT_ERR_INTERNAL);
        stats.next++;
    }
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_batch_item items[1024]{};
    ft_sprite_instance scratch[128]{};
    int32_t index = 0;
    while (index < 1024)
    {
        items[index] = {static_cast<uint64_t>(1 + index / 64), {{0,0,1,1},{index,0,1,1}}};
        index++;
    }
    auto begin = std::chrono::steady_clock::now();
    uint32_t frame = 0;
    batch_stats stats{};
    while (frame < 10000)
    {
        ft_size_t cursor = 0;
        stats.next = 256;
        if (batch_visible(items, 1024, {256,0,512,1}, scratch, 128, check_visible, &stats, cursor)
            || cursor != 1024 || stats.next != 768)
            return (1);
        frame++;
    }
    if (stats.submissions != 80000)
        return (2);
    std::printf("10000 frames, 512 visible sprites per frame in 8 batches, %.3f ms total\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - begin).count());
    return (0);
}
