#ifndef FT_AUDIO_STREAMING_HPP
# define FT_AUDIO_STREAMING_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Audio/Music/music.hpp"

#include <atomic>

enum ft_pcm_format : uint32_t
{
    FT_PCM_U8 = 1, FT_PCM_S16BE = 2, FT_PCM_S24LE = 3,
    FT_PCM_S16LE = 4, FT_PCM_S24BE = 5, FT_PCM_MULAW = 6, FT_PCM_ALAW = 7
};

struct ft_raw_audio
{
    const uint8_t *bytes;
    ft_size_t size;
    uint32_t channels;
    uint32_t format;
};

enum ft_decode_phase : uint32_t
{
    FT_DECODE_EMPTY, FT_DECODE_QUEUED, FT_DECODE_BUSY, FT_DECODE_READY
};

struct ft_decode_block
{
    std::atomic<uint32_t> phase{FT_DECODE_EMPTY};
    ft_music_source source{};
    uint64_t first{};
    int16_t *samples{};
    ft_size_t frames{};
    int32_t status{};
};

int32_t audio_open_au(const uint8_t *bytes, ft_size_t size, uint32_t mixer_rate,
    ft_raw_audio &audio, ft_music_source &source) noexcept;
int32_t audio_read_pcm(void *context, uint64_t first, int16_t *output,
    ft_size_t frames) noexcept;
int32_t audio_queue_decode(ft_decode_block &block, ft_music_source source,
    uint64_t first, int16_t *samples, ft_size_t capacity, ft_size_t frames) noexcept;
ft_bool audio_decode_work(ft_decode_block &block) noexcept;
int32_t audio_collect_decode(ft_decode_block &block, ft_pcm_view &view) noexcept;

#endif
