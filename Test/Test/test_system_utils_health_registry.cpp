#include "../test_internal.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "test_cma_failure_injection.hpp"

#include <memory>

struct registry_fixture
{
    struct entry
    {
        registry_fixture *owner;
        uint32_t index;
    };

    entry entries[10] = {};
    const char *names[10] = {"check0", "check1", "check2", "check3", "check4",
        "check5", "check6", "check7", "check8", "check9"};
    uint32_t order[12] = {};
    uint32_t calls = 0U;
    ft_bool add = FT_FALSE;
    ft_bool fail = FT_FALSE;
    ft_bool detail_requested = FT_FALSE;
    test_cma_failure_controller memory{};

    registry_fixture()
    {
        su_health_clear_checks();
        uint32_t index = 0U;
        while (index < 10U)
        {
            entries[index] = {this, index};
            ++index;
        }
    }

    ~registry_fixture()
    {
        su_health_clear_checks();
        if (memory.active)
            (void)test_cma_failure_controller_end(memory);
    }

    static int32_t check(void *context, ft_string &detail)
    {
        const entry &item = *static_cast<entry *>(context);
        registry_fixture &probe = *item.owner;
        if (probe.calls >= 12U)
            return (-1);
        probe.order[probe.calls++] = item.index;
        if (probe.add)
        {
            probe.add = FT_FALSE;
            if (probe.install(2U) != 0)
                return (-1);
        }
        if (probe.detail_requested)
            return (detail.assign("ready now", 9U));
        if (probe.fail)
            return (-1);
        return (0);
    }

    int32_t install(uint32_t index)
    {
        return (su_health_register_check(names[index], check, &entries[index]));
    }

    ft_bool prepare(uint32_t count)
    {
        uint32_t index = 0U;
        while (index < count)
        {
            if (install(index++) != 0)
                return (FT_FALSE);
        }
        return (FT_TRUE);
    }

    ft_bool track()
    {
        return (test_cma_failure_controller_initialize(memory) == FT_ERR_SUCCESS
            && test_cma_failure_controller_begin(memory) == FT_ERR_SUCCESS);
    }

    ft_bool ordered(uint32_t expected)
    {
        ft_size_t count = 0U;
        calls = 0U;
        if (su_health_run_checks(ft_nullptr, 0U, &count) != 0
            || count != expected || calls != expected)
            return (FT_FALSE);
        uint32_t index = 0U;
        while (index < expected)
        {
            if (order[index] != index)
                return (FT_FALSE);
            ++index;
        }
        return (FT_TRUE);
    }
};

// SHL-01
FT_TEST(test_system_utils_health_shared_entry_denied)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    const ft_size_t live = probe.memory.allocation_slots;
    const ft_size_t before = probe.memory.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE, 0U));
    FT_ASSERT_EQ(-1, probe.install(0U));
    FT_ASSERT_EQ(1U, probe.memory.allocation_attempts - before);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    FT_ASSERT(probe.memory.denied_size >= sizeof(ft_string));
    FT_ASSERT_EQ(-1, su_health_run_check(probe.names[0], ft_nullptr));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(probe.ordered(0U));
    FT_ASSERT_EQ(0, probe.install(0U));
    FT_ASSERT(probe.ordered(1U));
    su_health_clear_checks();
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// SHL-02
FT_TEST(test_system_utils_health_owned_name_denied)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    const ft_size_t live = probe.memory.allocation_slots;
    const ft_size_t before = probe.memory.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE, 1U));
    FT_ASSERT_EQ(-1, probe.install(0U));
    FT_ASSERT_EQ(2U, probe.memory.allocation_attempts - before);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    FT_ASSERT_EQ(13U, probe.memory.denied_size);
    FT_ASSERT_EQ(-1, su_health_run_check(probe.names[0], ft_nullptr));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(probe.ordered(0U));
    FT_ASSERT_EQ(0, probe.install(0U));
    FT_ASSERT(probe.ordered(1U));
    su_health_clear_checks();
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// SHL-03
FT_TEST(test_system_utils_health_vector_growth_denied)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    FT_ASSERT(probe.prepare(1U));
    const ft_size_t live = probe.memory.allocation_slots;
    const ft_size_t before = probe.memory.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE, 2U));
    FT_ASSERT_EQ(-1, probe.install(1U));
    FT_ASSERT_EQ(3U, probe.memory.allocation_attempts - before);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    FT_ASSERT_EQ(2U * sizeof(std::shared_ptr<void>), probe.memory.denied_size);
    FT_ASSERT_EQ(-1, su_health_run_check(probe.names[1], ft_nullptr));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(probe.ordered(1U));
    FT_ASSERT_EQ(0, probe.install(1U));
    FT_ASSERT(probe.ordered(2U));
    su_health_clear_checks();
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// SHL-04
FT_TEST(test_system_utils_health_null_name_preserves_result)
{
    registry_fixture probe;
    FT_ASSERT(probe.prepare(1U));
    t_su_health_check_result result{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.name.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.detail.initialize("prior"));
    result.error_code = 73;
    result.healthy = FT_TRUE;
    FT_ASSERT_EQ(-1, su_health_run_check(ft_nullptr, &result));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT(result.name == "old" && result.detail == "prior");
    FT_ASSERT_EQ(73, result.error_code);
    FT_ASSERT(result.healthy);
    return (1);
}

