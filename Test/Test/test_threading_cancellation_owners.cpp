#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cancellation_probe.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_math_lock_trace.hpp"

namespace
{
struct release_count
{
    uint32_t *count;

    explicit release_count(uint32_t *target) : count(target) {}
    ~release_count() { ++*count; }
};

template <typename Owner>
int32_t queue_probe(Owner &owner, uint32_t &released, uint32_t &ran)
{
    auto capture = std::make_shared<release_count>(&released);
    ft_function<void()> callback([capture, &ran]() { ++ran; });
    if (!callback)
        return (FT_ERR_NO_MEMORY);
    return (owner.register_callback(callback));
}

int32_t queue_probe(ft_cancellation_source &owner, uint32_t &released, uint32_t &ran)
{
    auto token = owner.get_token();
    return (queue_probe(token, released, ran));
}
}

// CAN-SL04
FT_TEST(test_threading_cancel_sl04)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-SL05
FT_TEST(test_threading_cancel_sl05)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    {
        ft_cancellation_state owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
        FT_ASSERT_EQ(0U, released);
        FT_ASSERT_EQ(0U, ran);
    }
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-X01
FT_TEST(test_threading_cancel_x01)
{
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    return (1);
}

// CAN-X02
FT_TEST(test_threading_cancel_x02)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-X03
FT_TEST(test_threading_cancel_x03)
{
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    return (1);
}

// CAN-X04
FT_TEST(test_threading_cancel_x04)
{
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    return (1);
}

// CAN-OL04
FT_TEST(test_threading_cancel_ol04)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-OL05
FT_TEST(test_threading_cancel_ol05)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    {
        ft_cancellation_source owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
        FT_ASSERT_EQ(0U, released);
        FT_ASSERT_EQ(0U, ran);
    }
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-X05
FT_TEST(test_threading_cancel_x05)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT(!cancellation_probe::owned(owner));
    return (1);
}

// CAN-X06
FT_TEST(test_threading_cancel_x06)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT(!cancellation_probe::owned(owner));
    return (1);
}

// CAN-X07
FT_TEST(test_threading_cancel_x07)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT(!cancellation_probe::owned(owner));
    return (1);
}

// CAN-X08
FT_TEST(test_threading_cancel_x08)
{
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    return (1);
}

// CAN-SL07
FT_TEST(test_threading_cancel_sl07)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    uint32_t calls = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_callback(callback));
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-SL08
FT_TEST(test_threading_cancel_sl08)
{
    uint32_t calls = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_callback(callback));
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    return (1);
}

// CAN-SL09
FT_TEST(test_threading_cancel_sl09)
{
    uint32_t calls = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT(owner.is_cancelled());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    FT_ASSERT_EQ(1U, calls);
    return (1);
}

// CAN-SL10
FT_TEST(test_threading_cancel_sl10)
{
    uint32_t calls = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    return (1);
}

// CAN-X11
FT_TEST(test_threading_cancel_x11)
{
    uint32_t calls = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_callback(callback));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    return (1);
}

// CAN-OL08
FT_TEST(test_threading_cancel_ol08)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_cancellation_source owner;
    auto token = source.get_token();
    FT_ASSERT(token.is_valid());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT(!token.is_cancellation_requested());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT(token.is_cancellation_requested());
    return (1);
}

// CAN-OL09
FT_TEST(test_threading_cancel_ol09)
{
    uint32_t released = 0;
    uint32_t ran = 0;
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue_probe(owner, released, ran));
    FT_ASSERT_EQ(0U, released);
    FT_ASSERT_EQ(0U, ran);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    auto token = owner.get_token();
    FT_ASSERT(token.is_valid() && !token.is_cancellation_requested());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT(token.is_cancellation_requested());
    FT_ASSERT_EQ(1U, released);
    FT_ASSERT_EQ(0U, ran);
    return (1);
}

// CAN-OL10
FT_TEST(test_threading_cancel_ol10)
{
    ft_cancellation_source source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(source));
    auto token = owner.get_token();
    FT_ASSERT(token.is_valid() && token.is_cancellation_requested());
    return (1);
}

