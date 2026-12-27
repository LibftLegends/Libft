#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "test_storage_worker_probe.hpp"

// STO-W08
FT_TEST(test_storage_worker_interval_zero)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.start_background_compaction(0));
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(0, probe.creates);
    return (1);
}

// STO-W09
FT_TEST(test_storage_worker_interval_negative)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.start_background_compaction(-1));
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(0, probe.creates);
    return (1);
}

// STO-W10
FT_TEST(test_storage_worker_clamp)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(UINT32_MAX / 1000U + 1U));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(UINT32_MAX, thread_probe::last_timeout.load());
    const auto then = time_monotonic();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    FT_ASSERT(time_monotonic() - then < 1500);
    return (1);
}

// STO-W11
FT_TEST(test_storage_worker_interval_update)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(1));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(1000U, thread_probe::last_timeout.load());
    const auto *wake = owner._background_wake;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(2));
    FT_ASSERT_EQ(60000U, thread_probe::last_timeout.load());
    FT_ASSERT(wake == owner._background_wake);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    return (1);
}

// STO-W12
FT_TEST(test_storage_worker_start_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.start_background_compaction(60));
    }
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(0, probe.creates);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    return (1);
}

// STO-W13
FT_TEST(test_storage_worker_wake_failure)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    probe.fail_wake = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.start_background_compaction(60));
    probe.fail_wake = FT_FALSE;
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(0, probe.creates);
    FT_ASSERT_EQ(0, probe.wakes_freed);
    FT_ASSERT_EQ(0, probe.payloads_freed);
    FT_ASSERT_EQ(0, probe.capsules_freed);
    FT_ASSERT_EQ(0, probe.controls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    return (1);
}

// STO-W14
FT_TEST(test_storage_worker_create_failure)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    probe.fail_create = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.start_background_compaction(60));
    probe.fail_create = FT_FALSE;
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(1, probe.wakes_freed);
    FT_ASSERT_EQ(1, probe.payloads_freed);
    FT_ASSERT_EQ(1, probe.capsules_freed);
    FT_ASSERT_EQ(0, probe.controls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    return (1);
}

// STO-W15
FT_TEST(test_storage_worker_control_failure)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    probe.fail_control = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.start_background_compaction(60));
    probe.fail_control = FT_FALSE;
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(0, probe.creates);
    FT_ASSERT_EQ(1, probe.wakes_freed);
    FT_ASSERT_EQ(1, probe.payloads_freed);
    FT_ASSERT_EQ(0, probe.capsules_freed);
    FT_ASSERT_EQ(1, probe.controls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    return (1);
}

// STO-W16
FT_TEST(test_storage_worker_stop_retry)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    const auto *wake = owner._background_wake;
    probe.fail_join = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.stop_background_compaction());
    FT_ASSERT(owner._background_wake == wake);
    FT_ASSERT(owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joins);
    FT_ASSERT_EQ(0, probe.joined);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.stop_background_compaction());
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(2, probe.joins);
    return (1);
}

// STO-W17
FT_TEST(test_storage_worker_disable_join)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    probe.fail_join = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.disable_thread_safety());
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT(!owner._mutex && !owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-W18
FT_TEST(test_storage_worker_destroy_join_failure)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    probe.fail_join = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.destroy());
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT(!owner._mutex && !owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-W19
FT_TEST(test_storage_worker_destroy_waiting)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT(!owner._mutex && !owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._file_path.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-W20
FT_TEST(test_storage_worker_move_waiting)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    kv_store target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    return (1);
}

// STO-W21
FT_TEST(test_storage_worker_move_retry)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_worker_probe probe(owner);
    kv_store target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    const auto *wake = owner._background_wake;
    probe.fail_join = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, target.move(owner));
    FT_ASSERT(owner._background_wake == wake);
    FT_ASSERT(owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joins);
    FT_ASSERT_EQ(0, probe.joined);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(owner));
    FT_ASSERT(!owner._background_wake);
    FT_ASSERT(!owner._background_thread.joinable());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(0, ft_strcmp("value", target.kv_get("sample")));
    return (1);
}
