#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "test_cma_failure_injection.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "../../Modules/Template/move.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t yaml_populate_owner(yaml_value &value)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("- first\n- second\n"));
    const std::unique_ptr<yaml_value> source(yaml_read_from_string(input));
    FT_ASSERT(source && source->get_type() == YAML_LIST);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(*source)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    return (1);
}

FT_TEST(test_yaml_value_reinitialize_after_destroy)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0U, value.get_scalar().size());
    FT_ASSERT_EQ(0U, value.get_list().size());
    FT_ASSERT_EQ(0U, value.get_map().size());
    FT_ASSERT_EQ(0U, value.get_map_keys().size());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_destroy_fresh_noop)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    return (1);
}

FT_TEST(test_yaml_value_destroy_twice)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(YAML_SCALAR, value._type);
    FT_ASSERT_EQ(FT_FALSE, value._scalar.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._list.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map_keys.is_initialised());
    return (1);
}

FT_TEST(test_yaml_value_destroy_releases_all_members)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(YAML_SCALAR, value._type);
    FT_ASSERT_EQ(FT_FALSE, value._scalar.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._list.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map_keys.is_initialised());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.get_type();
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_destroy_synchronized)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(YAML_SCALAR, value._type);
    FT_ASSERT_EQ(FT_FALSE, value._scalar.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._list.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map_keys.is_initialised());
    return (1);
}

FT_TEST(test_yaml_value_destructor_fresh)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        yaml_value value;
    }
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    return (1);
}

FT_TEST(test_yaml_value_destructor_destroyed)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        yaml_value value;

        status = value.initialize();
        if (status == FT_ERR_SUCCESS)
            status = value.destroy();
    }
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    return (1);
}

FT_TEST(test_yaml_value_destructor_live)
{
    test_cma_failure_controller controller;
    int32_t status = FT_ERR_SUCCESS;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        ft_string input;

        status = input.initialize("key:\n  - first\n  - second\n");
        if (status == FT_ERR_SUCCESS)
        {
            const std::unique_ptr<yaml_value> tree(yaml_read_from_string(input));

            if (!tree)
                status = FT_ERR_INVALID_ARGUMENT;
            else
                status = tree->enable_thread_safety();
        }
    }
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT(controller.allocation_attempts > 3);
    return (1);
}

FT_TEST(test_yaml_value_copy_from_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    yaml_value target;

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    return (1);
}

FT_TEST(test_yaml_value_copy_into_live)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    yaml_value target;
    yaml_value *original = value.get_list()[0];

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(value));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(2U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] != original);
    FT_ASSERT_EQ(0, std::strcmp(target.get_list()[0]->get_scalar().c_str(), "first"));
    FT_ASSERT_EQ(2U, value.get_list().size());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_self_copy_live_preserves_children)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    const auto *child = value.get_list()[0];
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(value));
    FT_ASSERT(value._mutex == mutex && value.get_list()[0] == child);
    FT_ASSERT_EQ(2U, value.get_list().size());
    return (1);
}

FT_TEST(test_yaml_value_rvalue_from_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    yaml_value target;

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(value)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    return (1);
}

FT_TEST(test_yaml_value_rvalue_into_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    yaml_value target;
    yaml_value *original = value.get_list()[0];

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(value)));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(2U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] == original);
    FT_ASSERT_EQ(0, std::strcmp(target.get_list()[0]->get_scalar().c_str(), "first"));
    FT_ASSERT_EQ(0U, value.get_list().size());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_self_rvalue_live_preserves_children)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    const auto *child = value.get_list()[0];
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(value)));
    FT_ASSERT(value._mutex == mutex && value.get_list()[0] == child);
    FT_ASSERT_EQ(2U, value.get_list().size());
    return (1);
}

FT_TEST(test_yaml_value_move_from_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    yaml_value target;

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(0U, target.move(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(target._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    return (1);
}

FT_TEST(test_yaml_value_move_into_live)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    yaml_value target;
    yaml_value *original = value.get_list()[0];

    FT_ASSERT_EQ(1, yaml_populate_owner(target));
    FT_ASSERT_EQ(0U, target.move(value));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(2U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] == original);
    FT_ASSERT_EQ(0, std::strcmp(target.get_list()[0]->get_scalar().c_str(), "first"));
    FT_ASSERT_EQ(0U, value.get_list().size());
    FT_ASSERT_EQ(FT_TRUE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_self_copy_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(value));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(YAML_SCALAR, value._type);
    FT_ASSERT_EQ(FT_FALSE, value._scalar.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._list.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._map_keys.is_initialised());
    return (1);
}

FT_TEST(test_yaml_value_repeated_enable)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    const auto *mutex = value._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT(mutex && mutex == value._mutex);
    return (1);
}

FT_TEST(test_yaml_value_repeated_disable)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(2U, value.get_list().size());
    return (1);
}

FT_TEST(test_yaml_value_safety_query_fresh)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_safety_query_destroyed)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_populate_owner(value));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    FT_ASSERT_EQ(FT_FALSE, value.is_thread_safe());
    return (1);
}

FT_TEST(test_yaml_value_mutex_native_allocation_denial)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const int32_t status = value.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT_EQ(FT_TRUE, consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    return (1);
}

FT_TEST(test_yaml_value_mutex_outer_allocation_denial)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    cma_set_alloc_limit(1);
    const int32_t status = value.enable_thread_safety();
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(value._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.disable_thread_safety());
    return (1);
}
#endif
