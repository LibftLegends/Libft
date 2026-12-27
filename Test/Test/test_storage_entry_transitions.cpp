#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"

namespace
{
int32_t check_entry(kv_store_entry &item, const char *expected, ft_bool active, int64_t deadline)
{
    const char *value = ft_nullptr;
    ft_bool flag = !active;
    int64_t timestamp = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.get_value_pointer(&value));
    FT_ASSERT(value && std::strcmp(value, expected) == 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.has_expiration(flag));
    FT_ASSERT_EQ(active, flag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.get_expiration(timestamp));
    FT_ASSERT_EQ(deadline, timestamp);
    return (1);
}
}

// STO-L7a
FT_TEST(test_storage_entry_reuse)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(1, check_entry(item, "", FT_FALSE, 0));
    return (1);
}

// STO-L7b
FT_TEST(test_storage_entry_destroy_fresh)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, item._initialised_state);
    return (1);
}

// STO-L7c
FT_TEST(test_storage_entry_repeat_destroy)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, item._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, item._initialised_state);
    return (1);
}

// STO-L8a
FT_TEST(test_storage_entry_copy_replace)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(source));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT_EQ(1, check_entry(source, "live", FT_TRUE, 371));
    return (1);
}

// STO-L8c
FT_TEST(test_storage_entry_copy_fresh)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    kv_store_entry source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)item.initialize(source);
        return ;
    }));
    return (1);
}

// STO-L8e
FT_TEST(test_storage_entry_copy_destroyed)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, item._initialised_state);
    return (1);
}

// STO-L8g
FT_TEST(test_storage_entry_self_copy)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    const auto *mutex = item._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(item));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT(mutex && mutex == item._mutex);
    return (1);
}

// STO-L8b
FT_TEST(test_storage_entry_rvalue_replace)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(ft_move(source)));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, check_entry(source, "", FT_FALSE, 0));
    return (1);
}

// STO-L8d
FT_TEST(test_storage_entry_rvalue_fresh)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    kv_store_entry source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)item.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

// STO-L8f
FT_TEST(test_storage_entry_rvalue_destroyed)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, item._initialised_state);
    return (1);
}

// STO-EF14
FT_TEST(test_storage_entry_self_rvalue)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    const auto *mutex = item._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(ft_move(item)));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT(mutex && mutex == item._mutex);
    return (1);
}

// STO-EF06
FT_TEST(test_storage_entry_move_replace)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.move(source));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(1, check_entry(source, "", FT_FALSE, 0));
    return (1);
}

// STO-EF09
FT_TEST(test_storage_entry_move_fresh)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    kv_store_entry source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)item.move(source);
        return ;
    }));
    return (1);
}

// STO-EF12
FT_TEST(test_storage_entry_move_destroyed)
{
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 52));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, item._initialised_state);
    return (1);
}

// STO-L8h
FT_TEST(test_storage_entry_self_move)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    const auto *mutex = item._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.move(item));
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    FT_ASSERT(mutex && mutex == item._mutex);
    return (1);
}

// STO-L8i
FT_TEST(test_storage_entry_double_init)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)item.initialize();
        return ;
    }));
    return (1);
}

// STO-L8j
FT_TEST(test_storage_entry_enable)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, item.is_thread_safe());
    return (1);
}

// STO-L8k
FT_TEST(test_storage_entry_disable)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, item.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, item.is_thread_safe());
    return (1);
}

// STO-EF19
FT_TEST(test_storage_entry_repeat_enable)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, item.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, item.is_thread_safe());
    return (1);
}

// STO-EF20
FT_TEST(test_storage_entry_disable_without_enable)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, item.is_thread_safe());
    return (1);
}

// STO-EF28
FT_TEST(test_storage_entry_repeat_disable)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, item.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, item.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, item.is_thread_safe());
    return (1);
}

// STO-EF23
FT_TEST(test_storage_entry_null_output)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, item.get_value_pointer(ft_nullptr));
    return (1);
}

// STO-EF24
FT_TEST(test_storage_entry_empty_value)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value(""));
    ft_string copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.copy_value(copy));
    FT_ASSERT(copy == "");
    FT_ASSERT_EQ(1, check_entry(item, "", FT_TRUE, 371));
    return (1);
}

// STO-EF25
FT_TEST(test_storage_entry_copy_value_replace)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    ft_string copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.copy_value(copy));
    FT_ASSERT(copy == "live");
    FT_ASSERT_EQ(1, check_entry(item, "live", FT_TRUE, 371));
    return (1);
}

// STO-EF26
FT_TEST(test_storage_entry_c_string_expiration)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("next"));
    FT_ASSERT_EQ(1, check_entry(item, "next", FT_TRUE, 371));
    return (1);
}

// STO-EF29
FT_TEST(test_storage_entry_string_expiration)
{
    kv_store_entry item;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value("live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.configure_expiration(FT_TRUE, 371));
    ft_string next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.initialize("next"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.set_value(next));
    FT_ASSERT_EQ(1, check_entry(item, "next", FT_TRUE, 371));
    return (1);
}
