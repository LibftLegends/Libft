#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include <thread>

namespace
{
struct checked_buffer : pt_buffer<int32_t>
{
    checked_buffer()
    {
        pt_buffer_init(*this);
    }
    ~checked_buffer()
    {
        pt_buffer_destroy(*this);
    }
};
}

// PTM-G02a
FT_TEST(test_pthread_checked_buffer_init)
{
    int32_t dummy = 0;
    pt_buffer<int32_t> buffer{&dummy, 1, 1};
    pt_buffer_init(buffer);
    FT_ASSERT(!buffer.data && !buffer.size && !buffer.capacity);
    return (1);
}

// PTM-G02b
FT_TEST(test_pthread_checked_buffer_clear)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    pt_buffer_clear(buffer);
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(0U, buffer.size);
    return (1);
}

// PTM-G02c
FT_TEST(test_pthread_checked_buffer_destroy)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    pt_buffer_destroy(buffer);
    FT_ASSERT(!buffer.data && !buffer.size && !buffer.capacity);
    return (1);
}

// PTM-G02d
FT_TEST(test_pthread_checked_buffer_reuse)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    pt_buffer_destroy(buffer);
    pt_buffer_init(buffer);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(19)));
    FT_ASSERT_EQ(1U, buffer.size);
    FT_ASSERT_EQ(19, buffer.data[0]);
    return (1);
}

// PTM-G02e
FT_TEST(test_pthread_checked_buffer_repeat_destroy)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    pt_buffer_destroy(buffer);
    FT_ASSERT(!buffer.data && !buffer.size && !buffer.capacity);
    pt_buffer_destroy(buffer);
    FT_ASSERT(!buffer.data && !buffer.size && !buffer.capacity);
    return (1);
}

// PRW-M07a
FT_TEST(test_pthread_checked_buffer_at_end)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    pt_buffer_erase(buffer, buffer.size);
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRW-M07b
FT_TEST(test_pthread_checked_buffer_past_end)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    pt_buffer_erase(buffer, buffer.size + 1U);
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRW-M09
FT_TEST(test_pthread_checked_buffer_reserve_equal)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_reserve(buffer, capacity));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRW-M10
FT_TEST(test_pthread_checked_buffer_copy_empty)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    checked_buffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_copy(buffer, source));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(0U, buffer.size);
    return (1);
}

// PRW-M11
FT_TEST(test_pthread_checked_buffer_copy_self)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_copy(buffer, buffer));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRN-18
FT_TEST(test_pthread_checked_buffer_reserve_failure)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    static thread_local void *observed;
    static thread_local std::size_t requested;
    observed = ft_nullptr;
    requested = 0;
    const auto prior = pt_buffer_test_hooks<int32_t>::resize;
    pt_buffer_test_hooks<int32_t>::resize = [](void *address, std::size_t bytes) -> void *
    {
        observed = address;
        requested = bytes;
        return (ft_nullptr);
    };
    const auto result = pt_buffer_reserve(buffer, capacity + 1U);
    pt_buffer_test_hooks<int32_t>::resize = prior;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(observed == data && requested > capacity * sizeof(int32_t));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRN-19
FT_TEST(test_pthread_checked_buffer_push_failure)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    while (buffer.size < capacity)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(12)));
    }
    static thread_local void *observed;
    static thread_local std::size_t requested;
    observed = ft_nullptr;
    requested = 0;
    const auto prior = pt_buffer_test_hooks<int32_t>::resize;
    pt_buffer_test_hooks<int32_t>::resize = [](void *address, std::size_t bytes) -> void *
    {
        observed = address;
        requested = bytes;
        return (ft_nullptr);
    };
    const auto result = pt_buffer_push(buffer, INT32_C(42));
    pt_buffer_test_hooks<int32_t>::resize = prior;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(observed == data && requested > capacity * sizeof(int32_t));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(capacity, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    ft_size_t index = 2;
    while (index < buffer.size)
    {
        FT_ASSERT_EQ(12, buffer.data[index]);
        ++index;
    }
    return (1);
}

// PRN-20
FT_TEST(test_pthread_checked_buffer_copy_failure)
{
    checked_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(77)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(buffer, INT32_C(93)));
    const auto *data = buffer.data;
    const auto capacity = buffer.capacity;
    checked_buffer source;
    while (source.size <= capacity)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_buffer_push(source, INT32_C(6)));
    }
    static thread_local void *observed;
    static thread_local std::size_t requested;
    observed = ft_nullptr;
    requested = 0;
    const auto prior = pt_buffer_test_hooks<int32_t>::resize;
    pt_buffer_test_hooks<int32_t>::resize = [](void *address, std::size_t bytes) -> void *
    {
        observed = address;
        requested = bytes;
        return (ft_nullptr);
    };
    const auto result = pt_buffer_copy(buffer, source);
    pt_buffer_test_hooks<int32_t>::resize = prior;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(observed == data && requested > capacity * sizeof(int32_t));
    FT_ASSERT(buffer.data == data);
    FT_ASSERT_EQ(capacity, buffer.capacity);
    FT_ASSERT_EQ(2U, buffer.size);
    FT_ASSERT_EQ(77, buffer.data[0]);
    FT_ASSERT_EQ(93, buffer.data[1]);
    return (1);
}

