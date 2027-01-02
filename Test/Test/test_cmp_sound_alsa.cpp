#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/DUMB/sound_device.hpp"
#include "../../Modules/DUMB/sound_clip.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#if !defined(_WIN32) && !defined(__APPLE__)
# include <alsa/asoundlib.h>
# include <pthread.h>
# include <cerrno>
# include <atomic>

namespace
{
struct alsa_script
{
    int32_t id = 0;
    int32_t opens = 0;
    int32_t closes = 0;
    int32_t configured = 0;
    int32_t applied = 0;
    int32_t created = 0;
    int32_t joins = 0;
    int32_t writes = 0;
    int32_t recoveries = 0;
    int32_t callbacks = 0;
    std::atomic<ft_bool> *streaming = ft_nullptr;
    uint8_t first_byte[2]{};
    const void *data[2]{};
    snd_pcm_uframes_t frames[2]{};
    ft_bool valid = FT_TRUE;
};
static alsa_script pcm;
static snd_pcm_t *token = reinterpret_cast<snd_pcm_t *>(&pcm);

static int32_t fake_pcm_open(snd_pcm_t **handle, const char *, snd_pcm_stream_t, int32_t)
{
    ++pcm.opens;
    if (pcm.id == 13)
        return (-EIO);
    *handle = token;
    return (0);
}

static int32_t fake_pcm_close(snd_pcm_t *handle)
{
    if (handle != token)
        pcm.valid = FT_FALSE;
    ++pcm.closes;
    return (0);
}

static int32_t set_pcm(snd_pcm_t *handle, int32_t step)
{
    if (handle != token || ++pcm.configured != step)
        pcm.valid = FT_FALSE;
    return (0);
}

static int32_t set_period(snd_pcm_t *handle, snd_pcm_uframes_t *period)
{
    if (pcm.id == 15)
        *period = 0;
    return (set_pcm(handle, 6));
}

static int32_t apply_pcm(snd_pcm_t *handle)
{
    if (handle != token || pcm.configured != 6)
        pcm.valid = FT_FALSE;
    ++pcm.applied;
    if (pcm.id == 14)
        return (-EINVAL);
    return (0);
}

static snd_pcm_sframes_t write_pcm(snd_pcm_t *handle, const void *data, snd_pcm_uframes_t frames)
{
    const int32_t index = pcm.writes++;
    if (pcm.streaming != ft_nullptr && index >= 1)
        pcm.streaming->store(FT_FALSE);
    if (handle != token || index >= 2)
    {
        pcm.valid = FT_FALSE;
        return (0);
    }
    pcm.first_byte[index] = static_cast<const uint8_t *>(data)[0];
    pcm.data[index] = data;
    pcm.frames[index] = frames;
    if (pcm.id == 21)
        return (static_cast<snd_pcm_sframes_t>(frames) + 1);
    if (pcm.id == 22)
        return (-EPIPE);
    if (pcm.id == 20)
        return (0);
    if (index == 0 && pcm.id == 17)
        return (2);
    if (index == 0 && (pcm.id == 18 || pcm.id == 19))
        return (-EPIPE);
    return (static_cast<snd_pcm_sframes_t>(frames));
}

static int32_t recover_pcm(snd_pcm_t *handle, int32_t error, int32_t silent)
{
    if (handle != token || error != -EPIPE || silent != 1)
        pcm.valid = FT_FALSE;
    ++pcm.recoveries;
    if (pcm.id == 19)
        return (-EIO);
    return (0);
}

// Run the production worker synchronously so every submitted range is observable.
static int32_t create_pcm_thread(pthread_t *thread, const pthread_attr_t *,
    void *(*worker)(void *), void *context)
{
    ++pcm.created;
    if (pcm.id == 16 && pcm.created == 1)
        return (EAGAIN);
    *thread = pthread_self();
    worker(context);
    return (0);
}

static int32_t join_pcm_thread(pthread_t thread, void **)
{
    if (!pthread_equal(thread, pthread_self()))
        pcm.valid = FT_FALSE;
    ++pcm.joins;
    return (0);
}
}

