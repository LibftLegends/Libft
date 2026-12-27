#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"

// STO-L5a
FT_TEST(test_storage_store_fresh_destroy)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// STO-L5b
FT_TEST(test_storage_store_repeat_destroy)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// STO-L9
FT_TEST(test_storage_store_double_init)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED, "kv_store::initialize", [&]()
    {
        (void)owner.initialize("Fixtures/lifecycle_store.json");
        return ;
    }, "initialize called on initialised instance"));
    return (1);
}

// STO-L10
FT_TEST(test_storage_store_copy_fresh)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "kv_store::initialize(const kv_store &)", [&]()
    {
        (void)owner.initialize(source);
        return ;
    }, "source is uninitialised"));
    return (1);
}

// STO-L12
FT_TEST(test_storage_store_self_copy)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    const auto backend = owner.get_backend();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(backend, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("current", owner.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("old"));
    return (1);
}

// STO-L14
FT_TEST(test_storage_store_copy_destroyed)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("unsaved"));
    return (1);
}

// STO-L11
FT_TEST(test_storage_store_rvalue_fresh)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "kv_store::move", [&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }, "source is uninitialised"));
    return (1);
}

// STO-C03
FT_TEST(test_storage_store_self_rvalue)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    const auto backend = owner.get_backend();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(backend, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("current", owner.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("old"));
    return (1);
}

// STO-L15
FT_TEST(test_storage_store_rvalue_destroyed)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("unsaved"));
    return (1);
}

// STO-C01
FT_TEST(test_storage_store_move_fresh)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_UNINITIALISED, "kv_store::move", [&]()
    {
        (void)owner.move(source);
        return ;
    }, "source is uninitialised"));
    return (1);
}

// STO-L13
FT_TEST(test_storage_store_self_move)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    const auto backend = owner.get_backend();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(backend, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("current", owner.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("old"));
    return (1);
}

// STO-C02
FT_TEST(test_storage_store_move_destroyed)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    kv_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("unsaved"));
    return (1);
}

// STO-L16
FT_TEST(test_storage_store_copy_replaces_live)
{
    kv_store source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.kv_set("unsaved", "current"));
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("old", "obsolete"));
    const auto backend = source.get_backend();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._file_path.assign("old-location", 12));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(backend, owner.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("current", owner.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("old"));
    FT_ASSERT(source._file_path == "Fixtures/lifecycle_store.json");
    FT_ASSERT_EQ(backend, source.get_backend());
    FT_ASSERT_EQ(0, ft_strcmp("current", source.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_FALSE, source.kv_contains("old"));
    return (1);
}

// STO-C04
FT_TEST(test_storage_store_fresh_safety)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// STO-C05
FT_TEST(test_storage_store_destroyed_safety)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("unsaved", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}
