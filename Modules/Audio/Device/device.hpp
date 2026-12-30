#ifndef FT_AUDIO_DEVICE_HPP
# define FT_AUDIO_DEVICE_HPP

#include "../Mixer/mixer.hpp"

class ft_sound_device;
struct ft_audio_stream;

constexpr uint32_t FT_AUDIO_QUEUE_FRAMES = 8192U;

// One control thread owns the device. Only the backend consumes queued PCM.
class ft_audio_device
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_audio_stream *_stream;

        int32_t open(ft_sound_device *backend, int32_t rate, int32_t frames) noexcept;

    public:
        ft_audio_device() noexcept;
        ~ft_audio_device() noexcept;
        ft_audio_device(const ft_audio_device &other) = delete;
        ft_audio_device(ft_audio_device &&other) = delete;
        ft_audio_device &operator=(const ft_audio_device &other) = delete;
        ft_audio_device &operator=(ft_audio_device &&other) = delete;

        int32_t initialize(int32_t rate, int32_t frames) noexcept;
        int32_t initialize(ft_sound_device &backend, int32_t rate, int32_t frames) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_audio_device &other) noexcept;
        int32_t submit(ft_audio_mixer &mixer, uint32_t frames) noexcept;
        int32_t submit_pcm(ft_pcm_view stereo) noexcept;
        int32_t start() noexcept;
        int32_t stop() noexcept;
        uint32_t queued_frames() const noexcept;
};

#endif
