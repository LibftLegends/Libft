#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/DUMB/sound_device.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if defined(_WIN32)
# include "../../Modules/Audio/Device/device.hpp"
# include "test_lifecycle_guard_fixture.hpp"
# include "test_isolated_case.hpp"
# include <atomic>
# include <mmsystem.h>
# include <new>

struct wave_script
{
    HANDLE worker{};
    HWAVEOUT paused{};
    HWAVEOUT resumed{};
    int32_t joined{};
    int32_t closures{};
    int32_t pauses{};
    int32_t restarts{};
    int32_t failure = 0;
    int32_t events = 0;
    HANDLE handles[4]{};
    int32_t released[4]{};
    int32_t allocations = 0;
    void *arrays[4]{};
    int32_t freed[4]{};
    int32_t opens = 0;
    int32_t workers = 0;
    int32_t attempts = 0;
    uintptr_t prepared[4]{};
    uintptr_t unprepared[4]{};
    ft_bool valid = FT_TRUE;
};
static wave_script wave;

static HANDLE fixture_event(LPSECURITY_ATTRIBUTES attributes, BOOL manual,
    BOOL initial, LPCSTR name)
{
    const int32_t index = wave.events++;
    if (index >= 4 || wave.failure == 3 + index)
        return (ft_nullptr);
    wave.handles[index] = CreateEventA(attributes, manual, initial, name);
    return (wave.handles[index]);
}

static BOOL fixture_close_handle(HANDLE handle)
{
    ++wave.closures;
    if (handle == wave.worker && WaitForSingleObject(handle, 0) == WAIT_OBJECT_0)
    {
        ++wave.joined;
        wave.worker = ft_nullptr;
    }
    int32_t index = wave.events;
    while (index > 0)
    {
        --index;
        if (handle == wave.handles[index] && !wave.released[index])
        {
            ++wave.released[index];
            break ;
        }
    }
    const BOOL result = CloseHandle(handle);
    if (!result)
        wave.valid = FT_FALSE;
    return (result);
}

static HANDLE fixture_worker(LPSECURITY_ATTRIBUTES attributes, SIZE_T stack,
    LPTHREAD_START_ROUTINE routine, LPVOID context, DWORD flags, LPDWORD id)
{
    ++wave.workers;
    if (wave.failure == 9)
        return (ft_nullptr);
    wave.worker = CreateThread(attributes, stack, routine, context, flags, id);
    return (wave.worker);
}

template <typename Factory>
static auto fixture_array(Factory allocate) -> decltype(allocate())
{
    const int32_t index = wave.allocations++;
    if (index >= 4 || wave.failure == 5 + index)
        return (ft_nullptr);
    auto *array = allocate();
    wave.arrays[index] = array;
    return (array);
}

template <typename Value>
static void fixture_delete(Value *pointer)
{
    if (!pointer)
        return ;
    int32_t index = wave.allocations;
    while (index > 0)
    {
        --index;
        if (wave.arrays[index] == pointer && !wave.freed[index])
        {
            ++wave.freed[index];
            delete[] pointer;
            return ;
        }
    }
    wave.valid = FT_FALSE;
}


static std::atomic<uint32_t> g_test_wave_writes;
static DWORD g_test_wave_lengths[16];
static uint8_t g_test_wave_first_byte[16];
static uint32_t g_test_wave_prepares;
static uint32_t g_test_wave_unprepares;
static uint32_t g_test_wave_closes;
static uint32_t g_test_wave_resets;
static ft_bool g_test_wave_fail_second_prepare;

static void test_wave_reset_fixture()
{
    wave = wave_script{};
    g_test_wave_writes.store(0, std::memory_order_relaxed);
    g_test_wave_prepares = 0;
    g_test_wave_unprepares = 0;
    g_test_wave_closes = 0;
    g_test_wave_resets = 0;
    g_test_wave_fail_second_prepare = FT_FALSE;
    return ;
}

