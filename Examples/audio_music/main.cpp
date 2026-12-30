#include "../../Modules/Audio/Music/music.hpp"
#include <cstring>

// A tiny read-only test fixture stands in for a decoder or a file reader.
static int32_t read_block(void *context, uint64_t first, int16_t *output,
    ft_size_t frames) noexcept
{
    const int16_t *data = static_cast<const int16_t *>(context);
    if (first >= 4U || frames > 4U - first)
        return (FT_ERR_OUT_OF_RANGE);
    std::memcpy(output, data + first * 2U, frames * 2U * sizeof(int16_t));
    return (FT_ERR_SUCCESS);
}

int main()
{
    int16_t data[8] = {1, -1, 2, -2, 3, -3, 4, -4};
    ft_music_stream stream;
    int16_t block[10] = {};
    const int16_t expected[10] = {1, -1, 2, -2, 3, -3, 2, -2, 3, -3};

    if (stream.initialize({read_block, data, 4U}, 5U) != FT_ERR_SUCCESS
        || stream.set_loop(1U, 3U) != FT_ERR_SUCCESS || stream.play() != FT_ERR_SUCCESS
        || stream.mix(block, 10U) != FT_ERR_SUCCESS)
        return (1);
    if (std::memcmp(block, expected, sizeof(block)) || stream.position() != 1U)
        return (1);
    std::memset(block, 0, sizeof(block));
    if (stream.clear_loop() != FT_ERR_SUCCESS || stream.mix(block, 10U) != FT_ERR_SUCCESS
        || stream.is_playing() || block[4] != 4 || block[6] != 0)
        return (1);
    return (0);
}
