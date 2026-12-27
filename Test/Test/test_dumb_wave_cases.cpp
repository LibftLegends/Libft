#include "test_dumb_wave_fixture.hpp"

// DU-W01
FT_TEST(test_dumb_wave_null_path)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(0, f.trace.opens);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W02
FT_TEST(test_dumb_wave_absent_file)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(0, unlink(f.next.path));
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W03
FT_TEST(test_dumb_wave_reject_lock)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.clip.enable_thread_safety());
    f.live = f.control.allocation_slots;
    f.attempts = f.control.allocation_attempts;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = f.load(f.next.path);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(0, f.trace.opens);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.clip.load_wav(f.next.path));
    FT_ASSERT(f.clip.get_size() == 8U);
    return (1);
}

// DU-W04
FT_TEST(test_dumb_wave_size_error)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.size_error = FT_ERR_OUT_OF_RANGE;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(0, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W05
FT_TEST(test_dumb_wave_short_riff)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.short_read = 1;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(12U, f.trace.requested);
    FT_ASSERT_EQ(11U, f.trace.accepted);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W06
FT_TEST(test_dumb_wave_short_chunk)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.short_read = 2;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(8U, f.trace.requested);
    FT_ASSERT_EQ(7U, f.trace.accepted);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W07
FT_TEST(test_dumb_wave_short_format)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.short_read = 3;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(16U, f.trace.requested);
    FT_ASSERT_EQ(15U, f.trace.accepted);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W08
FT_TEST(test_dumb_wave_metadata_seek)
{
    wave_case f;
    f.next.build();
    std::memmove(f.next.bytes + 22U, f.next.bytes + 12U, f.next.size - 12U);
    f.next.size += 10U;
    std::memcpy(f.next.bytes + 12U, "JUNK", 4U);
    f.next.put(16U, 2U);
    f.next.put(4U, f.next.size - 8U);
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.reject_seek = 1;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(22U, f.trace.offset);
    FT_ASSERT_EQ(f.trace.reject_seek, f.trace.seeks);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W09
FT_TEST(test_dumb_wave_sample_seek)
{
    wave_case f;
    f.next.build(8U, 22050U, 41U, FT_TRUE);
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.reject_seek = 2;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(20U, f.trace.offset);
    FT_ASSERT_EQ(f.trace.reject_seek, f.trace.seeks);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W10
FT_TEST(test_dumb_wave_short_samples)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.short_read = 5;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(8U, f.trace.requested);
    FT_ASSERT_EQ(7U, f.trace.accepted);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W11
FT_TEST(test_dumb_wave_close_error)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.reject_close = FT_TRUE;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(5, f.trace.reads);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W12
FT_TEST(test_dumb_wave_earlier_error)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    f.trace.size_error = FT_ERR_OUT_OF_RANGE;
    f.trace.reject_close = FT_TRUE;
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(0, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W15
FT_TEST(test_dumb_wave_tiny)
{
    wave_case f;
    f.next.build();
    f.next.size = 11U;
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(0, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W16
FT_TEST(test_dumb_wave_bad_riff)
{
    wave_case f;
    f.next.build();
    f.next.bytes[0] = 'Z';
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(1, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W17
FT_TEST(test_dumb_wave_bad_form)
{
    wave_case f;
    f.next.build();
    f.next.bytes[8] = 'Z';
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(1, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W18
FT_TEST(test_dumb_wave_short_extent)
{
    wave_case f;
    f.next.build();
    f.next.put(4U, 3U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(1, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W19
FT_TEST(test_dumb_wave_partial_header)
{
    wave_case f;
    f.next.build();
    f.next.size += 3U;
    f.next.put(4U, f.next.size - 8U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W20
FT_TEST(test_dumb_wave_short_pcm)
{
    wave_case f;
    f.next.build();
    f.next.put(16U, 14U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W21
FT_TEST(test_dumb_wave_missing_pad)
{
    wave_case f;
    f.next.build();
    f.next.chunk("JUNK", 1U);
    ++f.next.size;
    f.next.put(4U, f.next.size - 8U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W22
FT_TEST(test_dumb_wave_wrong_format)
{
    wave_case f;
    f.next.build();
    f.next.bytes[20] = 3;
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W23
FT_TEST(test_dumb_wave_zero_rate)
{
    wave_case f;
    f.next.build();
    f.next.put(24U, 0U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W24
FT_TEST(test_dumb_wave_frame_width)
{
    wave_case f;
    f.next.build();
    f.next.bytes[32] = 4;
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W25
FT_TEST(test_dumb_wave_maximum_rate)
{
    wave_case f;
    f.next.build(8U, 1073741823U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(8U, f.clip.get_size());
    FT_ASSERT_EQ(1073741823, f.clip.get_spec()->freq);
    FT_ASSERT_EQ(1, f.clip.get_spec()->channels);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    ft_size_t index = 0;
    while (index < 8U)
    {
        FT_ASSERT_EQ(41U + index, f.clip.get_data()[index]);
        ++index;
    }
    return (1);
}

// DU-W26
FT_TEST(test_dumb_wave_high_rate)
{
    wave_case f;
    f.next.build(8U, 1073741824U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W27
FT_TEST(test_dumb_wave_no_format)
{
    wave_case f;
    f.next.build();
    std::memcpy(f.next.bytes + 12U, "JUNK", 4U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W28
FT_TEST(test_dumb_wave_no_data)
{
    wave_case f;
    f.next.build();
    std::memcpy(f.next.bytes + 36U, "JUNK", 4U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W29
FT_TEST(test_dumb_wave_partial_frame)
{
    wave_case f;
    f.next.build(3U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-W30
FT_TEST(test_dumb_wave_reversed)
{
    wave_case f;
    f.next.build(8U, 22050U, 41U, FT_TRUE);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(8U, f.clip.get_size());
    FT_ASSERT_EQ(22050, f.clip.get_spec()->freq);
    FT_ASSERT_EQ(1, f.clip.get_spec()->channels);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    ft_size_t index = 0;
    while (index < 8U)
    {
        FT_ASSERT_EQ(41U + index, f.clip.get_data()[index]);
        ++index;
    }
    return (1);
}

// DU-W31
FT_TEST(test_dumb_wave_empty)
{
    wave_case f;
    f.next.build(0U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(4, f.trace.reads);
    FT_ASSERT_EQ(f.attempts, f.control.allocation_attempts);
    FT_ASSERT_EQ(0U, f.clip.get_size());
    FT_ASSERT_EQ(22050, f.clip.get_spec()->freq);
    FT_ASSERT_EQ(1, f.clip.get_spec()->channels);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    return (1);
}

// DU-W32
FT_TEST(test_dumb_wave_smaller)
{
    wave_case f;
    f.next.build(2U);
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(2U, f.clip.get_size());
    FT_ASSERT_EQ(22050, f.clip.get_spec()->freq);
    FT_ASSERT_EQ(1, f.clip.get_spec()->channels);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(41U + index, f.clip.get_data()[index]);
        ++index;
    }
    FT_ASSERT(f.clip.get_data() == f.original);
    FT_ASSERT_EQ(4U, f.clip._capacity);
    return (1);
}

// DU-W33
FT_TEST(test_dumb_wave_larger)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    const auto result = f.load(f.next.path);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(f.attempts + 1U, f.control.allocation_attempts);
    FT_ASSERT_EQ(8U, f.clip.get_size());
    FT_ASSERT_EQ(22050, f.clip.get_spec()->freq);
    FT_ASSERT_EQ(1, f.clip.get_spec()->channels);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    ft_size_t index = 0;
    while (index < 8U)
    {
        FT_ASSERT_EQ(41U + index, f.clip.get_data()[index]);
        ++index;
    }
    FT_ASSERT(f.clip.get_data() != f.original);
    FT_ASSERT_EQ(8U, f.clip._capacity);
    return (1);
}

// DU-O06-RIFF-SHORT
FT_TEST(test_dumb_wave_short_declared_riff)
{
    wave_case f;
    f.next.build();
    f.next.put(4U, 28U);
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.load(f.next.path));
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DU-O07-ZERO-CHANNELS
FT_TEST(test_dumb_wave_zero_channels)
{
    wave_case f;
    f.next.build();
    f.next.bytes[22] = 0;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, f.load(f.next.path));
    FT_ASSERT_EQ(1, f.unchanged());
    return (1);
}

// DUMB-AL-C07
FT_TEST(test_dumb_wave_destroyed_load)
{
    wave_case f;
    f.next.build();
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.clip.destroy());
    auto *previous = wav_trace::active;
    wav_trace::active = &f.trace;
    const auto aborted = test_guard_abort([&]()
    {
        (void)f.clip.load_wav(f.next.path);
        return ;
    });
    wav_trace::active = previous;
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(0, f.trace.opens);
    return (1);
}

// DU-W14
FT_TEST(test_dumb_wave_factory_retry)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 1U);
    auto *failed = ft_create_sound_device();
    const auto denied = control.denied_size;
    if (failed)
        delete failed;
    auto *device = ft_create_sound_device();
    const ft_bool ready = device && device->_initialised_state == FT_CLASS_STATE_INITIALISED;
    ft_size_t index = 0;
    while (index < control.allocation_slots && control.allocations[index].memory_pointer != device)
        ++index;
    const ft_bool owned = index < control.allocation_slots;
    delete device;
    const auto live = control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(control));
    FT_ASSERT(ready && owned);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(!failed && denied > 0U);
    return (1);
}

// DUMB-OWN-01
FT_TEST(test_dumb_wave_factory_ownership)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    auto *device = ft_create_sound_device();
    const ft_bool ready = device && device->_initialised_state == FT_CLASS_STATE_INITIALISED;
    ft_size_t index = 0;
    while (index < control.allocation_slots && control.allocations[index].memory_pointer != device)
        ++index;
    const ft_bool owned = index < control.allocation_slots;
    delete device;
    const auto live = control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(control));
    FT_ASSERT(ready && owned);
    FT_ASSERT_EQ(0U, live);
    return (1);
}
