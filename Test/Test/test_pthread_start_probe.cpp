#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread.hpp"
#include "../../Modules/PThread/pthread_create_test_hooks.hpp"
#include "../../Modules/PThread/pthread_lock_tracking.hpp"
#include <cerrno>

namespace
{
struct create_probe : pt_start_observer
{
    inline static thread_local create_probe *current{};
    int32_t creates{};
    int32_t callbacks{};
    ft_bool reject_create{};
    const pthread_attr_t *received{};
    uintptr_t payload{};
    void *(*routine)(void *){};

    create_probe()
    {
        current = this;
        pt_start_for_test = this;
    }

    ~create_probe()
    {
        pt_start_for_test = ft_nullptr;
        current = ft_nullptr;
    }
};

void *on_start(void *data)
{
    ++static_cast<create_probe *>(data)->callbacks;
    return (data);
}

int32_t intercept_start(pthread_t *thread, const pthread_attr_t *attributes,
    void *(*routine)(void *), void *payload)
{
    auto &probe = *create_probe::current;
    ++probe.creates;
    probe.received = attributes;
    probe.routine = routine;
    probe.payload = reinterpret_cast<uintptr_t>(payload);
    if (probe.reject_create)
        return (EAGAIN);
    return (pthread_create(thread, attributes, routine, payload));
}
}

#define pthread_create intercept_start
#define pt_thread_create observed_start
#define pt_thread_id observed_thread_id_for_creation
#define s_pt_thread_start_payload observed_start_payload
#include "../../Modules/Concurrency/PThread/concurrency_pthread_thread_create.cpp"
#undef s_pt_thread_start_payload
#undef pt_thread_id
#undef pt_thread_create
#undef pthread_create

// PTP-01
FT_TEST(test_pthread_start_null_output)
{
    create_probe probe;
    const auto status = observed_start(ft_nullptr, ft_nullptr, on_start, &probe);
    FT_ASSERT_EQ(EINVAL, status);
    FT_ASSERT_EQ(0, probe.attempts);
    FT_ASSERT_EQ(0, probe.creates);
    FT_ASSERT_EQ(0, probe.callbacks);
    FT_ASSERT_EQ(0, probe.releases);
    return (1);
}

// PTP-02
FT_TEST(test_pthread_start_allocation)
{
    create_probe probe;
    pthread_t thread = pthread_self();
    probe.reject = FT_TRUE;
    const auto status = observed_start(&thread, ft_nullptr, on_start, &probe);
    FT_ASSERT_EQ(ENOMEM, status);
    FT_ASSERT(pthread_equal(thread, pthread_self()));
    FT_ASSERT_EQ(1, probe.attempts);
    FT_ASSERT_EQ(0, probe.creates);
    FT_ASSERT_EQ(0, probe.callbacks);
    FT_ASSERT_EQ(0, probe.releases);
    return (1);
}

// PTP-03
FT_TEST(test_pthread_start_refused)
{
    create_probe probe;
    pthread_t thread = pthread_self();
    probe.reject_create = FT_TRUE;
    const auto status = observed_start(&thread, ft_nullptr, on_start, &probe);
    FT_ASSERT_EQ(EAGAIN, status);
    FT_ASSERT_EQ(1, probe.attempts);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(0, probe.callbacks);
    FT_ASSERT_EQ(1, probe.releases);
    FT_ASSERT(probe.allocated != 0 && probe.payload == probe.allocated);
    FT_ASSERT_EQ(probe.allocated, probe.released);
    return (1);
}

// PTP-04
FT_TEST(test_pthread_start_attributes)
{
    create_probe probe;
    pthread_t thread = pthread_self();
    pthread_attr_t attr;
    FT_ASSERT_EQ(0, pthread_attr_init(&attr));
    const auto status = observed_start(&thread, &attr, on_start, &probe);
    const auto closed = pthread_attr_destroy(&attr);
    FT_ASSERT_EQ(0, status);
    void *result = ft_nullptr;
    FT_ASSERT_EQ(0, pthread_join(thread, &result));
    FT_ASSERT(result == &probe);
    FT_ASSERT_EQ(0, closed);
    FT_ASSERT(probe.received == &attr);
    FT_ASSERT(probe.routine == pt_thread_start_trampoline);
    FT_ASSERT_EQ(1, probe.attempts);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(1, probe.callbacks);
    FT_ASSERT_EQ(1, probe.releases);
    FT_ASSERT(probe.allocated != 0 && probe.payload == probe.allocated);
    FT_ASSERT_EQ(probe.allocated, probe.released);
    return (1);
}

// PTP-05
FT_TEST(test_pthread_start_release)
{
    create_probe probe;
    pthread_t thread = pthread_self();
    const auto status = observed_start(&thread, ft_nullptr, on_start, &probe);
    FT_ASSERT_EQ(0, status);
    void *result = ft_nullptr;
    FT_ASSERT_EQ(0, pthread_join(thread, &result));
    FT_ASSERT(result == &probe);
    FT_ASSERT_EQ(1, probe.attempts);
    FT_ASSERT_EQ(1, probe.creates);
    FT_ASSERT_EQ(1, probe.callbacks);
    FT_ASSERT_EQ(1, probe.releases);
    FT_ASSERT(probe.allocated != 0 && probe.payload == probe.allocated);
    FT_ASSERT_EQ(probe.allocated, probe.released);
    return (1);
}