static MMRESULT test_wave_open(HWAVEOUT *device, UINT_PTR, const WAVEFORMATEX *,
    DWORD_PTR event, DWORD_PTR, DWORD flags)
{
    ++wave.opens;
    if (wave.failure == 7)
        return (MMSYSERR_ERROR);
    if (event == 0 || flags != CALLBACK_EVENT)
        return (MMSYSERR_INVALFLAG);
    *device = reinterpret_cast<HWAVEOUT>(&g_test_wave_prepares);
    return (MMSYSERR_NOERROR);
}

static MMRESULT test_wave_prepare(HWAVEOUT, WAVEHDR *header, UINT)
{
    if (g_test_wave_prepares < 4U)
        wave.prepared[g_test_wave_prepares] = reinterpret_cast<uintptr_t>(header);
    ++g_test_wave_prepares;
    if (wave.failure == 8)
        return (MMSYSERR_ERROR);
    if (g_test_wave_fail_second_prepare && g_test_wave_prepares == 2)
        return (MMSYSERR_NOMEM);
    header->dwFlags |= WHDR_PREPARED;
    return (MMSYSERR_NOERROR);
}

static MMRESULT test_wave_write(HWAVEOUT, WAVEHDR *header, UINT)
{
    ++wave.attempts;
    if (wave.failure == 10 || (wave.failure == 14 && wave.attempts == 2)
        || (wave.failure == 15 && wave.attempts == 4))
        return (MMSYSERR_ERROR);
    const uint32_t index = g_test_wave_writes.load(std::memory_order_relaxed);
    if (index >= 16 || header->dwBufferLength == 0)
        return (MMSYSERR_INVALPARAM);
    g_test_wave_lengths[index] = header->dwBufferLength;
    g_test_wave_first_byte[index] = static_cast<uint8_t>(header->lpData[0]);
    header->dwFlags &= ~WHDR_DONE;
    g_test_wave_writes.store(index + 1, std::memory_order_release);
    return (MMSYSERR_NOERROR);
}

static MMRESULT test_wave_reset(HWAVEOUT)
{
    ++g_test_wave_resets;
    if (wave.failure == 11)
        return (MMSYSERR_ERROR);
    return (MMSYSERR_NOERROR);
}

static MMRESULT test_wave_unprepare(HWAVEOUT, WAVEHDR *header, UINT)
{
    if (g_test_wave_unprepares < 4U)
        wave.unprepared[g_test_wave_unprepares] = reinterpret_cast<uintptr_t>(header);
    ++g_test_wave_unprepares;
    if (wave.failure == 12 && g_test_wave_unprepares == 2U)
        return (WAVERR_STILLPLAYING);
    return (MMSYSERR_NOERROR);
}

static MMRESULT test_wave_close(HWAVEOUT)
{
    ++g_test_wave_closes;
    return (MMSYSERR_NOERROR);
}

# define CMP_WAVE_TEST_STORAGE
# define CMP_WAVE_ALLOCATE(array) fixture_array([&]() { return (new (std::nothrow) array); })
# define CMP_WAVE_RELEASE(pointer) fixture_delete(pointer)
# define CreateEventA fixture_event
# define CloseHandle fixture_close_handle
# define CreateThread fixture_worker
static MMRESULT fixture_pause(HWAVEOUT handle)
{
    wave.paused = handle;
    ++wave.pauses;
    return (MMSYSERR_NOERROR);
}

static MMRESULT fixture_restart(HWAVEOUT handle)
{
    wave.resumed = handle;
    ++wave.restarts;
    return (MMSYSERR_NOERROR);
}

