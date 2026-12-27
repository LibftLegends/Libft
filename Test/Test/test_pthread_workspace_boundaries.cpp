#include "test_lifecycle_guard_fixture.hpp"
#include <pthread.h>
#include <atomic>
#include <new>
#include <thread>
#include <cerrno>

namespace
{
thread_local int32_t fault{};
thread_local int32_t key_calls{};
thread_local int32_t associations{};
thread_local int32_t allocations{};
thread_local int32_t frees{};

int32_t workspace_once(pthread_once_t *once, void (*init)())
{
    if (fault == 6)
        return (EAGAIN);
    return (pthread_once(once, init));
}

int32_t workspace_key(pthread_key_t *key, void (*destroy)(void *))
{
    ++key_calls;
    if (fault == 7)
        return (EAGAIN);
    return (pthread_key_create(key, destroy));
}

int32_t workspace_associate(pthread_key_t key, const void *value)
{
    ++associations;
    if (fault == 9)
        return (ENOMEM);
    return (pthread_setspecific(key, value));
}

template <int32_t Id>
struct tracked_workspace
{
    inline static std::atomic<int32_t> created{};
    inline static std::atomic<int32_t> destroyed{};
    inline static std::atomic<uintptr_t> released{};
    std::atomic<int32_t> marker{};

    static void *operator new(std::size_t bytes, const std::nothrow_t &) noexcept
    {
        ++allocations;
        if (fault == 8)
            return (ft_nullptr);
        return (::operator new(bytes, std::nothrow));
    }

    static void operator delete(void *storage) noexcept
    {
        released.store(reinterpret_cast<uintptr_t>(storage));
        ++frees;
        ::operator delete(storage);
        return ;
    }

    tracked_workspace() noexcept
    {
        ++created;
    }

    ~tracked_workspace()
    {
        ++destroyed;
    }
};
}

#define pt_thread_workspace observed_workspace
#define pthread_once workspace_once
#define pthread_key_create workspace_key
#define pthread_setspecific workspace_associate
#include "../../Modules/PThread/pt_thread_workspace.hpp"
#undef pthread_setspecific
#undef pthread_key_create
#undef pthread_once
#undef pt_thread_workspace

