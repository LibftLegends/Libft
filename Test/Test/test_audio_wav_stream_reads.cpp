#include "test_audio_wav_stream_fixture.hpp"

FT_TEST(test_audio_wav_stream_lazy_open_and_sequential_reads)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(4, scope.trace.reads);
    FT_ASSERT_EQ(0, scope.trace.seeks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 2U));
    FT_ASSERT_EQ(5, scope.trace.reads);
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(INT16_MAX, out[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out + 2, 4U));
    FT_ASSERT_EQ(6, scope.trace.reads);
    FT_ASSERT_EQ(0, scope.trace.seeks);
    FT_ASSERT_EQ(100, out[2]);
    FT_ASSERT_EQ(-100, out[3]);
    FT_ASSERT_EQ(-1, out[4]);
    FT_ASSERT_EQ(1, out[5]);
    FT_ASSERT_EQ(FT_FALSE, stream.is_playing());
    return (1);
}

FT_TEST(test_audio_wav_stream_mono_duplicated)
{
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    file.build(4U, 48000U);
    file.put(44U, 0x7FFF8000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(2U, reader.source().frames);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 4U));
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(INT16_MIN, out[1]);
    FT_ASSERT_EQ(INT16_MAX, out[2]);
    FT_ASSERT_EQ(INT16_MAX, out[3]);
    return (1);
}

FT_TEST(test_audio_wav_stream_data_before_format)
{
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    file.build(4U, 48000U, 0U, FT_TRUE);
    file.put(20U, 0xFFFF0001U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 4U));
    FT_ASSERT_EQ(1, out[0]);
    FT_ASSERT_EQ(1, out[1]);
    FT_ASSERT_EQ(-1, out[2]);
    FT_ASSERT_EQ(-1, out[3]);
    return (1);
}

FT_TEST(test_audio_wav_stream_loop_and_seek)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 8U));
    FT_ASSERT_EQ(-1, out[0]);
    FT_ASSERT_EQ(100, out[2]);
    FT_ASSERT_EQ(-1, out[4]);
    FT_ASSERT_EQ(100, out[6]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(3, scope.trace.seeks);
    return (1);
}

FT_TEST(test_audio_wav_stream_same_reader_independent_streams)
{
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    ft_music_stream second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.mix(out + 2, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out + 4, 2U));
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(-1, out[2]);
    FT_ASSERT_EQ(100, out[4]);
    FT_ASSERT_EQ(2U, stream.position());
    FT_ASSERT_EQ(3U, second.position());
    return (1);
}

FT_TEST(test_audio_wav_stream_failed_sequential_read_reseeks_on_retry)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    scope.trace.short_read = scope.trace.reads + 1;
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(out, 4U));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(7U, scope.trace.accepted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 4U));
    FT_ASSERT_EQ(1, scope.trace.seeks);
    FT_ASSERT_EQ(44U, scope.trace.offset);
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(-100, out[3]);
    return (1);
}

FT_TEST(test_audio_wav_stream_failed_seek_retry)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.seek(1U));
    scope.trace.reject_seek = 1;
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(out, 2U));
    FT_ASSERT_EQ(1U, stream.position());
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 2U));
    FT_ASSERT_EQ(2, scope.trace.seeks);
    FT_ASSERT_EQ(100, out[0]);
    FT_ASSERT_EQ(-100, out[1]);
    return (1);
}

FT_TEST(test_audio_wav_stream_failed_loop_read_restores_position)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    scope.trace.short_read = scope.trace.reads + 2;
    FT_ASSERT_EQ(FT_ERR_IO, stream.mix(out, 10U));
    FT_ASSERT_EQ(0U, stream.position());
    FT_ASSERT_EQ(0, out[0]);
    FT_ASSERT_EQ(0, out[6]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 10U));
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(100, out[6]);
    FT_ASSERT_EQ(-1, out[8]);
    FT_ASSERT_EQ(1U, stream.position());
    return (1);
}

FT_TEST(test_audio_wav_stream_reader_rejects_bad_span)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    const ft_music_source source = reader.source();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.read(nullptr, 0U, out, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.read(source.context, 0U, nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.read(source.context, 0U, out, 0U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.read(source.context, 3U, out, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.read(source.context, 2U, out, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.read(source.context, UINT64_MAX, out, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.read(source.context, 1U, out, SIZE_MAX));
    FT_ASSERT_EQ(4, scope.trace.reads);
    FT_ASSERT_EQ(0, out[0]);
    return (1);
}

FT_TEST(test_audio_wav_stream_source_fresh_aborts)
{
    ft_wav_reader reader;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)reader.source();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_wav_stream_source_destroyed_aborts)
{
    ft_wav_reader reader;

    wave_file file;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)reader.source();
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_wav_stream_double_initialize_aborts)
{
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)reader.initialize(file.path, 48000);
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_wav_stream_move_fresh_aborts)
{
    ft_wav_reader reader;
    ft_wav_reader other;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)reader.move(other);
        return ;
    }));
    return (1);
}
