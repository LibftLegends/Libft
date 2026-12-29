#include "../../Examples/beacon_vault/vault.hpp"
#include <cstdio>

static ft_bool unchanged(const vault &room, uint32_t expected) noexcept
{
    uint32_t keys;

    return (room.horizontal == -625 && room.depth == -350
        && vault_keys(room, keys) == FT_ERR_SUCCESS && keys == expected);
}

static ft_bool rejects(vault &room, const char *path, const char *data, ft_size_t length)
{
    FILE *stream = std::fopen(path, "wb");

    if (stream == ft_nullptr)
        return (FT_FALSE);
    const ft_size_t count = std::fwrite(data, 1U, length, stream);

    return (std::fclose(stream) == 0 && count == length
        && vault_load(room, path) != FT_ERR_SUCCESS && unchanged(room, 1U));
}

int main(int argument_count, char **arguments)
{
    vault room;

    if (argument_count != 2 || vault_initialize(room) != FT_ERR_SUCCESS)
        return (1);
    const char *path = arguments[1];
    uint32_t keys = 0U;

    while (keys <= 3U)
    {
        uint32_t actual;

        if (vault_restore(room, 775, -475, keys) != FT_ERR_SUCCESS
            || vault_save(room, path) != FT_ERR_SUCCESS
            || vault_restore(room, 0, 350, 0U) != FT_ERR_SUCCESS
            || vault_load(room, path) != FT_ERR_SUCCESS
            || room.horizontal != 775 || room.depth != -475
            || vault_keys(room, actual) != FT_ERR_SUCCESS || actual != keys)
            return (2);
        ++keys;
    }
    if (vault_restore(room, -625, -350, 1U) != FT_ERR_SUCCESS
        || vault_restore(room, 0, 0, 0U) == FT_ERR_SUCCESS
        || vault_restore(room, -625, -350, 0U) == FT_ERR_SUCCESS
        || vault_restore(room, 776, 350, 1U) == FT_ERR_SUCCESS
        || vault_restore(room, 0, 350, 4U) == FT_ERR_SUCCESS
        || vault_load(room, ft_nullptr) == FT_ERR_SUCCESS || !unchanged(room, 1U))
        return (3);
    char record[] = "BV1 1000135000\n";
    ft_size_t index = 0U;

    while (index < 15U)
    {
        if (!rejects(room, path, record, index))
            return (4);
        record[index] ^= 1;
        if (!rejects(room, path, record, 15U))
            return (5);
        record[index] ^= 1;
        ++index;
    }
    if (!rejects(room, path, record, 16U)
        || !rejects(room, path, "BV1 1000100002\n", 15U)
        || !rejects(room, path, "BV2 1000135000\n", 15U))
        return (6);
    std::puts("Inventory, position and malformed save checks passed.");
    return (0);
}