# define snd_pcm_open fake_pcm_open
# define snd_pcm_close fake_pcm_close
# define snd_pcm_hw_params_any(h, p) set_pcm(h, 1)
# define snd_pcm_hw_params_set_access(h, p, a) set_pcm(h, 2)
# define snd_pcm_hw_params_set_format(h, p, f) set_pcm(h, 3)
# define snd_pcm_hw_params_set_channels(h, p, c) set_pcm(h, 4)
# define snd_pcm_hw_params_set_rate_near(h, p, f, dir) ((void)(f), set_pcm(h, 5))
# define snd_pcm_hw_params_set_period_size_near(h, p, size, dir) set_period(h, size)
# define snd_pcm_hw_params(h, p) apply_pcm(h)
# define snd_pcm_writei write_pcm
# define snd_pcm_recover recover_pcm
# define pthread_create create_pcm_thread
# define pthread_join join_pcm_thread
# define cmp_create_sound_device test_alsa_create_device
# define ft_sound_device_alsa test_sound_device_alsa
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_sound_linux_alsa.cpp"
# undef snd_pcm_open
# undef snd_pcm_close
# undef snd_pcm_hw_params_any
# undef snd_pcm_hw_params_set_access
# undef snd_pcm_hw_params_set_format
# undef snd_pcm_hw_params_set_channels
# undef snd_pcm_hw_params_set_rate_near
# undef snd_pcm_hw_params_set_period_size_near
# undef snd_pcm_hw_params
# undef snd_pcm_writei
# undef snd_pcm_recover
# undef pthread_create
# undef pthread_join
# undef cmp_create_sound_device
# undef ft_sound_device_alsa

