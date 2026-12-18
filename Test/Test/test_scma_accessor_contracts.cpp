#include "../test_internal.hpp"
#include "test_scma_shared.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include <type_traits>
#include <utility>

using integer_accessor = scma_handle_accessor<int32_t>;

template <typename Scenario>
static int32_t check_bound_accessor(Scenario scenario, ft_size_t size = sizeof(int32_t))
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_test_initialize(128U));
    const int32_t result = [&]()
    {
        const scma_handle handle = scma_allocate(size);
        FT_ASSERT(scma_handle_is_valid(handle));
        const int32_t seed = 0x12345678;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_write(handle, 0U, &seed, sizeof(seed)));
        integer_accessor accessor;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.initialize(handle));
        return (scenario(accessor, handle));
    }();
    scma_shutdown();
    return (result);
}

static int32_t check_binding(integer_accessor &accessor, scma_handle expected)
{
    const scma_handle actual = accessor.get_handle();
    FT_ASSERT_EQ(expected.index, actual.index);
    FT_ASSERT_EQ(expected.generation, actual.generation);
    return (1);
}

static int32_t check_seed(scma_handle handle)
{
    int32_t value = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_read(handle, 0U, &value, sizeof(value)));
    FT_ASSERT_EQ(0x12345678, value);
    return (1);
}

template <typename Operation>
static auto with_failed_accessor_lock(Operation operation)
{
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = operation();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
    return (result);
}

// SAC-O01
FT_TEST(test_scma_accessor_rebind_live)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const scma_handle next = scma_allocate(sizeof(int32_t));
        FT_ASSERT(scma_handle_is_valid(next));
        FT_ASSERT_EQ(1, accessor.bind(next));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(1, check_seed(handle));
        return (check_binding(accessor, next));
    }));
}

// SAC-O02
FT_TEST(test_scma_accessor_rebind_stale)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const scma_handle next = scma_allocate(sizeof(int32_t));
        FT_ASSERT(scma_handle_is_valid(next));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_free(next));
        FT_ASSERT_EQ(0, accessor.bind(next));
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, accessor.get_error());
        return (check_binding(accessor, handle));
    }));
}

// SAC-O03
FT_TEST(test_scma_accessor_rebind_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const scma_handle next = scma_allocate(sizeof(int32_t));
        FT_ASSERT(scma_handle_is_valid(next));
        const int32_t result = with_failed_accessor_lock([&]() { return (accessor.bind(next)); });
        FT_ASSERT_EQ(0, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (check_binding(accessor, handle));
    }));
}

// SAC-O04
FT_TEST(test_scma_accessor_bound_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const int32_t result = with_failed_accessor_lock([&]() { return (accessor.is_bound()); });
        FT_ASSERT_EQ(0, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (check_binding(accessor, handle));
    }));
}

// SAC-O05
FT_TEST(test_scma_accessor_handle_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const scma_handle result = with_failed_accessor_lock([&]() { return (accessor.get_handle()); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result.index);
        FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result.generation);
        return (check_binding(accessor, handle));
    }));
}

// SAC-O06
FT_TEST(test_scma_accessor_set_enabled)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.enable_thread_safety());
        FT_ASSERT_EQ(FT_TRUE, scma_is_thread_safe_enabled());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        return (1);
    }));
}

// SAC-O07
FT_TEST(test_scma_accessor_set_disabled)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.disable_thread_safety());
        FT_ASSERT_EQ(FT_FALSE, scma_is_thread_safe_enabled());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        return (1);
    }));
}

// SAC-O08
FT_TEST(test_scma_accessor_query_enabled)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_enable_thread_safety());
        FT_ASSERT_EQ(FT_TRUE, accessor.is_thread_safe());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        return (1);
    }));
}

// SAC-O09
FT_TEST(test_scma_accessor_query_disabled)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, scma_disable_thread_safety());
        FT_ASSERT_EQ(FT_FALSE, accessor.is_thread_safe());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        return (1);
    }));
}

