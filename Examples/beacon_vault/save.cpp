#include "vault.hpp"
#include "../../Modules/IO/File/file_utils.hpp"
#include <cstring>

static constexpr ft_size_t SAVE_SIZE = 15U;

static char check_digit(const char *data) noexcept
{
    uint32_t sum = 0U;
    ft_size_t index = 4U;

    while (index < 13U)
        sum += static_cast<uint32_t>(data[index++] - '0');
    return (static_cast<char>('0' + sum % 10U));
}

int32_t vault_save(const vault &room, const char *path) noexcept
{
    char data[SAVE_SIZE + 1U];
    uint32_t keys;
    const int32_t status = vault_keys(room, keys);

    if (status != FT_ERR_SUCCESS)
        return (status);
    if (std::snprintf(data, sizeof(data), "BV1 %04d%04d%u", room.horizontal + 1000,
            room.depth + 1000, keys) != 13)
        return (FT_ERR_INVALID_STATE);
    data[13] = check_digit(data);
    data[14] = '\n';
    return (file_write_all_atomic(path, data, SAVE_SIZE));
}

int32_t vault_load(vault &room, const char *path) noexcept
{
    if (path == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    FILE *stream = std::fopen(path, "rb");

    if (stream == ft_nullptr)
        return (FT_ERR_FILE_OPEN_FAILED);
    char data[SAVE_SIZE + 1U];
    const ft_size_t count = std::fread(data, 1U, sizeof(data), stream);
    const int32_t failed = std::ferror(stream);

    if (std::fclose(stream) != 0 || failed != 0 || count != SAVE_SIZE
        || std::memcmp(data, "BV1 ", 4U) != 0 || data[14] != '\n')
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t position = 0;
    ft_size_t index = 4U;

    while (index < 13U)
    {
        if (data[index] < '0' || data[index] > '9')
            return (FT_ERR_INVALID_ARGUMENT);
        if (index < 12U)
            position = position * 10 + (data[index] - '0');
        ++index;
    }
    if (data[13] != check_digit(data))
        return (FT_ERR_INVALID_ARGUMENT);
    return (vault_restore(room, position / 10000 - 1000, position % 10000 - 1000,
        static_cast<uint32_t>(data[12] - '0')));
}
