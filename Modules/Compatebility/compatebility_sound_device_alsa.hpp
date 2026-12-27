#ifndef COMPATEBILITY_SOUND_DEVICE_ALSA_HPP
#define COMPATEBILITY_SOUND_DEVICE_ALSA_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#if !defined(_WIN32) && !defined(__APPLE__)

#include "../DUMB/sound_device.hpp"
#include "../DUMB/sound_clip.hpp"
#include <alsa/asoundlib.h>
#include <atomic>
#include <pthread.h>

class ft_sound_device_alsa : public ft_sound_device
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        snd_pcm_t               *_pcm_handle;
        snd_pcm_uframes_t       _period_frames;
        ft_size_t               _bytes_per_frame;
        const ft_sound_clip     *_current_clip;
        pthread_t               _playback_thread;
        std::atomic<ft_bool>    _streaming;
        ft_bool                 _stream_thread_running;
        pthread_t               _stream_thread;
        void                    (*_stream_callback)(void *userdata, uint8_t *stream, int32_t length);
        void                    *_stream_user_data;

        static void *sound_thread(void *argument);
        static void *stream_thread_main(void *argument);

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
        int32_t start_stream(void);
};

#endif

#endif
