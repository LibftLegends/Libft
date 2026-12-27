#include "test_dumb_wave_fixture.hpp"

FT_TEST(test_dumb_sound_clip_load_wav_reports_failure_when_allocation_is_constrained)
{
    wave_case f;
    f.next.build(16U);
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(
        f.control, TEST_CMA_FAILURE_ALLOCATE, f.attempts + 1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.load(f.next.path));
    FT_ASSERT_EQ(16U, f.control.denied_size);
    FT_ASSERT_EQ(1, f.unchanged());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.clip.load_wav(f.next.path));
    FT_ASSERT_EQ(16U, f.clip.get_size());
    FT_ASSERT_EQ(56U, f.clip.get_data()[15]);
    FT_ASSERT_EQ(f.live, f.control.allocation_slots);
    return (1);
}
