#include "streaming.hpp"

static int16_t decode_sample(const uint8_t *bytes, uint32_t format) noexcept
{
    if (format == FT_PCM_U8)
        return (static_cast<int16_t>((bytes[0] - 128) * 256));
    int32_t value = bytes[0] * 256 + bytes[1];
    if (format == FT_PCM_S24LE)
        value = bytes[2] * 256 + bytes[1];
    if (value >= 32768)
        value -= 65536;
    return (static_cast<int16_t>(value));
}

int32_t audio_read_pcm(void *context, uint64_t first, int16_t *output,
    ft_size_t frames) noexcept
{
    if (!context || !output)
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_raw_audio &audio = *static_cast<const ft_raw_audio *>(context);
    if (!audio.bytes || audio.channels < 1 || audio.channels > 2
        || audio.format < FT_PCM_U8 || audio.format > FT_PCM_S24LE)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t stride = audio.channels * audio.format;
    if (audio.size % stride || first > audio.size / stride
        || frames > audio.size / stride - first || frames > PTRDIFF_MAX / 4)
        return (FT_ERR_OUT_OF_RANGE);
    const uint8_t *bytes = audio.bytes + first * stride;
    while (frames)
    {
        *output++ = decode_sample(bytes, audio.format);
        *output++ = decode_sample(bytes + (audio.channels - 1) * audio.format, audio.format);
        bytes += stride;
        frames--;
    }
    return (FT_ERR_SUCCESS);
}

int32_t audio_queue_decode(ft_decode_block &block, ft_music_source source,
    uint64_t first, int16_t *samples, ft_size_t capacity, ft_size_t frames) noexcept
{
    if (block.phase.load() != FT_DECODE_EMPTY)
        return (FT_ERR_INVALID_OPERATION);
    if (!source.read || !samples || !frames || capacity / 2 < frames
        || first > source.frames || frames > source.frames - first)
        return (FT_ERR_INVALID_ARGUMENT);
    block.source = source;
    block.first = first;
    block.samples = samples;
    block.frames = frames;
    block.phase.store(FT_DECODE_QUEUED);
    return (FT_ERR_SUCCESS);
}

ft_bool audio_decode_work(ft_decode_block &block) noexcept
{
    uint32_t expected = FT_DECODE_QUEUED;
    if (!block.phase.compare_exchange_strong(expected, FT_DECODE_BUSY))
        return (FT_FALSE);
    block.status = block.source.read(block.source.context, block.first, block.samples, block.frames);
    block.phase.store(FT_DECODE_READY);
    return (FT_TRUE);
}

int32_t audio_collect_decode(ft_decode_block &block, ft_pcm_view &view) noexcept
{
    if (block.phase.load() != FT_DECODE_READY)
        return (FT_ERR_INVALID_OPERATION);
    if (block.status == FT_ERR_SUCCESS)
        view = {block.samples, block.frames * 2};
    block.phase.store(FT_DECODE_EMPTY);
    return (block.status);
}
