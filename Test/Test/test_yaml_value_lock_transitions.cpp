#include "../test_internal.hpp"
#include "../../Modules/YAML/yaml.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Template/pair.hpp"
#include <cstring>
#include <memory>
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t yaml_live_list(yaml_value &value)
{
    std::unique_ptr<yaml_value> item(new (std::nothrow) yaml_value());

    FT_ASSERT(item.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->assign_scalar("first", 5));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.try_add_list_item(item.get()));
    (void)item.release();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    return (1);
}

FT_TEST(test_yaml_value_copy_source_lock_failure)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = source._mutex;
    const auto status = target.initialize(source);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_LIST, source.get_type());
    FT_ASSERT_EQ(1U, source.get_list().size());
    FT_ASSERT(source.get_list()[0] == child);
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_self_copy_fresh_guard)
{
    yaml_value source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_rvalue_source_lock_failure)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = source._mutex;
    const auto status = target.initialize(ft_move(source));
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_LIST, source.get_type());
    FT_ASSERT_EQ(1U, source.get_list().size());
    FT_ASSERT(source.get_list()[0] == child);
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_self_rvalue_fresh_guard)
{
    yaml_value source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_self_rvalue_destroyed)
{
    yaml_value source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    cma_set_alloc_limit(1);
    const auto status = source.initialize(ft_move(source));
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_value_rvalue_to_fresh)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(1U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] == child);
    FT_ASSERT_EQ(FT_FALSE, target.is_thread_safe());
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_SCALAR, source.get_type());
    FT_ASSERT_EQ(0U, source.get_list().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_scalar("reused", 6));
    FT_ASSERT_EQ(0, std::strcmp("reused", source.get_scalar().c_str()));
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_move_source_lock_failure)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = source._mutex;
    const auto status = target.move(source);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_SYS_MUTEX_LOCK_FAILED), status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_LIST, source.get_type());
    FT_ASSERT_EQ(1U, source.get_list().size());
    FT_ASSERT(source.get_list()[0] == child);
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_self_move_fresh_guard)
{
    yaml_value source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_self_move_destroyed)
{
    yaml_value source;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    cma_set_alloc_limit(1);
    const auto status = source.move(source);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._mutex == ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_value_move_to_fresh)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;

    FT_ASSERT_EQ(0U, target.move(source));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(1U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] == child);
    FT_ASSERT_EQ(FT_FALSE, target.is_thread_safe());
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_SCALAR, source.get_type());
    FT_ASSERT_EQ(0U, source.get_list().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_scalar("reused", 6));
    FT_ASSERT_EQ(0, std::strcmp("reused", source.get_scalar().c_str()));
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_move_to_destroyed)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    yaml_value target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());

    FT_ASSERT_EQ(0U, target.move(source));
    FT_ASSERT_EQ(YAML_LIST, target.get_type());
    FT_ASSERT_EQ(1U, target.get_list().size());
    FT_ASSERT(target.get_list()[0] == child);
    FT_ASSERT_EQ(FT_FALSE, target.is_thread_safe());
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_SCALAR, source.get_type());
    FT_ASSERT_EQ(0U, source.get_list().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_scalar("reused", 6));
    FT_ASSERT_EQ(0, std::strcmp("reused", source.get_scalar().c_str()));
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_named_move_fresh_guard)
{
    yaml_value source;
    yaml_value target;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)target.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_yaml_value_self_named_move_live)
{
    yaml_value source;

    FT_ASSERT_EQ(1, yaml_live_list(source));
    yaml_value *child = source.get_list()[0];
    const pt_recursive_mutex *mutex = source._mutex;
    FT_ASSERT_EQ(0U, source.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(mutex && source._mutex == mutex);
    FT_ASSERT_EQ(YAML_LIST, source.get_type());
    FT_ASSERT_EQ(1U, source.get_list().size());
    FT_ASSERT(source.get_list()[0] == child);
    FT_ASSERT_EQ(0, std::strcmp("first", child->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_lock_set_type)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("before", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    value.set_type(YAML_MAP);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "before"));
    return (1);
}

FT_TEST(test_yaml_value_lock_get_type)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("before", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const yaml_type type = value.get_type();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(YAML_SCALAR, type);
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "before"));
    return (1);
}

FT_TEST(test_yaml_value_lock_set_scalar)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("before", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    ft_string other;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, other.initialize("after"));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    value.set_scalar(other);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "before"));
    return (1);
}

