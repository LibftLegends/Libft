#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include "test_cma_failure_injection.hpp"

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/vector.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_su_environment_snapshot_capture_rejects_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, su_environment_snapshot_capture(ft_nullptr));
    return (1);
}

FT_TEST(test_su_environment_snapshot_failed_recapture_preserves_previous_values)
{
    const char *name = "LIBFT_SNAPSHOT_RECAPTURE_TEST";
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(name, "before", 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_snapshot_capture(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    g_cma_malloc_failure_for_test = {};
    const int32_t unchanged_status = su_environment_snapshot_capture(&snapshot);
    const cma_malloc_failure unchanged = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(name, "after", 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    g_cma_malloc_failure_for_test = {};
    const int32_t changed_status = su_environment_snapshot_capture(&snapshot);
    const cma_malloc_failure changed = g_cma_malloc_failure_for_test;
    (void)cma_set_alloc_limit(0U);
    ft_bool found_previous = FT_FALSE;
    ft_size_t index = 0U;
    while (index < snapshot.entries.size())
    {
        if (ft_strcmp(snapshot.entries[index].c_str(),
                "LIBFT_SNAPSHOT_RECAPTURE_TEST=before") == 0)
            found_previous = FT_TRUE;
        ++index;
    }
    (void)su_unsetenv(name);
    FT_ASSERT_EQ(ft_nullptr, unchanged.phase);
    FT_ASSERT(changed.phase && ft_strcmp(changed.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(1U, changed.allocation_limit);
    ft_size_t slots = snapshot.entries.size();
    if (slots < 9U)
        slots = 9U;
    FT_ASSERT_EQ(slots * sizeof(ft_string), changed.size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unchanged_status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, changed_status);
    FT_ASSERT_EQ(FT_TRUE, found_previous);
    return (1);
}

FT_TEST(test_su_environment_thread_safe_snapshot_reuses_unchanged_entries)
{
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_snapshot_capture(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, snapshot.entries.enable_thread_safety());
    const ft_size_t count = snapshot.entries.size();

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t capture = su_environment_snapshot_capture(&snapshot);
    const int32_t restore = su_environment_snapshot_restore(&snapshot);
    (void)cma_set_alloc_limit(0U);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, capture);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restore);
    FT_ASSERT_EQ(count, snapshot.entries.size());
    FT_ASSERT_EQ(FT_TRUE, snapshot.entries.is_thread_safe());
    return (1);
}

FT_TEST(test_su_environment_snapshot_restore_rejects_uninitialized_snapshot)
{
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, su_environment_snapshot_restore(&snapshot));
    return (1);
}

FT_TEST(test_su_environment_ended_sandbox_requires_a_new_capture)
{
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_sandbox_begin(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_sandbox_end(&snapshot));

    cmp_set_force_unsetenv_result(-1, 0);
    const int32_t repeated_end = su_environment_sandbox_end(&snapshot);
    cmp_clear_force_unsetenv_result();
    const int32_t new_begin = su_environment_sandbox_begin(&snapshot);
    const int32_t new_end = su_environment_sandbox_end(&snapshot);

    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, repeated_end);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, new_begin);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, new_end);
    return (1);
}

FT_TEST(test_su_environment_snapshot_restore_does_not_unset_matching_variables)
{
    const char *name = "LIBFT_SNAPSHOT_UPDATE_TEST";
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(name, "saved", 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_snapshot_capture(&snapshot));
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv("libft_snapshot_update_test", "changed", 1));
#else
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(name, "changed", 1));
#endif
    cmp_set_force_unsetenv_result(-1, 0);
    const int32_t status = su_environment_snapshot_restore(&snapshot);
    cmp_clear_force_unsetenv_result();
    const char *value = su_getenv(name);
    const ft_bool restored = value != ft_nullptr && ft_strcmp(value, "saved") == 0;
    (void)su_unsetenv(name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, restored);
    return (1);
}

FT_TEST(test_su_environment_duplicate_snapshot_uses_last_saved_value)
{
    constexpr char NAME[] = "LIBFT_SNAPSHOT_DUPLICATE_TEST";
#if defined(_WIN32) || defined(_WIN64)
    constexpr char LAST_ENTRY[] = "libft_snapshot_duplicate_test=last";
#else
    constexpr char LAST_ENTRY[] = "LIBFT_SNAPSHOT_DUPLICATE_TEST=last";
#endif
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(NAME, "first", 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_snapshot_capture(&snapshot));
    ft_string duplicate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, duplicate.initialize(LAST_ENTRY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, snapshot.entries.push_back(ft_move(duplicate)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(NAME, "changed", 1));

    const int32_t status = su_environment_snapshot_restore(&snapshot);
    const char *value = su_getenv(NAME);
    const ft_bool matched = value != ft_nullptr && ft_strcmp(value, "last") == 0;
    (void)su_unsetenv(NAME);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, matched);
    return (1);
}