// CSD-13
FT_TEST(test_cmp_sound_alsa_open_failure)
{
    pcm = alsa_script{};
    pcm.id = 13;
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(1, pcm.opens);
    FT_ASSERT_EQ(0, pcm.configured);
    FT_ASSERT_EQ(0, pcm.applied);
    FT_ASSERT(device._pcm_handle == ft_nullptr);
    device.close();
    FT_ASSERT_EQ(0, pcm.closes);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-14
FT_TEST(test_cmp_sound_alsa_apply_failure)
{
    pcm = alsa_script{};
    pcm.id = 14;
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(1, pcm.opens);
    FT_ASSERT_EQ(6, pcm.configured);
    FT_ASSERT_EQ(1, pcm.applied);
    FT_ASSERT(device._pcm_handle == ft_nullptr);
    device.close();
    FT_ASSERT_EQ(1, pcm.closes);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-15
FT_TEST(test_cmp_sound_alsa_zero_period)
{
    pcm = alsa_script{};
    pcm.id = 15;
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(1, pcm.opens);
    FT_ASSERT_EQ(6, pcm.configured);
    FT_ASSERT_EQ(0, pcm.applied);
    FT_ASSERT(device._pcm_handle == ft_nullptr);
    device.close();
    FT_ASSERT_EQ(1, pcm.closes);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-16
FT_TEST(test_cmp_sound_alsa_thread_retry)
{
    pcm = alsa_script{};
    pcm.id = 16;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(20U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 20U;
    clip._capacity = 20U;
    uint32_t index = 0;
    while (index < 20U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    FT_ASSERT(device._current_clip == ft_nullptr);
    device.stop();
    FT_ASSERT_EQ(0, pcm.joins);
    FT_ASSERT_EQ(0, pcm.writes);
    device.play(&clip);
    FT_ASSERT(device._current_clip == &clip);
    device.stop();
    FT_ASSERT_EQ(2, pcm.created);
    FT_ASSERT_EQ(1, pcm.joins);
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT_EQ(0, pcm.recoveries);
    FT_ASSERT(pcm.data[0] == clip.get_data());
    FT_ASSERT_EQ(5U, pcm.frames[0]);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-17
FT_TEST(test_cmp_sound_alsa_short_write)
{
    pcm = alsa_script{};
    pcm.id = 17;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(20U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 20U;
    clip._capacity = 20U;
    uint32_t index = 0;
    while (index < 20U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    device.stop();
    FT_ASSERT_EQ(1, pcm.created);
    FT_ASSERT_EQ(1, pcm.joins);
    FT_ASSERT_EQ(2, pcm.writes);
    FT_ASSERT_EQ(0, pcm.recoveries);
    FT_ASSERT(pcm.data[0] == clip.get_data());
    FT_ASSERT_EQ(5U, pcm.frames[0]);
    FT_ASSERT(pcm.data[1] == clip.get_data() + 8U);
    FT_ASSERT_EQ(3U, pcm.frames[1]);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-18
FT_TEST(test_cmp_sound_alsa_recover_retry)
{
    pcm = alsa_script{};
    pcm.id = 18;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(20U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 20U;
    clip._capacity = 20U;
    uint32_t index = 0;
    while (index < 20U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    device.stop();
    FT_ASSERT_EQ(1, pcm.created);
    FT_ASSERT_EQ(1, pcm.joins);
    FT_ASSERT_EQ(2, pcm.writes);
    FT_ASSERT_EQ(1, pcm.recoveries);
    FT_ASSERT(pcm.data[0] == clip.get_data());
    FT_ASSERT_EQ(5U, pcm.frames[0]);
    FT_ASSERT(pcm.data[1] == clip.get_data() + 0U);
    FT_ASSERT_EQ(5U, pcm.frames[1]);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-19
FT_TEST(test_cmp_sound_alsa_failed_recovery)
{
    pcm = alsa_script{};
    pcm.id = 19;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(20U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 20U;
    clip._capacity = 20U;
    uint32_t index = 0;
    while (index < 20U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    device.stop();
    FT_ASSERT_EQ(1, pcm.created);
    FT_ASSERT_EQ(1, pcm.joins);
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT_EQ(1, pcm.recoveries);
    FT_ASSERT(pcm.data[0] == clip.get_data());
    FT_ASSERT_EQ(5U, pcm.frames[0]);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

// CSD-20
FT_TEST(test_cmp_sound_alsa_zero_write)
{
    pcm = alsa_script{};
    pcm.id = 20;
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(20U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 20U;
    clip._capacity = 20U;
    uint32_t index = 0;
    while (index < 20U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_sound_device_alsa device;
    const ft_sound_spec spec = {44100, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    device.stop();
    FT_ASSERT_EQ(1, pcm.created);
    FT_ASSERT_EQ(1, pcm.joins);
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT_EQ(0, pcm.recoveries);
    FT_ASSERT(pcm.data[0] == clip.get_data());
    FT_ASSERT_EQ(5U, pcm.frames[0]);
    FT_ASSERT_EQ(FT_TRUE, pcm.valid);
    return (1);
}

static void fill_alsa_period(void *, uint8_t *buffer, int32_t length)
{
    ++pcm.callbacks;
    int32_t index = 0;
    while (index < length)
    {
        buffer[index] = static_cast<uint8_t>(pcm.callbacks + index);
        ++index;
    }
    return ;
}

static int32_t run_alsa_stream(int32_t script)
{
    pcm = alsa_script{};
    pcm.id = script;
    test_sound_device_alsa device;
    const ft_sound_spec spec = {48000, 2, 8, fill_alsa_period, ft_nullptr};

    pcm.streaming = &device._streaming;
    if (device.open(&spec) != FT_ERR_SUCCESS || device.start_stream() != FT_ERR_SUCCESS)
        return (0);
    device.close();
    pcm.streaming = ft_nullptr;
    return (pcm.valid && pcm.created == 1 && pcm.joins == 1 && pcm.closes == 1
        && pcm.callbacks == 1 && pcm.frames[0] == 8U && pcm.first_byte[0] == 1U);
}

FT_TEST(test_cmp_sound_alsa_stream_short_write)
{
    FT_ASSERT(run_alsa_stream(17));
    FT_ASSERT_EQ(2, pcm.writes);
    FT_ASSERT_EQ(6U, pcm.frames[1]);
    FT_ASSERT_EQ(9U, pcm.first_byte[1]);
    return (1);
}

FT_TEST(test_cmp_sound_alsa_stream_retry)
{
    FT_ASSERT(run_alsa_stream(18));
    FT_ASSERT_EQ(2, pcm.writes);
    FT_ASSERT_EQ(1, pcm.recoveries);
    FT_ASSERT_EQ(8U, pcm.frames[1]);
    FT_ASSERT_EQ(1U, pcm.first_byte[1]);
    return (1);
}

FT_TEST(test_cmp_sound_alsa_stream_stalled)
{
    FT_ASSERT(run_alsa_stream(19));
    FT_ASSERT_EQ(1, pcm.recoveries);
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT(run_alsa_stream(20));
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT(run_alsa_stream(21));
    FT_ASSERT_EQ(1, pcm.writes);
    FT_ASSERT(run_alsa_stream(22));
    FT_ASSERT_EQ(1, pcm.recoveries);
    FT_ASSERT_EQ(2, pcm.writes);
    return (1);
}

FT_TEST(test_cmp_sound_alsa_stream_length_overflow)
{
    pcm = alsa_script{};
    test_sound_device_alsa device;
    const ft_sound_spec spec = {48000, 2, INT32_MAX, fill_alsa_period, ft_nullptr};

    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(1, pcm.closes);
    FT_ASSERT_EQ(0, pcm.applied);
    return (1);
}
#endif