# define waveOutPause fixture_pause
# define waveOutRestart fixture_restart
# define waveOutOpen test_wave_open
# define waveOutPrepareHeader test_wave_prepare
# define waveOutWrite test_wave_write
# define waveOutReset test_wave_reset
# define waveOutUnprepareHeader test_wave_unprepare
# define waveOutClose test_wave_close
# define cmp_create_sound_device test_wave_create_device
# define ft_sound_device_win32 test_dumb_sound_device_win32
# include "../../Modules/System/Compatebility/system_Compatebility_dumb_sound_win32.cpp"
# undef CMP_WAVE_TEST_STORAGE
# undef CMP_WAVE_ALLOCATE
# undef CMP_WAVE_RELEASE
# undef CreateEventA
# undef CloseHandle
# undef CreateThread
# undef waveOutPause
# undef waveOutRestart
# undef waveOutOpen
# undef waveOutPrepareHeader
# undef waveOutWrite
# undef waveOutReset
# undef waveOutUnprepareHeader
# undef waveOutClose
# undef cmp_create_sound_device
# undef ft_sound_device_win32

static void test_wave_complete_buffer(test_dumb_sound_device_win32 &device, uint32_t index)
{
    AcquireSRWLockExclusive(&device._playback_lock);
    device._headers[index].dwFlags |= WHDR_DONE;
    SetEvent(device._completion_event);
    ReleaseSRWLockExclusive(&device._playback_lock);
    return ;
}

static ft_bool test_wave_wait_for_writes(uint32_t count)
{
    const uint64_t started = GetTickCount64();
    while (g_test_wave_writes.load(std::memory_order_acquire) < count)
    {
        if (GetTickCount64() - started >= 1000)
            return (FT_FALSE);
        Sleep(1);
    }
    return (FT_TRUE);
}

static ft_bool test_wave_wait_for_buffer_release(
    test_dumb_sound_device_win32 &device, uint32_t index)
{
    const uint64_t started = GetTickCount64();
    while (GetTickCount64() - started < 1000)
    {
        AcquireSRWLockExclusive(&device._playback_lock);
        const ft_bool queued = device._queued[index];
        ReleaseSRWLockExclusive(&device._playback_lock);
        if (!queued)
            return (FT_TRUE);
        Sleep(1);
    }
    return (FT_FALSE);
}

static void test_wave_stream(void *context, uint8_t *bytes, int32_t length)
{
    uint8_t *value = static_cast<uint8_t *>(context);
    int32_t index = 0;

    ++(*value);
    while (index < length)
        bytes[index++] = *value;
    return ;
}

FT_TEST(test_audio_device_winmm_requires_open_and_callback)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 backend;
    const ft_sound_spec spec = {48000, 2, 8, nullptr, nullptr};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, backend.start_stream());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.open(&spec));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, backend.start_stream());
    backend.close();
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, backend.start_stream());
    return (1);
}

FT_TEST(test_audio_device_winmm_callback_refill_stop_restart)
{
    test_wave_reset_fixture();
    uint8_t value = 0U;
    test_dumb_sound_device_win32 backend;
    const ft_sound_spec spec = {48000, 2, 7, test_wave_stream, &value};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.open(&spec));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.start_stream());
    FT_ASSERT_EQ(1U, g_test_wave_first_byte[0]);
    FT_ASSERT_EQ(2U, g_test_wave_first_byte[1]);
    FT_ASSERT_EQ(3U, g_test_wave_first_byte[2]);
    FT_ASSERT_EQ(4U, g_test_wave_first_byte[3]);
    FT_ASSERT_EQ(1920U, g_test_wave_lengths[0]);
    FT_ASSERT_EQ(4U, g_test_wave_prepares);
    test_wave_complete_buffer(backend, 3U);
    FT_ASSERT(test_wave_wait_for_writes(5U));
    FT_ASSERT_EQ(5U, g_test_wave_first_byte[4]);
    backend.stop();
    FT_ASSERT_EQ(FT_FALSE, backend._streaming);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.start_stream());
    FT_ASSERT_EQ(6U, g_test_wave_first_byte[5]);
    backend.close();
    FT_ASSERT(backend._stream_callback == nullptr && backend._stream_user_data == nullptr);
    FT_ASSERT_EQ(9U, value);
    FT_ASSERT_EQ(4U, g_test_wave_unprepares);
    return (1);
}

