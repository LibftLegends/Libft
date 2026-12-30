#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Audio/Device/device.hpp"
#include "../../Modules/Backends/DUMB/sound_device.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

#include <cstring>

namespace
{
struct audio_probe : ft_sound_device
{
    ft_sound_spec spec{};
    int32_t open_status = FT_ERR_SUCCESS;
    int32_t start_status = FT_ERR_SUCCESS;
    int32_t starts = 0;
    int32_t stops = 0;
    int32_t closes = 0;
    int16_t prime[2]{};

    int32_t open(const ft_sound_spec *request) override
    {
        if (open_status == FT_ERR_SUCCESS)
            spec = *request;
        return (open_status);
    }

    void close() override
    {
        ++closes;
        spec = {};
        return ;
    }

    int32_t start_stream() override
    {
        ++starts;
        spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(prime), 4);
        return (start_status);
    }

    void stop() override
    {
        ++stops;
        return ;
    }

    void pause(int32_t) override
    {
        return ;
    }

    void play(const ft_sound_clip *) override
    {
        return ;
    }
};
}

FT_TEST(test_audio_device_open_validation_and_retry)
{
    audio_probe probe;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.initialize(probe, 0, 64));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.initialize(probe, 44100, -1));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.initialize(probe, INT32_MAX, 64));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.initialize(probe, 48000, 8193));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.initialize(-1, 0));
    probe.open_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, device.initialize(probe, 48000, 64));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, device._initialised_state);
    FT_ASSERT_EQ(0, probe.closes);
    probe.open_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 44100, 8192));
    FT_ASSERT_EQ(2, probe.spec.channels);
    FT_ASSERT_EQ(44100, probe.spec.freq);
    FT_ASSERT_EQ(8192, probe.spec.samples);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 1));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_move_running_retains_callback_address)
{
    audio_probe probe;
    audio_probe previous;
    ft_audio_device first;
    ft_audio_device second;
    ft_audio_mixer mixer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, previous.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize(probe, 48000, 128));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(previous, 48000, 64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.submit(mixer, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.start());
    void *context = probe.spec.userdata;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.move(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(1, previous.closes);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, first._initialised_state);
    FT_ASSERT(context == probe.spec.userdata);
    FT_ASSERT_EQ(2U, second.queued_frames());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, second.start());
    probe.spec.callback(context, reinterpret_cast<uint8_t *>(probe.prime), 4);
    FT_ASSERT_EQ(1U, second.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.move(first));
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, second._initialised_state);
    return (1);
}

FT_TEST(test_audio_device_move_to_fresh_destructor_closes_once)
{
    audio_probe probe;
    ft_audio_device source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(probe, 48000, 64));
    {
        ft_audio_device target;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.start());
    }
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT(probe.spec.callback == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(probe, 48000, 64));
    return (1);
}

FT_TEST(test_audio_device_start_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            (void)device.start();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_stop_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            (void)device.stop();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_queued_frames_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            (void)device.queued_frames();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_submit_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            ft_audio_mixer mixer;
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            (void)device.submit(mixer, 1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            (void)device.move(device);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_start_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            audio_probe probe;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            if (device.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)device.start();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_stop_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            audio_probe probe;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            if (device.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)device.stop();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_queued_frames_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            audio_probe probe;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            if (device.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)device.queued_frames();
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_submit_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            audio_probe probe;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            if (device.destroy() != FT_ERR_SUCCESS)
                return ;
            ft_audio_mixer mixer;
            if (mixer.initialize() != FT_ERR_SUCCESS)
                return ;
            (void)device.submit(mixer, 1U);
            return ;
        }));
    return (1);
}

FT_TEST(test_audio_device_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_device>(
        [](ft_audio_device &device)
        {
            audio_probe probe;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            (void)device.initialize(0, 0);
            return ;
        }));
    return (1);
}

static constexpr int16_t EFFECT[] = {101, -101, 202, -202, 303, -303};

