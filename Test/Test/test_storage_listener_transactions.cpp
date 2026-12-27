#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Time/time.hpp"
#include <chrono>

namespace
{
struct delivery_log
{
    int32_t calls{};
    int32_t order[12]{};
    ft_bool committed{};
    ft_bool ordinary{};
    ft_bool accept{};
    int32_t snapshots{};
};

struct subscriber
{
    delivery_log *log;
    kv_store *owner;
    int32_t id;
    ft_bool fail;
};

int32_t deliver(const ft_vector<kv_store_operation> &batch, void *context)
{
    auto &sub = *static_cast<subscriber *>(context);
    auto &log = *sub.log;
    if (log.calls >= 12)
        return (FT_ERR_INVALID_OPERATION);
    log.order[log.calls++] = sub.id;
    if (batch.size() == 2 && batch[0]._key == "left" && batch[0]._value == "text"
        && batch[1]._type == KV_STORE_OPERATION_TYPE_DELETE && batch[1]._key == "sample")
        log.ordinary = FT_TRUE;
    if (sub.fail)
    {
        const auto *left = sub.owner->kv_get("left");
        const auto *right = sub.owner->kv_get("right");
        log.committed = left && right && ft_strcmp(left, "text") == 0
            && ft_strcmp(right, "two") == 0;
        return (FT_ERR_IO);
    }
    return (FT_ERR_SUCCESS);
}

int32_t snapshot_delivery(const ft_vector<kv_store_snapshot_entry> &, void *context)
{
    auto &log = *static_cast<subscriber *>(context)->log;
    ++log.snapshots;
    if (!log.accept)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}
}

// STO-X15
FT_TEST(test_storage_register_null)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_replication_sink(ft_nullptr, ft_nullptr, ft_nullptr, FT_FALSE));
    FT_ASSERT_EQ(0U, owner._replication_sinks.size());
    FT_ASSERT_EQ(0U, owner._replication_operation_count.load());
    return (1);
}

// STO-X16
FT_TEST(test_storage_register_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    }
    FT_ASSERT_EQ(0U, owner._replication_sinks.size());
    FT_ASSERT_EQ(0U, owner._replication_operation_count.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "sent"));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    return (1);
}

// STO-X17
FT_TEST(test_storage_register_growth)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    delivery_log log{};
    subscriber subs[9]{};
    int32_t index = 0;
    while (index < 9)
    {
        subs[index] = {&log, &owner, index, FT_FALSE};
        if (index < 8)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver,
                ft_nullptr, &subs[index], FT_FALSE));
        }
        ++index;
    }
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.register_replication_sink(deliver,
            ft_nullptr, &subs[8], FT_FALSE));
        FT_ASSERT(heap.control.denied_size > 0);
    }
    FT_ASSERT_EQ(8U, owner._replication_sinks.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("one", "first"));
    FT_ASSERT_EQ(8, log.calls);
    index = 0;
    while (index < 8)
    {
        FT_ASSERT_EQ(index, log.order[index]);
        ++index;
    }
    log.calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver,
        ft_nullptr, &subs[8], FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("two", "second"));
    FT_ASSERT_EQ(9, log.calls);
    FT_ASSERT_EQ(8, log.order[8]);
    return (1);
}

// STO-X18
FT_TEST(test_storage_unregister_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.unregister_replication_sink(deliver, ft_nullptr, &first));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "sent"));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.unregister_replication_sink(deliver, ft_nullptr, &first));
    FT_ASSERT_EQ(0U, owner._replication_sinks.size());
    FT_ASSERT_EQ(0U, owner._replication_operation_count.load());
    return (1);
}

// STO-X19
FT_TEST(test_storage_unregister_unknown)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    subscriber other{&log, &owner, 2, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.unregister_replication_sink(deliver, ft_nullptr, &other));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "sent"));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    return (1);
}

// STO-X20
FT_TEST(test_storage_initial_snapshot_rollback)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.register_replication_sink(deliver, snapshot_delivery, &first, FT_TRUE));
    FT_ASSERT_EQ(1, log.snapshots);
    FT_ASSERT_EQ(0U, owner._replication_sinks.size());
    FT_ASSERT_EQ(0U, owner._replication_operation_count.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "sent"));
    FT_ASSERT_EQ(0, log.calls);
    log.accept = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, snapshot_delivery, &first, FT_TRUE));
    FT_ASSERT_EQ(2, log.snapshots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("later", "sent"));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    return (1);
}

