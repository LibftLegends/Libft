#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/SCMA/scma_internal.hpp"
#include <cstring>
#include <cstdio>
#include <string>
#include <unistd.h>

template <typename Operation>
static ft_bool capture_scma_output(Operation operation, int32_t &status,
    std::string &output)
{
    if (std::fflush(stdout) != 0)
        return (FT_FALSE);
    FILE *capture = std::tmpfile();
    if (capture == ft_nullptr)
        return (FT_FALSE);
    const int32_t saved = dup(STDOUT_FILENO);
    if (saved < 0 || dup2(fileno(capture), STDOUT_FILENO) < 0)
    {
        if (saved >= 0)
            (void)close(saved);
        (void)std::fclose(capture);
        return (FT_FALSE);
    }
    status = operation();
    const int32_t flushed = std::fflush(stdout);
    const int32_t restored = dup2(saved, STDOUT_FILENO);
    const int32_t closed = close(saved);
    const int32_t seek = std::fseek(capture, 0, SEEK_SET);
    char bytes[1024];
    ft_size_t count = 0;
    while ((count = std::fread(bytes, 1U, sizeof(bytes), capture)) != 0U)
        output.append(bytes, count);
    const int32_t read_error = std::ferror(capture);
    const int32_t finished = std::fclose(capture);
#if defined(_WIN32) || defined(_WIN64)
    ft_size_t index = 0;
    while ((index = output.find("\r\n", index)) != std::string::npos)
    {
        output.erase(index, 1);
        ++index;
    }
#endif
    return (flushed == 0 && restored >= 0 && closed == 0 && seek == 0
        && read_error == 0 && finished == 0);
}

static int32_t emit_debug_dump(void)
{
    scma_debug_dump();
    return (FT_ERR_SUCCESS);
}

// SCMA-54a
FT_TEST(test_scma_dump_offline)
{
    scma_test_reset();
    std::string output;
    int32_t status = FT_ERR_INVALID_STATE;
    FT_ASSERT(capture_scma_output(emit_debug_dump, status, output));
    FT_ASSERT(output == "[scma] not initialised\n");
    return (1);
}

// SCMA-54b
FT_TEST(test_scma_dump_online)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const scma_handle handle = scma_allocate(8U);
    std::string output;
    int32_t status = FT_ERR_INVALID_STATE;
    const ft_bool captured = capture_scma_output(emit_debug_dump, status, output);
    scma_shutdown();
    FT_ASSERT(captured);
    FT_ASSERT_EQ(0U, handle.index);
    FT_ASSERT(output == "[scma] blocks=1 used=8 capacity=64\n"
        "  [0] offset=0 size=8 in_use=1 generation="
        + std::to_string(handle.generation) + "\n");
    return (1);
}

// SCMA-LH-13
FT_TEST(test_scma_report_excludes_ignored)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    const scma_handle live = scma_allocate(8U);
    const scma_handle ignored = scma_allocate(16U);
    const int32_t hidden = scma_untrack_leak(ignored);
    std::string output;
    int32_t status = FT_ERR_INVALID_STATE;
    const ft_bool captured = capture_scma_output(scma_report_leaks, status, output);
    scma_shutdown();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hidden);
    FT_ASSERT(captured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    const std::string expected = "[scma] leak summary: live_blocks=1 live_bytes=8"
        " ignored_blocks=1 ignored_bytes=16\n  [leak] handle={index="
        + std::to_string(live.index) + ",generation="
        + std::to_string(live.generation) + "} test=";
    FT_ASSERT(output.compare(0, expected.size(), expected) == 0);
    const auto end = output.find('\n', expected.size());
    FT_ASSERT(end != std::string::npos);
    FT_ASSERT(output.find(" offset=0 size=8\n", expected.size())
        == end - std::strlen(" offset=0 size=8"));
    FT_ASSERT(output.find("  [leak] handle=", end) == std::string::npos);
    return (1);
}

// SCB-T03
FT_TEST(test_scma_report_lock_failure)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(64U));
    std::string output;
    int32_t status = FT_ERR_INVALID_STATE;
    const ft_bool captured = capture_scma_output([]()
    {
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        const int32_t result = scma_report_leaks();
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        return (result);
    }, status, output);
    scma_shutdown();
    FT_ASSERT(captured);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(output.empty());
    return (1);
}