FT_TEST(test_su_environment_invalid_first_entry_is_rejected_before_allocation)
{
    constexpr char NAME[] = "LIBFT_SNAPSHOT_INVALID_TEST";
    constexpr char ENTRY[] = "MALFORMED=part\0tail";
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, snapshot.entries.initialize());
    ft_string invalid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invalid.assign(ENTRY, sizeof(ENTRY) - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, snapshot.entries.push_back(ft_move(invalid)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(NAME, "present", 1));

    test_cma_failure_controller memory{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(memory));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(memory));
    const int32_t status = su_environment_snapshot_restore(&snapshot);
    const ft_size_t attempts = memory.allocation_attempts;
    const int32_t cleanup = test_cma_failure_controller_end(memory);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(0U, attempts);
    const char *value = su_getenv(NAME);
    const ft_bool preserved = value != ft_nullptr && ft_strcmp(value, "present") == 0;
    (void)su_unsetenv(NAME);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    return (1);
}

FT_TEST(test_su_environment_sandbox_restore_can_retry_after_native_failure)
{
    const char *temporary = "LIBFT_SNAPSHOT_RESTORE_RETRY_TEST";
    (void)su_unsetenv(temporary);
    t_su_environment_snapshot snapshot;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_sandbox_begin(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_setenv(temporary, "extra", 1));
    cmp_set_force_unsetenv_result(-1, 0);
    const int32_t failed = su_environment_sandbox_end(&snapshot);
    cmp_clear_force_unsetenv_result();
    const ft_bool still_present = su_getenv(temporary) != ft_nullptr;
    const int32_t retried = su_environment_sandbox_end(&snapshot);
    const ft_bool removed = su_getenv(temporary) == ft_nullptr;
    (void)su_unsetenv(temporary);
    FT_ASSERT_EQ(FT_ERR_IO, failed);
    FT_ASSERT_EQ(FT_TRUE, still_present);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retried);
    FT_ASSERT_EQ(FT_TRUE, removed);
    return (1);
}

FT_TEST(test_su_environment_snapshot_restore_round_trip)
{
    const char  *variable_one = "FT_SU_SANDBOX_ONE";
    const char  *variable_two = "FT_SU_SANDBOX_TWO";
    const char  *variable_extra = "FT_SU_SANDBOX_EXTRA";
    t_su_environment_snapshot snapshot;
    char        *value;

    if (su_setenv(variable_one, "original_one", 1) != 0)
        return (0);
    if (su_setenv(variable_two, "original_two", 1) != 0)
    {
        su_unsetenv(variable_one);
        return (0);
    }
    if (su_environment_snapshot_capture(&snapshot) != 0)
    {
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        return (0);
    }
    if (su_setenv(variable_one, "mutated", 1) != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        return (0);
    }
    if (su_unsetenv(variable_two) != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        return (0);
    }
    if (su_setenv(variable_extra, "temporary", 1) != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        su_unsetenv(variable_extra);
        return (0);
    }
    if (su_environment_snapshot_restore(&snapshot) != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        su_unsetenv(variable_extra);
        return (0);
    }
    value = su_getenv(variable_one);
    if (value == ft_nullptr || ft_strcmp(value, "original_one") != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        su_unsetenv(variable_extra);
        return (0);
    }
    value = su_getenv(variable_two);
    if (value == ft_nullptr || ft_strcmp(value, "original_two") != 0)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        su_unsetenv(variable_extra);
        return (0);
    }
    value = su_getenv(variable_extra);
    if (value != ft_nullptr)
    {
        su_environment_snapshot_dispose(&snapshot);
        su_unsetenv(variable_one);
        su_unsetenv(variable_two);
        su_unsetenv(variable_extra);
        return (0);
    }
    su_environment_snapshot_dispose(&snapshot);
    su_unsetenv(variable_one);
    su_unsetenv(variable_two);
    su_unsetenv(variable_extra);
    return (1);
}

FT_TEST(test_su_environment_sandbox_end_restores_state)
{
    const char  *variable_name = "FT_SU_SANDBOX_AUTOCLEAR";
    t_su_environment_snapshot sandbox;

    su_unsetenv(variable_name);
    if (su_environment_sandbox_begin(&sandbox) != 0)
        return (0);
    if (su_setenv(variable_name, "sandboxed", 1) != 0)
    {
        su_environment_sandbox_end(&sandbox);
        su_unsetenv(variable_name);
        return (0);
    }
    if (su_environment_sandbox_end(&sandbox) != 0)
    {
        su_unsetenv(variable_name);
        return (0);
    }
    if (su_getenv(variable_name) != ft_nullptr)
    {
        su_unsetenv(variable_name);
        return (0);
    }
    return (1);
}
