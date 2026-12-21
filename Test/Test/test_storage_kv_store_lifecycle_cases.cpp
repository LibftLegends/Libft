#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Parser/document_backend.hpp"

FT_TEST(test_storage_kv_store_ksr_01_enable_thread_safety)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_02_enable_thread_safety)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_03_disable_thread_safety)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_04_disable_thread_safety)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_05_configure_encryption)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configure_encryption(ft_nullptr, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_06_configure_encryption)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.configure_encryption(ft_nullptr, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_07_register_replication_sink)
{
    kv_store owner;
    kv_store_replication_operations_callback operations = [](const ft_vector<kv_store_operation> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_replication_sink(operations, snapshot, ft_nullptr, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_08_register_replication_sink)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    kv_store_replication_operations_callback operations = [](const ft_vector<kv_store_operation> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.register_replication_sink(operations, snapshot, ft_nullptr, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_09_unregister_replication_sink)
{
    kv_store owner;
    kv_store_replication_operations_callback operations = [](const ft_vector<kv_store_operation> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unregister_replication_sink(operations, snapshot, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_10_unregister_replication_sink)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    kv_store_replication_operations_callback operations = [](const ft_vector<kv_store_operation> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.unregister_replication_sink(operations, snapshot, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_11_ship_replication_snapshot)
{
    kv_store owner;
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.ship_replication_snapshot(snapshot, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_12_ship_replication_snapshot)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    kv_store_replication_snapshot_callback snapshot = [](const ft_vector<kv_store_snapshot_entry> &, void *) -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.ship_replication_snapshot(snapshot, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_13_set_backend)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_backend(KV_STORE_BACKEND_JSON, "build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_14_set_backend)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_backend(KV_STORE_BACKEND_JSON, "build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_15_get_backend)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_backend();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_16_get_backend)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_backend();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_17_write_snapshot)
{
    kv_store owner;
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_snapshot(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_18_write_snapshot)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_memory_document_sink sink;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.write_snapshot(sink);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_19_read_snapshot)
{
    kv_store owner;
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("{}", 2);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_snapshot(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_20_read_snapshot)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_memory_document_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source.set_data("{}", 2);

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.read_snapshot(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_21_prune_expired)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.prune_expired();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_22_prune_expired)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.prune_expired();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_23_kv_set)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_set("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_24_kv_set)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_set("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_25_kv_insert_if_absent)
{
    kv_store owner;
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_insert_if_absent(ft_move(key), ft_move(value));
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_26_kv_insert_if_absent)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("key"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("value"));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_insert_if_absent(ft_move(key), ft_move(value));
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_27_kv_contains)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_contains("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_28_kv_contains)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_contains("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_29_kv_get)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_get("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_30_kv_get)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_get("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_31_kv_delete)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_32_kv_delete)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete("key");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_33_kv_delete_if_value_matches)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete_if_value_matches("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_34_kv_delete_if_value_matches)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete_if_value_matches("key", "value");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_35_kv_delete_unreplicated_keys_by_suffix)
{
    kv_store owner;
    const std::string_view prefix("key");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete_unreplicated_keys_by_suffix(&prefix, 1, "suffix");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_36_kv_delete_unreplicated_keys_by_suffix)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const std::string_view prefix("key");

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_delete_unreplicated_keys_by_suffix(&prefix, 1, "suffix");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_37_kv_flush)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_flush();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_38_kv_flush)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_flush();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_39_get_metrics)
{
    kv_store owner;
    kv_store_metrics metrics = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_metrics(metrics);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_40_get_metrics)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    kv_store_metrics metrics = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_metrics(metrics);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_41_export_snapshot)
{
    kv_store owner;
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_snapshot(entries);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_42_export_snapshot)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_snapshot(entries);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_43_export_key_suffixes)
{
    kv_store owner;
    ft_vector<ft_string> suffixes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, suffixes.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_key_suffixes("key", suffixes);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_44_export_key_suffixes)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<ft_string> suffixes;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, suffixes.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_key_suffixes("key", suffixes);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_45_export_snapshot_to_file)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_snapshot_to_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_46_export_snapshot_to_file)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.export_snapshot_to_file("build_logs/guard.json");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_47_kv_apply)
{
    kv_store owner;
    ft_vector<kv_store_operation> operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operations.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_apply(operations);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_48_kv_apply)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<kv_store_operation> operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operations.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_apply(operations);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_49_kv_apply_incrementing)
{
    kv_store owner;
    ft_vector<kv_store_operation> operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operations.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_apply_incrementing(operations, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_50_kv_apply_incrementing)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<kv_store_operation> operations;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, operations.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_apply_incrementing(operations, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_51_kv_compare_and_swap)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_compare_and_swap("key", "old", "new");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_52_kv_compare_and_swap)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.kv_compare_and_swap("key", "old", "new");
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_53_import_snapshot)
{
    kv_store owner;
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.import_snapshot(entries);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_54_import_snapshot)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.import_snapshot(entries);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_55_start_background_compaction)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.start_background_compaction(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_56_start_background_compaction)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.start_background_compaction(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_57_stop_background_compaction)
{
    kv_store owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.stop_background_compaction();
        return ;
    }));
    return (1);
}

FT_TEST(test_storage_kv_store_ksr_58_stop_background_compaction)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.stop_background_compaction();
        return ;
    }));
    return (1);
}