// SAC-O10
FT_TEST(test_scma_accessor_read_struct_undersized)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        scma_handle_accessor<int64_t> typed;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, typed.initialize(accessor.get_handle()));
        int64_t value = {91};
        (void)typed.read_struct(value);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, typed.get_error());
        FT_ASSERT_EQ(91, value);
        return (1);
    }));
}

// SAC-O11
FT_TEST(test_scma_accessor_write_struct_undersized)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        scma_handle_accessor<int64_t> typed;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, typed.initialize(accessor.get_handle()));
        int64_t value = {91};
        (void)typed.write_struct(value);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, typed.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O12
FT_TEST(test_scma_accessor_read_struct_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        int32_t value = {91};
        const int32_t status = with_failed_accessor_lock([&]() { return (accessor.read_struct(value)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        FT_ASSERT_EQ(91, value);
        return (1);
    }));
}

// SAC-O13
FT_TEST(test_scma_accessor_write_struct_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        int32_t value = {91};
        const int32_t status = with_failed_accessor_lock([&]() { return (accessor.write_struct(value)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O14
FT_TEST(test_scma_accessor_read_at_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        int32_t value = {91};
        const int32_t status = with_failed_accessor_lock([&]() { return (accessor.read_at(value, 0U)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        FT_ASSERT_EQ(91, value);
        return (1);
    }));
}

// SAC-O15
FT_TEST(test_scma_accessor_write_at_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        int32_t value = {91};
        const int32_t status = with_failed_accessor_lock([&]() { return (accessor.write_at(value, 0U)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O16
FT_TEST(test_scma_accessor_count_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(1U, accessor.get_count());
        const ft_size_t count = with_failed_accessor_lock([&]() { return (accessor.get_count()); });
        FT_ASSERT_EQ(0U, count);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (1);
    }));
}

// SAC-O17
FT_TEST(test_scma_accessor_read_at_past_end)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        int32_t value = {91};
        (void)accessor.read_at(value, 1U);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, accessor.get_error());
        FT_ASSERT_EQ(91, value);
        return (1);
    }));
}

// SAC-O18
FT_TEST(test_scma_accessor_write_at_past_end)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        int32_t value = {91};
        (void)accessor.write_at(value, 1U);
        FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, accessor.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O19
FT_TEST(test_scma_accessor_read_at_overflow)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        const ft_size_t index = FT_SYSTEM_SIZE_MAX / sizeof(int32_t) + 1U;
        int32_t value = {91};
        (void)accessor.read_at(value, index);
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, accessor.get_error());
        FT_ASSERT_EQ(91, value);
        return (1);
    }));
}

// SAC-O20
FT_TEST(test_scma_accessor_write_at_overflow)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const ft_size_t index = FT_SYSTEM_SIZE_MAX / sizeof(int32_t) + 1U;
        int32_t value = {91};
        (void)accessor.write_at(value, index);
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, accessor.get_error());
        return (check_seed(handle));
    }));
}

struct nontrivial_value
{
    int32_t number;
    ~nontrivial_value() {}
};

static_assert(!std::is_trivially_copyable<nontrivial_value>::value);

// SAC-O21
FT_TEST(test_scma_accessor_read_at_nontrivial)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        scma_handle_accessor<nontrivial_value> typed;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, typed.initialize(accessor.get_handle()));
        nontrivial_value value = {91};
        (void)typed.read_at(value, 0U);
        FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, typed.get_error());
        FT_ASSERT_EQ(91, value.number);
        return (1);
    }));
}

// SAC-O22
FT_TEST(test_scma_accessor_write_at_nontrivial)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        scma_handle_accessor<nontrivial_value> typed;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, typed.initialize(accessor.get_handle()));
        nontrivial_value value = {91};
        (void)typed.write_at(value, 0U);
        FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, typed.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O23
