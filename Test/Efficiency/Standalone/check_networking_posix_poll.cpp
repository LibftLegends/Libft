#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Networking/networking.hpp"
#include <cerrno>
#include <cstdio>
#include <sys/socket.h>
#include <unistd.h>

static ft_bool check_small_wait(int32_t socket_descriptor)
{
    int32_t readable[] = {socket_descriptor, socket_descriptor};
    int32_t writable[] = {socket_descriptor, socket_descriptor};
    cma_set_alloc_limit(1U);
    const int32_t ready = nw_poll(readable, 2, writable, 2, 0);
    cma_set_alloc_limit(0U);
    if (ready != 1 || readable[0] != -1 || readable[1] != -1
        || writable[0] != socket_descriptor || writable[1] != socket_descriptor)
        return (FT_FALSE);
#if defined(__FreeBSD__)
    int32_t invalid = INT32_MAX;
    errno = 0;
    if (nw_poll(&invalid, 1, nullptr, 0, 0) != -1 || errno != EBADF
        || invalid != INT32_MAX)
        return (FT_FALSE);
#endif
    return (FT_TRUE);
}

static constexpr int32_t SOCKET_COUNT = 40;

#if defined(LIBFT_STANDALONE_POSIX_EVENT_LOOP)
static ft_bool check_event_loop(int32_t socket_descriptor, int32_t peer_descriptor)
{
    event_loop loop;
    if (event_loop_initialize(&loop) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    event_loop_ready_event event{};
    uint32_t count = 0;
    const uint32_t read_write = EVENT_LOOP_READY_READ | EVENT_LOOP_READY_WRITE;
    const ft_bool passed = loop.backend_descriptor < 0
        && event_loop_add_socket(&loop, socket_descriptor, FT_FALSE) == FT_ERR_SUCCESS
        && event_loop_wait(&loop, &event, 1, &count, 0) == FT_ERR_SUCCESS
        && count == 0U
        && event_loop_add_socket(&loop, socket_descriptor, FT_TRUE) == FT_ERR_SUCCESS
        && send(peer_descriptor, "e", 1U, 0) == 1
        && event_loop_wait(&loop, &event, 1, &count, 100) == FT_ERR_SUCCESS
        && count == 1U && event.file_descriptor == socket_descriptor
        && (event.ready_mask & read_write) == read_write;
    const int32_t destroyed = event_loop_destroy(&loop);
    if (passed && destroyed == FT_ERR_SUCCESS)
        std::puts("Native POSIX event-loop timeout and merged readiness checks passed");
    return (passed && destroyed == FT_ERR_SUCCESS);
}
#endif

static ft_bool check_large_wait(const int32_t (&sockets)[SOCKET_COUNT][2])
{
    int32_t readable[SOCKET_COUNT];
    int32_t writable[SOCKET_COUNT];
    int32_t index = 0;
    while (index < SOCKET_COUNT)
    {
        readable[index] = sockets[index][0];
        writable[index] = sockets[SOCKET_COUNT - index - 1][0];
        if (index % 2 == 0 && send(sockets[index][1], "x", 1U, 0) != 1)
            return (FT_FALSE);
        ++index;
    }
    cma_set_alloc_limit(1U);
    const int32_t limited = nw_poll(readable, SOCKET_COUNT, writable, SOCKET_COUNT, 0);
    const int32_t limited_error = errno;
    cma_set_alloc_limit(0U);
    if (limited != -1 || limited_error != ENOMEM
        || nw_poll(readable, SOCKET_COUNT, writable, SOCKET_COUNT, 0) != SOCKET_COUNT)
        return (FT_FALSE);
    index = 0;
    while (index < SOCKET_COUNT)
    {
        int32_t expected_readable = -1;
        if (index % 2 == 0)
            expected_readable = sockets[index][0];
        if (readable[index] != expected_readable
            || writable[index] != sockets[SOCKET_COUNT - index - 1][0])
            return (FT_FALSE);
        ++index;
    }
    return (FT_TRUE);
}

int main()
{
    int32_t sockets[SOCKET_COUNT][2];
    int32_t opened = 0;
    while (opened < SOCKET_COUNT && socketpair(AF_UNIX, SOCK_STREAM, 0, sockets[opened]) == 0)
        ++opened;
    ft_bool passed = opened == SOCKET_COUNT && check_small_wait(sockets[0][0])
        && check_large_wait(sockets);
#if defined(LIBFT_STANDALONE_POSIX_EVENT_LOOP)
    // The large test leaves the odd-numbered read descriptors empty.
    if (passed)
        passed = check_event_loop(sockets[1][0], sockets[1][1]);
#endif
    while (opened != 0)
    {
        --opened;
        close(sockets[opened][0]);
        close(sockets[opened][1]);
    }
    if (!passed)
    {
        std::fputs("POSIX poll readiness or allocation-limit check failed\n", stderr);
        return (1);
    }
    std::puts("Native POSIX poll passed duplicate, mixed readiness, and heap fallback checks");
    return (0);
}