// CAN-SL14
FT_TEST(test_threading_cancel_sl14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!cancellation_probe::mutex(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(cancellation_probe::mutex(owner));
    return (1);
}

// CAN-SL15
FT_TEST(test_threading_cancel_sl15)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT(!cancellation_probe::mutex(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(cancellation_probe::mutex(owner));
    return (1);
}

// CAN-OL07
FT_TEST(test_threading_cancel_ol07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cancellation_source owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(sizeof(ft_cancellation_state), heap.control.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT(!cancellation_probe::owned(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT(owner.get_token().is_valid());
    return (1);
}

// CAN-O06
FT_TEST(test_threading_cancel_o06)
{
    uint32_t calls = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    const auto *mutex = cancellation_probe::mutex(owner);
    FT_ASSERT(mutex);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.register_callback(callback);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(!owner.is_cancelled());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// CAN-O07
FT_TEST(test_threading_cancel_o07)
{
    uint32_t calls = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    const auto *mutex = cancellation_probe::mutex(owner);
    FT_ASSERT(mutex);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.request_cancel();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, std::strcmp(owner.get_error_str(), ft_strerror(FT_ERR_SYS_MUTEX_LOCK_FAILED)));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(!owner.is_cancelled());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// CAN-O08
FT_TEST(test_threading_cancel_o08)
{
    uint32_t calls = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    const auto *mutex = cancellation_probe::mutex(owner);
    FT_ASSERT(mutex);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.request_cancel();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(0, std::strcmp(owner.get_error_str(), ft_strerror(FT_ERR_SYS_MUTEX_LOCK_FAILED)));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT(!owner.is_cancelled());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    return (1);
}

// CAN-X12
FT_TEST(test_threading_cancel_x12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    uint32_t calls = 0;
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
    uint32_t rejected = 0;
    ft_function<void()> second([&rejected]() { ++rejected; });
    FT_ASSERT(second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.register_callback(second));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size > 0U && heap.control.denied_size < 9U * sizeof(ft_function<void()>));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(0U, rejected);
    return (1);
}

// CAN-X13
FT_TEST(test_threading_cancel_x13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    uint32_t calls = 0;
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    ft_function<void()> callback([&calls]() { ++calls; });
    FT_ASSERT(callback);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_callback(callback));
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size > 0U && heap.control.denied_size < 9U * sizeof(ft_function<void()>));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, cancellation_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(1U, calls);
    return (1);
}

// CAN-O09
FT_TEST(test_threading_cancel_o09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    uint32_t order[9] = {};
    uint32_t count = 0;
    uint32_t index = 0;
    while (index < 8U)
    {
        ft_function<void()> callback([&order, &count, index]() {
            if (count < 9U)
                order[count] = index;
            ++count;
        });
        FT_ASSERT(callback);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(callback));
        ++index;
    }
    ft_function<void()> ninth([&order, &count]() {
        if (count < 9U)
            order[count] = 8U;
        ++count;
    });
    FT_ASSERT(ninth);
    // The first allocation copies the callable. Fail the subsequent vector growth.
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.register_callback(ninth));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT(heap.control.denied_size >= 9U * sizeof(ft_function<void()>));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_callback(ninth));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(9U, count);
    index = 0;
    while (index < count)
    {
        FT_ASSERT_EQ(index, order[index]);
        ++index;
    }
    return (1);
}

// CAN-SL16
FT_TEST(test_threading_cancel_sl16)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cancellation_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    uint32_t order[9] = {};
    uint32_t count = 0;
    uint32_t index = 0;
    while (index < 9U)
    {
        ft_function<void()> callback([&order, &count, index]() {
            if (count < 9U)
                order[count] = index;
            ++count;
        });
        FT_ASSERT(callback);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.register_callback(callback));
        ++index;
    }
    ft_cancellation_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(9U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, cancellation_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, cancellation_probe::state(source));
    FT_ASSERT(heap.control.denied_size >= 9U * sizeof(ft_function<void()>));
    FT_ASSERT_EQ(0U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.request_cancel());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(9U, count);
    index = 0;
    while (index < count)
    {
        FT_ASSERT_EQ(index, order[index]);
        ++index;
    }
    return (1);
}
