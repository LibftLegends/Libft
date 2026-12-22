#ifndef TEST_CARD_GAME_ENGINE_JOURNAL_FIXTURE_HPP
#define TEST_CARD_GAME_ENGINE_JOURNAL_FIXTURE_HPP

#include "../test_internal.hpp"
#include "../../Modules/CardGame/card_game.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// Historical layout in bytes, independent of the production reader and writer.
// Offsets are relative to the beginning of each command record.
struct journal_layout
{
    uint32_t size;
    uint32_t expected_sequence;
    uint32_t target;
    uint32_t hashes;
    uint32_t last_type;
};

static const journal_layout JOURNAL_VERSIONS[] = {
    {56U, 8U, 28U, 32U, 3U},
    {56U, 8U, 28U, 32U, 4U},
    {56U, 8U, 28U, 32U, 5U},
    {64U, 16U, 36U, 40U, 5U},
    {68U, 16U, 36U, 44U, 5U},
    {72U, 16U, 36U, 48U, 5U},
    {80U, 16U, 36U, 56U, 6U},
    {84U, 16U, 36U, 56U, 7U},
    {88U, 16U, 40U, 60U, 7U},
    {96U, 24U, 48U, 68U, 7U},
    {160U, 24U, 48U, 68U, 7U},
    {160U, 24U, 48U, 68U, 8U},
    {164U, 24U, 48U, 68U, 8U}
};

static void journal_u64(uint8_t *bytes, uint64_t value)
{
    uint32_t index = 0U;

    while (index < 8U)
    {
        bytes[index] = static_cast<uint8_t>(value & 255U);
        value >>= 8U;
        ++index;
    }
    return ;
}

static void journal_header(uint8_t *bytes, uint8_t version, uint8_t count)
{
    bytes[0] = 0x31U;
    bytes[1] = 0x52U;
    bytes[2] = 0x47U;
    bytes[3] = 0x43U;
    bytes[4] = version;
    bytes[8] = count;
    return ;
}

static void journal_record(uint8_t *bytes, uint8_t version,
    uint8_t type, uint8_t sequence)
{
    const journal_layout &layout = JOURNAL_VERSIONS[version - 1U];
    const uint32_t player = layout.expected_sequence + 8U;
    const uint32_t target = layout.target;

    journal_u64(bytes, 0x100000000ULL + sequence);
    if (version >= 4U)
        journal_u64(bytes + 8U, 0x200000000ULL + sequence);
    if (version >= 10U)
        journal_u64(bytes + 16U, 0x300000001ULL);
    journal_u64(bytes + layout.expected_sequence, 0x400000002ULL);
    bytes[player] = 1U;
    bytes[player + 4U] = type;
    if (type == 1U || type == 4U || type == 6U || type == 8U)
    {
        bytes[player + 8U] = 41U;
        bytes[target] = 23U;
    }
    if (type == 1U || type == 8U)
    {
        if (version >= 9U)
            bytes[target - 4U] = 35U;
        if (version >= 11U)
        {
            bytes[96U] = 0xA7U;
            bytes[159U] = 0x5CU;
        }
    }
    if (type == 5U && version >= 5U)
    {
        bytes[target + 4U] = 3U;
        if (version >= 6U)
            bytes[target + 8U] = 2U;
    }
    if (type == 6U || type == 7U)
        journal_u64(bytes + target + 12U, 0x500000003ULL);
    if (type == 7U)
    {
        ft_memset(bytes + player, 255, 4U);
        bytes[layout.hashes + 24U] = 2U;
    }
    if (type == 8U && version == 12U)
        bytes[target + 4U] = 42U;
    if (type == 8U && version == 13U)
        bytes[160U] = 42U;
    journal_u64(bytes + layout.hashes, 0x600000004ULL);
    journal_u64(bytes + layout.hashes + 8U, 0x700000005ULL);
    journal_u64(bytes + layout.hashes + 16U, 0x800000006ULL);
    return ;
}

#endif
