#include "test_lifecycle_guard_fixture.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/DUMB/sound_device.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include <cstring>

namespace
{
struct closed_device : ft_sound_device
{
    int32_t open(const ft_sound_spec *) override
    {
        return (FT_ERR_INVALID_OPERATION);
    }
    void close() override {}
    void pause(int32_t) override {}
    void play(const ft_sound_clip *) override {}
    void stop() override {}
};

struct sound_tracker
{
    test_cma_failure_controller control{};

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    ~sound_tracker()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};

int32_t fill_clip(ft_sound_clip &clip, uint8_t sample)
{
    clip._data = static_cast<uint8_t *>(cma_malloc(64U));
    if (!clip._data)
        return (0);
    std::memset(clip._data, sample, 64U);
    clip._size = 64U;
    clip._capacity = 64U;
    clip._spec->freq = 22050;
    clip._spec->channels = 1;
    clip._spec->samples = 32;
    return (1);
}
}

// DUMB-AL-C01
FT_TEST(test_dumb_audio_c01_destroyed_get_data)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.get_data();
        return ;
    }));
    return (1);
}

// DUMB-AL-C02
FT_TEST(test_dumb_audio_c02_destroyed_get_size)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.get_size();
        return ;
    }));
    return (1);
}

// DUMB-AL-C03
FT_TEST(test_dumb_audio_c03_destroyed_get_spec)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.get_spec();
        return ;
    }));
    return (1);
}

// DUMB-AL-C04
FT_TEST(test_dumb_audio_c04_destroyed_enable_thread_safety)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.enable_thread_safety();
        return ;
    }));
    return (1);
}

// DUMB-AL-C05
FT_TEST(test_dumb_audio_c05_destroyed_disable_thread_safety)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.disable_thread_safety();
        return ;
    }));
    return (1);
}

// DUMB-AL-C06
FT_TEST(test_dumb_audio_c06_destroyed_is_thread_safe)
{
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.is_thread_safe();
        return ;
    }));
    return (1);
}

// DUMB-AL-S01
FT_TEST(test_dumb_audio_s01_default_source)
{
    ft_sound_clip source;
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(source);
        return ;
    }));
    return (1);
}

// DUMB-AL-DC01
FT_TEST(test_dumb_audio_dc01_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT(!target._data && !target._spec && !target._size && !target._capacity);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CC01
FT_TEST(test_dumb_audio_cc01_copy_into_u)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.get_data() == original && target.get_data() != original);
    FT_ASSERT(target.get_spec() != source.get_spec());
    FT_ASSERT(source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT(std::memcmp(original, target.get_data(), 64U) == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CC02
FT_TEST(test_dumb_audio_cc02_copy_into_d)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.get_data() == original && target.get_data() != original);
    FT_ASSERT(target.get_spec() != source.get_spec());
    FT_ASSERT(source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT(std::memcmp(original, target.get_data(), 64U) == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CC03
FT_TEST(test_dumb_audio_cc03_copy_into_i)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source.get_data() == original && target.get_data() != original);
    FT_ASSERT(target.get_spec() != source.get_spec());
    FT_ASSERT(source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT(std::memcmp(original, target.get_data(), 64U) == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-S02
FT_TEST(test_dumb_audio_s02_default_source)
{
    ft_sound_clip source;
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(static_cast<ft_sound_clip &&>(source));
        return ;
    }));
    return (1);
}

// DUMB-AL-DC02
FT_TEST(test_dumb_audio_dc02_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_clip &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT(!target._data && !target._spec && !target._size && !target._capacity);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-MC01
FT_TEST(test_dumb_audio_mc01_rvalue_into_u)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_clip &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target.get_data() == original && original[63] == 0x73U);
    FT_ASSERT(!source.get_data() && !source.get_size() && !source._capacity);
    FT_ASSERT_EQ(44100, source.get_spec()->freq);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-MC02
FT_TEST(test_dumb_audio_mc02_rvalue_into_d)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_clip &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target.get_data() == original && original[63] == 0x73U);
    FT_ASSERT(!source.get_data() && !source.get_size() && !source._capacity);
    FT_ASSERT_EQ(44100, source.get_spec()->freq);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-C08
FT_TEST(test_dumb_audio_c08_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT(!target._data && !target._spec && !target._size && !target._capacity);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-XC01
FT_TEST(test_dumb_audio_xc01_move_into_i)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    auto *original = source.get_data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(64U, target.get_size());
    FT_ASSERT_EQ(22050, target.get_spec()->freq);
    FT_ASSERT_EQ(1, target.get_spec()->channels);
    FT_ASSERT_EQ(32, target.get_spec()->samples);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(target.get_data() == original && original[63] == 0x73U);
    FT_ASSERT(!source.get_data() && !source.get_size() && !source._capacity);
    FT_ASSERT_EQ(44100, source.get_spec()->freq);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-D01
FT_TEST(test_dumb_audio_d01_destroyed_enable_thread_safety)
{
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.enable_thread_safety();
        return ;
    }));
    return (1);
}

// DUMB-AL-D02
FT_TEST(test_dumb_audio_d02_destroyed_disable_thread_safety)
{
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.disable_thread_safety();
        return ;
    }));
    return (1);
}

