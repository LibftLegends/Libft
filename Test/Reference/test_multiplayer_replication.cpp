#include "../../Modules/Multiplayer/Replication/replication.hpp"
#include <cstdio>
#include <cstring>

static int32_t verify_snapshots(std::FILE *stream, ft_bool record)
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
        if (stream && record && std::fwrite(bytes, 1, length, stream) != length)
            return (2);
        if (stream && !record)
        {
            uint8_t packet[544]{};
            if (std::fread(packet, 1, length, stream) != length || std::memcmp(packet, bytes, length))
            {
                std::fprintf(stderr, "Packet differs at tick %u\n", static_cast<uint32_t>(sender.tick));
                return (3);
            }
            std::memcpy(bytes, packet, length);
        }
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
    if (stream && !record && (std::fgetc(stream) != EOF || std::ferror(stream)))
        return (4);
    return (0);
}

int main(int argc, char **argv)
{
    std::FILE *stream = nullptr;
    ft_bool record = FT_FALSE;
    if (argc == 3)
    {
        if (std::strcmp(argv[1], "record") == 0)
        {
            record = FT_TRUE;
            stream = std::fopen(argv[2], "wbx");
        }
        else if (std::strcmp(argv[1], "replay") == 0)
            stream = std::fopen(argv[2], "rb");
        if (!stream)
            return (5);
    }
    else if (argc != 1)
        return (5);
    int32_t status = verify_snapshots(stream, record);
    if (stream && std::fclose(stream))
        return (6);
    if (!status)
        std::printf("4096 snapshots verified\n");
    return (status);
}
