#if defined(__APPLE__)

#include "compatebility_internal.hpp"
#include "compatebility_sound_device_coreaudio.hpp"
#include <AudioToolbox/AudioToolbox.h>

static constexpr uint32_t COREAUDIO_BUFFER_BYTES = 4096U;

ft_bool ft_sound_device_coreaudio::enqueue_clip_data(AudioQueueRef audio_queue,
    AudioQueueBufferRef audio_buffer)
{
    const ft_size_t remaining = this->_clip_size - this->_playback_pos;
    ft_size_t bytes = audio_buffer->mAudioDataBytesCapacity;
    if (bytes > remaining)
        bytes = remaining;
    bytes -= bytes % this->_bytes_per_frame;
    if (bytes == 0U)
        return (FT_FALSE);
    ft_memcpy(audio_buffer->mAudioData, this->_clip_data + this->_playback_pos, bytes);
    audio_buffer->mAudioDataByteSize = static_cast<uint32_t>(bytes);
    if (AudioQueueEnqueueBuffer(audio_queue, audio_buffer, 0, ft_nullptr) != noErr)
        return (FT_FALSE);
    this->_playback_pos += bytes;
    return (FT_TRUE);
}

ft_bool ft_sound_device_coreaudio::enqueue_stream_data(AudioQueueRef audio_queue,
    AudioQueueBufferRef audio_buffer)
{
    ft_size_t bytes = audio_buffer->mAudioDataBytesCapacity;

    bytes -= bytes % this->_bytes_per_frame;
    if (bytes == 0U)
        return (FT_FALSE);
    ft_memset(audio_buffer->mAudioData, 0, bytes);
    if (this->_stream_callback != ft_nullptr)
        this->_stream_callback(this->_stream_user_data,
            static_cast<uint8_t *>(audio_buffer->mAudioData),
            static_cast<int32_t>(bytes));
    audio_buffer->mAudioDataByteSize = static_cast<uint32_t>(bytes);
    if (AudioQueueEnqueueBuffer(audio_queue, audio_buffer, 0, ft_nullptr) != noErr)
        return (FT_FALSE);
    return (FT_TRUE);
}

void ft_sound_device_coreaudio::audio_queue_callback(void *user_data,
        AudioQueueRef audio_queue, AudioQueueBufferRef audio_buffer)
{
    ft_sound_device_coreaudio *sound_device = static_cast<ft_sound_device_coreaudio *>(user_data);
    if (sound_device->_streaming.load(std::memory_order_acquire))
    {
        (void)sound_device->enqueue_stream_data(audio_queue, audio_buffer);
        return ;
    }
    if (!sound_device->_refill_enabled.load(std::memory_order_acquire))
        return ;
    if (!sound_device->enqueue_clip_data(audio_queue, audio_buffer)
        && sound_device->_refill_enabled.exchange(FT_FALSE, std::memory_order_acq_rel))
    {
        // The other queued buffer can still contain the end of the clip.
        (void)AudioQueueStop(audio_queue, FT_FALSE);
    }
    return ;
}

ft_sound_device_coreaudio::ft_sound_device_coreaudio(void)
    : _audio_queue(ft_nullptr), _buffers{}, _bytes_per_frame(0U), _is_running(FT_FALSE),
      _refill_enabled(FT_FALSE), _streaming(FT_FALSE), _stream_callback(ft_nullptr),
      _stream_user_data(ft_nullptr), _clip_data(ft_nullptr), _clip_size(0U), _playback_pos(0U)
{
    return ;
}

ft_sound_device_coreaudio::~ft_sound_device_coreaudio(void)
{
    this->close();
    return ;
}

int32_t ft_sound_device_coreaudio::open(const ft_sound_spec *spec)
{
    return (this->open_queue(spec, ft_nullptr));
}