FT_TEST(test_audio_device_winmm_stream_capacity_rounds_up_by_rate_and_request)
{
    test_wave_reset_fixture();
    uint8_t value = 0U;
    test_dumb_sound_device_win32 backend;
    ft_sound_spec spec = {44101, 2, 256, test_wave_stream, &value};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.open(&spec));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.start_stream());
    FT_ASSERT_EQ(442U * 4U, g_test_wave_lengths[3]);
    backend.close();
    FT_ASSERT_EQ(4U, g_test_wave_unprepares);
    test_wave_reset_fixture();
    spec.freq = 96000;
    spec.samples = 4097;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.open(&spec));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.start_stream());
    FT_ASSERT_EQ(1025U * 4U, g_test_wave_lengths[3]);
    backend.close();
    FT_ASSERT_EQ(4U, g_test_wave_unprepares);
    return (1);
}

FT_TEST(test_audio_device_winmm_partial_prime_failure_releases_buffers)
{
    test_wave_reset_fixture();
    uint8_t value = 0U;
    test_dumb_sound_device_win32 backend;
    const ft_sound_spec spec = {44100, 2, 8, test_wave_stream, &value};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.open(&spec));
    wave.failure = 10;
    FT_ASSERT_EQ(FT_ERR_IO, backend.start_stream());
    FT_ASSERT_EQ(FT_FALSE, backend._streaming);
    wave.attempts = 0;
    wave.failure = 14;
    FT_ASSERT_EQ(FT_ERR_IO, backend.start_stream());
    FT_ASSERT_EQ(FT_FALSE, backend._streaming);
    FT_ASSERT(!backend._queued[0] && !backend._queued[1]);
    FT_ASSERT_EQ(1U, g_test_wave_resets);
    wave.attempts = 0;
    wave.failure = 15;
    FT_ASSERT_EQ(FT_ERR_IO, backend.start_stream());
    FT_ASSERT_EQ(FT_FALSE, backend._streaming);
    FT_ASSERT(!backend._queued[0] && !backend._queued[1] && !backend._queued[2] && !backend._queued[3]);
    FT_ASSERT_EQ(2U, g_test_wave_resets);
    wave.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.start_stream());
    backend.close();
    return (1);
}

FT_TEST(test_audio_device_winmm_mixer_drains_then_silence)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 backend;
    ft_audio_mixer mixer;
    ft_audio_device device;
    int16_t samples[1921U * 2U]{};
    samples[0] = 17;
    samples[480U * 2U] = 18;
    samples[960U * 2U] = 19;
    samples[1440U * 2U] = 20;
    samples[1920U * 2U] = 21;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, backend.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize(backend, 48000, 256));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, mixer.play(1U, {samples, 3842U}, 1000U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.submit(mixer, 1921U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.start());
    FT_ASSERT_EQ(17U, g_test_wave_first_byte[0]);
    FT_ASSERT_EQ(18U, g_test_wave_first_byte[1]);
    FT_ASSERT_EQ(19U, g_test_wave_first_byte[2]);
    FT_ASSERT_EQ(20U, g_test_wave_first_byte[3]);
    FT_ASSERT_EQ(1U, device.queued_frames());
    test_wave_complete_buffer(backend, 0U);
    FT_ASSERT(test_wave_wait_for_writes(5U));
    FT_ASSERT_EQ(21U, g_test_wave_first_byte[4]);
    test_wave_complete_buffer(backend, 1U);
    FT_ASSERT(test_wave_wait_for_writes(6U));
    FT_ASSERT_EQ(0U, g_test_wave_first_byte[5]);
    FT_ASSERT_EQ(0U, device.queued_frames());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.destroy());
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    return (1);
}

