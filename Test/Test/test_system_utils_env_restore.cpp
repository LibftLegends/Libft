#include "test_system_utils_env_fixture.hpp"
#include "compatebility_system_test_hooks.hpp"

// SEN-06
FT_TEST(test_system_utils_environment_no_changes)
{
    environment_fixture fixture;
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT_EQ(0U, fixture.probe.parsed_bytes);
    return (1);
}

// SEN-07
FT_TEST(test_system_utils_environment_reject_empty_entry)
{
    environment_fixture fixture;
    fixture.put(0U, "");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    fixture.entries[1] = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fixture.restore());
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT_STR_EQ("A=new", fixture.entries[0]);
    return (1);
}

#if !defined(_WIN32) && !defined(_WIN64)

// SEN-08
FT_TEST(test_system_utils_environment_reject_empty_key)
{
    environment_fixture fixture;
    fixture.put(0U, "=value");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    fixture.entries[1] = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fixture.restore());
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT_STR_EQ("A=new", fixture.entries[0]);
    return (1);
}
#endif

// SEN-09
FT_TEST(test_system_utils_environment_reject_invalid_after_change)
{
    environment_fixture fixture;
    fixture.put(0U, "A=old");
    fixture.put(1U, "");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    fixture.entries[1] = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, fixture.restore());
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT_STR_EQ("A=new", fixture.entries[0]);
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)

// SEN-10
FT_TEST(test_system_utils_environment_drive_entry)
{
    environment_fixture fixture;
    fixture.put(0U, "=C:=C:\\old");
    fixture.put(1U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "=C:=C:\\new");
    fixture.put(1U, "A=new");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_STR_EQ("=C:=C:\\new", fixture.entries[0]);
    FT_ASSERT_STR_EQ("A=old", fixture.entries[1]);
    return (1);
}

// SEN-17
FT_TEST(test_system_utils_environment_unset_native_error)
{
    environment_fixture fixture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=extra");
    fixture.probe.apply = ft_nullptr;
    const int32_t mapped = cmp_map_system_error_to_ft(ERROR_ACCESS_DENIED);
    FT_ASSERT(mapped != cmp_map_system_error_to_ft(ENOMEM));
    cmp_set_force_unsetenv_result(-1, ENOMEM);
    cmp_set_force_unsetenv_windows_errors(ERROR_ACCESS_DENIED, ERROR_ACCESS_DENIED);
    const int32_t status = fixture.restore();
    cmp_clear_force_unsetenv_result();
    FT_ASSERT_EQ(mapped, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, fixture.snapshot.entries.is_initialised());
    return (1);
}
#endif

// SEN-11
FT_TEST(test_system_utils_environment_bare_removes)
{
    environment_fixture fixture;
    fixture.put(0U, "A");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=present");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_EQ(1U, fixture.removals);
    FT_ASSERT_EQ(ft_nullptr, fixture.entries[0]);
    return (1);
}

#if !defined(_WIN32) && !defined(_WIN64)

// SEN-12
FT_TEST(test_system_utils_environment_empty_present)
{
    environment_fixture fixture;
    fixture.put(0U, "A=");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=present");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_EQ(0U, fixture.removals);
    FT_ASSERT_STR_EQ("A=", fixture.entries[0]);
    return (1);
}
#else

// SEN-13
FT_TEST(test_system_utils_environment_empty_removes)
{
    environment_fixture fixture;
    fixture.put(0U, "A=");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=present");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_EQ(1U, fixture.removals);
    FT_ASSERT_EQ(ft_nullptr, fixture.entries[0]);
    return (1);
}
#endif

// SEN-14
FT_TEST(test_system_utils_environment_denied_parsed_plan)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    const ft_size_t live = fixture.memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        fixture.memory, TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, fixture.restore());
    FT_ASSERT(fixture.probe.parsed_bytes > 0U);
    FT_ASSERT_EQ(fixture.probe.parsed_bytes, fixture.memory.denied_size);
    FT_ASSERT_EQ(live, fixture.memory.allocation_slots);
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_STR_EQ("A=old", fixture.entries[0]);
    return (1);
}

// SEN-15
FT_TEST(test_system_utils_environment_denied_change_plan)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    const ft_size_t live = fixture.memory.allocation_slots;
    fixture.probe.before_change = []()
    {
        (void)test_cma_failure_controller_fail_next(environment_fixture::current->memory,
            TEST_CMA_FAILURE_ALLOCATE);
    };
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, fixture.restore());
    FT_ASSERT(fixture.probe.parsed_bytes > 0U);
    fixture.probe.before_change = ft_nullptr;
    FT_ASSERT(fixture.probe.change_bytes > 0U);
    FT_ASSERT_EQ(fixture.probe.change_bytes, fixture.memory.denied_size);
    FT_ASSERT_EQ(live, fixture.memory.allocation_slots);
    FT_ASSERT_EQ(0U, fixture.calls);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.calls);
    FT_ASSERT_STR_EQ("A=old", fixture.entries[0]);
    return (1);
}

// SEN-16
FT_TEST(test_system_utils_environment_partial_commit_retry)
{
    environment_fixture fixture;
    fixture.put(0U, "A=one");
    fixture.put(1U, "B=two");
    fixture.put(2U, "C=three");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_sandbox_begin(&fixture.snapshot));
    fixture.put(0U, "A=x");
    fixture.put(1U, "B=y");
    fixture.put(2U, "C=z");
    fixture.denied = 2U;
    FT_ASSERT_EQ(FT_ERR_IO, su_environment_sandbox_end(&fixture.snapshot));
    FT_ASSERT_EQ(2U, fixture.calls);
    FT_ASSERT_STR_EQ("AB", fixture.changes);
    FT_ASSERT_STR_EQ("A=one", fixture.entries[0]);
    FT_ASSERT_STR_EQ("B=y", fixture.entries[1]);
    FT_ASSERT_STR_EQ("C=z", fixture.entries[2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, fixture.snapshot.entries.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, su_environment_sandbox_end(&fixture.snapshot));
    FT_ASSERT_STR_EQ("ABBC", fixture.changes);
    FT_ASSERT_STR_EQ("A=one", fixture.entries[0]);
    FT_ASSERT_STR_EQ("B=two", fixture.entries[1]);
    FT_ASSERT_STR_EQ("C=three", fixture.entries[2]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, fixture.snapshot.entries.is_initialised());
    return (1);
}
