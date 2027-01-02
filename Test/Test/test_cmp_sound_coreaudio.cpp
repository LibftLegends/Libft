#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/DUMB/sound_device.hpp"
#include "../../Modules/DUMB/sound_clip.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#if defined(__APPLE__)
# include <AudioToolbox/AudioToolbox.h>
# include <cstring>
# include <type_traits>

namespace
{
struct audio_script
{
    int32_t id = 0;
    int32_t created = 0;
    int32_t allocated = 0;
    int32_t disposed = 0;
    int32_t enqueued = 0;
    int32_t started = 0;
    int32_t stopped = 0;
    int32_t draining = 0;
    int32_t fills = 0;
    ft_bool valid = FT_TRUE;
    AudioQueueOutputCallback callback = ft_nullptr;
    void *context = ft_nullptr;
};
static audio_script audio;
static AudioQueueRef queue_token = reinterpret_cast<AudioQueueRef>(&audio);
static uint8_t fixture_bytes[2][8];
// Older SDKs expose an aggregate. Newer SDKs provide a C++ constructor.
template <typename Buffer>
static Buffer make_fixture_buffer(uint8_t *bytes)
{
    if constexpr (std::is_aggregate_v<Buffer>)
        return (Buffer{8U, bytes, 0U, ft_nullptr, 0U, ft_nullptr, 0U});
    else
        return (Buffer(bytes, 8U, ft_nullptr, 0U));
}

static AudioQueueBuffer fixture_buffers[] = {
    make_fixture_buffer<AudioQueueBuffer>(fixture_bytes[0]),
    make_fixture_buffer<AudioQueueBuffer>(fixture_bytes[1])
};

static OSStatus new_output(const AudioStreamBasicDescription *format,
    AudioQueueOutputCallback callback, void *context, CFRunLoopRef, CFStringRef,
    UInt32, AudioQueueRef *queue)
{
    ++audio.created;
    audio.callback = callback;
    audio.context = context;
    if (format->mBytesPerFrame != 4 || !callback || !context)
        audio.valid = FT_FALSE;
    if (audio.id == 21)
        return (-1);
    *queue = queue_token;
    return (noErr);
}

static OSStatus allocate_buffer(AudioQueueRef queue, UInt32 capacity, AudioQueueBufferRef *buffer)
{
    const int32_t index = audio.allocated++;
    if (queue != queue_token || capacity < 8U || index >= 2)
    {
        audio.valid = FT_FALSE;
        return (-1);
    }
    if (audio.id == 22 + index)
        return (-1);
    fixture_buffers[index].mAudioDataByteSize = 0;
    std::memset(fixture_bytes[index], 0xff, sizeof(fixture_bytes[index]));
    *buffer = &fixture_buffers[index];
    return (noErr);
}

static OSStatus dispose_queue(AudioQueueRef queue, Boolean immediate)
{
    if (queue != queue_token || !immediate)
        audio.valid = FT_FALSE;
    ++audio.disposed;
    return (noErr);
}

static OSStatus enqueue(AudioQueueRef queue, AudioQueueBufferRef buffer, UInt32,
    const AudioStreamPacketDescription *)
{
    if (queue != queue_token || !buffer->mAudioDataByteSize
        || buffer->mAudioDataByteSize > buffer->mAudioDataBytesCapacity)
        audio.valid = FT_FALSE;
    ++audio.enqueued;
    if (audio.id == 26 || (audio.id == 31 && audio.enqueued == 2))
        return (-1);
    return (noErr);
}

static OSStatus start_queue(AudioQueueRef queue, const AudioTimeStamp *)
{
    if (queue != queue_token)
        audio.valid = FT_FALSE;
    ++audio.started;
    if (audio.id == 27)
        return (-1);
    return (noErr);
}

static OSStatus stop_queue(AudioQueueRef queue, Boolean immediate)
{
    if (queue != queue_token)
        audio.valid = FT_FALSE;
    if (!immediate)
        ++audio.draining;
    else
        ++audio.stopped;
    if (audio.id == 31 && audio.stopped <= 2)
        return (-1);
    if ((audio.id == 28 || audio.id == 29) && audio.stopped == 1)
        return (-1);
    return (noErr);
}
}

# define AudioQueueNewOutput new_output
# define AudioQueueAllocateBuffer allocate_buffer
# define AudioQueueDispose dispose_queue
# define AudioQueueEnqueueBuffer enqueue
# define AudioQueueStart start_queue
# define AudioQueueStop stop_queue
# define AudioQueuePause(queue) noErr
# define AudioQueueOfflineRender(queue, time, buffer, frames) ((void)(time), (void)(buffer), noErr)
# define cmp_create_sound_device fixture_create_coreaudio
# define ft_sound_device_coreaudio fixture_coreaudio
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_sound_macos_coreaudio.cpp"
# undef AudioQueueNewOutput
# undef AudioQueueAllocateBuffer
# undef AudioQueueDispose
# undef AudioQueueEnqueueBuffer
# undef AudioQueueStart
# undef AudioQueueStop
# undef AudioQueuePause
# undef AudioQueueOfflineRender
# undef cmp_create_sound_device
# undef ft_sound_device_coreaudio

