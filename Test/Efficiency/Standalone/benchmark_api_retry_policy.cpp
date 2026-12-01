#include "../../../Modules/API/api_http_internal.hpp"
#include <chrono>
#include <cstdio>

static int32_t benchmark_attempt_settings(ft_bool use_snapshot)
{
    constexpr int32_t ITERATIONS = 1000000;
    api_retry_policy policy;
    if (policy.initialize() != FT_ERR_SUCCESS
        || policy.enable_thread_safety() != FT_ERR_SUCCESS)
        return (1);
    policy.set_max_attempts(4);
    policy.set_initial_delay_ms(10);
    policy.set_max_delay_ms(100);
    policy.set_backoff_multiplier(3);
    const auto start = std::chrono::steady_clock::now();
    int64_t total = 0;
    int32_t iteration = 0;
    while (iteration < ITERATIONS)
    {
        if (use_snapshot)
        {
            const api_retry_attempt_settings settings = api_retry_get_attempt_settings(&policy);
            total += settings.max_attempts + settings.initial_delay + settings.max_delay
                + settings.multiplier;
        }
        else
        {
            total += policy.get_max_attempts();
            total += policy.get_initial_delay_ms();
            total += policy.get_max_delay_ms();
            total += policy.get_backoff_multiplier();
        }
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (total != static_cast<int64_t>(ITERATIONS) * 117)
        return (1);
    const double nanoseconds = std::chrono::duration<double, std::nano>(elapsed).count();
    std::printf("retry attempt settings ns/read=%.3f\n", nanoseconds / ITERATIONS);
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--snapshot") == 0)
        return (benchmark_attempt_settings(FT_TRUE));
    if (argument_count == 2 && ft_strcmp(arguments[1], "--getters") == 0)
        return (benchmark_attempt_settings(FT_FALSE));
    if (argument_count != 1)
        return (1);
    constexpr int32_t ITERATIONS = 1000000;
    api_retry_policy policy;
    if (policy.initialize() != FT_ERR_SUCCESS)
        return (1);
    policy.set_initial_delay_ms(10);
    policy.set_max_delay_ms(100);
    policy.set_backoff_multiplier(2);
    policy.set_circuit_breaker_threshold(6);
    const auto start = std::chrono::steady_clock::now();
    int64_t total = 0;
    int32_t iteration = 0;
    while (iteration < ITERATIONS)
    {
        policy.set_max_attempts(iteration);
        total += policy.get_max_attempts();
        total += policy.get_initial_delay_ms();
        total += policy.get_max_delay_ms();
        total += policy.get_backoff_multiplier();
        total += policy.get_circuit_breaker_threshold();
        ++iteration;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (total != static_cast<int64_t>(ITERATIONS) * (ITERATIONS - 1) / 2
        + static_cast<int64_t>(ITERATIONS) * 118)
        return (1);
    const double microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::printf("api_retry_policy us/op=%.5f\n", microseconds / ITERATIONS);
    return (0);
}