FT_TEST(test_audio_device_failed_start_restores_prefill_and_stop_discards_pending)
{
    audio_probe probe;
    ft_audio_mixer mixer;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {EFFECT, 6U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 3U));
    FT_ASSERT_EQ(0U, mixer.active_count());
    probe.start_status = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, device.start());
    FT_ASSERT_EQ(101, probe.prime[0]);
    FT_ASSERT_EQ(1, probe.stops);
    FT_ASSERT_EQ(3U, device.queued_frames());
    probe.start_status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(101, probe.prime[0]);
    FT_ASSERT_EQ(-101, probe.prime[1]);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, device.start());
    FT_ASSERT_EQ(2, probe.starts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.stop());
    FT_ASSERT_EQ(2, probe.stops);
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(0, probe.prime[0]);
    return (1);
}

FT_TEST(test_audio_device_short_reads_unaligned_output_and_silent_tail)
{
    audio_probe probe;
    ft_audio_mixer mixer;
    ft_audio_device device;
    uint8_t bytes[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {EFFECT, 6U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 2U));
    ft_sound_spec &spec = probe.spec;
    bytes[0] = 55U;
    spec.callback(spec.userdata, nullptr, 8);
    spec.callback(spec.userdata, bytes, -1);
    spec.callback(spec.userdata, bytes, 0);
    FT_ASSERT_EQ(55U, bytes[0]);
    spec.callback(spec.userdata, bytes, 3);
    FT_ASSERT_EQ(0U, bytes[0]);
    FT_ASSERT_EQ(2U, device.queued_frames());
    std::memset(bytes, 77, sizeof(bytes));
    spec.callback(spec.userdata, bytes + 1, 13);
    FT_ASSERT_EQ(77U, bytes[0]);
    FT_ASSERT_EQ(0, std::memcmp(bytes + 1, EFFECT, 8U));
    FT_ASSERT_EQ(0U, bytes[9]);
    FT_ASSERT_EQ(0U, bytes[13]);
    FT_ASSERT_EQ(77U, bytes[14]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 1U));
    spec.callback(spec.userdata, bytes, 4);
    FT_ASSERT_EQ(0, std::memcmp(bytes, EFFECT + 4, 4U));
    return (1);
}

FT_TEST(test_audio_device_full_queue_backpressure_does_not_advance_mixer)
{
    audio_probe probe;
    ft_audio_mixer mixer;
    ft_audio_device device;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, FT_AUDIO_QUEUE_FRAMES));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {EFFECT, 6U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 0U));
    FT_ASSERT_EQ(FT_ERR_FULL, device.submit(mixer, 1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.submit(mixer, UINT32_MAX));
    FT_ASSERT_EQ(FT_AUDIO_QUEUE_FRAMES, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.stop());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(101, probe.prime[0]);
    return (1);
}

FT_TEST(test_audio_device_wraps_both_writer_and_callback)
{
    audio_probe probe;
    ft_audio_mixer mixer;
    ft_audio_device device;
    int16_t output[FT_AUDIO_QUEUE_FRAMES * 2U] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 64));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, FT_AUDIO_QUEUE_FRAMES - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    ft_sound_spec &spec = probe.spec;
    spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(output),
        (FT_AUDIO_QUEUE_FRAMES - 3) * 4);
    FT_ASSERT_EQ(1U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {EFFECT, 6U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 3U));
    spec.callback(spec.userdata, reinterpret_cast<uint8_t *>(output), 16);
    FT_ASSERT_EQ(0, output[0]);
    FT_ASSERT_EQ(0, output[1]);
    FT_ASSERT_EQ(0, std::memcmp(output + 2, EFFECT, sizeof(EFFECT)));
    FT_ASSERT_EQ(0U, device.queued_frames());
    return (1);
}

FT_TEST(test_audio_device_submit_fresh_mixer_aborts_in_mixer)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_audio_mixer>(
        [](ft_audio_mixer &mixer)
        {
            audio_probe probe;
            ft_audio_device device;
            if (probe.initialize() != FT_ERR_SUCCESS
                || device.initialize(probe, 48000, 64) != FT_ERR_SUCCESS)
                return ;
            (void)device.submit(mixer, 1U);
            return ;
        }));
    return (1);
}