// PTU-01
FT_TEST(test_pthread_workspace_before_creation)
{
    using item = tracked_workspace<1>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    std::thread worker([&]()
    {
        fault = 1;
        observed = !slots::get_existing() && !slots::ready.load()
            && !key_calls && !allocations;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(0, item::created.load());
    FT_ASSERT_EQ(0, item::destroyed.load());
    return (1);
}

// PTU-02
FT_TEST(test_pthread_workspace_first_query)
{
    using item = tracked_workspace<2>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    uintptr_t address = 0;
    std::thread worker([&]()
    {
        fault = 2;
        auto *local = slots::get_or_create();
        address = reinterpret_cast<uintptr_t>(local);
        observed = local && slots::get_existing() == local && pthread_getspecific(slots::key) == local
            && key_calls == 1 && allocations == 1 && associations == 1;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(1, item::created.load());
    FT_ASSERT_EQ(1, item::destroyed.load());
    FT_ASSERT_EQ(address, item::released.load());
    return (1);
}

// PTU-03
FT_TEST(test_pthread_workspace_reuse)
{
    using item = tracked_workspace<3>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    uintptr_t address = 0;
    std::thread worker([&]()
    {
        fault = 3;
        auto *local = slots::get_or_create();
        address = reinterpret_cast<uintptr_t>(local);
        observed = local && slots::get_existing() == local && pthread_getspecific(slots::key) == local
            && key_calls == 1 && allocations == 1 && associations == 1;
        observed = observed && slots::get_or_create() == local && allocations == 1
            && associations == 1;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(1, item::created.load());
    FT_ASSERT_EQ(1, item::destroyed.load());
    FT_ASSERT_EQ(address, item::released.load());
    return (1);
}

// PTU-04
FT_TEST(test_pthread_workspace_isolation)
{
    using item = tracked_workspace<4>;
    using slots = observed_workspace<item>;
    std::atomic<int32_t> arrived{};
    std::atomic<int32_t> verified{};
    std::atomic<uintptr_t> pointers[2]{};
    const auto worker = [&](int32_t index)
    {
        auto *local = slots::get_or_create();
        if (local)
        {
            pointers[index].store(reinterpret_cast<uintptr_t>(local));
            local->marker = index + 10;
        }
        ++arrived;
        while (arrived.load() != 2)
            std::this_thread::yield();
        if (local && local == slots::get_existing() && local->marker == index + 10)
            ++verified;
        return ;
    };
    std::thread first(worker, 0);
    std::thread second(worker, 1);
    first.join();
    second.join();
    FT_ASSERT_EQ(2, verified.load());
    FT_ASSERT(pointers[0].load() != pointers[1].load());
    FT_ASSERT_EQ(2, item::destroyed.load());
    return (1);
}

// PTU-05
FT_TEST(test_pthread_workspace_exit_release)
{
    using item = tracked_workspace<5>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    uintptr_t address = 0;
    std::thread worker([&]()
    {
        fault = 5;
        auto *local = slots::get_or_create();
        address = reinterpret_cast<uintptr_t>(local);
        observed = local && slots::get_existing() == local && pthread_getspecific(slots::key) == local
            && key_calls == 1 && allocations == 1 && associations == 1;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(1, item::created.load());
    FT_ASSERT_EQ(1, item::destroyed.load());
    FT_ASSERT_EQ(address, item::released.load());
    return (1);
}

// PTU-06
FT_TEST(test_pthread_workspace_once_fault)
{
    using item = tracked_workspace<6>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    std::thread worker([&]()
    {
        fault = 6;
        const auto *failed = slots::get_or_create();
        observed = !failed && !slots::get_existing() && !slots::ready.load()
            && key_calls == 0 && !allocations && !associations;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(0, item::created.load());
    FT_ASSERT_EQ(0, item::destroyed.load());
    return (1);
}

// PTU-07
FT_TEST(test_pthread_workspace_key_fault)
{
    using item = tracked_workspace<7>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    std::thread worker([&]()
    {
        fault = 7;
        const auto *failed = slots::get_or_create();
        observed = !failed && !slots::get_existing() && !slots::ready.load()
            && key_calls == 1 && !allocations && !associations;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(0, item::created.load());
    FT_ASSERT_EQ(0, item::destroyed.load());
    return (1);
}

// PTU-08
FT_TEST(test_pthread_workspace_allocation_retry)
{
    using item = tracked_workspace<8>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    uintptr_t address = 0;
    std::thread worker([&]()
    {
        fault = 8;
        const auto *failed = slots::get_or_create();
        observed = !failed && !slots::get_existing() && slots::ready.load()
            && allocations == 1 && associations == 0 && frees == 0
            && item::destroyed.load() == 0;
        fault = 0;
        auto *local = slots::get_or_create();
        address = reinterpret_cast<uintptr_t>(local);
        observed = observed && local && slots::get_existing() == local && allocations == 2;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(1, item::created.load());
    FT_ASSERT_EQ(1, item::destroyed.load());
    FT_ASSERT_EQ(address, item::released.load());
    return (1);
}

// PTU-09
FT_TEST(test_pthread_workspace_association_retry)
{
    using item = tracked_workspace<9>;
    using slots = observed_workspace<item>;
    ft_bool observed = FT_FALSE;
    uintptr_t address = 0;
    std::thread worker([&]()
    {
        fault = 9;
        const auto *failed = slots::get_or_create();
        observed = !failed && !slots::get_existing() && slots::ready.load()
            && allocations == 1 && associations == 1 && frees == 1
            && item::destroyed.load() == 1;
        fault = 0;
        auto *local = slots::get_or_create();
        address = reinterpret_cast<uintptr_t>(local);
        observed = observed && local && slots::get_existing() == local && allocations == 2;
        return ;
    });
    worker.join();
    FT_ASSERT(observed);
    FT_ASSERT_EQ(2, item::created.load());
    FT_ASSERT_EQ(2, item::destroyed.load());
    FT_ASSERT_EQ(address, item::released.load());
    return (1);
}
