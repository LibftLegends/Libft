#include "test_audio_device_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/Audio/Effects/effects.hpp"

namespace
{
struct delay_allocations
{
    test_cma_failure_controller control{};

    ~delay_allocations()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        return ;
    }
};
}

FT_TEST(test_audio_effects_delay_allocation_failure_retry)
{
    delay_allocations scope;
    ft_audio_delay delay;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(scope.control,
        TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, delay.initialize(480U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, delay._initialised_state);
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U));
    FT_ASSERT_EQ(3U, delay.delay_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.destroy());
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_effects_delay_processing_and_move_without_allocations)
{
    delay_allocations scope;
    ft_audio_delay source;
    ft_audio_delay target;
    int16_t block[6] = {100, 0, 0, 0, 0, 0};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    const ft_size_t live = scope.control.allocation_slots;
    FT_ASSERT(live > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(2U));
    const ft_size_t attempts = scope.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.process(block, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(live, scope.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_mix({0U, 1000U, 500U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.process(block + 2, 4U));
    FT_ASSERT_EQ(100, block[2]);
    FT_ASSERT_EQ(50, block[4]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.clear());
    FT_ASSERT_EQ(attempts, scope.control.allocation_attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_effects_delay_destructor_releases_history)
{
    delay_allocations scope;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    {
        ft_audio_delay delay;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(3U));
        FT_ASSERT(scope.control.allocation_slots > 0U);
    }
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_effects_delay_tail_reaches_device_after_one_shot)
{
    audio_probe probe;
    ft_audio_device device;
    ft_audio_delay delay;
    ft_audio_mixer mixer;
    const int16_t hit[2] = {100, -100};
    int16_t block[4] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(probe, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {hit, 2U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(block, 4U));
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(block, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, delay.process(block, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit_pcm({block, 4U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(100, probe.prime[0]);
    FT_ASSERT_EQ(-100, probe.prime[1]);
    probe.spec.callback(probe.spec.userdata, reinterpret_cast<uint8_t *>(block), 8);
    FT_ASSERT_EQ(0, block[0]);
    FT_ASSERT_EQ(0, block[1]);
    FT_ASSERT_EQ(50, block[2]);
    FT_ASSERT_EQ(-50, block[3]);
    return (1);
}
