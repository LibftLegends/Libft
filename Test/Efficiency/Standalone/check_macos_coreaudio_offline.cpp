#include "../../../Modules/Compatebility/compatebility_sound_device_coreaudio.hpp"
#include <CoreFoundation/CoreFoundation.h>
#include <cstdio>

static constexpr uint32_t RENDER_FRAMES = 512U;

static int32_t check_rendered_samples(const ft_sound_device_coreaudio &device,
    AudioQueueBufferRef buffer, const ft_sound_clip &clip, uint32_t frame_size)
{
    AudioQueueRef queue = device.get_queue_for_test();
    const uint8_t *expected = clip.get_data();
    const ft_size_t total_frames = clip.get_size() / frame_size;
    AudioTimeStamp timestamp{};
    timestamp.mFlags = kAudioTimeStampSampleTimeValid;
    ft_size_t frame_offset = 0;
    uint32_t empty_renders = 0U;
    while (frame_offset < total_frames)
    {
        uint32_t frame_count = RENDER_FRAMES;
        if (total_frames - frame_offset < frame_count)
            frame_count = static_cast<uint32_t>(total_frames - frame_offset);
        timestamp.mSampleTime = static_cast<Float64>(frame_offset);
        const uint32_t byte_count = frame_count * frame_size;
        const OSStatus status = AudioQueueOfflineRender(queue, &timestamp, buffer, frame_count);
        if (status != noErr)
        {
            std::fprintf(stderr, "AudioQueueOfflineRender failed at frame %" FT_PRIu64 " (%d)\n",
                frame_offset, status);
            return (5);
        }
        const uint32_t bytes_rendered = buffer->mAudioDataByteSize;
        if (bytes_rendered == 0U && empty_renders < 5U)
        {
            ++empty_renders;
            (void)CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.001, FT_FALSE);
            continue ;
        }
        if (bytes_rendered == 0U || bytes_rendered > byte_count || bytes_rendered % frame_size != 0U
            || ft_memcmp(buffer->mAudioData, expected + frame_offset * frame_size, bytes_rendered) != 0)
        {
            std::fprintf(stderr, "PCM mismatch at frame %" FT_PRIu64 " (%u rendered bytes)\n",
                frame_offset, bytes_rendered);
            return (6);
        }
        frame_offset += bytes_rendered / frame_size;
        empty_renders = 0U;
        (void)CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.001, FT_FALSE);
    }
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count != 2)
        return (1);
    ft_sound_clip clip;
    if (clip.initialize() != FT_ERR_SUCCESS || clip.load_wav(arguments[1]) != FT_ERR_SUCCESS
        || clip.get_spec()->channels != 1 || clip.get_size() <= 8192U)
        return (2);
    ft_sound_device_coreaudio device;
    if (device.open_on_run_loop_for_test(clip.get_spec(), CFRunLoopGetCurrent()) != FT_ERR_SUCCESS)
        return (3);
    AudioQueueRef queue = device.get_queue_for_test();
    AudioStreamBasicDescription format{};
    UInt32 format_size = sizeof(format);
    AudioChannelLayout layout{};
    layout.mChannelLayoutTag = kAudioChannelLayoutTag_Mono;
    AudioQueueBufferRef buffer = nullptr;
    if (AudioQueueGetProperty(queue, kAudioQueueProperty_StreamDescription, &format, &format_size) != noErr
        || format.mBytesPerFrame != sizeof(int16_t)
        || AudioQueueSetOfflineRenderFormat(queue, &format, &layout) != noErr
        || AudioQueueAllocateBuffer(queue, RENDER_FRAMES * format.mBytesPerFrame, &buffer) != noErr)
        return (4);
    OSStatus start_status = device.start_offline_for_test(&clip, buffer);
    if (start_status != noErr)
    {
        std::fprintf(stderr, "AudioQueue offline start failed (%d)\n", start_status);
        return (7);
    }
    int32_t status = check_rendered_samples(device, buffer, clip, format.mBytesPerFrame);
    device.stop();
    if (status != 0)
        return (status);
    start_status = device.start_offline_for_test(&clip, buffer);
    if (start_status != noErr)
    {
        std::fprintf(stderr, "AudioQueue offline replay start failed (%d)\n", start_status);
        return (7);
    }
    status = check_rendered_samples(device, buffer, clip, format.mBytesPerFrame);
    device.stop();
    if (status == 0)
        std::puts("Native CoreAudio offline PCM and replay matched");
    return (status);
}
