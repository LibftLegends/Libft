#include "test_audio_wav_stream_fixture.hpp"

FT_TEST(test_audio_wav_stream_reject_invalid_arguments)
{
    scoped_wav_trace scope;
    ft_wav_reader reader;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(nullptr, 48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize("", 48000));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize("unused", 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize("unused", -1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, reader.initialize("unused", INT32_MAX));
    FT_ASSERT_EQ(0, scope.trace.opens);
    return (1);
}

FT_TEST(test_audio_wav_stream_missing_file)
{
    scoped_wav_trace scope;
    ft_wav_reader reader;

    FT_ASSERT_EQ(FT_ERR_IO, reader.initialize("no-such-libft-wav-stream-fixture.wav", 48000));
    FT_ASSERT_EQ(1, scope.trace.opens);
    FT_ASSERT_EQ(0, scope.trace.closes);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, reader._initialised_state);
    return (1);
}

FT_TEST(test_audio_wav_stream_wrong_rate_retry)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 44100));
    FT_ASSERT_EQ(1, scope.trace.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(3U, reader.source().frames);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(2, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_empty_payload)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    file.build(0U, 48000U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_surround_payload)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    file.build(6U, 48000U);
    file.put(20U, 0x00030001U);
    file.put(28U, 288000U);
    file.put(32U, 0x00100006U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_bad_riff)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    file.put(0U, 0U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_partial_frame)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    file.put(40U, 11U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_unsupported_encoding)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    file.put(20U, 0x00020003U);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_failed_size_closes_file)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    scope.trace.size_error = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(0, scope.trace.reads);
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_short_metadata_read_closes_file)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    scope.trace.short_read = 2;
    FT_ASSERT_EQ(FT_ERR_IO, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_error_precedence_on_bad_file_and_close)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    file.put(0U, 0U);
    FT_ASSERT_EQ(1, file.save());
    scope.trace.reject_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_destroy_repeat_then_reopen)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(1, scope.trace.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(2, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_destroy_after_close_error_consumes_file)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    scope.trace.reject_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, reader.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, reader._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(1, scope.trace.closes);
    scope.trace.reject_close = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    return (1);
}

FT_TEST(test_audio_wav_stream_self_move_keeps_borrow)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    const ft_music_source before = reader.source();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.move(reader));
    FT_ASSERT(reader.source().context == before.context);
    FT_ASSERT_EQ(0, scope.trace.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, before.read(before.context, 1U, out, 1U));
    FT_ASSERT_EQ(100, out[0]);
    return (1);
}

FT_TEST(test_audio_wav_stream_move_preserves_existing_stream)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;
    ft_music_stream stream;
    int16_t out[16] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    ft_wav_reader moved;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(reader));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, reader._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(out, 6U));
    FT_ASSERT_EQ(INT16_MIN, out[0]);
    FT_ASSERT_EQ(INT16_MAX, out[1]);
    FT_ASSERT_EQ(-1, out[4]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.destroy());
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_move_replaces_live_destination)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    ft_wav_reader other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(file.path, 48000));
    const ft_music_source before = other.source();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.move(other));
    FT_ASSERT_EQ(1, scope.trace.closes);
    FT_ASSERT(reader.source().context == before.context);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(3, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_move_close_failure_preserves_source)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    ft_wav_reader other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(file.path, 48000));
    scope.trace.reject_close = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, reader.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, reader._initialised_state);
    FT_ASSERT_EQ(3U, other.source().frames);
    scope.trace.reject_close = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.move(other));
    FT_ASSERT_EQ(3U, reader.source().frames);
    FT_ASSERT_EQ(1, scope.trace.closes);
    return (1);
}

FT_TEST(test_audio_wav_stream_move_from_destroyed)
{
    scoped_wav_trace scope;
    wave_file file;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    ft_wav_reader other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.move(other));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, reader._initialised_state);
    FT_ASSERT_EQ(2, scope.trace.closes);
    return (1);
}