FT_TEST(test_scma_accessor_count_partial_tail)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        FT_ASSERT_EQ(2U, accessor.get_count());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
        return (1);
    }, 2U * sizeof(int32_t) + 1U));
}

// SACC-L04
FT_TEST(test_scma_accessor_initialize_plain_lock_retry)
{
    return (check_bound_accessor([](integer_accessor &, scma_handle handle)
    {
        integer_accessor target;
        const int32_t result = with_failed_accessor_lock([&]() { return (target.initialize()); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, target.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(handle));
        return (check_binding(target, handle));
    }));
}

// SAC-L01
FT_TEST(test_scma_accessor_initialize_bound_lock_retry)
{
    return (check_bound_accessor([](integer_accessor &, scma_handle handle)
    {
        integer_accessor target;
        const int32_t result = with_failed_accessor_lock([&]() { return (target.initialize(handle)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, target.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
        FT_ASSERT(scma_handle_is_valid(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(handle));
        return (check_binding(target, handle));
    }));
}

// SACC-L13
FT_TEST(test_scma_accessor_move_live_into_fresh)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
        FT_ASSERT_EQ(1, check_binding(target, handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
        return (check_seed(handle));
    }));
}

// SACC-L14
FT_TEST(test_scma_accessor_move_live_into_bound)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        const scma_handle prior = scma_allocate(sizeof(int32_t));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(prior));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT(scma_handle_is_valid(prior));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
        FT_ASSERT_EQ(1, check_binding(target, handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
        return (check_seed(handle));
    }));
}

// SACC-L41
FT_TEST(test_scma_accessor_move_live_into_destroyed)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
        FT_ASSERT_EQ(1, check_binding(target, handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
        return (check_seed(handle));
    }));
}

// SACC-L17
FT_TEST(test_scma_accessor_move_destroyed_into_fresh)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, source.initialize(scma_invalid_handle()));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, target.get_error());
        FT_ASSERT_EQ(1, check_seed(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
        return (1);
    }));
}

// SACC-L42
FT_TEST(test_scma_accessor_move_destroyed_into_destroyed)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, source.initialize(scma_invalid_handle()));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
        FT_ASSERT_EQ(FT_ERR_INVALID_HANDLE, target.get_error());
        FT_ASSERT_EQ(1, check_seed(handle));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
        return (1);
    }));
}

// SACC-L15
FT_TEST(test_scma_accessor_self_move_bound)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
        return (check_binding(source, handle));
    }));
}

// SACC-L11
FT_TEST(test_scma_accessor_destroy_cleanup_lock_error)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        const int32_t result = with_failed_accessor_lock([&]() { return (source.destroy()); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, source.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
        FT_ASSERT_EQ(0U, source._handle.index);
        FT_ASSERT_EQ(0U, source._handle.generation);
        return (check_seed(handle));
    }));
}

// SACC-L45
FT_TEST(test_scma_accessor_move_cleanup_lock_error)
{
    return (check_bound_accessor([](integer_accessor &source, scma_handle handle)
    {
        integer_accessor target;
        const scma_handle prior = scma_allocate(sizeof(int32_t));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(prior));
        const int32_t result = with_failed_accessor_lock([&]() { return (target.move(source)); });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, target.get_error());
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
        FT_ASSERT(scma_handle_is_valid(prior));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
        FT_ASSERT_EQ(1, check_binding(source, handle));
        return (check_seed(handle));
    }));
}

// SAC-O24
FT_TEST(test_scma_proxy_assignment_disarms_deferred_write)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        integer_accessor second;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize(handle));
        int32_t value = 0;
        {
            auto proxy = accessor[0];
            *proxy.operator->() = 11;
            proxy = 42;
            FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.get_error());
            FT_ASSERT_EQ(FT_ERR_SUCCESS, second.read_at(value, 0U));
            FT_ASSERT_EQ(42, value);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, second.write_at(75, 0U));
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.read_at(value, 0U));
        FT_ASSERT_EQ(75, value);
        return (1);
    }));
}

