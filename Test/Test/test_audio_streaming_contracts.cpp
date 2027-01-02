#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Streaming/streaming.hpp"

FT_TEST(test_audio_streaming_additional_boundaries)
{
    int16_t sample[2]{};
    ft_raw_audio raw{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_read_pcm(nullptr,0,sample,1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_read_pcm(&raw,0,sample,1));
    return (1);
}

#include <thread>

FT_TEST(test_audio_streaming_formats)
{
    uint8_t bytes[6]{0,128,255,255,255,127};
    ft_raw_audio raw{bytes,3,1,FT_PCM_U8};
    int16_t result[6]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_read_pcm(&raw,0,result,3));
    FT_ASSERT_EQ(-32768, result[0]);
    FT_ASSERT_EQ(0, result[2]);
    FT_ASSERT_EQ(32512, result[5]);
    raw = {bytes,4,2,FT_PCM_S16BE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_read_pcm(&raw,0,result,1));
    FT_ASSERT_EQ(128, result[0]);
    FT_ASSERT_EQ(-1, result[1]);
    raw = {bytes,6,2,FT_PCM_S24LE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_read_pcm(&raw,0,result,1));
    FT_ASSERT_EQ(-128, result[0]);
    FT_ASSERT_EQ(32767, result[1]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, audio_read_pcm(&raw,1,result,1));
    FT_ASSERT_EQ(32767, result[1]);
    return (1);
}

FT_TEST(test_audio_streaming_worker)
{
    uint8_t bytes[2]{0,255};
    ft_raw_audio raw{bytes,1,1,FT_PCM_U8};
    ft_music_source source{audio_read_pcm,&raw,2};
    int16_t output[4]{};
    ft_decode_block block{};
    ft_pcm_view view{};
    const ft_size_t oversized = PTRDIFF_MAX / (2U * sizeof(int16_t)) + 1U;
    ft_music_source large{audio_read_pcm, &raw, oversized};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        audio_queue_decode(block, large, 0, output, oversized * 2U, oversized));
    FT_ASSERT_EQ(FT_DECODE_EMPTY, block.phase.load());
    FT_ASSERT_EQ(FT_FALSE, audio_decode_work(block));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_queue_decode(block,source,0,output,3,2));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_queue_decode(block,source,0,output,4,2));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, audio_queue_decode(block,source,0,output,4,2));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, audio_collect_decode(block,view));
    FT_ASSERT_EQ(1, audio_decode_work(block));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, audio_collect_decode(block,view));
    FT_ASSERT_EQ(0U, view.count);
    raw.size = 2;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_queue_decode(block,source,1,output,4,1));
    std::thread decoder([&block]()
    {
        audio_decode_work(block);
        return ;
    });
    decoder.join();
    FT_ASSERT_EQ(0, audio_decode_work(block));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_collect_decode(block,view));
    FT_ASSERT_EQ(2U, view.count);
    FT_ASSERT_EQ(32512, view.samples[0]);
    return (1);
}

FT_TEST(test_audio_streaming_au_worker)
{
    uint8_t bytes[32] = {46,115,110,100, 0,0,0,28, 255,255,255,255, 0,0,0,1,
        0,0,31,64, 0,0,0,2, 0,0,0,0, 255,127,0,128};
    ft_raw_audio raw{};
    ft_music_source source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_open_au(bytes, 32, 8000, raw, source));
    FT_ASSERT_EQ(2U, source.frames);
    int16_t output[4]{};
    ft_decode_block block{};
    ft_pcm_view view{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_queue_decode(block, source, 1, output, 4, 1));
    std::thread worker([&block]()
    {
        audio_decode_work(block);
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_collect_decode(block, view));
    FT_ASSERT_EQ(-32124, view.samples[0]);
    FT_ASSERT_EQ(32124, view.samples[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read(source.context, 0, output, 1));
    FT_ASSERT_EQ(0, output[0]);
    FT_ASSERT_EQ(0, output[1]);
    bytes[15] = 27;
    bytes[28] = 213;
    bytes[29] = 85;
    bytes[30] = 170;
    bytes[31] = 42;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_open_au(bytes, 32, 8000, raw, source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read(source.context, 0, output, 2));
    FT_ASSERT_EQ(8, output[0]);
    FT_ASSERT_EQ(-8, output[1]);
    FT_ASSERT_EQ(32256, output[2]);
    FT_ASSERT_EQ(-32256, output[3]);
    return (1);
}

FT_TEST(test_audio_streaming_au_validation)
{
    uint8_t bytes[30] = {46,115,110,100, 0,0,0,24, 0,0,0,6, 0,0,0,4,
        0,0,31,64, 0,0,0,1, 128,0,255,127,255,0};
    ft_raw_audio raw{};
    ft_music_source source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_open_au(bytes, 30, 8000, raw, source));
    int16_t output[4]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.read(source.context, 0, output, 2));
    FT_ASSERT_EQ(-32768, output[0]);
    FT_ASSERT_EQ(32767, output[3]);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_open_au(bytes, 23, 8000, raw, source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_open_au(bytes, 30, 48000, raw, source));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, audio_open_au(bytes, 29, 8000, raw, source));
    bytes[15] = 99;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, audio_open_au(bytes, 30, 8000, raw, source));
    FT_ASSERT_EQ(2U, source.frames);
    FT_ASSERT_EQ(FT_PCM_S24BE, raw.format);
    bytes[15] = 3;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_open_au(bytes, 30, 8000, raw, source));
    FT_ASSERT_EQ(3U, source.frames);
    raw.format = FT_PCM_S16LE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, audio_read_pcm(&raw, 0, output, 1));
    FT_ASSERT_EQ(128, output[0]);
    return (1);
}