// STO-X12
FT_TEST(test_storage_middle_listener_fails)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    subscriber second{&log, &owner, 2, FT_TRUE};
    subscriber third{&log, &owner, 3, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &second, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &third, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation a{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(a, "left", "text"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(a)));
    kv_store_operation b{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(b, "right", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(b)));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
    FT_ASSERT_EQ(2, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    FT_ASSERT_EQ(2, log.order[1]);
    FT_ASSERT(log.committed);
    FT_ASSERT_EQ(0, ft_strcmp("text", owner.kv_get("left")));
    FT_ASSERT_EQ(0, ft_strcmp("two", owner.kv_get("right")));
    return (1);
}

// STO-X09
FT_TEST(test_storage_zero_counters)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation a{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(a, "left", "text"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(a)));
    kv_store_operation b{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_delete_operation(b, "sample"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(b)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply_incrementing(ops, 0));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    FT_ASSERT(log.ordinary);
    FT_ASSERT(ops[0]._value == "text");
    FT_ASSERT(!owner.kv_contains("sample"));
    FT_ASSERT_EQ(0, ft_strcmp("text", owner.kv_get("left")));
    return (1);
}

// STO-X10
FT_TEST(test_storage_increment_invalid_10)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("seq", ""));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation counter{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(counter, "seq", "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(counter)));
    kv_store_operation b{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(b, "right", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(b)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 1));
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT(!owner.kv_contains("right"));
    FT_ASSERT_EQ(0, ft_strcmp("", owner.kv_get("seq")));
    return (1);
}

// STO-X11
FT_TEST(test_storage_increment_invalid_11)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("seq", "-9223372036854775809"));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation counter{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(counter, "seq", "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(counter)));
    kv_store_operation b{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(b, "right", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(b)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 1));
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT(!owner.kv_contains("right"));
    FT_ASSERT_EQ(0, ft_strcmp("-9223372036854775809", owner.kv_get("seq")));
    return (1);
}

// STO-T4
FT_TEST(test_storage_counter_format_rollback)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("seq", "9999999999999999"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation counter{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(counter, "seq", "x"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(counter)));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    cma_set_alloc_limit(16U);
    const auto result = owner.kv_apply_incrementing(ops, 1);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(0, ft_strcmp("9999999999999999", owner.kv_get("seq")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply_incrementing(ops, 1));
    FT_ASSERT_EQ(0, ft_strcmp("10000000000000000", owner.kv_get("seq")));
    return (1);
}

// STO-X01
FT_TEST(test_storage_apply_vector_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation a{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(a, "left", "text"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(a)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, ops.get_error());
    }
    FT_ASSERT(!owner.kv_contains("left"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-X02
FT_TEST(test_storage_apply_store_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation a{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(a, "left", "text"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(a)));
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
    }
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT(!owner.kv_contains("left"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(ops));
    FT_ASSERT_EQ(1, log.calls);
    FT_ASSERT_EQ(1, log.order[0]);
    FT_ASSERT_EQ(0, ft_strcmp("text", owner.kv_get("left")));
    return (1);
}

// STO-X03
FT_TEST(test_storage_apply_clock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("dated", "prior", 86400));
    delivery_log log{};
    subscriber first{&log, &owner, 1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(deliver, ft_nullptr, &first, FT_FALSE));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation a{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(a, "left", "text"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(a)));
    const auto expiration = owner._next_expiration;
    time_set_clock_now_hook([]()
    {
        return (std::chrono::system_clock::time_point(std::chrono::seconds(-1)));
    });
    const auto result = owner.kv_apply(ops);
    time_reset_clock_now_hook();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, result);
    FT_ASSERT_EQ(expiration, owner._next_expiration);
    FT_ASSERT_EQ(0, log.calls);
    FT_ASSERT(!owner.kv_contains("left"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("prior", owner.kv_get("dated")));
    return (1);
}

// STO-X08
FT_TEST(test_storage_matched_cas_allocation)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION,
            owner.kv_compare_and_swap("sample", "value", "next"));
        FT_ASSERT(heap.control.denied_size > 0);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_compare_and_swap("sample", "value", "next"));
    FT_ASSERT_EQ(0, ft_strcmp("next", owner.kv_get("sample")));
    return (1);
}