FT_TEST(test_dumb_win32_audio_refills_from_completion_event_and_reuses_capacity)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, nullptr, nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(18U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 18U;
    clip._capacity = 18U;
    uint32_t index = 0;
    while (index < clip.get_size())
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    FT_ASSERT(test_wave_wait_for_writes(2));
    test_wave_complete_buffer(device, 0);
    FT_ASSERT(test_wave_wait_for_writes(3));
    FT_ASSERT_EQ(8U, g_test_wave_lengths[0]);
    FT_ASSERT_EQ(8U, g_test_wave_lengths[1]);
    FT_ASSERT_EQ(2U, g_test_wave_lengths[2]);
    FT_ASSERT_EQ(16U, g_test_wave_first_byte[2]);
    test_wave_complete_buffer(device, 1);
    FT_ASSERT(test_wave_wait_for_buffer_release(device, 1));
    FT_ASSERT_EQ(0U, g_test_wave_resets);

    device.stop();
    device.play(&clip);
    FT_ASSERT(test_wave_wait_for_writes(5));
    FT_ASSERT_EQ(8U, g_test_wave_lengths[3]);
    FT_ASSERT_EQ(0U, g_test_wave_first_byte[3]);
    device.close();
    FT_ASSERT_EQ(2U, g_test_wave_unprepares);
    FT_ASSERT(wave.valid);
    FT_ASSERT_EQ(1, wave.joined);
    FT_ASSERT_EQ(3, wave.closures);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    return (1);
}