int32_t ft_sound_device_coreaudio::open_queue(const ft_sound_spec *spec,
    CFRunLoopRef callback_run_loop)
{
    AudioStreamBasicDescription format;
    OSStatus status;
    int32_t buffer_index;

    if (spec == ft_nullptr || spec->freq <= 0 || spec->channels <= 0
        || static_cast<uint32_t>(spec->channels) > COREAUDIO_BUFFER_BYTES / sizeof(int16_t))
        return (FT_ERR_INVALID_ARGUMENT);
    if (this->_audio_queue != ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    const uint32_t channels = static_cast<uint32_t>(spec->channels);
    const uint32_t bytes_per_frame = channels * sizeof(int16_t);
    format.mSampleRate = spec->freq;
    format.mFormatID = kAudioFormatLinearPCM;
    format.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
    format.mFramesPerPacket = 1;
    format.mChannelsPerFrame = channels;
    format.mBitsPerChannel = 16;
    format.mBytesPerPacket = bytes_per_frame;
    format.mBytesPerFrame = bytes_per_frame;
    format.mReserved = 0;
    AudioQueueRef queue = ft_nullptr;
    AudioQueueBufferRef buffers[2] = {};
    status = AudioQueueNewOutput(&format, ft_sound_device_coreaudio::audio_queue_callback,
        this, callback_run_loop, ft_nullptr, 0, &queue);
    if (status != noErr)
        return (FT_ERR_IO);
    buffer_index = 0;
    while (buffer_index < 2)
    {
        status = AudioQueueAllocateBuffer(queue, COREAUDIO_BUFFER_BYTES, &buffers[buffer_index]);
        if (status != noErr)
        {
            (void)AudioQueueDispose(queue, FT_TRUE);
            return (FT_ERR_NO_MEMORY);
        }
        buffer_index++;
    }
    this->_stream_callback = spec->callback;
    this->_stream_user_data = spec->userdata;
    this->_buffers[0] = buffers[0];
    this->_buffers[1] = buffers[1];
    this->_bytes_per_frame = bytes_per_frame;
    this->_audio_queue = queue;
    return (FT_ERR_SUCCESS);
}

void ft_sound_device_coreaudio::close(void)
{
    this->stop();
    if (this->_audio_queue != ft_nullptr)
    {
        AudioQueueDispose(this->_audio_queue, FT_TRUE);
        this->_audio_queue = ft_nullptr;
    }
    this->_clip_data = ft_nullptr;
    this->_clip_size = 0U;
    this->_playback_pos = 0U;
    this->_is_running = FT_FALSE;
    return ;
}

void ft_sound_device_coreaudio::pause(int32_t pause_on)
{
    if (this->_audio_queue == ft_nullptr || this->_clip_data == ft_nullptr)
        return ;
    if (pause_on)
    {
        if (this->_is_running == FT_TRUE && AudioQueuePause(this->_audio_queue) == noErr)
            this->_is_running = FT_FALSE;
    }
    else if (this->_is_running == FT_FALSE && AudioQueueStart(this->_audio_queue, ft_nullptr) == noErr)
        this->_is_running = FT_TRUE;
    return ;
}

ft_bool ft_sound_device_coreaudio::prepare_clip(const ft_sound_clip *clip)
{
    if (clip == ft_nullptr || this->_audio_queue == ft_nullptr)
        return (FT_FALSE);
    this->stop();
    if (this->_clip_data != ft_nullptr)
        return (FT_FALSE);
    const uint8_t *data = clip->get_data();
    const ft_size_t size = clip->get_size();
    if (data == ft_nullptr || size < this->_bytes_per_frame)
        return (FT_FALSE);
    this->_clip_data = data;
    this->_clip_size = size;
    return (FT_TRUE);
}

void ft_sound_device_coreaudio::play(const ft_sound_clip *clip)
{
    if (!this->prepare_clip(clip))
        return ;
    int32_t buffer_index = 0;
    while (buffer_index < 2)
    {
        if (!this->enqueue_clip_data(this->_audio_queue, this->_buffers[buffer_index]))
            break ;
        buffer_index++;
    }
    if (buffer_index == 0)
    {
        this->stop();
        return ;
    }
    this->_refill_enabled.store(FT_TRUE, std::memory_order_release);
    if (AudioQueueStart(this->_audio_queue, ft_nullptr) == noErr)
        this->_is_running = FT_TRUE;
    else
        this->stop();
    return ;
}

int32_t ft_sound_device_coreaudio::start_stream(void)
{
    int32_t buffer_index;

    if (this->_audio_queue == ft_nullptr)
        return (FT_ERR_INVALID_STATE);
    if (this->_stream_callback == ft_nullptr)
        return (FT_ERR_INVALID_OPERATION);
    this->stop();
    this->_streaming.store(FT_TRUE, std::memory_order_release);
    buffer_index = 0;
    while (buffer_index < 2)
    {
        if (!this->enqueue_stream_data(this->_audio_queue, this->_buffers[buffer_index]))
        {
            this->stop();
            return (FT_ERR_IO);
        }
        buffer_index++;
    }
    if (AudioQueueStart(this->_audio_queue, ft_nullptr) != noErr)
    {
        this->stop();
        return (FT_ERR_IO);
    }
    this->_is_running = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

void ft_sound_device_coreaudio::stop(void)
{
    const ft_bool was_streaming = this->_streaming.exchange(FT_FALSE, std::memory_order_acq_rel);

    this->_refill_enabled.store(FT_FALSE, std::memory_order_release);
    if (was_streaming == FT_TRUE && this->_audio_queue != ft_nullptr)
    {
        if (AudioQueueStop(this->_audio_queue, FT_TRUE) == noErr)
            this->_is_running = FT_FALSE;
        return ;
    }
    if (this->_clip_data != ft_nullptr && AudioQueueStop(this->_audio_queue, FT_TRUE) == noErr)
    {
        this->_is_running = FT_FALSE;
        this->_clip_data = ft_nullptr;
        this->_clip_size = 0U;
        this->_playback_pos = 0U;
    }
    return ;
}

ft_sound_device *cmp_create_sound_device(void)
{
    return (new ft_sound_device_coreaudio());
}

#if defined(LIBFT_TEST_BUILD)
int32_t ft_sound_device_coreaudio::open_on_run_loop_for_test(const ft_sound_spec *spec,
    CFRunLoopRef callback_run_loop)
{
    return (this->open_queue(spec, callback_run_loop));
}

OSStatus ft_sound_device_coreaudio::start_offline_for_test(const ft_sound_clip *clip,
    AudioQueueBufferRef render_buffer)
{
    if (!this->prepare_clip(clip))
        return (kAudioQueueErr_InvalidRunState);
    OSStatus status = AudioQueueStart(this->_audio_queue, ft_nullptr);
    if (status == noErr)
    {
        AudioTimeStamp timestamp{};
        timestamp.mFlags = kAudioTimeStampSampleTimeValid;
        status = AudioQueueOfflineRender(this->_audio_queue, &timestamp, render_buffer, 0);
    }
    if (status == noErr)
    {
        this->_refill_enabled.store(FT_TRUE, std::memory_order_release);
        if (this->enqueue_clip_data(this->_audio_queue, this->_buffers[0]))
        {
            this->_is_running = FT_TRUE;
            return (noErr);
        }
        status = kAudioQueueErr_InvalidRunState;
    }
    this->stop();
    return (status);
}

AudioQueueRef ft_sound_device_coreaudio::get_queue_for_test() const noexcept
{
    return (this->_audio_queue);
}
#endif

#endif
