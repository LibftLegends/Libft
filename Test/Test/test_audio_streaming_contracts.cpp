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