// SAC-O25
FT_TEST(test_scma_proxy_assignment_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        auto proxy = accessor[0];
        const int32_t error = with_failed_accessor_lock([&]()
        {
            proxy = 42;
            return (proxy.get_error());
        });
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
        return (check_seed(handle));
    }));
}

// SAC-O26
FT_TEST(test_scma_proxy_destructor_lock_failure)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        {
            auto proxy = accessor[0];
            *proxy.operator->() = 17;
            pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED);
        }
        pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, accessor.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O27
FT_TEST(test_scma_proxy_dereference_write_back)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        {
            auto proxy = accessor[0];
            *proxy = 17;
        }
        int32_t value = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.read_at(value, 0U));
        FT_ASSERT_EQ(17, value);
        return (1);
    }));
}

// SAC-O28
FT_TEST(test_scma_proxy_const_arrow)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        const integer_accessor &view = accessor;
        auto proxy = view[0];
        FT_ASSERT_EQ(0x12345678, *proxy.operator->());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
        return (1);
    }));
}

// SAC-O29
FT_TEST(test_scma_proxy_const_dereference)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        const integer_accessor &view = accessor;
        auto proxy = view[0];
        FT_ASSERT_EQ(0x12345678, *proxy);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
        return (1);
    }));
}

// SAC-O30
FT_TEST(test_scma_proxy_invalid_const_dereference)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const integer_accessor &view = accessor;
        auto proxy = view[1];
        (void)*proxy;
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
        return (check_seed(handle));
    }));
}

// SAC-O31
FT_TEST(test_scma_proxy_copy_pending_write)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        {
            auto original = accessor[0];
            *original = 17;
            {
                const auto copy = original;
                FT_ASSERT_EQ(17, static_cast<int32_t>(copy));
                FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.get_error());
            }
            FT_ASSERT_EQ(1, check_seed(handle));
        }
        int32_t value = 0;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.read_at(value, 0U));
        FT_ASSERT_EQ(17, value);
        return (1);
    }));
}

// SAC-O32
FT_TEST(test_scma_proxy_move_pending_write)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        int32_t value = 0;
        {
            auto original = accessor[0];
            *original = 17;
            {
                auto moved = std::move(original);
                FT_ASSERT_EQ(FT_ERR_INVALID_STATE, original.get_error());
                FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_error());
            }
            FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.read_at(value, 0U));
            FT_ASSERT_EQ(17, value);
            FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.write_at(59, 0U));
        }
        FT_ASSERT_EQ(FT_ERR_SUCCESS, accessor.read_at(value, 0U));
        FT_ASSERT_EQ(59, value);
        return (1);
    }));
}

// SAC-O33
FT_TEST(test_scma_proxy_const_copy)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        const integer_accessor &view = accessor;
        auto original = view[0];
        auto other = original;
        FT_ASSERT_EQ(0x12345678, *other);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.get_error());
        FT_ASSERT_EQ(0x12345678, *original);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, original.get_error());
        return (1);
    }));
}

// SAC-O34
FT_TEST(test_scma_proxy_const_move)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle)
    {
        const integer_accessor &view = accessor;
        auto original = view[0];
        auto other = std::move(original);
        FT_ASSERT_EQ(0x12345678, *other);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, other.get_error());
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, original.get_error());
        return (1);
    }));
}

// SAC-O35
FT_TEST(test_scma_proxy_invalid_const_conversion)
{
    return (check_bound_accessor([](integer_accessor &accessor, scma_handle handle)
    {
        const integer_accessor &view = accessor;
        auto proxy = view[1];
        FT_ASSERT_EQ(0, static_cast<int32_t>(proxy));
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, proxy.get_error());
        return (check_seed(handle));
    }));
}