// PRW-M02a
FT_TEST(test_pthread_null_strategy_rdlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_rdlock(ft_nullptr));
    return (1);
}

// PRW-M02b
FT_TEST(test_pthread_null_strategy_try_rdlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_try_rdlock(ft_nullptr));
    return (1);
}

// PRW-M02c
FT_TEST(test_pthread_null_strategy_rdunlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_rdunlock(ft_nullptr));
    return (1);
}

// PRW-M02d
FT_TEST(test_pthread_null_strategy_wrlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_wrlock(ft_nullptr));
    return (1);
}

// PRW-M02e
FT_TEST(test_pthread_null_strategy_try_wrlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_try_wrlock(ft_nullptr));
    return (1);
}

// PRW-M02f
FT_TEST(test_pthread_null_strategy_wrunlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_wrunlock(ft_nullptr));
    return (1);
}

// PRW-M02g
FT_TEST(test_pthread_null_strategy_unlock)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_unlock(ft_nullptr));
    return (1);
}

// PRW-M02h
FT_TEST(test_pthread_null_strategy_destroy)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_destroy(ft_nullptr));
    return (1);
}

// PRW-M12a
FT_TEST(test_pthread_fresh_strategy_try_rdlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_try_rdlock(&rw));
    return (1);
}

// PRW-M12b
FT_TEST(test_pthread_fresh_strategy_rdunlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdunlock(&rw));
    return (1);
}

// PRW-M12c
FT_TEST(test_pthread_fresh_strategy_try_wrlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_try_wrlock(&rw));
    return (1);
}

// PRW-M12d
FT_TEST(test_pthread_fresh_strategy_wrunlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_wrunlock(&rw));
    return (1);
}

// PRW-M12e
FT_TEST(test_pthread_fresh_strategy_unlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_unlock(&rw));
    return (1);
}

// PRW-M13a
FT_TEST(test_pthread_destroyed_strategy_rdlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M13b
FT_TEST(test_pthread_destroyed_strategy_rdunlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M13c
FT_TEST(test_pthread_destroyed_strategy_wrlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_wrlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M13d
FT_TEST(test_pthread_destroyed_strategy_try_wrlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_try_wrlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M13e
FT_TEST(test_pthread_destroyed_strategy_wrunlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_wrunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M13f
FT_TEST(test_pthread_destroyed_strategy_unlock)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_unlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PRW-M03
FT_TEST(test_pthread_null_legacy_init)
{
    FT_ASSERT_EQ(-1, pt_rwlock_init(ft_nullptr, ft_nullptr));
    return (1);
}

// PRW-M04b
FT_TEST(test_pthread_null_legacy_rdlock)
{
    FT_ASSERT_EQ(-1, pt_rwlock_rdlock(ft_nullptr));
    return (1);
}

// PRW-M05b
FT_TEST(test_pthread_null_legacy_wrlock)
{
    FT_ASSERT_EQ(-1, pt_rwlock_wrlock(ft_nullptr));
    return (1);
}

// PRW-M06
FT_TEST(test_pthread_null_legacy_destroy)
{
    FT_ASSERT_EQ(-1, pt_rwlock_destroy(ft_nullptr));
    return (1);
}

// PRW-M04a
FT_TEST(test_pthread_legacy_rdlock)
{
    pthread_rwlock_t rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_init(&rw, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_unlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_destroy(&rw));
    return (1);
}

// PRW-M05a
FT_TEST(test_pthread_legacy_wrlock)
{
    pthread_rwlock_t rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_init(&rw, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_wrlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_unlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_destroy(&rw));
    return (1);
}

// PRW-M08
FT_TEST(test_pthread_foreign_reader_busy)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_wrlock(&rw));
    const auto writer = rw.active_writer_thread;
    int32_t result = 0;
    std::thread other([&]()
    {
        result = pt_rwlock_strategy_try_rdlock(&rw);
        if (!result)
            (void)pt_rwlock_strategy_rdunlock(&rw);
        return ;
    });
    other.join();
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(0U, rw.active_readers);
    FT_ASSERT_EQ(0U, rw.fast_active_readers.load());
    FT_ASSERT(rw.writer_active && rw.active_writer_thread == writer);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_wrunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PTM-G01a
FT_TEST(test_pthread_strategy_error_stored)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_get_error(&rw));
    return (1);
}

// PTM-G01b
FT_TEST(test_pthread_strategy_error_text)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdlock(&rw));
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_INVALID_STATE), pt_rwlock_strategy_get_error_str(&rw)));
    return (1);
}

// PTM-G01c
FT_TEST(test_pthread_strategy_error_clear)
{
    t_pt_rwlock rw;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, pt_rwlock_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_init(&rw, PT_RWLOCK_STRATEGY_WRITER_PRIORITY));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_rdlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_get_error(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_rdunlock(&rw));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, pt_rwlock_strategy_destroy(&rw));
    return (1);
}

// PTM-G01d
FT_TEST(test_pthread_strategy_error_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pt_rwlock_strategy_get_error(ft_nullptr));
    return (1);
}

// PTM-G01e
FT_TEST(test_pthread_strategy_error_null_text)
{
    FT_ASSERT_EQ(0, ft_strcmp(ft_strerror(FT_ERR_INVALID_ARGUMENT), pt_rwlock_strategy_get_error_str(ft_nullptr)));
    return (1);
}
