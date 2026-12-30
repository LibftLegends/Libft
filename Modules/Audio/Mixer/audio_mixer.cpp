#include "mixer.hpp"
#include "audio_storage_internal.hpp"
#include "../../Core/Errno/errno_lifecycle.hpp"

ft_audio_mixer::ft_audio_mixer() noexcept
    : _initialised_state(FT_CLASS_STATE_UNINITIALISED), _master_gain(FT_MIXER_UNITY), _voices{}
{
    return ;
}

ft_audio_mixer::~ft_audio_mixer() noexcept
{
    (void)this->destroy();
    return ;
}

void audio_release_storage(ft_audio_storage *storage) noexcept
{
    if (storage && storage->references.fetch_sub(1U, std::memory_order_acq_rel) == 1U)
    {
        delete[] storage->samples;
        delete storage;
    }
    return ;
}

void ft_audio_mixer::release(voice &slot) noexcept
{
    audio_release_storage(slot.storage);
    slot = {};
    return ;
}

void ft_audio_mixer::clear() noexcept
{
    uint32_t index = 0U;

    while (index < FT_MIXER_VOICES)
        release(this->_voices[index++]);
    return ;
}

int32_t ft_audio_mixer::initialize() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state, "ft_audio_mixer::initialize",
            "already initialised");
    this->_master_gain = FT_MIXER_UNITY;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::destroy() noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
    {
        this->clear();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    }
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::move(ft_audio_mixer &other) noexcept
{
    if (other._initialised_state == FT_CLASS_STATE_UNINITIALISED)
        errno_abort_lifecycle(other._initialised_state, "ft_audio_mixer::move",
            "uninitialised source");
    if (this == &other)
        return (FT_ERR_SUCCESS);
    this->clear();
    this->_initialised_state = other._initialised_state;
    this->_master_gain = other._master_gain;
    uint32_t index = 0U;

    while (index < FT_MIXER_VOICES)
    {
        this->_voices[index] = other._voices[index];
        other._voices[index] = {};
        ++index;
    }
    return (other.destroy());
}

ft_audio_mixer::voice *ft_audio_mixer::find(uint64_t id) noexcept
{
    uint32_t index = 0U;

    while (index < FT_MIXER_VOICES)
    {
        if (this->_voices[index].id == id)
            return (&this->_voices[index]);
        ++index;
    }
    return (nullptr);
}

int32_t ft_audio_mixer::play(uint64_t id, ft_pcm_view clip, uint32_t gain, ft_bool loop) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::play");
    if (!id || !clip.samples || !clip.count || clip.count % 2U || gain > FT_MIXER_UNITY
        || loop > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    if (clip.count > PTRDIFF_MAX / sizeof(int16_t))
        return (FT_ERR_OUT_OF_RANGE);
    if (this->find(id))
        return (FT_ERR_ALREADY_EXISTS);
    voice *slot = this->find(0U);
    if (!slot)
        return (FT_ERR_FULL);
    *slot = {id, clip, 0U, gain, loop, FT_FALSE, nullptr, {}, {}, {}};
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::stop(uint64_t id) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::stop");
    if (!id)
        return (FT_ERR_INVALID_ARGUMENT);
    voice *slot = this->find(id);
    if (!slot)
        return (FT_ERR_NOT_FOUND);
    release(*slot);
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::set_gain(uint64_t id, uint32_t gain) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::set_gain");
    return (this->fade_gain(id, gain, 0U));
}

int32_t ft_audio_mixer::set_channel_gain(uint64_t id, ft_stereo_gain channels) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_audio_mixer::set_channel_gain");
    return (this->fade_channels(id, channels, 0U));
}

int32_t ft_audio_mixer::fade_gain(uint64_t id, uint32_t target, uint32_t frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::fade_gain");
    if (!id || target > FT_MIXER_UNITY)
        return (FT_ERR_INVALID_ARGUMENT);
    voice *slot = this->find(id);
    if (!slot)
        return (FT_ERR_NOT_FOUND);
    if (!frames)
    {
        slot->gain = target;
        slot->volume = {};
        return (FT_ERR_SUCCESS);
    }
    slot->volume = {slot->gain, target, frames, 0U, FT_FALSE};
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::fade_out(uint64_t id, uint32_t frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::fade_out");
    if (!frames)
        return (this->stop(id));
    if (!id)
        return (FT_ERR_INVALID_ARGUMENT);
    voice *slot = this->find(id);
    if (!slot)
        return (FT_ERR_NOT_FOUND);
    slot->volume = {slot->gain, 0U, frames, 0U, FT_TRUE};
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::fade_channels(uint64_t id, ft_stereo_gain target, uint32_t frames) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_audio_mixer::fade_channels");
    if (!id || target.left > FT_MIXER_UNITY || target.right > FT_MIXER_UNITY)
        return (FT_ERR_INVALID_ARGUMENT);
    voice *slot = this->find(id);
    if (!slot)
        return (FT_ERR_NOT_FOUND);
    if (!frames)
    {
        slot->channels = target;
        slot->balance = {};
        return (FT_ERR_SUCCESS);
    }
    slot->balance = {slot->channels, target, frames, 0U};
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::set_paused(uint64_t id, ft_bool paused) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::set_paused");
    if (!id || paused > FT_TRUE)
        return (FT_ERR_INVALID_ARGUMENT);
    voice *slot = this->find(id);
    if (!slot)
        return (FT_ERR_NOT_FOUND);
    slot->paused = paused;
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::stop_all() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::stop_all");
    this->clear();
    return (FT_ERR_SUCCESS);
}

int32_t ft_audio_mixer::set_master_gain(uint32_t gain) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::set_master_gain");
    if (gain > FT_MIXER_UNITY)
        return (FT_ERR_INVALID_ARGUMENT);
    this->_master_gain = gain;
    return (FT_ERR_SUCCESS);
}