// DUMB-AL-D03
FT_TEST(test_dumb_audio_d03_destroyed_is_thread_safe)
{
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.is_thread_safe();
        return ;
    }));
    return (1);
}

// DUMB-AL-S03
FT_TEST(test_dumb_audio_s03_default_source)
{
    closed_device source;
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(source);
        return ;
    }));
    return (1);
}

// DUMB-AL-DD01
FT_TEST(test_dumb_audio_dd01_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CD01
FT_TEST(test_dumb_audio_cd01_copy_into_u)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(source._mutex != target._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CD02
FT_TEST(test_dumb_audio_cd02_copy_into_d)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(source._mutex != target._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-CD03
FT_TEST(test_dumb_audio_cd03_copy_into_i)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(source._mutex != target._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-S04
FT_TEST(test_dumb_audio_s04_default_source)
{
    closed_device source;
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.initialize(static_cast<ft_sound_device &&>(source));
        return ;
    }));
    return (1);
}

// DUMB-AL-DD02
FT_TEST(test_dumb_audio_dd02_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_device &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-MD01
FT_TEST(test_dumb_audio_md01_rvalue_into_u)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    closed_device target;
    auto *original = source._mutex;
    FT_ASSERT(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_device &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(target._mutex == original && !source._mutex);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_DESTROYED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-MD02
FT_TEST(test_dumb_audio_md02_rvalue_into_d)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    auto *original = source._mutex;
    FT_ASSERT(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_device &&>(source)));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(target._mutex == original && !source._mutex);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_DESTROYED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-D04
FT_TEST(test_dumb_audio_d04_propagate_destroyed)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._mutex);
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-XD01
FT_TEST(test_dumb_audio_xd01_move_into_i)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    auto *original = source._mutex;
    FT_ASSERT(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(target._mutex == original && !source._mutex);
    FT_ASSERT(source._initialised_state == FT_CLASS_STATE_DESTROYED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(0U, f.control.allocation_slots);
    return (1);
}

// DUMB-AL-F01
FT_TEST(test_dumb_audio_f01_initialize_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.initialize();
    FT_ASSERT_EQ(sizeof(ft_sound_spec), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    return (1);
}

// DUMB-AL-F02
FT_TEST(test_dumb_audio_f02_initialize_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    auto *original = source.get_data();
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.initialize(source);
    FT_ASSERT_EQ(sizeof(ft_sound_spec), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT(source.get_data() == original && source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT_EQ(2U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target.get_size() == 64U && target.get_data()[63] == 0x73U);
    return (1);
}

// DUMB-AL-F03
FT_TEST(test_dumb_audio_f03_initialize_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    auto *original = source.get_data();
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.initialize(static_cast<ft_sound_clip &&>(source));
    FT_ASSERT_EQ(sizeof(ft_sound_spec), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT(source.get_data() == original && source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT_EQ(2U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(static_cast<ft_sound_clip &&>(source)));
    FT_ASSERT(target.get_size() == 64U && target.get_data()[63] == 0x73U);
    return (1);
}

// DUMB-AL-F04
FT_TEST(test_dumb_audio_f04_move_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    auto *original = source.get_data();
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.move(source);
    FT_ASSERT_EQ(sizeof(ft_sound_spec), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT(source.get_data() == original && source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT_EQ(2U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target.get_size() == 64U && target.get_data()[63] == 0x73U);
    return (1);
}

// DUMB-AL-F05
FT_TEST(test_dumb_audio_f05_initialize_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *original = source.get_data();
    ft_sound_clip target;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT(source.get_data() == original && source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT_EQ(3U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target.get_size() == 64U && target.get_data()[63] == 0x73U);
    return (1);
}

// DUMB-AL-F06
FT_TEST(test_dumb_audio_f06_move_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, fill_clip(source, 0x73U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *original = source.get_data();
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, fill_clip(target, 0x11U));
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.move(source);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(target._initialised_state == FT_CLASS_STATE_DESTROYED && !target._data && !target._spec);
    FT_ASSERT(source.get_data() == original && source.get_size() == 64U && original[63] == 0x73U);
    FT_ASSERT_EQ(3U, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(target.get_size() == 64U && target.get_data()[63] == 0x73U);
    return (1);
}

// DUMB-AL-F07
FT_TEST(test_dumb_audio_f07_enable_thread_safety_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!target._mutex);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(target.is_thread_safe());
    return (1);
}

// DUMB-AL-F08
FT_TEST(test_dumb_audio_f08_enable_thread_safety_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    ft_sound_clip target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!target._mutex);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(target.is_thread_safe());
    return (1);
}

// DUMB-AL-F09
FT_TEST(test_dumb_audio_f09_enable_thread_safety_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const auto live = f.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_on_call(f.control, TEST_CMA_FAILURE_ALLOCATE, f.control.allocation_attempts + 1U));
    const auto result = target.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), f.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!target._mutex);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(target.is_thread_safe());
    return (1);
}

// DUMB-AL-F10
FT_TEST(test_dumb_audio_f10_enable_thread_safety_failure)
{
    sound_tracker f;
    FT_ASSERT_EQ(1, f.begin());
    closed_device target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    const auto live = f.control.allocation_slots;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!target._mutex);
    FT_ASSERT_EQ(live, f.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT(target.is_thread_safe());
    return (1);
}