// SHL-05
FT_TEST(test_system_utils_health_missing_unregister)
{
    registry_fixture probe;
    FT_ASSERT(probe.prepare(1U));
    FT_ASSERT_EQ(-1, su_health_unregister_check("missing"));
    FT_ASSERT_EQ(0, su_health_run_check("check0", ft_nullptr));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.order[0]);
    return (1);
}

// SHL-06
FT_TEST(test_system_utils_health_heap_order)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    FT_ASSERT(probe.prepare(9U));
    const ft_size_t live = probe.memory.allocation_slots;
    const ft_size_t attempts = probe.memory.allocation_attempts;
    FT_ASSERT(probe.ordered(9U));
    FT_ASSERT_EQ(1U, probe.memory.allocation_attempts - attempts);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    return (1);
}

// SHL-07
FT_TEST(test_system_utils_health_snapshot_denied)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    FT_ASSERT(probe.prepare(9U));
    const ft_size_t live = probe.memory.allocation_slots;
    const ft_size_t attempts = probe.memory.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE));
    ft_size_t count = 71U;
    FT_ASSERT_EQ(-1, su_health_run_checks(ft_nullptr, 0U, &count));
    FT_ASSERT_EQ(9U * sizeof(std::shared_ptr<void>), probe.memory.denied_size);
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    FT_ASSERT(probe.ordered(9U));
    FT_ASSERT_EQ(2U, probe.memory.allocation_attempts - attempts);
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    return (1);
}

// SHL-08
FT_TEST(test_system_utils_health_detail_copy_denied)
{
    registry_fixture probe;
    FT_ASSERT(probe.track());
    FT_ASSERT(probe.prepare(1U));
    probe.detail_requested = FT_TRUE;
    const ft_size_t live = probe.memory.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_after(
        probe.memory, TEST_CMA_FAILURE_ALLOCATE, 2U));
    {
        t_su_health_check_result result{};
        FT_ASSERT_EQ(-1, su_health_run_check("check0", &result));
        FT_ASSERT_EQ(1U, probe.calls);
        FT_ASSERT_EQ(19U, probe.memory.denied_size);
        FT_ASSERT(!result.healthy);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.error_code);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result.name.get_lifecycle_state());
        FT_ASSERT(result.name == "check0");
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, result.detail.get_lifecycle_state());
    }
    FT_ASSERT_EQ(live, probe.memory.allocation_slots);
    return (1);
}

// SHL-09
FT_TEST(test_system_utils_health_stop_on_first_failure)
{
    registry_fixture probe;
    FT_ASSERT(probe.prepare(2U));
    probe.fail = FT_TRUE;
    ft_size_t count = 0U;
    FT_ASSERT_EQ(-1, su_health_run_checks(ft_nullptr, 0U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.order[0]);
    return (1);
}

// SHL-10
FT_TEST(test_system_utils_health_register_during_snapshot)
{
    registry_fixture probe;
    FT_ASSERT(probe.prepare(2U));
    probe.add = FT_TRUE;
    FT_ASSERT(probe.ordered(2U));
    FT_ASSERT(!probe.add);
    FT_ASSERT(probe.ordered(3U));
    return (1);
}
