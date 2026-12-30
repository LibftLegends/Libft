#include "test_audio_device_fixture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

static constexpr int16_t DATA[] = {-100, 100, -500, 300, 11, -7};
static constexpr ft_pcm_view CLIP = {DATA, 6U};

FT_TEST(test_audio_device_submit_pcm_fresh_aborts)
{
    ft_audio_device device;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)device.submit_pcm({nullptr, 0U});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_device_submit_pcm_destroyed_aborts)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)device.submit_pcm({nullptr, 0U});
        return ;
    }));
    return (1);
}

FT_TEST(test_audio_device_pcm_empty_is_noop)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({nullptr, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA, 0U}));
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 12);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    return (1);
}

FT_TEST(test_audio_device_pcm_null_rejected)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.submit_pcm({nullptr, 2U}));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_odd_sample_count_rejected)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.submit_pcm({DATA, 3U}));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_oversized_rejected_before_narrowing)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.submit_pcm({DATA, FT_AUDIO_QUEUE_FRAMES * 2U + 2U}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.submit_pcm({DATA, SIZE_MAX - 1U}));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_invalid_requests_preserve_pending_frames)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.submit_pcm({nullptr, 2U}));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.submit_pcm({DATA, 5U}));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.submit_pcm({DATA, SIZE_MAX - 1U}));
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 16);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    FT_ASSERT_EQ(0, output[6]);
    FT_ASSERT_EQ(0, output[7]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_copies_before_return)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    int16_t input[4] = {INT16_MIN, INT16_MAX, -1, 1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({input, 4U}));
    std::memset(input, 0, sizeof(input));
    FT_ASSERT_EQ(2U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(INT16_MIN, probe.prime[0]);
    FT_ASSERT_EQ(INT16_MAX, probe.prime[1]);
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 4);
    FT_ASSERT_EQ(-1, output[0]);
    FT_ASSERT_EQ(1, output[1]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_appends_multiple_blocks_in_order)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA + 2, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA + 4, 2U}));
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 12);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    return (1);
}

FT_TEST(test_audio_device_pcm_interleaves_mixer_and_processed_blocks)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    ft_audio_mixer mixer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA + 4, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 2U));
    FT_ASSERT_EQ(5U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 20);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA + 4, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output + 2, DATA, 4U));
    FT_ASSERT_EQ(0, std::memcmp(output + 4, DATA, sizeof(DATA)));
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_device_pcm_exact_capacity_and_full)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    int16_t block[FT_AUDIO_QUEUE_FRAMES * 2U] = {};
    block[0] = 17;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, FT_AUDIO_QUEUE_FRAMES * 2U}));
    FT_ASSERT_EQ(FT_ERR_FULL, device.submit_pcm({DATA, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({nullptr, 0U}));
    FT_ASSERT_EQ(FT_AUDIO_QUEUE_FRAMES, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 4);
    FT_ASSERT_EQ(17, output[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA, 2U}));
    FT_ASSERT_EQ(FT_AUDIO_QUEUE_FRAMES, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_insufficient_space_retry_entire_block)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    int16_t block[FT_AUDIO_QUEUE_FRAMES * 2U] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, FT_AUDIO_QUEUE_FRAMES * 2U - 4U}));
    FT_ASSERT_EQ(FT_ERR_FULL, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_AUDIO_QUEUE_FRAMES - 2U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_AUDIO_QUEUE_FRAMES, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(block),
        (FT_AUDIO_QUEUE_FRAMES - 3) * 4);
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 12);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_full_queue_does_not_consume_mixer_fade)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    ft_audio_mixer mixer;
    int16_t block[FT_AUDIO_QUEUE_FRAMES * 2U] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, CLIP, 1000U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.fade_out(1U, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, FT_AUDIO_QUEUE_FRAMES * 2U}));
    FT_ASSERT_EQ(FT_ERR_FULL, device.submit(mixer, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 2U));
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 8);
    FT_ASSERT_EQ(DATA[0] / 2, output[0]);
    FT_ASSERT_EQ(DATA[1] / 2, output[1]);
    FT_ASSERT_EQ(0, output[2]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    return (1);
}

FT_TEST(test_audio_device_pcm_wrap_without_old_data)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    int16_t block[FT_AUDIO_QUEUE_FRAMES * 2U] = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, FT_AUDIO_QUEUE_FRAMES * 2U - 2U}));
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(block),
        (FT_AUDIO_QUEUE_FRAMES - 1) * 4);
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 16);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    FT_ASSERT_EQ(0, output[6]);
    FT_ASSERT_EQ(0, output[7]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_short_request_preserves_whole_frame)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    output[0] = 100;
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 3);
    FT_ASSERT_EQ(0, output[0]);
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 6);
    FT_ASSERT_EQ(DATA[0], output[0]);
    FT_ASSERT_EQ(DATA[1], output[1]);
    FT_ASSERT_EQ(0, output[2]);
    FT_ASSERT_EQ(2U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 8);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA + 2, 8U));
    return (1);
}

FT_TEST(test_audio_device_pcm_failed_start_retries_same_first_frame)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    probe.start_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, device.start());
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.start_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(DATA[0], probe.prime[0]);
    FT_ASSERT_EQ(DATA[1], probe.prime[1]);
    FT_ASSERT_EQ(2U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 8);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA + 2, 8U));
    return (1);
}

FT_TEST(test_audio_device_pcm_self_move_preserves_prefill)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.move(device));
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 12);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA, sizeof(DATA)));
    return (1);
}

FT_TEST(test_audio_device_pcm_move_transfers_running_stream)
{
    audio_probe probe;
    ft_audio_device device;
    int16_t output[12] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    ft_audio_device moved;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(device));
    FT_ASSERT_EQ(2U, moved.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.submit_pcm({DATA, 2U}));
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(output), 12);
    FT_ASSERT_EQ(0, std::memcmp(output, DATA + 2, 8U));
    FT_ASSERT_EQ(0, std::memcmp(output + 4, DATA, 4U));
    FT_ASSERT_EQ(0U, moved.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_stop_discards_and_restart_accepts)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.stop());
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({DATA + 4, 2U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(DATA[4], probe.prime[0]);
    FT_ASSERT_EQ(DATA[5], probe.prime[1]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_pcm_destroy_reinitialize_empty)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 44100, 128));
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(0, probe.prime[0]);
    FT_ASSERT_EQ(0, probe.prime[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm(CLIP));
    FT_ASSERT_EQ(3U, device.queued_frames());
    return (1);
}
