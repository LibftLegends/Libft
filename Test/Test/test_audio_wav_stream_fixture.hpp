#ifndef TEST_AUDIO_WAV_STREAM_FIXTURE_HPP
#define TEST_AUDIO_WAV_STREAM_FIXTURE_HPP

#include "test_dumb_wave_fixture.hpp"
#include "../../Modules/Audio/WavStream/wav_stream.hpp"

namespace
{
struct scoped_wav_trace
{
    wav_trace trace{};
    wav_trace *previous = wav_trace::active;

    scoped_wav_trace()
    {
        wav_trace::active = &trace;
        return ;
    }

    ~scoped_wav_trace()
    {
        wav_trace::active = previous;
        return ;
    }
};

static void make_wave(wave_file &file)
{
    file.build(12U, 48000U);
    file.put(20U, 0x00020001U);
    file.put(28U, 192000U);
    file.put(32U, 0x00100004U);
    file.put(44U, 0x7FFF8000U);
    file.put(48U, 0xFF9C0064U);
    file.put(52U, 0x0001FFFFU);
    return ;
}
}

#endif
