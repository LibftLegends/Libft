#include "test_system_utils_env_fixture.hpp"
#include "compatebility_system_test_hooks.hpp"

// SEN-01
FT_TEST(test_system_utils_environment_empty_snapshot)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, fixture.snapshot.entries.is_initialised());
    FT_ASSERT_EQ(0U, fixture.snapshot.entries.size());
    FT_ASSERT_EQ(0U, fixture.memory.allocation_attempts);
    return (1);
}

// SEN-02
FT_TEST(test_system_utils_environment_denied_reserve)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    const ft_size_t live = fixture.memory.allocation_slots;
    const ft_size_t before = fixture.memory.allocation_attempts;
    fixture.put(0U, "A=next");
    fixture.put(1U, "B=longer");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        fixture.memory, TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, fixture.capture());
    FT_ASSERT_EQ(1U, fixture.memory.allocation_attempts - before);
    FT_ASSERT_EQ(9U * sizeof(ft_string), fixture.memory.denied_size);
    FT_ASSERT_EQ(live, fixture.memory.allocation_slots);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    FT_ASSERT_EQ(2U, fixture.snapshot.entries.size());
    FT_ASSERT(fixture.snapshot.entries[0] == "A=next");
    FT_ASSERT(fixture.snapshot.entries[1] == "B=longer");
    return (1);
}

// SEN-03
FT_TEST(test_system_utils_environment_denied_second_copy)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    const ft_size_t live = fixture.memory.allocation_slots;
    const ft_size_t before = fixture.memory.allocation_attempts;
    fixture.put(0U, "A=next");
    fixture.put(1U, "B=longer");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        fixture.memory, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, fixture.capture());
    FT_ASSERT_EQ(3U, fixture.memory.allocation_attempts - before);
    FT_ASSERT_EQ(17U, fixture.memory.denied_size);
    FT_ASSERT_EQ(live, fixture.memory.allocation_slots);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    FT_ASSERT_EQ(2U, fixture.snapshot.entries.size());
    FT_ASSERT(fixture.snapshot.entries[0] == "A=next");
    FT_ASSERT(fixture.snapshot.entries[1] == "B=longer");
    return (1);
}

// SEN-04
FT_TEST(test_system_utils_environment_dispose_populated)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    FT_ASSERT(fixture.memory.allocation_slots > 0U);
    su_environment_snapshot_dispose(&fixture.snapshot);
    FT_ASSERT_EQ(0U, fixture.memory.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, fixture.snapshot.entries.is_initialised());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.probe.enumerations);
    FT_ASSERT_EQ(0U, fixture.calls);
    return (1);
}

// SEN-05
FT_TEST(test_system_utils_environment_dispose_twice)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    su_environment_snapshot_dispose(&fixture.snapshot);
    FT_ASSERT_EQ(0U, fixture.memory.allocation_slots);
    su_environment_snapshot_dispose(&fixture.snapshot);
    FT_ASSERT_EQ(0U, fixture.memory.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, fixture.snapshot.entries.is_initialised());
    return (1);
}

// SU-PE-01
FT_TEST(test_system_utils_environment_null_disposal)
{
    environment_fixture fixture;
    FT_ASSERT(fixture.track());
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    const ft_size_t live = fixture.memory.allocation_slots;
    su_environment_snapshot_dispose(ft_nullptr);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(live, fixture.memory.allocation_slots);
    return (1);
}

// SEN-18
FT_TEST(test_system_utils_environment_mutex_capture)
{
    environment_fixture fixture;
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    const int32_t mapped = cmp_map_system_error_to_ft(EBUSY);
    FT_ASSERT(mapped != FT_ERR_SUCCESS);
    fixture.probe.lock_error = EBUSY;
    FT_ASSERT_EQ(mapped, fixture.capture());
    FT_ASSERT_EQ(1U, fixture.probe.enumerations);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(0U, fixture.calls);
    fixture.probe.lock_error = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    return (1);
}

// SEN-19
FT_TEST(test_system_utils_environment_mutex_restore)
{
    environment_fixture fixture;
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    const int32_t mapped = cmp_map_system_error_to_ft(EBUSY);
    FT_ASSERT(mapped != FT_ERR_SUCCESS);
    fixture.probe.lock_error = EBUSY;
    FT_ASSERT_EQ(mapped, fixture.restore());
    FT_ASSERT_EQ(1U, fixture.probe.enumerations);
    FT_ASSERT(fixture.saved("A=old"));
    FT_ASSERT_EQ(0U, fixture.calls);
    fixture.probe.lock_error = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.restore());
    return (1);
}

// SEN-20
FT_TEST(test_system_utils_environment_mutex_unlock)
{
    environment_fixture fixture;
    fixture.put(0U, "A=old");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    fixture.put(0U, "A=new");
    const int32_t mapped = cmp_map_system_error_to_ft(EBUSY);
    FT_ASSERT(mapped != FT_ERR_SUCCESS);
    fixture.probe.unlock_error = EBUSY;
    FT_ASSERT_EQ(mapped, fixture.capture());
    FT_ASSERT(fixture.saved("A=new"));
    fixture.probe.unlock_error = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, fixture.capture());
    return (1);
}
