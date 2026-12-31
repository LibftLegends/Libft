#include "../../Modules/Multiplayer/Replication/replication.hpp"
#include <cstdio>

int main()
{
    ft_replica receiver;
    ft_replica sender = {UINT64_MAX, 0U, {}};
    uint8_t bytes[544] = {};
    ft_size_t length = 0U;

    while (sender.tick < 4096U)
    {
        const ft_replica previous = sender;
        const ft_replica *baseline = &previous;
        if (previous.tick % 256U == 0U)
            baseline = nullptr;
        ++sender.tick;
        const uint64_t count = sender.tick % 65U;
        uint64_t index = 0U;
        while (index < count)
        {
            sender.fields[(sender.tick + index) % 64U] ^= sender.tick * 123456789ULL;
            ++index;
        }
        if (replica_encode(baseline, sender, bytes, 544U, length) != FT_ERR_SUCCESS)
            return (1);
        if ((baseline && length != 32U + count * 8U) || (!baseline && length != 544U))
            return (1);
        if (replica_apply(receiver, bytes, length) != FT_ERR_SUCCESS
            || receiver.id != sender.id || receiver.tick != sender.tick)
            return (1);
        index = 0U;
        while (index < 64U)
        {
            if (receiver.fields[index] != sender.fields[index])
                return (1);
            ++index;
        }
    }
    std::printf("4096 snapshots verified\n");
    return (0);
}
