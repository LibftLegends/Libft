#include "test_audio_music_fixture.hpp"
#include "test_cma_failure_injection.hpp"

namespace
{
struct music_allocations
{
    test_cma_failure_controller control{};

    ~music_allocations()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
        return ;
    }
};
}

FT_TEST(test_audio_music_buffer_failure_can_retry)
{
    music_allocations scope;
    music_probe probe;
    ft_music_stream stream;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(scope.control,
        TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_music_reads_and_move_without_allocations)
{
    music_allocations scope;
    music_probe probe;
    ft_music_stream stream;
    int16_t block[16] = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(scope.control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe), 8U));
    const ft_size_t live = scope.control.allocation_slots;
    FT_ASSERT(live > 0U);
    {
        ft_music_stream other;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize(track(probe), 1U));
        const ft_size_t attempts = scope.control.allocation_attempts;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.set_loop(1U, 3U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.move(stream));
        FT_ASSERT_EQ(live, scope.control.allocation_slots);
        probe.fail_at = 2U;
        FT_ASSERT_EQ(FT_ERR_IO, other.mix(block, 16U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.mix(block, 16U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.stop());
        FT_ASSERT_EQ(attempts, scope.control.allocation_attempts);
    }
    FT_ASSERT_EQ(0U, scope.control.allocation_slots);
    return (1);
}

FT_TEST(test_audio_music_add_to_effects_preserves_one_shot_cursor)
{
    music_probe probe;
    ft_audio_mixer mixer;
    ft_music_stream stream;
    int16_t block[6] = {};
    const int16_t data[4] = {23, -10, -5, 15};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize(track(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {data, 4U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.play());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.mix(block, 6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.mix(block, 6U));
    FT_ASSERT_EQ(123, block[0]);
    FT_ASSERT_EQ(-110, block[1]);
    FT_ASSERT_EQ(195, block[2]);
    FT_ASSERT_EQ(-185, block[3]);
    FT_ASSERT_EQ(300, block[4]);
    FT_ASSERT_EQ(-300, block[5]);
    FT_ASSERT_EQ(0U, mixer.active_count());
    FT_ASSERT_EQ(3U, stream.position());
    return (1);
}
