#include "../Basic/limits.hpp"
#include "../DUMB/sound_device.hpp"
#include "../PThread/mutex.hpp"
#include "../PThread/recursive_mutex.hpp"
#include "../Basic/basic.hpp"
#if !defined(_WIN32) && !defined(__APPLE__)

#include "compatebility_internal.hpp"
#include "compatebility_sound_device_alsa.hpp"
#include <alsa/asoundlib.h>
#include <new>
#include <pthread.h>

void *ft_sound_device_alsa::sound_thread(void *argument)
{
    ft_sound_device_alsa *sound_device = static_cast<ft_sound_device_alsa *>(argument);
    const ft_sound_clip &clip = *sound_device->_current_clip;
    const uint8_t *data = clip.get_data();
    const ft_size_t bytes_per_frame = sound_device->_bytes_per_frame;
    ft_size_t remaining_frames = clip.get_size() / bytes_per_frame;
    ft_bool recovered = FT_FALSE;
    while (remaining_frames != 0U)
    {
        snd_pcm_uframes_t requested = sound_device->_period_frames;
        if (remaining_frames < requested)
            requested = ft_platform_cast<snd_pcm_uframes_t>(remaining_frames);
        const snd_pcm_sframes_t written = snd_pcm_writei(sound_device->_pcm_handle,
            data, requested);
        if (written < 0)
        {
            if (recovered || snd_pcm_recover(sound_device->_pcm_handle,
                    static_cast<int32_t>(written), 1) < 0)
                break ;
            recovered = FT_TRUE;
            continue ;
        }
        if (written == 0 || static_cast<snd_pcm_uframes_t>(written) > requested)
            break ;
        const ft_size_t completed_frames = static_cast<ft_size_t>(written);
        data += completed_frames * bytes_per_frame;
        remaining_frames -= completed_frames;
        recovered = FT_FALSE;
    }
    return (ft_nullptr);
}

void *ft_sound_device_alsa::stream_thread_main(void *argument)
{
    ft_sound_device_alsa *sound_device = static_cast<ft_sound_device_alsa *>(argument);
    const ft_size_t period_bytes = ft_platform_cast<ft_size_t>(sound_device->_period_frames)
        * sound_device->_bytes_per_frame;
    uint8_t *buffer = new (std::nothrow) uint8_t[period_bytes];
    ft_bool recovered = FT_FALSE;

    if (buffer == ft_nullptr)
        return (ft_nullptr);
    while (sound_device->_streaming.load(std::memory_order_acquire) == FT_TRUE)
    {
        ft_memset(buffer, 0, period_bytes);
        sound_device->_stream_callback(sound_device->_stream_user_data, buffer,
            static_cast<int32_t>(period_bytes));
        const snd_pcm_sframes_t written = snd_pcm_writei(sound_device->_pcm_handle,
            buffer, sound_device->_period_frames);
        if (written < 0)
        {
            if (recovered || snd_pcm_recover(sound_device->_pcm_handle,
                    static_cast<int32_t>(written), 1) < 0)
                break ;
            recovered = FT_TRUE;
            continue ;
        }
        recovered = FT_FALSE;
    }
    delete[] buffer;
    return (ft_nullptr);
}

ft_sound_device_alsa::ft_sound_device_alsa(void)
    : _pcm_handle(ft_nullptr), _period_frames(0U), _bytes_per_frame(0U),
      _current_clip(ft_nullptr), _playback_thread(), _streaming(FT_FALSE),
      _stream_thread_running(FT_FALSE), _stream_thread(), _stream_callback(ft_nullptr),
      _stream_user_data(ft_nullptr)
{
    return ;
}

ft_sound_device_alsa::~ft_sound_device_alsa(void)
{
    this->close();
    return ;
}

