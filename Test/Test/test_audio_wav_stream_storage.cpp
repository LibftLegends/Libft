#include "test_audio_wav_stream_fixture.hpp"

namespace
{
struct wav_allocations
{
    test_cma_failure_controller control{};

    ~wav_allocations()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        return ;
    }
};
}

FT_TEST(test_audio_wav_stream_failed_allocation_does_not_open_file)
{
    wave_file file;
    scoped_wav_trace scope;
    wav_allocations allocations;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(allocations.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(allocations.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(allocations.control,
        TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(0, scope.trace.opens);
    FT_ASSERT_EQ(0U, allocations.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.destroy());
    FT_ASSERT_EQ(0U, allocations.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_wav_stream_read_and_loop_without_heap_growth)
{
    wave_file file;
    scoped_wav_trace scope;
    wav_allocations allocations;
    int16_t block[32] = {};

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(allocations.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(allocations.control));
    {
        ft_wav_reader reader;
        ft_music_stream stream;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, reader.initialize(file.path, 48000));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(reader.source(), 16U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(0U, 3U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
        const ft_size_t before = allocations.control.allocation_attempts;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 32U));
        FT_ASSERT_EQ(1U, stream.position());
        FT_ASSERT_EQ(before, allocations.control.allocation_attempts);
    }
    FT_ASSERT_EQ(1, scope.trace.closes);
    FT_ASSERT_EQ(0U, allocations.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_wav_stream_failed_metadata_frees_reader)
{
    wave_file file;
    wav_allocations allocations;
    ft_wav_reader reader;

    make_wave(file);
    FT_ASSERT_EQ(1, file.save());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(allocations.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(allocations.control));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, reader.initialize(file.path, 44100));
    FT_ASSERT_EQ(0U, allocations.control.allocation_slots);
    return (1);
}