// CSD-21
FT_TEST(test_cmp_sound_mac_queue_failure)
{
    audio = audio_script{};
    audio.id = 21;
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(1, audio.created);
    FT_ASSERT_EQ(0, audio.allocated);
    FT_ASSERT(device._audio_queue == ft_nullptr);
    FT_ASSERT(!device._buffers[0] && !device._buffers[1]);
    device.close();
    FT_ASSERT_EQ(0, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-22
FT_TEST(test_cmp_sound_mac_first_buffer)
{
    audio = audio_script{};
    audio.id = 22;
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, device.open(&spec));
    FT_ASSERT_EQ(1, audio.created);
    FT_ASSERT_EQ(1, audio.allocated);
    FT_ASSERT(device._audio_queue == ft_nullptr);
    FT_ASSERT(!device._buffers[0] && !device._buffers[1]);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-23
FT_TEST(test_cmp_sound_mac_second_buffer)
{
    audio = audio_script{};
    audio.id = 23;
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, device.open(&spec));
    FT_ASSERT_EQ(1, audio.created);
    FT_ASSERT_EQ(2, audio.allocated);
    FT_ASSERT(device._audio_queue == ft_nullptr);
    FT_ASSERT(!device._buffers[0] && !device._buffers[1]);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-24
FT_TEST(test_cmp_sound_mac_incomplete_frame)
{
    audio = audio_script{};
    audio.id = 24;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(3U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 3U;
    clip._capacity = 3U;
    uint32_t index = 0;
    while (index < 3U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT_EQ(0, audio.enqueued);
    FT_ASSERT_EQ(0, audio.started);
    FT_ASSERT(!device._clip_data && !device._is_running);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-25
FT_TEST(test_cmp_sound_mac_trailing_bytes)
{
    audio = audio_script{};
    audio.id = 25;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(11U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 11U;
    clip._capacity = 11U;
    uint32_t index = 0;
    while (index < 11U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT_EQ(1, audio.enqueued);
    FT_ASSERT_EQ(1, audio.started);
    FT_ASSERT_EQ(8U, fixture_buffers[0].mAudioDataByteSize);
    FT_ASSERT_EQ(0, std::memcmp(fixture_bytes[0], clip.get_data(), 8U));
    FT_ASSERT_EQ(8U, device._playback_pos);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-26
FT_TEST(test_cmp_sound_mac_enqueue_failure)
{
    audio = audio_script{};
    audio.id = 26;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(8U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 8U;
    clip._capacity = 8U;
    uint32_t index = 0;
    while (index < 8U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT_EQ(1, audio.enqueued);
    FT_ASSERT_EQ(0, audio.started);
    FT_ASSERT_EQ(1, audio.stopped);
    FT_ASSERT(!device._refill_enabled.load() && !device._is_running);
    FT_ASSERT(!device._clip_data);
    FT_ASSERT_EQ(0U, device._playback_pos);
    FT_ASSERT_EQ(0U, device._clip_size);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-27
FT_TEST(test_cmp_sound_mac_start_failure)
{
    audio = audio_script{};
    audio.id = 27;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(8U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 8U;
    clip._capacity = 8U;
    uint32_t index = 0;
    while (index < 8U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT_EQ(1, audio.enqueued);
    FT_ASSERT_EQ(1, audio.started);
    FT_ASSERT_EQ(1, audio.stopped);
    FT_ASSERT(!device._refill_enabled.load() && !device._is_running);
    FT_ASSERT(!device._clip_data);
    FT_ASSERT_EQ(0U, device._playback_pos);
    FT_ASSERT_EQ(0U, device._clip_size);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-28
FT_TEST(test_cmp_sound_mac_stop_retry)
{
    audio = audio_script{};
    audio.id = 28;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(24U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 24U;
    clip._capacity = 24U;
    uint32_t index = 0;
    while (index < 24U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT(device._is_running && device._refill_enabled.load());
    FT_ASSERT_EQ(2, audio.enqueued);
    device.stop();
    FT_ASSERT_EQ(1, audio.stopped);
    FT_ASSERT(!device._refill_enabled.load());
    FT_ASSERT(device._clip_data == clip.get_data());
    FT_ASSERT_EQ(24U, device._clip_size);
    FT_ASSERT_EQ(16U, device._playback_pos);
    device.stop();
    FT_ASSERT_EQ(2, audio.stopped);
    FT_ASSERT(!device._clip_data && !device._is_running);
    FT_ASSERT_EQ(0U, device._playback_pos);
    FT_ASSERT_EQ(0U, device._clip_size);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-29
FT_TEST(test_cmp_sound_mac_disabled_refill)
{
    audio = audio_script{};
    audio.id = 29;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(24U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 24U;
    clip._capacity = 24U;
    uint32_t index = 0;
    while (index < 24U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT(device._is_running && device._refill_enabled.load());
    FT_ASSERT_EQ(2, audio.enqueued);
    device.stop();
    FT_ASSERT_EQ(1, audio.stopped);
    FT_ASSERT(!device._refill_enabled.load());
    FT_ASSERT(device._clip_data == clip.get_data());
    FT_ASSERT_EQ(24U, device._clip_size);
    FT_ASSERT_EQ(16U, device._playback_pos);
    audio.callback(audio.context, queue_token, &fixture_buffers[0]);
    FT_ASSERT_EQ(2, audio.enqueued);
    FT_ASSERT_EQ(16U, device._playback_pos);
    FT_ASSERT_EQ(0, audio.draining);
    device.stop();
    FT_ASSERT_EQ(2, audio.stopped);
    FT_ASSERT(!device._clip_data && !device._is_running);
    FT_ASSERT_EQ(0U, device._playback_pos);
    FT_ASSERT_EQ(0U, device._clip_size);
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

// CSD-30
FT_TEST(test_cmp_sound_mac_drained)
{
    audio = audio_script{};
    audio.id = 30;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(8U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 8U;
    clip._capacity = 8U;
    uint32_t index = 0;
    while (index < 8U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    fixture_coreaudio device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT(audio.callback && audio.context == &device);
    device.play(&clip);
    FT_ASSERT_EQ(1, audio.enqueued);
    FT_ASSERT_EQ(1, audio.started);
    FT_ASSERT(device._refill_enabled.load());
    audio.callback(audio.context, queue_token, &fixture_buffers[0]);
    FT_ASSERT_EQ(1, audio.draining);
    FT_ASSERT_EQ(0, audio.stopped);
    FT_ASSERT_EQ(1, audio.enqueued);
    FT_ASSERT(!device._refill_enabled.load());
    device.close();
    FT_ASSERT_EQ(1, audio.disposed);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

static void fill_coreaudio_test(void *context, uint8_t *bytes, int32_t length)
{
    if (context != &audio || length != 8 || !bytes)
    {
        audio.valid = FT_FALSE;
        return ;
    }
    ++audio.fills;
    int32_t index = 0;
    while (index < length)
    {
        if (bytes[index] != 0U)
            audio.valid = FT_FALSE;
        bytes[index] = static_cast<uint8_t>(audio.fills);
        ++index;
    }
    return ;
}

FT_TEST(test_cmp_sound_mac_stream_stop_retry)
{
    audio = audio_script{};
    audio.id = 28;
    fixture_coreaudio device;
    const ft_sound_spec spec = {48000, 2, 8, fill_coreaudio_test, &audio};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start_stream());
    FT_ASSERT_EQ(2, audio.fills);
    audio.callback(audio.context, queue_token, &fixture_buffers[0]);
    FT_ASSERT_EQ(3, audio.fills);
    device.stop();
    FT_ASSERT_EQ(1, audio.stopped);
    audio.callback(audio.context, queue_token, &fixture_buffers[1]);
    FT_ASSERT_EQ(3, audio.fills);
    device.stop();
    FT_ASSERT_EQ(2, audio.stopped);
    FT_ASSERT(!device._is_running);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start_stream());
    FT_ASSERT_EQ(5, audio.fills);
    device.close();
    FT_ASSERT_EQ(3, audio.stopped);
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

FT_TEST(test_cmp_sound_mac_stream_partial_start)
{
    audio = audio_script{};
    audio.id = 31;
    fixture_coreaudio device;
    const ft_sound_spec spec = {48000, 2, 8, fill_coreaudio_test, &audio};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    FT_ASSERT_EQ(FT_ERR_IO, device.start_stream());
    FT_ASSERT_EQ(1, audio.stopped);
    FT_ASSERT_EQ(FT_ERR_IO, device.start_stream());
    FT_ASSERT_EQ(2, audio.stopped);
    FT_ASSERT_EQ(2, audio.fills);
    FT_ASSERT_EQ(0, audio.started);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start_stream());
    FT_ASSERT_EQ(3, audio.stopped);
    FT_ASSERT_EQ(4, audio.fills);
    FT_ASSERT_EQ(1, audio.started);
    device.close();
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}

FT_TEST(test_cmp_sound_mac_stream_clip_transition)
{
    audio = audio_script{};
    audio.id = 28;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(8U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 8U;
    clip._capacity = 8U;
    std::memset(clip._data, 0, 8U);
    fixture_coreaudio device;
    const ft_sound_spec spec = {48000, 2, 8, fill_coreaudio_test, &audio};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    FT_ASSERT_EQ(1, audio.started);
    FT_ASSERT_EQ(FT_ERR_IO, device.start_stream());
    FT_ASSERT_EQ(0, audio.fills);
    FT_ASSERT(device._clip_data == clip.get_data());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start_stream());
    FT_ASSERT_EQ(2, audio.fills);
    FT_ASSERT(!device._clip_data);
    audio.stopped = 0;
    device.play(&clip);
    FT_ASSERT_EQ(2, audio.started);
    FT_ASSERT(!device._clip_data);
    device.play(&clip);
    FT_ASSERT_EQ(3, audio.started);
    FT_ASSERT(device._clip_data == clip.get_data());
    device.close();
    FT_ASSERT_EQ(FT_TRUE, audio.valid);
    return (1);
}
#endif
