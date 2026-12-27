#pragma once
#include "../../Modules/RNG/rng_internal.hpp"
#include "../../Modules/RNG/rng_sampler_test_hooks.hpp"

namespace
{
struct engine_snapshot
{
    std::mt19937 previous = g_random_engine;
    ft_bool seeded = g_random_engine_seeded.load();
    pt_mutex *mutex = rng_engine_mutex_for_test();

    ~engine_snapshot()
    {
        if (!mutex && rng_engine_mutex_for_test())
            (void)rng_disable_random_engine_thread_safety();
        g_random_engine = previous;
        g_random_engine_seeded.store(seeded);
    }
};

inline int32_t expected_integer(std::mt19937 &engine)
{
    std::uniform_int_distribution<int32_t> draw(0, INT32_MAX);
    return (draw(engine));
}

}
