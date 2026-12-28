#pragma once
#ifdef LIBFT_TEST_BUILD
#include "rng.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include <cstdint>
#include <random>

class pt_mutex;
pt_mutex *rng_engine_mutex_for_test();

struct rng_sampler_script
{
    int32_t poisson_calls = 0;
    int32_t gamma_calls = 0;
    int32_t single_calls = 0;
    int32_t pair_calls = 0;
    ft_size_t pair_size = 0;
    int64_t poisson = 0;
    float gamma = 0.0f;

    inline static thread_local rng_sampler_script *active = ft_nullptr;
    rng_sampler_script *previous = active;

    rng_sampler_script()
    {
        active = this;
    }

    ~rng_sampler_script()
    {
        active = previous;
    }
};

inline int64_t rng_test_poisson(std::poisson_distribution<int64_t> &distribution,
    std::mt19937 &engine)
{
    auto *script = rng_sampler_script::active;
    if (!script)
        return (distribution(engine));
    ++script->poisson_calls;
    return (script->poisson);
}

inline float rng_test_gamma(std::gamma_distribution<float> &distribution,
    std::mt19937 &engine)
{
    auto *script = rng_sampler_script::active;
    if (!script)
        return (distribution(engine));
    ++script->gamma_calls;
    return (script->gamma);
}
#endif
