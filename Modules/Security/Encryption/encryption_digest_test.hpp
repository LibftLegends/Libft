#pragma once
#ifdef LIBFT_TEST_BUILD
namespace digest_probe
{
enum stage { idle, fetch, allocate, setup, update, finish, wrong_size, free_context, free_mac, limit };

struct trace
{
    static inline thread_local trace *active{};
    trace *previous;
    stage target;
    int32_t calls[limit]{};
    ft_bool consumed{};
    ft_bool wiped{};
    explicit trace(stage fault = idle) : previous(active), target(fault) { active = this; }
    ~trace() { active = previous; }
    trace(const trace &) = delete;
    trace &operator=(const trace &) = delete;
};

inline ft_bool visit(stage point)
{
    trace *log = trace::active;
    if (!log)
        return (FT_FALSE);
    ++log->calls[point];
    if (log->target != point || log->consumed)
        return (FT_FALSE);
    log->consumed = FT_TRUE;
    return (FT_TRUE);
}

template <typename Call>
auto invoke(stage point, Call call) -> decltype(call())
{
    if (visit(point))
        return {};
    return (call());
}

template <typename Result, typename Count>
Result terminal(Result result, Count *count)
{
    if (visit(finish))
        return {};
    if (result && *count && visit(wrong_size))
        --*count;
    return (result);
}

inline void observe(const uint8_t *digest)
{
    if (!trace::active || !trace::active->consumed)
        return ;
    trace::active->wiped = FT_TRUE;
    ft_size_t index = 0;
    while (index < 32U)
    {
        if (digest[index++] != 0U)
            trace::active->wiped = FT_FALSE;
    }
}
}
#endif