FT_TEST(test_dumb_win32_audio_prepare_failure_releases_prepared_header)
{
    test_wave_reset_fixture();
    g_test_wave_fail_second_prepare = FT_TRUE;
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, nullptr, nullptr};
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2U, g_test_wave_prepares);
    FT_ASSERT_EQ(1U, g_test_wave_unprepares);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(wave.prepared[0], wave.unprepared[0]);
    FT_ASSERT(wave.prepared[0] != wave.prepared[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    return (1);
}

// CSD-01
FT_TEST(test_cmp_sound_win_null_spec)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.open(ft_nullptr));
    FT_ASSERT_EQ(0, wave.events);
    FT_ASSERT_EQ(0, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-02
FT_TEST(test_cmp_sound_win_byte_rate)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {INT32_MAX, 2, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, device.open(&spec));
    FT_ASSERT_EQ(0, wave.events);
    FT_ASSERT_EQ(0, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-03
FT_TEST(test_cmp_sound_win_completion_event)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 3;
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(0, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT_EQ(0, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-04
FT_TEST(test_cmp_sound_win_stop_event)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 4;
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(0, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(0, wave.released[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-05
FT_TEST(test_cmp_sound_win_header_storage)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 5;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(0, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-06
FT_TEST(test_cmp_sound_win_sample_storage)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 6;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(0, wave.freed[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-07
FT_TEST(test_cmp_sound_win_open_failure)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 7;
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(0U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-08
FT_TEST(test_cmp_sound_win_first_prepare)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 8;
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(1U, g_test_wave_prepares);
    FT_ASSERT_EQ(0, wave.workers);
    FT_ASSERT_EQ(0U, g_test_wave_unprepares);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-09
FT_TEST(test_cmp_sound_win_worker_retry)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    wave.failure = 9;
    FT_ASSERT_EQ(FT_ERR_IO, device.open(&spec));
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2U, g_test_wave_prepares);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(2U, g_test_wave_unprepares);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT(device._headers == ft_nullptr && device._buffer == ft_nullptr);
    FT_ASSERT(device._completion_event == ft_nullptr && device._stop_event == ft_nullptr);
    FT_ASSERT(device._wave_out == ft_nullptr && device._worker == ft_nullptr);
    FT_ASSERT_EQ(wave.prepared[1], wave.unprepared[0]);
    FT_ASSERT_EQ(wave.prepared[0], wave.unprepared[1]);
    wave.failure = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.close();
    FT_ASSERT_EQ(2, wave.workers);
    FT_ASSERT_EQ(2U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.freed[2]);
    FT_ASSERT_EQ(1, wave.freed[3]);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-10
FT_TEST(test_cmp_sound_win_first_write)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(18U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 18U;
    clip._capacity = 18U;
    uint32_t index = 0;
    while (index < 18U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    wave.failure = 10;
    device.play(&clip);
    FT_ASSERT_EQ(1, wave.attempts);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0U, device._playback_pos);
    FT_ASSERT(device._samples == ft_nullptr);
    device.close();
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-11
FT_TEST(test_cmp_sound_win_reset_retry)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clip.initialize());
    clip._data = static_cast<uint8_t *>(cma_malloc(18U));
    FT_ASSERT(clip._data != ft_nullptr);
    clip._size = 18U;
    clip._capacity = 18U;
    uint32_t index = 0;
    while (index < 18U)
    {
        clip._data[index] = static_cast<uint8_t>(index);
        ++index;
    }
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    device.play(&clip);
    FT_ASSERT(device._queued[0] && device._queued[1]);
    wave.failure = 11;
    device.stop();
    FT_ASSERT_EQ(1U, g_test_wave_resets);
    FT_ASSERT(device._queued[0] && device._queued[1]);
    wave.failure = 0;
    device.stop();
    FT_ASSERT_EQ(2U, g_test_wave_resets);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    device.close();
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

// CSD-12
FT_TEST(test_cmp_sound_win_unprepare_retry)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    const ft_sound_spec spec = {44100, 1, 8, ft_nullptr, ft_nullptr};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&spec));
    wave.failure = 12;
    device.close();
    FT_ASSERT_EQ(1U, device._prepared_headers);
    FT_ASSERT_EQ(0U, g_test_wave_closes);
    FT_ASSERT(device._wave_out && device._headers && device._buffer);
    FT_ASSERT(device._completion_event && device._stop_event);
    FT_ASSERT_EQ(0, wave.freed[0] + wave.freed[1] + wave.released[0] + wave.released[1]);
    wave.failure = 0;
    device.close();
    FT_ASSERT_EQ(3U, g_test_wave_unprepares);
    FT_ASSERT_EQ(wave.prepared[1], wave.unprepared[0]);
    FT_ASSERT_EQ(wave.prepared[0], wave.unprepared[1]);
    FT_ASSERT_EQ(wave.prepared[0], wave.unprepared[2]);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(FT_TRUE, wave.valid);
    return (1);
}

static const ft_sound_spec playback_spec = {44100, 1, 8, ft_nullptr, ft_nullptr};

static int32_t playback_sample(ft_sound_clip &clip)
{
    if (clip.initialize() != FT_ERR_SUCCESS)
        return (0);
    clip._data = static_cast<uint8_t *>(cma_malloc(24U));
    if (!clip._data)
        return (0);
    clip._size = 24U;
    clip._capacity = 24U;
    ft_memset(clip._data, 42, 24U);
    return (1);
}

// DU-P01
FT_TEST(test_dumb_playback_pause_closed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    device.pause(1);
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, device._initialised_state);
    return (1);
}

// DU-P02
FT_TEST(test_dumb_playback_resume_closed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    device.pause(0);
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, device._initialised_state);
    return (1);
}

// DU-P03
FT_TEST(test_dumb_playback_play_closed)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(1, playback_sample(clip));
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    device.play(&clip);
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, device._initialised_state);
    return (1);
}

// DU-P04
FT_TEST(test_dumb_playback_stop_closed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    device.stop();
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, device._initialised_state);
    return (1);
}

// DU-P05
FT_TEST(test_dumb_playback_close_closed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    device.close();
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, device._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    return (1);
}

// DU-O09-INVALID-SPEC
FT_TEST(test_dumb_playback_zero_channels)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    auto spec = playback_spec;
    spec.channels = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, device.open(&spec));
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DU-P06
FT_TEST(test_dumb_playback_double_open)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    const HANDLE worker = device._worker;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, device.open(&playback_spec));
    FT_ASSERT(worker == device._worker);
    FT_ASSERT_EQ(WAIT_TIMEOUT, WaitForSingleObject(worker, 0));
    FT_ASSERT(device._worker && device._wave_out);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_closes + g_test_wave_resets);
    return (1);
}

