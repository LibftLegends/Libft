#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"

// STO-G-S01
FT_TEST(test_storage_entry_set_uninitialised)
{
    kv_store_entry entry;
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.set_value("original"));
    const auto result = argument_guard(FT_CLASS_STATE_UNINITIALISED, "kv_store_entry::", "ft_string", [&]()
    {
        (void)entry.set_value(input);
        return ;
    }, [&]()
    {
        const char *stored = ft_nullptr;
        return (entry.get_value_pointer(&stored) == FT_ERR_SUCCESS
            && stored && std::strcmp(stored, "original") == 0);
    });
    FT_ASSERT_EQ(1, result);
    return (1);
}

// STO-G-S02
FT_TEST(test_storage_entry_set_destroyed)
{
    kv_store_entry entry;
    ft_string input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.set_value("original"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    const auto result = argument_guard(FT_CLASS_STATE_DESTROYED, "kv_store_entry::", "ft_string", [&]()
    {
        (void)entry.set_value(input);
        return ;
    }, [&]()
    {
        const char *stored = ft_nullptr;
        return (entry.get_value_pointer(&stored) == FT_ERR_SUCCESS
            && stored && std::strcmp(stored, "original") == 0);
    });
    FT_ASSERT_EQ(1, result);
    return (1);
}

// STO-VR01
FT_TEST(test_storage_operation_copy)
{
    kv_store_operation source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(source, "item", "payload", 37));
    kv_store_operation target{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._key.get_lifecycle_state());
    FT_ASSERT(target._key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._value.get_lifecycle_state());
    FT_ASSERT(target._value == "payload");
    FT_ASSERT_EQ(KV_STORE_OPERATION_TYPE_SET, target._type);
    FT_ASSERT_EQ(FT_TRUE, target._has_value);
    FT_ASSERT_EQ(FT_TRUE, target._has_ttl);
    FT_ASSERT_EQ(37, target._ttl_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._key.get_lifecycle_state());
    FT_ASSERT(source._key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._value.get_lifecycle_state());
    FT_ASSERT(source._value == "payload");
    FT_ASSERT_EQ(KV_STORE_OPERATION_TYPE_SET, source._type);
    FT_ASSERT_EQ(FT_TRUE, source._has_value);
    FT_ASSERT_EQ(FT_TRUE, source._has_ttl);
    FT_ASSERT_EQ(37, source._ttl_seconds);
    return (1);
}

// STO-VR02
FT_TEST(test_storage_operation_move)
{
    kv_store_operation source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(source, "item", "payload", 37));
    kv_store_operation target{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._key.get_lifecycle_state());
    FT_ASSERT(target._key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._value.get_lifecycle_state());
    FT_ASSERT(target._value == "payload");
    FT_ASSERT_EQ(KV_STORE_OPERATION_TYPE_SET, target._type);
    FT_ASSERT_EQ(FT_TRUE, target._has_value);
    FT_ASSERT_EQ(FT_TRUE, target._has_ttl);
    FT_ASSERT_EQ(37, target._ttl_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._value.get_lifecycle_state());
    FT_ASSERT_EQ(KV_STORE_OPERATION_TYPE_SET, source._type);
    FT_ASSERT_EQ(FT_FALSE, source._has_value);
    FT_ASSERT_EQ(FT_FALSE, source._has_ttl);
    FT_ASSERT_EQ(-1, source._ttl_seconds);
    return (1);
}

// STO-VR03
FT_TEST(test_storage_operation_destroy)
{
    kv_store_operation source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(source, "item", "payload", 37));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._value.get_lifecycle_state());
    FT_ASSERT_EQ(KV_STORE_OPERATION_TYPE_SET, source._type);
    FT_ASSERT_EQ(FT_FALSE, source._has_value);
    FT_ASSERT_EQ(FT_FALSE, source._has_ttl);
    FT_ASSERT_EQ(-1, source._ttl_seconds);
    return (1);
}

// STO-VR04
FT_TEST(test_storage_snapshot_entry_copy)
{
    kv_store_snapshot_entry source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.initialize("item"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.value.initialize("payload"));
    source.has_expiration = FT_TRUE;
    source.expiration_timestamp = 924;
    kv_store_snapshot_entry target{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.key.get_lifecycle_state());
    FT_ASSERT(target.key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.value.get_lifecycle_state());
    FT_ASSERT(target.value == "payload");
    FT_ASSERT_EQ(FT_TRUE, target.has_expiration);
    FT_ASSERT_EQ(924, target.expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.key.get_lifecycle_state());
    FT_ASSERT(source.key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source.value.get_lifecycle_state());
    FT_ASSERT(source.value == "payload");
    FT_ASSERT_EQ(FT_TRUE, source.has_expiration);
    FT_ASSERT_EQ(924, source.expiration_timestamp);
    return (1);
}

// STO-VR05
FT_TEST(test_storage_snapshot_entry_move)
{
    kv_store_snapshot_entry source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.initialize("item"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.value.initialize("payload"));
    source.has_expiration = FT_TRUE;
    source.expiration_timestamp = 924;
    kv_store_snapshot_entry target{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.key.get_lifecycle_state());
    FT_ASSERT(target.key == "item");
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target.value.get_lifecycle_state());
    FT_ASSERT(target.value == "payload");
    FT_ASSERT_EQ(FT_TRUE, target.has_expiration);
    FT_ASSERT_EQ(924, target.expiration_timestamp);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.value.get_lifecycle_state());
    FT_ASSERT_EQ(FT_FALSE, source.has_expiration);
    FT_ASSERT_EQ(0, source.expiration_timestamp);
    return (1);
}

// STO-VR06
FT_TEST(test_storage_snapshot_entry_destroy)
{
    kv_store_snapshot_entry source{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.key.initialize("item"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.value.initialize("payload"));
    source.has_expiration = FT_TRUE;
    source.expiration_timestamp = 924;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.key.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.value.get_lifecycle_state());
    FT_ASSERT_EQ(FT_FALSE, source.has_expiration);
    FT_ASSERT_EQ(0, source.expiration_timestamp);
    return (1);
}
