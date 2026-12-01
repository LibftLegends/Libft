#include "../../../Modules/System_utils/system_utils.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include "../../../Modules/Template/move.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <string>

static int32_t measure_unchanged_capture()
{
    constexpr uint32_t ITERATIONS = 1024U;
    t_su_environment_snapshot snapshot;
    if (su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t count = 0U;
    uint32_t iteration = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        if (su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
            return (1);
        count += snapshot.entries.size();
        ++iteration;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("unchanged environment capture %.2f us/op, total entries %" PRIu64 "\n",
        elapsed / ITERATIONS, count);
    return (0);
}

static int32_t measure_restore_one_change()
{
    constexpr uint32_t ITERATIONS = 128U;
    const char *name = "LIBFT_STANDALONE_SNAPSHOT_BENCHMARK";
    t_su_environment_snapshot snapshot;
    if (su_setenv(name, "saved", 1) != FT_ERR_SUCCESS
        || su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    uint32_t iteration = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        if (su_setenv(name, "changed", 1) != FT_ERR_SUCCESS
            || su_environment_snapshot_restore(&snapshot) != FT_ERR_SUCCESS)
            return (1);
        const char *value = su_getenv(name);
        if (value == ft_nullptr || ft_strcmp(value, "saved") != 0)
            return (1);
        ++iteration;
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    (void)su_unsetenv(name);
    std::printf("one-variable environment restore %.2f us/op, restores %u\n",
        elapsed / ITERATIONS, iteration);
    return (0);
}

static int32_t measure_default_fixtures()
{
    if (measure_unchanged_capture() != 0)
        return (1);
    return (measure_restore_one_change());
}

static int32_t measure_snapshot(const char *fixture, ft_bool restore)
{
    constexpr uint32_t PASSES = 2048U;
    t_su_environment_snapshot snapshot;
    if (su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    const ft_size_t expected_entries = snapshot.entries.size();
    ft_size_t checksum = 0U;
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const int32_t result = restore ? su_environment_snapshot_restore(&snapshot)
            : su_environment_snapshot_capture(&snapshot);
        if (result != FT_ERR_SUCCESS)
            return (1);
        checksum += snapshot.entries.size();
    }
    const double elapsed = std::chrono::duration<double, std::micro>(
        std::chrono::steady_clock::now() - start).count();
    if (checksum != expected_entries * PASSES)
        return (1);
    std::printf("%s us=%.3f checksum=%" FT_PRIu64 "\n", fixture, elapsed / PASSES, checksum);
    return (0);
}

static int32_t measure_capture_count_change()
{
    constexpr uint32_t PASSES = 128U;
    constexpr char NAME[] = "LIBFT_SNAPSHOT_CHANGE_COUNT_BENCH";
    int32_t status = su_unsetenv(NAME);
    t_su_environment_snapshot snapshot;
    if (status != FT_ERR_SUCCESS || su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    const ft_size_t expected = snapshot.entries.size();
    ft_size_t checksum = 0U;
    std::chrono::steady_clock::duration elapsed{};
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        const ft_bool add = pass % 2U == 0U;
        status = add ? su_setenv(NAME, "present", 1) : su_unsetenv(NAME);
        if (status != FT_ERR_SUCCESS)
            return (1);
        const auto start = std::chrono::steady_clock::now();
        status = su_environment_snapshot_capture(&snapshot);
        elapsed += std::chrono::steady_clock::now() - start;
        if (status != FT_ERR_SUCCESS || snapshot.entries.size() != expected + add)
            return (1);
        checksum += snapshot.entries.size();
    }
    std::printf("capture-count-change us=%.3f checksum=%" FT_PRIu64 "\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / PASSES, checksum);
    return (0);
}

static int32_t measure_environment_fixtures()
{
    if (measure_snapshot("capture-current", FT_FALSE) != 0
        || measure_snapshot("restore-current", FT_TRUE) != 0 || measure_capture_count_change() != 0)
        return (1);
    constexpr char WIDE[] = "LIBFT_SNAPSHOT_WIDE_BENCH";
    const std::string value(8192U, 'w');
    if (su_setenv(WIDE, value.c_str(), 1) != FT_ERR_SUCCESS)
        return (1);
    if (measure_snapshot("capture-wide", FT_FALSE) != 0
        || measure_snapshot("restore-wide", FT_TRUE) != 0)
        return (1);
    return (su_unsetenv(WIDE) != FT_ERR_SUCCESS);
}

static int32_t render_sample(const char *fixture, std::chrono::steady_clock::duration elapsed,
    uint32_t passes, ft_size_t allocations)
{
    std::printf("%s us=%.3f allocations=%" FT_PRIu64 " verified=%u\n", fixture,
        std::chrono::duration<double, std::micro>(elapsed).count() / passes, allocations, passes);
    return (0);
}

static int32_t measure_restore(const char *fixture, uint32_t changes)
{
    constexpr uint32_t PASSES = 128U;
    const char *const names[] = {
        "LIBFT_RESTORE_BENCH_ONE", "LIBFT_RESTORE_BENCH_TWO",
        "LIBFT_RESTORE_BENCH_THREE", "LIBFT_RESTORE_BENCH_FOUR"
    };
    for (uint32_t index = 0U; index < changes; ++index)
    {
        if (su_setenv(names[index], "original", 1) != FT_ERR_SUCCESS)
            return (1);
    }
    t_su_environment_snapshot snapshot;
    if (su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t allocation_count = 0U;
    std::chrono::steady_clock::duration elapsed{};
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        for (uint32_t index = 0U; index < changes; ++index)
        {
            if (su_setenv(names[index], "changed", 1) != FT_ERR_SUCCESS)
                return (1);
        }
        ft_size_t before = 0U;
        ft_size_t after = 0U;
        if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
            return (1);
        const auto start = std::chrono::steady_clock::now();
        const int32_t status = su_environment_snapshot_restore(&snapshot);
        elapsed += std::chrono::steady_clock::now() - start;
        if (status != FT_ERR_SUCCESS || cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
            return (1);
        allocation_count += after - before;
        for (uint32_t index = 0U; index < changes; ++index)
        {
            const char *value = su_getenv(names[index]);
            if (value == ft_nullptr || ft_strcmp(value, "original") != 0)
                return (1);
        }
    }
    for (uint32_t index = 0U; index < changes; ++index)
    {
        if (su_unsetenv(names[index]) != FT_ERR_SUCCESS)
            return (1);
    }
    return (render_sample(fixture, elapsed, PASSES, allocation_count));
}

static int32_t measure_invalid_tail()
{
    constexpr uint32_t PASSES = 1024U;
    constexpr char NAME[] = "LIBFT_RESTORE_BENCH_INVALID_CONTROL";
    t_su_environment_snapshot snapshot;
    if (su_environment_snapshot_capture(&snapshot) != FT_ERR_SUCCESS)
        return (1);
    ft_string invalid;
    constexpr char ENTRY[] = "MALFORMED=part\0remaining";
    if (invalid.initialize() != FT_ERR_SUCCESS
        || invalid.assign(ENTRY, sizeof(ENTRY) - 1U) != FT_ERR_SUCCESS
        || snapshot.entries.push_back(ft_move(invalid)) != FT_ERR_SUCCESS
        || su_setenv(NAME, "unchanged", 1) != FT_ERR_SUCCESS)
        return (1);
    ft_size_t before = 0U;
    ft_size_t after = 0U;
    if (cma_get_stats(&before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        if (su_environment_snapshot_restore(&snapshot) != FT_ERR_INVALID_ARGUMENT)
            return (1);
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (cma_get_stats(&after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const char *value = su_getenv(NAME);
    if (value == ft_nullptr || ft_strcmp(value, "unchanged") != 0 || su_unsetenv(NAME) != FT_ERR_SUCCESS)
        return (1);
    return (render_sample("invalid-tail", elapsed, PASSES, after - before));
}

static int32_t measure_restore_plan_fixtures()
{
    if (measure_restore("unchanged-restore", 0U) != 0
        || measure_restore("one-change", 1U) != 0
        || measure_restore("four-changes", 4U) != 0)
        return (1);
    return (measure_invalid_tail());
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 1)
        return (measure_default_fixtures());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--fixtures") == 0)
        return (measure_environment_fixtures());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--restore-plan") == 0)
        return (measure_restore_plan_fixtures());
    return (1);
}