// DU-P07
FT_TEST(test_dumb_playback_null_preserves_queue)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(1, playback_sample(clip));
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    device.play(&clip);
    FT_ASSERT(test_wave_wait_for_writes(2));
    FT_ASSERT(device._queued[0] && device._queued[1]);
    FT_ASSERT_EQ(16U, device._playback_pos);
    FT_ASSERT_EQ(24U, device._sample_size);
    FT_ASSERT(device._samples == clip.get_data());
    FT_ASSERT_EQ(2U, g_test_wave_writes.load());
    FT_ASSERT_EQ(0U, g_test_wave_resets);
    device.play(ft_nullptr);
    FT_ASSERT(device._queued[0] && device._queued[1]);
    FT_ASSERT_EQ(16U, device._playback_pos);
    FT_ASSERT_EQ(24U, device._sample_size);
    FT_ASSERT(device._samples == clip.get_data());
    FT_ASSERT_EQ(2U, g_test_wave_writes.load());
    FT_ASSERT_EQ(0U, g_test_wave_resets);
    FT_ASSERT(device._worker && device._wave_out);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_closes + g_test_wave_resets);
    return (1);
}

// DU-P08
FT_TEST(test_dumb_playback_empty_then_valid)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(1, playback_sample(clip));
    ft_sound_clip empty;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    device.play(&empty);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load());
    FT_ASSERT(device._worker && device._wave_out);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_closes + g_test_wave_resets);
    device.play(&clip);
    FT_ASSERT(test_wave_wait_for_writes(2));
    return (1);
}

// DU-P09
FT_TEST(test_dumb_playback_pause_handle)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    const auto original = device._wave_out;
    device.pause(1);
    FT_ASSERT_EQ(1, wave.pauses);
    FT_ASSERT(original == wave.paused);
    FT_ASSERT(device._worker && device._wave_out);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_closes + g_test_wave_resets);
    FT_ASSERT(original == device._wave_out);
    return (1);
}

// DU-P10
FT_TEST(test_dumb_playback_restart_handle)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    const auto original = device._wave_out;
    device.pause(1);
    FT_ASSERT_EQ(1, wave.pauses);
    FT_ASSERT(original == wave.paused);
    device.pause(0);
    FT_ASSERT_EQ(1, wave.restarts);
    FT_ASSERT(original == wave.resumed);
    FT_ASSERT(device._worker && device._wave_out);
    FT_ASSERT_EQ(1, wave.workers);
    FT_ASSERT_EQ(1, wave.opens);
    FT_ASSERT_EQ(2, wave.events);
    FT_ASSERT_EQ(2, wave.allocations);
    FT_ASSERT_EQ(0, wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_closes + g_test_wave_resets);
    FT_ASSERT(original == device._wave_out);
    return (1);
}

// DU-P11
FT_TEST(test_dumb_playback_close_twice)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    device.close();
    FT_ASSERT(wave.valid);
    FT_ASSERT_EQ(1, wave.joined);
    FT_ASSERT_EQ(3, wave.closures);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(2U, g_test_wave_unprepares);
    test_wave_reset_fixture();
    device.close();
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DU-P13
FT_TEST(test_dumb_playback_base_destroy)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    ft_sound_device &base = device;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, base.destroy());
    FT_ASSERT(wave.valid);
    FT_ASSERT_EQ(1, wave.joined);
    FT_ASSERT_EQ(3, wave.closures);
    FT_ASSERT_EQ(1, wave.released[0]);
    FT_ASSERT_EQ(1, wave.released[1]);
    FT_ASSERT_EQ(1, wave.freed[0]);
    FT_ASSERT_EQ(1, wave.freed[1]);
    FT_ASSERT_EQ(1U, g_test_wave_closes);
    FT_ASSERT_EQ(2U, g_test_wave_unprepares);
    FT_ASSERT(!device._worker && !device._wave_out);
    FT_ASSERT(!device._completion_event && !device._stop_event);
    FT_ASSERT(!device._headers && !device._buffer);
    FT_ASSERT(!device._samples && !device._sample_size && !device._playback_pos);
    FT_ASSERT(!device._queued[0] && !device._queued[1]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, device._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, device.open(&playback_spec));
    device.close();
    FT_ASSERT_EQ(2, wave.joined);
    return (1);
}

