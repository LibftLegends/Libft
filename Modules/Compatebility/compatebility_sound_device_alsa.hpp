#ifndef COMPATEBILITY_SOUND_DEVICE_ALSA_HPP
#define COMPATEBILITY_SOUND_DEVICE_ALSA_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#if !defined(_WIN32) && !defined(__APPLE__)

#include "../DUMB/sound_device.hpp"
#include "../DUMB/sound_clip.hpp"
#include <alsa/asoundlib.h>
#include <pthread.h>

class ft_sound_device_alsa : public ft_sound_device
{
    private:
        snd_pcm_t               *_pcm_handle;
        snd_pcm_uframes_t       _period_frames;
        ft_size_t               _bytes_per_frame;
        const ft_sound_clip     *_current_clip;
        pthread_t               _playback_thread;

        static void *sound_thread(void *argument);

    public:
        ft_sound_device_alsa(void);
        ft_sound_device_alsa(const ft_sound_device_alsa &other) = delete;
        ft_sound_device_alsa(ft_sound_device_alsa &&other) = delete;
        ft_sound_device_alsa &operator=(const ft_sound_device_alsa &other) = delete;
        ft_sound_device_alsa &operator=(ft_sound_device_alsa &&other) = delete;
        ~ft_sound_device_alsa(void);

        int32_t open(const ft_sound_spec *spec);
        void close(void);
        void pause(int32_t pause_on);
        void play(const ft_sound_clip *clip);
        void stop(void);
};

#endif

#endif