int32_t ft_sound_device_alsa::open(const ft_sound_spec *spec)
{
    if (spec == ft_nullptr || spec->freq <= 0 || spec->channels <= 0 || spec->samples <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_pcm_handle != ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    snd_pcm_t *handle = ft_nullptr;
    if (snd_pcm_open(&handle, "default", SND_PCM_STREAM_PLAYBACK, 0) < 0)
        return (FT_ERR_IO);
    snd_pcm_hw_params_t *hardware_parameters;
    snd_pcm_hw_params_alloca(&hardware_parameters);
    uint32_t frequency = static_cast<uint32_t>(spec->freq);
    snd_pcm_uframes_t period_frames = static_cast<snd_pcm_uframes_t>(spec->samples);
    const uint32_t channels = static_cast<uint32_t>(spec->channels);
    if (snd_pcm_hw_params_any(handle, hardware_parameters) < 0
        || snd_pcm_hw_params_set_access(handle, hardware_parameters, SND_PCM_ACCESS_RW_INTERLEAVED) < 0
        || snd_pcm_hw_params_set_format(handle, hardware_parameters, SND_PCM_FORMAT_S16_LE) < 0
        || snd_pcm_hw_params_set_channels(handle, hardware_parameters, channels) < 0
        || snd_pcm_hw_params_set_rate_near(handle, hardware_parameters, &frequency, ft_nullptr) < 0
        || snd_pcm_hw_params_set_period_size_near(handle, hardware_parameters, &period_frames, ft_nullptr) < 0
        || period_frames == 0U || period_frames > static_cast<snd_pcm_uframes_t>(FT_INT32_MAX)
        || snd_pcm_hw_params(handle, hardware_parameters) < 0)
    {
        (void)snd_pcm_close(handle);
        return (FT_ERR_IO);
    }
    this->_period_frames = period_frames;
    this->_bytes_per_frame = static_cast<ft_size_t>(channels) * sizeof(int16_t);
    this->_stream_callback = spec->callback;
    this->_stream_user_data = spec->userdata;
    this->_pcm_handle = handle;
    return (FT_ERR_SUCCESS);
}

void ft_sound_device_alsa::close(void)
{
    this->stop();
    if (this->_pcm_handle != ft_nullptr)
    {
        snd_pcm_close(this->_pcm_handle);
        this->_pcm_handle = ft_nullptr;
    }
    return ;
}

void ft_sound_device_alsa::pause(int32_t pause_on)
{
    if (this->_pcm_handle == ft_nullptr)
        return ;
    snd_pcm_pause(this->_pcm_handle, pause_on);
    return ;
}

void ft_sound_device_alsa::play(const ft_sound_clip *clip)
{
    if (clip == ft_nullptr || this->_pcm_handle == ft_nullptr)
        return ;
    this->stop();
    this->_current_clip = clip;
    if (pthread_create(&this->_playback_thread, ft_nullptr,
            ft_sound_device_alsa::sound_thread, this) != 0)
        this->_current_clip = ft_nullptr;
    return ;
}

int32_t ft_sound_device_alsa::start_stream(void)
{
    if (this->_pcm_handle == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (this->_stream_callback == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    this->stop();
    this->_streaming.store(FT_TRUE, std::memory_order_release);
    if (pthread_create(&this->_stream_thread, ft_nullptr,
            ft_sound_device_alsa::stream_thread_main, this) != 0)
    {
        this->_streaming.store(FT_FALSE, std::memory_order_release);
        return (FT_ERR_SYSTEM);
    }
    this->_stream_thread_running = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

void ft_sound_device_alsa::stop(void)
{
    if (this->_stream_thread_running == FT_TRUE)
    {
        this->_streaming.store(FT_FALSE, std::memory_order_release);
        pthread_join(this->_stream_thread, ft_nullptr);
        this->_stream_thread_running = FT_FALSE;
    }
    if (this->_current_clip != ft_nullptr)
    {
        pthread_join(this->_playback_thread, ft_nullptr);
        this->_current_clip = ft_nullptr;
    }
    return ;
}

ft_sound_device *cmp_create_sound_device(void)
{
    return (new ft_sound_device_alsa());
}

#endif
