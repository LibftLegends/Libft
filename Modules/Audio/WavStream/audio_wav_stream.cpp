#include "wav_stream.hpp"
#include "../../Backends/DUMB/wav_internal.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"
#include <new>

struct ft_wav_input
{
    FILE *file;
    dumb_wav_payload payload;
    ft_size_t position;
    ft_size_t stride;
    ft_size_t frames;
};

static int16_t signed_sample(const uint8_t *bytes) noexcept
{
    int32_t value = bytes[0] + bytes[1] * 256;

    if (value > INT16_MAX)
        value -= 65536;
    return (static_cast<int16_t>(value));
}

static int32_t read_stereo(void *context, uint64_t first, int16_t *output,
    ft_size_t frames) noexcept
{
    if (!context || !output || !frames)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_wav_input &input = *static_cast<ft_wav_input *>(context);
    if (first >= input.frames || frames > input.frames - first)
        return (FT_ERR_OUT_OF_RANGE);
    uint8_t bytes[4096];
    ft_size_t offset = input.payload.sample_offset + first * input.stride;

    while (frames)
    {
        ft_size_t group = sizeof(bytes) / input.stride;
        if (group > frames)
            group = frames;
        const ft_size_t size = group * input.stride;
        if (!dumb_wav_read_at(input.file, input.position, offset, bytes, size))
        {
            // A short read can advance the file even when the cached offset did not change.
            input.position = UINT64_MAX;
            std::clearerr(input.file);
            return (FT_ERR_IO);
        }
        ft_size_t index = 0U;
        while (index < size)
        {
            *output++ = signed_sample(bytes + index);
            *output++ = signed_sample(bytes + index + input.stride - 2U);
            index += input.stride;
        }
        frames -= group;
        offset += size;
    }
    return (FT_ERR_SUCCESS);
}

ft_wav_reader::ft_wav_reader() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _input(nullptr)
{
    return ;
}

ft_wav_reader::~ft_wav_reader() noexcept
{
    (void)this->destroy();
    return ;
}

int32_t ft_wav_reader::initialize(const char *path, int32_t output_rate) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_wav_reader::initialize",
            "already initialised");
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    if (!path || !*path || output_rate <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (output_rate > INT32_MAX / 4)
        return (FT_ERR_OUT_OF_RANGE);
    ft_wav_input *input = new (std::nothrow) ft_wav_input{};
    if (!input)
        return (FT_ERR_NO_MEMORY);
    dumb_wav_payload &payload = input->payload;
    int32_t status = dumb_wav_open(path, input->file, input->position, payload);

    if (status == FT_ERR_SUCCESS && (payload.sample_rate != output_rate
            || (payload.channels != 1 && payload.channels != 2) || !payload.sample_size))
        status = FT_ERR_INVALID_ARGUMENT;
    if (status != FT_ERR_SUCCESS)
    {
        if (input->file)
            (void)dumb_wav_close(input->file);
        delete input;
        return (status);
    }
    input->stride = static_cast<ft_size_t>(payload.channels) * 2U;
    input->frames = payload.sample_size / input->stride;
    this->_input = input;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_wav_reader::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    const int32_t status = dumb_wav_close(this->_input->file);
    delete this->_input;
    this->_input = nullptr;
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (status);
}

int32_t ft_wav_reader::move(ft_wav_reader &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_wav_reader::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->destroy();
    if (status != FT_ERR_SUCCESS)
        return (status);
    this->_initialised_state = other._initialised_state;
    this->_input = other._input;
    other._input = nullptr;
    other._initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

ft_music_source ft_wav_reader::source() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_wav_reader::source");
    return (ft_music_source{read_stereo, this->_input, this->_input->frames});
}