FT_TEST(test_yaml_value_lock_assign_scalar)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("before", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const int32_t status = value.assign_scalar("after", 5);
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "before"));
    return (1);
}

FT_TEST(test_yaml_value_lock_get_scalar)
{
    yaml_value value;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign_scalar("before", 6));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const ft_string *borrowed = &value.get_scalar();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT(borrowed == &value._scalar);
    FT_ASSERT_EQ(YAML_SCALAR, value.get_type());
    FT_ASSERT_EQ(0, std::strcmp(value.get_scalar().c_str(), "before"));
    return (1);
}

FT_TEST(test_yaml_value_lock_add_list_item)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_live_list(value));
    std::unique_ptr<yaml_value> detached(new (std::nothrow) yaml_value());
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->initialize());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    value.add_list_item(detached.get());
    pt_recursive_mutex_fail_lock_for_test = previous;
    if (value.get_list().size() != 1)
        (void)detached.release();
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->assign_scalar("mine", 4));
    FT_ASSERT_EQ(1U, value.get_list().size());
    FT_ASSERT_EQ(0, std::strcmp("first", value.get_list()[0]->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_lock_try_add_list_item)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_live_list(value));
    std::unique_ptr<yaml_value> detached(new (std::nothrow) yaml_value());
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->initialize());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const int32_t status = value.try_add_list_item(detached.get());
    pt_recursive_mutex_fail_lock_for_test = previous;
    if (value.get_list().size() != 1)
        (void)detached.release();
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->assign_scalar("mine", 4));
    FT_ASSERT_EQ(1U, value.get_list().size());
    FT_ASSERT_EQ(0, std::strcmp("first", value.get_list()[0]->get_scalar().c_str()));
    return (1);
}

FT_TEST(test_yaml_value_lock_get_list)
{
    yaml_value value;

    FT_ASSERT_EQ(1, yaml_live_list(value));
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const auto *member = &value.get_list();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT(member == &value._list);
    FT_ASSERT_EQ(1U, member->size());
    return (1);
}

FT_TEST(test_yaml_value_lock_add_map_item)
{
    yaml_value value;
    ft_string input;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("name: old\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("other"));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(input));
    FT_ASSERT(parsed.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(*parsed)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    std::unique_ptr<yaml_value> detached(new (std::nothrow) yaml_value());
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->initialize());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    value.add_map_item(key, detached.get());
    pt_recursive_mutex_fail_lock_for_test = previous;
    if (value.get_map_keys().size() != 1)
        (void)detached.release();
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->assign_scalar("mine", 4));
    FT_ASSERT_EQ(1U, value.get_map().size());
    FT_ASSERT_EQ(0, std::strcmp("name", value.get_map_keys()[0].c_str()));
    return (1);
}

FT_TEST(test_yaml_value_lock_try_add_map_item)
{
    yaml_value value;
    ft_string input;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("name: old\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("other"));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(input));
    FT_ASSERT(parsed.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(*parsed)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    std::unique_ptr<yaml_value> detached(new (std::nothrow) yaml_value());
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->initialize());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const int32_t status = value.try_add_map_item(key, detached.get());
    pt_recursive_mutex_fail_lock_for_test = previous;
    if (value.get_map_keys().size() != 1)
        (void)detached.release();
    FT_ASSERT(detached.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, detached->assign_scalar("mine", 4));
    FT_ASSERT_EQ(1U, value.get_map().size());
    FT_ASSERT_EQ(0, std::strcmp("name", value.get_map_keys()[0].c_str()));
    return (1);
}

FT_TEST(test_yaml_value_lock_get_map)
{
    yaml_value value;
    ft_string input;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("name: old\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("other"));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(input));
    FT_ASSERT(parsed.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(*parsed)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const auto *member = &value.get_map();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT(member == &value._map);
    FT_ASSERT_EQ(1U, member->size());
    return (1);
}

FT_TEST(test_yaml_value_lock_get_map_keys)
{
    yaml_value value;
    ft_string input;
    ft_string key;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("name: old\n"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("other"));
    const std::unique_ptr<yaml_value> parsed(yaml_read_from_string(input));
    FT_ASSERT(parsed.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize(ft_move(*parsed)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = value._mutex;
    const auto *member = &value.get_map_keys();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT(member == &value._map_keys);
    FT_ASSERT_EQ(1U, member->size());
    return (1);
}
#endif
