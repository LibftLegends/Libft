#include "../test_internal.hpp"
#include "../../Modules/RNG/rng.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_entropy_test_hooks.hpp"
#include <cerrno>
#include <cstring>

// CER-01
FT_TEST(test_cmp_entropy_null_zero)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rng_secure_bytes(ft_nullptr, 0));
    return (1);
}

#ifdef _WIN32
#include <windows.h>
#include <process.h>

static intptr_t run_entropy_fixture(const wchar_t *id)
{
    wchar_t file[32768] = {};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-entropy-test",
            id, static_cast<const wchar_t *>(ft_nullptr)));
}

// CER-02
FT_TEST(test_cmp_entropy_modern_success)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"2"));
    return (1);
}

// CER-03
FT_TEST(test_cmp_entropy_modern_maximum_count)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"3"));
    return (1);
}

// CER-04
FT_TEST(test_cmp_entropy_missing_dll)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"4"));
    return (1);
}

// CER-05
FT_TEST(test_cmp_entropy_missing_symbol)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"5"));
    return (1);
}

// CER-06
FT_TEST(test_cmp_entropy_modern_failure)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"6"));
    return (1);
}

// CER-07
FT_TEST(test_cmp_entropy_acquire_failure)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"7"));
    return (1);
}

// CER-08
FT_TEST(test_cmp_entropy_acquire_no_error)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"8"));
    return (1);
}

// CER-09
FT_TEST(test_cmp_entropy_generation_error_survives_release)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"9"));
    return (1);
}

// CER-10
FT_TEST(test_cmp_entropy_release_failure)
{
    FT_ASSERT_EQ(0, run_entropy_fixture(L"10"));
    return (1);
}
#else
namespace
{
struct entropy_script
{
    int32_t scenario;
    int32_t opens;
    int32_t reads;
    int32_t closes;
    int32_t flags;
    int32_t saved_error;
    int32_t status;
    ft_bool mismatch;
    unsigned char bytes[7];
};
thread_local entropy_script probe;

int32_t device_open(const char *path, int32_t flags, ...)
{
    ++probe.opens;
    probe.flags = flags;
    if (std::strcmp(path, "/dev/urandom") || (flags & O_ACCMODE) != O_RDONLY)
        probe.mismatch = FT_TRUE;
    if (probe.scenario == 11)
    {
        errno = EACCES;
        return (-1);
    }
    return (371);
}

ssize_t device_read(int32_t descriptor, void *buffer, size_t count)
{
    ++probe.reads;
    const int32_t id = probe.scenario;
    const ft_bool partial = id >= 12 && id <= 14;
    ft_size_t offset = 0;
    if (partial && probe.reads > 1)
        offset = 2;
    if (descriptor != 371 || probe.reads > 3 || probe.closes
        || buffer != probe.bytes + 1 + offset || count != 5 - offset)
    {
        probe.mismatch = FT_TRUE;
        errno = EBADF;
        return (-1);
    }
    if (probe.reads == 2 && (id == 13 || id == 14))
    {
        errno = EINTR;
        if (id == 14)
            errno = EACCES;
        return (-1);
    }
    if (id == 15 || id == 16)
        return (0);
    if (partial && probe.reads == 1)
        count = 2;
    std::memcpy(buffer, &"abcde"[offset], count);
    return (static_cast<ssize_t>(count));
}

int32_t device_close(int32_t descriptor)
{
    ++probe.closes;
    if (descriptor != 371 || !probe.reads)
        probe.mismatch = FT_TRUE;
    if (probe.scenario == 14 || probe.scenario == 16 || probe.scenario == 17)
    {
        errno = EBADF;
        return (-1);
    }
    return (0);
}

void exercise_device(int32_t scenario)
{
    probe = entropy_script{};
    probe.scenario = scenario;
    std::memset(probe.bytes, '.', sizeof(probe.bytes));
    const auto previous = g_cmp_entropy_native;
    g_cmp_entropy_native.call_open = device_open;
    g_cmp_entropy_native.call_read = device_read;
    g_cmp_entropy_native.call_close = device_close;
    probe.status = rng_secure_bytes(probe.bytes + 1, 5);
    probe.saved_error = errno;
    g_cmp_entropy_native = previous;
}
}

// CER-11
FT_TEST(test_cmp_entropy_open_error)
{
    exercise_device(11);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(0, probe.reads);
    FT_ASSERT_EQ(0, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".......", 7));
    return (1);
}

// CER-12
FT_TEST(test_cmp_entropy_short_native_read)
{
    exercise_device(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(2, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".abcde.", 7));
    return (1);
}

// CER-13
FT_TEST(test_cmp_entropy_retry_interrupted_suffix)
{
    exercise_device(13);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(3, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".abcde.", 7));
    return (1);
}

// CER-14
FT_TEST(test_cmp_entropy_preserve_read_error)
{
    exercise_device(14);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(2, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".ab....", 7));
    FT_ASSERT_EQ(EACCES, probe.saved_error);
    return (1);
}

// CER-15
FT_TEST(test_cmp_entropy_early_eof)
{
    exercise_device(15);
    FT_ASSERT_EQ(FT_ERR_IO, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(1, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".......", 7));
    return (1);
}

// CER-16
FT_TEST(test_cmp_entropy_close_after_eof)
{
    exercise_device(16);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(1, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".......", 7));
    return (1);
}

// CER-17
FT_TEST(test_cmp_entropy_close_after_fill)
{
    exercise_device(17);
    FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(1, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".abcde.", 7));
    return (1);
}

#ifdef O_CLOEXEC

// CER-18
FT_TEST(test_cmp_entropy_close_on_exec)
{
    exercise_device(18);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.status);
    FT_ASSERT_EQ(FT_FALSE, probe.mismatch);
    FT_ASSERT_EQ(1, probe.opens);
    FT_ASSERT_EQ(1, probe.reads);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT_EQ(0, std::memcmp(probe.bytes, ".abcde.", 7));
    FT_ASSERT_EQ(O_CLOEXEC, probe.flags & O_CLOEXEC);
    return (1);
}
#endif
#endif
