#ifndef COMPATEBILITY_SOUND_DEVICE_COREAUDIO_HPP
#define COMPATEBILITY_SOUND_DEVICE_COREAUDIO_HPP


#ifndef LIBFT_INTERNAL_HEADERS
# error "This is a libft internal header. Define LIBFT_INTERNAL_HEADERS only when building libft internals."
#endif
#if defined(__APPLE__)

#include "../../Backends/DUMB/sound_device.hpp"
#include "../../Backends/DUMB/sound_clip.hpp"
#include <AudioToolbox/AudioToolbox.h>
#include <atomic>

class ft_sound_device_coreaudio : public ft_sound_device
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        AudioQueueRef           _audio_queue;
        AudioQueueBufferRef     _buffers[2];
        uint32_t                _bytes_per_frame;
        ft_bool                 _is_running;
        ft_bool                 _stream_stop_pending;
        std::atomic<ft_bool>    _refill_enabled;
        std::atomic<ft_bool>    _streaming;
        void                    (*_stream_callback)(void *userdata, uint8_t *stream, int32_t length);
        void                    *_stream_user_data;
        const uint8_t           *_clip_data;
        ft_size_t               _clip_size;
        ft_size_t               _playback_pos;
        ft_bool prepare_clip(const ft_sound_clip *clip);
        ft_bool enqueue_clip_data(AudioQueueRef audio_queue, AudioQueueBufferRef audio_buffer);
        ft_bool enqueue_stream_data(AudioQueueRef audio_queue, AudioQueueBufferRef audio_buffer);
        int32_t open_queue(const ft_sound_spec *spec, CFRunLoopRef callback_run_loop);
        static void audio_queue_callback(void *user_data,
            AudioQueueRef audio_queue, AudioQueueBufferRef audio_buffer);

    public:
        ft_sound_device_coreaudio(void);
        ft_sound_device_coreaudio(const ft_sound_device_coreaudio &other) = delete;
        ft_sound_device_coreaudio(ft_sound_device_coreaudio &&other) = delete;
        ft_sound_device_coreaudio &operator=(const ft_sound_device_coreaudio &other) = delete;
        ft_sound_device_coreaudio &operator=(ft_sound_device_coreaudio &&other) = delete;
        ~ft_sound_device_coreaudio(void);

        int32_t open(const ft_sound_spec *spec);
        void close(void);
        void pause(int32_t pause_on);
        void play(const ft_sound_clip *clip);
        void stop(void);
        int32_t start_stream(void);
#if defined(LIBFT_TEST_BUILD)
        int32_t open_on_run_loop_for_test(const ft_sound_spec *spec, CFRunLoopRef callback_run_loop);
        OSStatus start_offline_for_test(const ft_sound_clip *clip,
            AudioQueueBufferRef render_buffer);
        AudioQueueRef get_queue_for_test() const noexcept;
#endif
};

#endif

#endif
