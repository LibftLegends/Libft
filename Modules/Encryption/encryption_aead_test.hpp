#pragma once
#ifdef LIBFT_TEST_BUILD
namespace aead_probe
{
enum stage
{
    idle, allocate, copy, reset, configure, select_mode, iv_size, install,
    aad, payload, finish, read_tag, write_tag, partial, short_count, release, free_context, limit
};

struct trace
{
    static inline thread_local trace *current{};
    trace *previous;
    stage target;
    int32_t calls[limit]{};
    int32_t releases{};
    ft_bool consumed{};

    explicit trace(stage fault = idle) : previous(current), target(fault) { current = this; }
    ~trace() { current = previous; }
    trace(const trace &) = delete;
    trace &operator=(const trace &) = delete;
};

inline ft_bool visit(stage point)
{
    trace *log = trace::current;
    if (!log)
        return (FT_FALSE);
    ++log->calls[point];
    if (point == release || point == free_context)
    {
        if (log->releases < 1000)
        {
            log->releases *= 10;
            if (point == release)
                log->releases += 1;
            else
                log->releases += 2;
        }
    }
    if (point != log->target || log->consumed)
        return (FT_FALSE);
    log->consumed = FT_TRUE;
    return (FT_TRUE);
}
}
#endif
