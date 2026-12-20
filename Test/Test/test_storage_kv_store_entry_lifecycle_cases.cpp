#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Basic/basic.hpp"

FT_TEST(test_storage_kv_store_entry_sto_g_u01_enable_thread_safety)
{
    kv_store_entry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d01_enable_thread_safety)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u02_set_value)
{
    kv_store_entry owner;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d02_set_value)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u03_set_value)
{
    kv_store_entry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value("value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d03_set_value)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_value("value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u04_copy_value)
{
    kv_store_entry owner;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.copy_value(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d04_copy_value)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.copy_value(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u05_get_value_pointer)
{
    kv_store_entry owner;
    const char *value = ft_nullptr;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value_pointer(&value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d05_get_value_pointer)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const char *value = ft_nullptr;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_value_pointer(&value);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u06_configure_expiration)
{
    kv_store_entry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configure_expiration(FT_TRUE, 42);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d06_configure_expiration)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configure_expiration(FT_TRUE, 42);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u07_has_expiration)
{
    kv_store_entry owner;
    ft_bool flag = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_expiration(flag);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d07_has_expiration)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool flag = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.has_expiration(flag);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u08_get_expiration)
{
    kv_store_entry owner;
    int64_t timestamp = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_expiration(timestamp);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d08_get_expiration)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    int64_t timestamp = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_expiration(timestamp);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_u09_is_expired)
{
    kv_store_entry owner;
    ft_bool flag = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_expired(17, flag);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_d09_is_expired)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_bool flag = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.is_expired(17, flag);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_q01_disable_thread_safety)
{
    kv_store_entry owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_q03_query)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_q02_disable_thread_safety)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_q04_query)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_c01_transfer)
{
    kv_store_entry owner;
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", source._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, source._has_expiration);
    FT_ASSERT_EQ(123, source._expiration_timestamp);
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_c02_transfer)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", source._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, source._has_expiration);
    FT_ASSERT_EQ(123, source._expiration_timestamp);
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_m01_transfer)
{
    kv_store_entry owner;
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_m02_transfer)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_x01_transfer)
{
    kv_store_entry owner;
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_x02_transfer)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    kv_store_entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.configure_expiration(FT_TRUE, 123));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner._value.c_str()));
    FT_ASSERT_EQ(FT_TRUE, owner._has_expiration);
    FT_ASSERT_EQ(123, owner._expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

FT_TEST(test_storage_kv_store_entry_sto_g_s04_copy_into_destroyed)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_destroy(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_value("value"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_value(output));
    FT_ASSERT_EQ(0, ft_strcmp("value", output.c_str()));
    return (1);
}
