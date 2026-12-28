#pragma once
#ifdef LIBFT_TEST_BUILD
#include "../../Numerics/RNG/rng.hpp"
#include "../../Core/Errno/errno.hpp"
namespace encryption_file_probe
{
struct trace
{
    static inline thread_local trace *active{};
    trace *previous;
    int32_t calls{};
    int32_t fail_on{};
    int32_t closes{};
    ft_bool fail_close{};
    ft_size_t wiped[2]{};
    int32_t count{};

    explicit trace(int32_t fail = 0) : previous(active), fail_on(fail) { active = this; }
    ~trace() { active = previous; }
    trace(const trace &) = delete;
    trace &operator=(const trace &) = delete;
};

inline int32_t entropy(uint8_t *bytes, ft_size_t length)
{
    trace *log = trace::active;
    if (!log)
        return (rng_secure_bytes(bytes, length));
    ++log->calls;
    ft_size_t index = 0;
    while (index < length)
    {
        bytes[index] = 2U;
        if (log->calls == 1)
        {
            bytes[index] = 255U;
            if (index < 5U)
                bytes[index] = 1U;
        }
        ++index;
    }
    if (log->fail_on == log->calls)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

inline void observe(const void *buffer, ft_size_t length)
{
    trace *log = trace::active;
    if (!log || log->count >= 2)
        return ;
    const auto *bytes = static_cast<const uint8_t *>(buffer);
    ft_size_t index = 0;
    while (index < length)
    {
        if (bytes[index++] != 0U)
            return ;
    }
    log->wiped[log->count++] = length;
}

inline int32_t closed(int32_t status)
{
    if (trace::active && status == FT_ERR_SUCCESS)
    {
        ++trace::active->closes;
        if (trace::active->fail_close)
            return (FT_ERR_IO);
    }
    return (status);
}
}
#endif
