#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "test_filesystem_directory_fixture.hpp"
#include <cinttypes>
#include <cstdio>


// CSV-01
FT_TEST(test_cmp_service_contract_null_directory)
{
    std::error_code error;
    const auto before = std::filesystem::current_path(error);
    FT_ASSERT(!error);
    const int32_t status = cmp_service_set_working_directory(ft_nullptr);
    const auto after = std::filesystem::current_path(error);
    const ft_bool unchanged = !error && before == after;
    if (!unchanged)
        std::filesystem::current_path(before, error);
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(unchanged);
    return (1);
}

// CSV-02
FT_TEST(test_cmp_service_contract_empty_directory)
{
    std::error_code error;
    const auto before = std::filesystem::current_path(error);
    FT_ASSERT(!error);
    const int32_t status = cmp_service_set_working_directory("");
    const auto after = std::filesystem::current_path(error);
    const ft_bool unchanged = !error && before == after;
    if (!unchanged)
        std::filesystem::current_path(before, error);
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(unchanged);
    return (1);
}

// CSV-03
FT_TEST(test_cmp_service_contract_change_directory)
{
    filesystem_fixture p;
    FT_ASSERT(p.create());
    std::error_code error;
    const auto before = std::filesystem::current_path(error);
    FT_ASSERT(!error);
    const auto target = before / p.root;
    const std::string path = target.string();
    const int32_t status = cmp_service_set_working_directory(path.c_str());
    const auto actual = std::filesystem::current_path(error);
    const ft_bool matches = !error && std::filesystem::equivalent(actual, target, error);
    std::filesystem::current_path(before, error);
    FT_ASSERT(!error);
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(matches);
    return (1);
}

// CSV-04
FT_TEST(test_cmp_service_contract_pid_no_length)
{
    char expected[32] = {};
    char output[32] = {};
#if defined(_WIN32) || defined(_WIN64)
    const int32_t pid = _getpid();
#else
    const int32_t pid = getpid();
#endif
    FT_ASSERT(std::snprintf(expected, sizeof(expected), "%" PRId32 "\n", pid) > 1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_service_format_pid_line(output, sizeof(output), ft_nullptr));
    FT_ASSERT(std::strcmp(expected, output) == 0);
    return (1);
}
