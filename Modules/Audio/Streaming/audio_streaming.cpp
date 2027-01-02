#include "streaming.hpp"

static uint32_t sample_width(uint32_t format) noexcept
{
    if (format == FT_PCM_U8 || format == FT_PCM_MULAW || format == FT_PCM_ALAW)
        return (1);
    if (format == FT_PCM_S16LE || format == FT_PCM_S16BE)
        return (2);
    if (format == FT_PCM_S24LE || format == FT_PCM_S24BE)
        return (3);
    return (0);
}

static uint32_t read_be32(const uint8_t *bytes) noexcept
{
    return ((static_cast<uint32_t>(bytes[0]) << 24) | (static_cast<uint32_t>(bytes[1]) << 16)
        | (static_cast<uint32_t>(bytes[2]) << 8) | bytes[3]);
}

int32_t audio_open_au(const uint8_t *bytes, ft_size_t size, uint32_t mixer_rate,
    ft_raw_audio &audio, ft_music_source &source) noexcept
{
    if (!bytes || size < 24 || size > PTRDIFF_MAX || read_be32(bytes) != 0x2e736e64U
        || !mixer_rate || read_be32(bytes + 16) != mixer_rate)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t offset = read_be32(bytes + 4);
    ft_size_t length = read_be32(bytes + 8);
    uint32_t encoding = read_be32(bytes + 12);
    uint32_t channels = read_be32(bytes + 20);
    if (offset < 24 || offset > size || channels < 1 || channels > 2)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t format = 0;
    if (encoding == 1)
        format = FT_PCM_MULAW;
    else if (encoding == 27)
        format = FT_PCM_ALAW;
    else if (encoding == 3)
        format = FT_PCM_S16BE;
    else if (encoding == 4)
        format = FT_PCM_S24BE;
    else
        return (FT_ERR_INVALID_ARGUMENT);
    if (length == UINT32_MAX)
        length = size - offset;
    uint32_t stride = channels * sample_width(format);
    if (!length || length > size - offset || length % stride)
        return (FT_ERR_OUT_OF_RANGE);
    audio = {bytes + offset, length, channels, format};
    source = {audio_read_pcm, &audio, length / stride};
    return (FT_ERR_SUCCESS);
}

static int16_t decode_law(uint8_t code, uint32_t format) noexcept
{
    int32_t value = 0;
    if (format == FT_PCM_MULAW)
    {
        code ^= 255;
        value = (((code & 15) * 8 + 132) << ((code >> 4) & 7)) - 132;
        if (code & 128)
            value = -value;
    }
    else
    {
        code ^= 85;
        int32_t exponent = (code >> 4) & 7;
        value = (code & 15) * 16 + 8;
        if (exponent)
            value = (value + 256) << (exponent - 1);
        if (!(code & 128))
            value = -value;
    }
    return (static_cast<int16_t>(value));
}

static int16_t decode_sample(const uint8_t *bytes, uint32_t format) noexcept
{
    if (format == FT_PCM_U8)
        return (static_cast<int16_t>((bytes[0] - 128) * 256));
    if (format == FT_PCM_MULAW || format == FT_PCM_ALAW)
        return (decode_law(bytes[0], format));
    int32_t value = bytes[0] * 256 + bytes[1];
    if (format == FT_PCM_S16LE)
        value = bytes[1] * 256 + bytes[0];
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
    uint32_t width = sample_width(audio.format);
    if (!audio.bytes || audio.channels < 1 || audio.channels > 2
        || !width || audio.size > PTRDIFF_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t stride = audio.channels * width;
    if (audio.size % stride || first > audio.size / stride
        || frames > audio.size / stride - first || frames > PTRDIFF_MAX / 4)
        return (FT_ERR_OUT_OF_RANGE);
    const uint8_t *bytes = audio.bytes + first * stride;
    while (frames)
    {
        *output++ = decode_sample(bytes, audio.format);
        *output++ = decode_sample(bytes + (audio.channels - 1) * width, audio.format);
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
        || frames > PTRDIFF_MAX / (2U * sizeof(int16_t))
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