uint32_t ft_audio_mixer::active_count() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::active_count");
    uint32_t count = 0U;
    uint32_t index = 0U;

    while (index < FT_MIXER_VOICES)
    {
        if (this->_voices[index].id)
            ++count;
        ++index;
    }
    return (count);
}

// Interpolate from the original endpoints so rounding never accumulates.
static uint32_t fade_value(uint32_t start, uint32_t target, uint32_t elapsed,
    uint32_t frames) noexcept
{
    const uint64_t weighted = static_cast<uint64_t>(start) * (frames - elapsed)
        + static_cast<uint64_t>(target) * elapsed;

    return (static_cast<uint32_t>((weighted + frames / 2U) / frames));
}

void ft_audio_mixer::advance_fades(voice &slot) noexcept
{
    gain_fade &volume = slot.volume;
    channel_fade &balance = slot.balance;

    if (volume.frames)
    {
        ++volume.elapsed;
        slot.gain = fade_value(volume.start, volume.target, volume.elapsed, volume.frames);
        if (volume.elapsed == volume.frames)
        {
            if (volume.stop)
            {
                release(slot);
                return ;
            }
            volume = {};
        }
    }
    if (balance.frames)
    {
        ++balance.elapsed;
        slot.channels.left = fade_value(balance.start.left, balance.target.left,
            balance.elapsed, balance.frames);
        slot.channels.right = fade_value(balance.start.right, balance.target.right,
            balance.elapsed, balance.frames);
        if (balance.elapsed == balance.frames)
            balance = {};
    }
    return ;
}

static int16_t scale_sample(int64_t sum, uint32_t master) noexcept
{
    // Even 32 full-scale voices with all three gains at unity fit in int64_t.
    constexpr int64_t SCALE = FT_MIXER_UNITY * FT_MIXER_UNITY * FT_MIXER_UNITY;
    const int64_t value = sum * master / SCALE;

    if (value > INT16_MAX)
        return (INT16_MAX);
    if (value < INT16_MIN)
        return (INT16_MIN);
    return (static_cast<int16_t>(value));
}

int32_t ft_audio_mixer::mix(int16_t *output, ft_size_t count) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state, "ft_audio_mixer::mix");
    if (!count)
        return (FT_ERR_SUCCESS);
    if (!output || count % 2U)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(int16_t))
        return (FT_ERR_OUT_OF_RANGE);
    const uintptr_t start = reinterpret_cast<uintptr_t>(output);
    uint32_t index = 0U;

    // Reject aliasing before touching output or advancing even one voice.
    while (index < FT_MIXER_VOICES)
    {
        const ft_pcm_view clip = this->_voices[index++].clip;
        if (!clip.samples)
            continue;
        const uintptr_t source = reinterpret_cast<uintptr_t>(clip.samples);
        if ((source >= start && source - start < count * sizeof(int16_t))
            || (source < start && start - source < clip.count * sizeof(int16_t)))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    ft_size_t offset = 0U;
    while (offset < count)
    {
        int64_t left = 0;
        int64_t right = 0;

        index = 0U;
        while (index < FT_MIXER_VOICES)
        {
            voice &slot = this->_voices[index++];
            if (!slot.id || slot.paused)
                continue;
            if (slot.volume.frames || slot.balance.frames)
            {
                advance_fades(slot);
                if (!slot.id)
                    continue;
            }
            const int16_t *frame = slot.clip.samples + slot.cursor;
            left += static_cast<int64_t>(frame[0]) * slot.gain * slot.channels.left;
            right += static_cast<int64_t>(frame[1]) * slot.gain * slot.channels.right;
            slot.cursor += 2U;
            if (slot.cursor == slot.clip.count)
            {
                if (slot.loop)
                    slot.cursor = 0U;
                else
                    release(slot);
            }
        }
        output[offset++] = scale_sample(left, this->_master_gain);
        output[offset++] = scale_sample(right, this->_master_gain);
    }
    return (FT_ERR_SUCCESS);
}