// DUMB-AL-R01
FT_TEST(test_dumb_playback_open_fresh)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)device.open(&playback_spec);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R02
FT_TEST(test_dumb_playback_open_destroyed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_destroy(device));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)device.open(&playback_spec);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R03
FT_TEST(test_dumb_playback_close_fresh)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.close();
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R04
FT_TEST(test_dumb_playback_close_destroyed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_destroy(device));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.close();
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R05
FT_TEST(test_dumb_playback_pause_fresh)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.pause(1);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R06
FT_TEST(test_dumb_playback_pause_destroyed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_destroy(device));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.pause(1);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R07
FT_TEST(test_dumb_playback_play_fresh)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(1, playback_sample(clip));
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.play(&clip);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R08
FT_TEST(test_dumb_playback_play_destroyed)
{
    test_wave_reset_fixture();
    ft_sound_clip clip;
    FT_ASSERT_EQ(1, playback_sample(clip));
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_destroy(device));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.play(&clip);
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R09
FT_TEST(test_dumb_playback_stop_fresh)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.stop();
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// DUMB-AL-R10
FT_TEST(test_dumb_playback_stop_destroyed)
{
    test_wave_reset_fixture();
    test_dumb_sound_device_win32 device;
    FT_ASSERT_EQ(1, test_guard_destroy(device));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        device.stop();
        return ;
    }));
    FT_ASSERT_EQ(0, wave.opens + wave.events + wave.workers + wave.allocations);
    FT_ASSERT_EQ(0, wave.pauses + wave.restarts + wave.closures);
    FT_ASSERT_EQ(0U, g_test_wave_writes.load() + g_test_wave_resets + g_test_wave_closes);
    FT_ASSERT_EQ(0U, g_test_wave_prepares + g_test_wave_unprepares);
    return (1);
}

// A failing clip guard can leave the playback lock held. Exit the child
// without asking its worker or device destructor to reacquire that lock.
int32_t playback_child(int32_t id)
{
    test_wave_reset_fixture();
    ft_sound_clip valid;
    ft_sound_clip invalid;
    test_dumb_sound_device_win32 device;
    if (id < 1 || id > 4 || device.initialize() != FT_ERR_SUCCESS)
        return (2);
    if ((id == 2 || id == 4) && !test_guard_destroy(invalid))
        return (3);
    if (id <= 2)
    {
        if (!playback_sample(valid) || device.open(&playback_spec) != FT_ERR_SUCCESS)
            return (4);
        device.play(&valid);
        if (!test_wave_wait_for_writes(2) || !device._queued[0] || !device._queued[1])
            return (5);
    }
    const int32_t aborted = test_guard_abort([&]()
    {
        device.play(&invalid);
        return ;
    });
    if (aborted != 1 || g_test_wave_resets != 0)
        _exit(6);
    if (id <= 2 && (g_test_wave_writes.load() != 2 || !device._queued[0]
            || !device._queued[1] || device._playback_pos != 16
            || device._sample_size != 24 || device._samples != valid.get_data()))
        _exit(7);
    if (id > 2 && (wave.opens || g_test_wave_writes.load()))
        _exit(8);
    _exit(0);
}

// DUMB-AL-W01
FT_TEST(test_dumb_playback_queued_fresh_clip)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_playback));
    return (1);
}

// DUMB-AL-W02
FT_TEST(test_dumb_playback_queued_destroyed_clip)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_playback));
    return (1);
}

// DUMB-AL-W03
FT_TEST(test_dumb_playback_closed_fresh_clip)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_playback));
    return (1);
}

// DUMB-AL-W04
FT_TEST(test_dumb_playback_closed_destroyed_clip)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_playback));
    return (1);
}

#endif
