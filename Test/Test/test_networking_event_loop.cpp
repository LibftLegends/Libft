#include "../test_internal.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/Networking/udp_socket.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <thread>

static int make_socket_pair(int descriptors[2])
{
    int listener;
    int client;
    int server;
    struct sockaddr_in address;
    socklen_t address_length;

    listener = nw_socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0)
        return (-1);
    ft_bzero(&address, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (nw_bind(listener, reinterpret_cast<const sockaddr *>(&address),
            sizeof(address)) != 0 || nw_listen(listener, 1) != 0)
    {
        nw_close(listener);
        return (-1);
    }
    address_length = sizeof(address);
    if (getsockname(listener, reinterpret_cast<sockaddr *>(&address),
            &address_length) != 0)
    {
        nw_close(listener);
        return (-1);
    }
    client = nw_socket(AF_INET, SOCK_STREAM, 0);
    if (client < 0 || nw_connect(client,
            reinterpret_cast<const sockaddr *>(&address),
            sizeof(address)) != 0)
    {
        if (client >= 0)
            nw_close(client);
        nw_close(listener);
        return (-1);
    }
    server = nw_accept(listener, ft_nullptr, ft_nullptr);
    nw_close(listener);
    if (server < 0)
    {
        nw_close(client);
        return (-1);
    }
    descriptors[0] = server;
    descriptors[1] = client;
    return (0);
}

static int make_pipe(int descriptors[2])
{
    return (make_socket_pair(descriptors));
}

static ft_bool wait_for_descriptor(event_loop *loop, int32_t file_descriptor,
    uint32_t ready_mask, uint32_t attempts)
{
    event_loop_ready_event event;
    uint32_t event_count;
    uint32_t attempt_index;

    attempt_index = 0U;
    while (attempt_index < attempts)
    {
        event_count = 0U;
        if (event_loop_wait(loop, &event, 1U, &event_count, 100)
            != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (event_count == 1U && event.file_descriptor == file_descriptor
            && (event.ready_mask & ready_mask) != 0U)
            return (FT_TRUE);
        std::this_thread::yield();
        attempt_index += 1U;
    }
    return (FT_FALSE);
}

static void close_pipe(int descriptors[2])
{
    nw_close(descriptors[0]);
    nw_close(descriptors[1]);
}

static int32_t consume_one_byte(int32_t file_descriptor)
{
    char value;

    return (static_cast<int32_t>(nw_recv(file_descriptor, &value, 1U, 0)));
}

static int write_test_descriptor(int descriptor, const char *value,
    size_t size)
{
    return (static_cast<int>(nw_send(descriptor, value, size, 0)));
}

static void close_socket_pair(int descriptors[2])
{
    close_pipe(descriptors);
}

static void close_one_socket(int descriptor)
{
    if (descriptor >= 0)
        (void)nw_close(descriptor);
}

static int32_t bind_udp_loopback(udp_socket &socket, struct sockaddr_in &address)
{
    SocketConfig configuration;
    if (configuration.initialize() != FT_ERR_SUCCESS)
        return (-1);
    configuration._type = SocketType::SERVER;
    configuration._protocol = IPPROTO_UDP;
    configuration._port = 0;
    if (socket.initialize() != FT_ERR_SUCCESS
        || socket.initialize(configuration) != FT_ERR_SUCCESS)
        return (-1);
    socklen_t address_length = sizeof(address);
    if (getsockname(socket.get_fd(), reinterpret_cast<sockaddr *>(&address),
            &address_length) != 0 || address.sin_family != AF_INET)
        return (-1);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    return (0);
}

FT_TEST(test_networking_udp_event_wait_ignores_other_ready_sockets)
{
    udp_socket socket;
    struct sockaddr_in address{};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    int32_t connection[2];
    FT_ASSERT_EQ(0, make_socket_pair(connection));
    event_loop loop;
    event_loop_init(&loop);
    const int32_t other_result = event_loop_add_interest(&loop, connection[0],
        EVENT_LOOP_INTEREST_READ);
    const int32_t write_result = event_loop_add_interest(&loop, socket.get_fd(),
        EVENT_LOOP_INTEREST_WRITE);
    const ssize_t other_sent = nw_send(connection[1], "x", 1, 0);
    const auto timeout_start = std::chrono::steady_clock::now();
    const int32_t idle_result = udp_event_loop_wait_read(&loop, socket, 60);
    const auto timeout_elapsed = std::chrono::steady_clock::now() - timeout_start;
    const int32_t sender = nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    ssize_t sent = -1;
    if (sender >= 0)
        sent = nw_sendto(sender, "y", 1, 0, reinterpret_cast<const sockaddr *>(&address),
            sizeof(address));
    char received_byte = '\0';
    const ssize_t received = udp_event_loop_receive(&loop, socket, &received_byte, 1, 0,
        ft_nullptr, ft_nullptr, 500);
    const int32_t writable = udp_event_loop_wait_write(&loop, socket, 500);
    event_loop_ready_event ready_events[2]{};
    uint32_t ready_count = 0U;
    const int32_t wait_result = event_loop_wait(&loop, ready_events, 2, &ready_count, 500);
    const uint32_t registration_count = loop.registration_count;
    event_loop_clear(&loop);
    close_socket_pair(connection);
    close_one_socket(sender);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, other_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, write_result);
    FT_ASSERT_EQ(1, other_sent);
    FT_ASSERT_EQ(0, idle_result);
    FT_ASSERT(timeout_elapsed >= std::chrono::milliseconds(40));
    FT_ASSERT_EQ(1, sent);
    FT_ASSERT_EQ(1, received);
    FT_ASSERT_EQ('y', received_byte);
    FT_ASSERT_EQ(1, writable);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wait_result);
    FT_ASSERT_EQ(2U, registration_count);
    FT_ASSERT_EQ(2U, ready_count);
    return (1);
}

FT_TEST(test_networking_udp_event_wait_can_be_interrupted)
{
    udp_socket socket;
    struct sockaddr_in address{};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop;
    event_loop_init(&loop);
    int32_t wait_result = -1;
    std::thread waiter([&]()
    {
        wait_result = udp_event_loop_wait_read(&loop, socket, 1500);
        return ;
    });
    ft_bool active = FT_FALSE;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(500);
    while (!active && std::chrono::steady_clock::now() < deadline)
    {
        if (event_loop_lock(&loop, ft_nullptr) == FT_ERR_SUCCESS)
        {
            active = loop.wait_active;
            event_loop_unlock(&loop, FT_TRUE);
        }
        if (!active)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    const auto interrupt_start = std::chrono::steady_clock::now();
    const int32_t interrupted = event_loop_interrupt(&loop);
    waiter.join();
    const auto interrupt_elapsed = std::chrono::steady_clock::now() - interrupt_start;
    event_loop_clear(&loop);

    FT_ASSERT(active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, interrupted);
    FT_ASSERT_EQ(0, wait_result);
    FT_ASSERT(interrupt_elapsed < std::chrono::milliseconds(800));
    return (1);
}

FT_TEST(test_networking_event_loop_add_socket_reports_allocation_failure)
{
    event_loop loop;
    int descriptors[2];
    int add_result;

    if (make_pipe(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    cma_set_alloc_limit(1);
    add_result = event_loop_add_socket(&loop, descriptors[0], FT_FALSE);
    cma_set_alloc_limit(0);
    if (add_result != FT_ERR_NO_MEMORY || loop.registration_count != 0U)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_remove_socket_sets_errno_when_missing)
{
    event_loop loop;
    int descriptors[2];

    if (make_pipe(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    if (event_loop_add_socket(&loop, descriptors[0], FT_FALSE) != FT_ERR_SUCCESS
        || event_loop_remove_socket(&loop, descriptors[1], FT_FALSE)
            != FT_ERR_INVALID_ARGUMENT
        || loop.read_count != 1 || loop.read_file_descriptors[0] != descriptors[0])
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_init_sets_up_thread_safety)
{
    event_loop loop;

    event_loop_init(&loop);
    if (!loop.thread_safe_enabled || loop.mutex == ft_nullptr
        || loop.wait_mutex == ft_nullptr || loop.wakeup_read_descriptor < 0
        || loop.wakeup_write_descriptor < 0)
    {
        event_loop_clear(&loop);
        return (0);
    }
    event_loop_clear(&loop);
    return (1);
}

FT_TEST(test_networking_event_loop_lock_and_unlock_reset_errno)
{
    event_loop loop;
    ft_bool lock_acquired;
    int lock_result;

    event_loop_init(&loop);
    lock_acquired = FT_FALSE;
    lock_result = event_loop_lock(&loop, &lock_acquired);
    if (lock_result != FT_ERR_SUCCESS || !lock_acquired)
    {
        event_loop_clear(&loop);
        return (0);
    }
    event_loop_unlock(&loop, lock_acquired);
    event_loop_clear(&loop);
    return (1);
}

FT_TEST(test_networking_event_loop_keeps_non_ready_registration)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    int descriptors[2];
    char value;

    if (make_pipe(descriptors) != 0)
    {
        std::fprintf(stderr, "event-loop non-ready: socket pair creation failed\n");
        return (0);
    }
    event_loop_init(&loop);
    if (event_loop_add_socket(&loop, descriptors[0], FT_FALSE) != FT_ERR_SUCCESS)
    {
        std::fprintf(stderr, "event-loop non-ready: registration failed fd=%d\n",
            descriptors[0]);
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_count = 0U;
    if (event_loop_wait(&loop, &event, 1U, &event_count, 0) != FT_ERR_SUCCESS
        || event_count != 0U || loop.read_count != 1
        || loop.read_file_descriptors[0] != descriptors[0]
        || write_test_descriptor(descriptors[1], "x", 1U) != 1)
    {
        std::fprintf(stderr, "event-loop non-ready: first wait/setup failed "
            "count=%u read_count=%d registered=%d\n", event_count,
            loop.read_count, descriptors[0]);
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_count = 0U;
    /* TCP delivery can be reported by the platform backend one scheduler
     * turn after send() returns.  Keep the assertion about the registration,
     * but give the backend a bounded opportunity to observe the payload. */
    if (event_loop_wait(&loop, &event, 1U, &event_count, 100) != FT_ERR_SUCCESS
        || event_count != 1U || event.file_descriptor != descriptors[0]
        || (event.ready_mask & EVENT_LOOP_READY_READ) == 0U)
    {
        std::fprintf(stderr, "event-loop non-ready: second wait failed count=%u "
            "fd=%d expected=%d mask=%u\n", event_count, event.file_descriptor,
            descriptors[0], event.ready_mask);
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    (void)value;
    (void)consume_one_byte(descriptors[0]);
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_merges_read_write_interest)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    int descriptors[2];

    if (make_socket_pair(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    if (event_loop_add_interest(&loop, descriptors[1],
        EVENT_LOOP_INTEREST_READ)
        != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_socket_pair(descriptors);
        return (0);
    }
    if (event_loop_add_interest(&loop, descriptors[1],
        EVENT_LOOP_INTEREST_WRITE)
        != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_socket_pair(descriptors);
        return (0);
    }
    event_count = 0U;
    if (event_loop_wait(&loop, &event, 1U, &event_count, 0)
        != FT_ERR_SUCCESS
        || event_count != 1U || event.file_descriptor != descriptors[1]
        || (event.ready_mask & EVENT_LOOP_READY_WRITE) == 0U)
    {
        event_loop_clear(&loop);
        close_socket_pair(descriptors);
        return (0);
    }
    event_loop_clear(&loop);
    close_socket_pair(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_updates_existing_interests_without_heap)
{
    int32_t descriptors[2];
    FT_ASSERT_EQ(0, make_socket_pair(descriptors));
    event_loop loop;
    const int32_t init_result = event_loop_initialize(&loop);
    if (init_result != FT_ERR_SUCCESS)
    {
        close_socket_pair(descriptors);
        return (0);
    }
    const int32_t first = event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_WRITE);
    const int32_t second = event_loop_add_interest(&loop, descriptors[1],
        EVENT_LOOP_INTEREST_READ);
    cma_set_alloc_limit(1);
    const int32_t merged = event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ);
    const ft_bool in_order = (loop.read_count == 2
        && loop.read_file_descriptors[0] == descriptors[0]
        && loop.read_file_descriptors[1] == descriptors[1]);
    const int32_t removed = event_loop_remove_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE);
    const ft_bool retained = (loop.registration_count == 1
        && loop.read_count == 1 && loop.write_count == 0
        && loop.read_file_descriptors[0] == descriptors[1]);
    cma_set_alloc_limit(0);
    event_loop_clear(&loop);
    close_socket_pair(descriptors);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, merged);
    FT_ASSERT(in_order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, removed);
    FT_ASSERT(retained);
    return (1);
}

#ifdef _WIN32
FT_TEST(test_networking_event_loop_runs_small_ready_set_without_heap)
{
    int32_t descriptors[2];
    FT_ASSERT_EQ(0, make_socket_pair(descriptors));
    event_loop loop;
    event_loop_init(&loop);
    const int32_t add_result = event_loop_add_interest(&loop, descriptors[1],
        EVENT_LOOP_INTEREST_WRITE);
    cma_set_alloc_limit(1);
    const int32_t ready = event_loop_run(&loop, 0);
    cma_set_alloc_limit(0);
    event_loop_clear(&loop);
    close_socket_pair(descriptors);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, add_result);
    FT_ASSERT_EQ(1, ready);
    return (1);
}

FT_TEST(test_networking_event_loop_recovers_after_large_snapshot_allocation_failure)
{
    constexpr uint32_t SOCKET_COUNT = 97U;
    event_loop loop;
    event_loop_init(&loop);
    int32_t descriptors[SOCKET_COUNT];
    uint32_t count = 0U;
    int32_t add_result = FT_ERR_SUCCESS;
    while (count < SOCKET_COUNT)
    {
        const int32_t descriptor = nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (descriptor < 0)
            break ;
        descriptors[count++] = descriptor;
        add_result = event_loop_add_interest(&loop, descriptor, EVENT_LOOP_INTEREST_WRITE);
        if (add_result != FT_ERR_SUCCESS)
            break ;
    }
    event_loop_ready_event ready[SOCKET_COUNT];
    uint32_t ready_count = 0U;
    cma_set_alloc_limit(1);
    const int32_t limited = event_loop_wait(&loop, ready, SOCKET_COUNT, &ready_count, 0);
    cma_set_alloc_limit(0);
    const int32_t recovered = event_loop_wait(&loop, ready, SOCKET_COUNT, &ready_count, 0);
    // The descriptor snapshot fits this limit. A second allocation for results does not.
    cma_set_alloc_limit(400U);
    const int32_t count_only = event_loop_run(&loop, 0);
    cma_set_alloc_limit(0U);
    event_loop_clear(&loop);
    const uint32_t opened = count;
    while (count > 0)
        nw_close(descriptors[--count]);
    FT_ASSERT_EQ(SOCKET_COUNT, opened);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, add_result);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, limited);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, recovered);
    FT_ASSERT_EQ(SOCKET_COUNT, ready_count);
    FT_ASSERT_EQ(static_cast<int32_t>(SOCKET_COUNT), count_only);
    return (1);
}
#endif

static constexpr int32_t WAIT_PENDING = INT32_MIN;

// Synchronize with publication under the loop lock. A completed wait can
// also end the handshake, for example when backend initialization fails.
static ft_bool await_active_wait(event_loop &loop, const std::atomic<int32_t> &result)
{
    while (result.load() == WAIT_PENDING)
    {
        if (event_loop_lock(&loop, ft_nullptr) == FT_ERR_SUCCESS)
        {
            const ft_bool active = loop.wait_active;

            event_loop_unlock(&loop, FT_TRUE);
            if (active)
                return (FT_TRUE);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return (FT_FALSE);
}

FT_TEST(test_networking_event_loop_interrupt_wakes_waiter)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    std::atomic<int32_t> wait_result;
    std::thread waiter;

    event_loop_init(&loop);
    wait_result.store(WAIT_PENDING);
    waiter = std::thread([&loop, &event, &event_count, &wait_result]()
    {
        event_count = 0U;
        wait_result.store(event_loop_wait(&loop, &event, 1U, &event_count, -1));
        return ;
    });
    const ft_bool active = await_active_wait(loop, wait_result);
    if (!active || event_loop_interrupt(&loop) != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        waiter.join();
        return (0);
    }
    waiter.join();
    event_loop_clear(&loop);
    if (wait_result.load() != FT_ERR_SUCCESS || event_count != 0U)
        return (0);
    return (1);
}

#ifdef _WIN32
static int32_t test_event_loop_interrupt_wait(int32_t timeout)
{
    event_loop loop;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    constexpr int32_t STILL_WAITING = -1;
    std::atomic<int32_t> result(STILL_WAITING);
    uint32_t event_count = 0;
    std::thread waiter([&]()
    {
        event_loop_ready_event event;
        result.store(event_loop_wait(&loop, &event, 1, &event_count, timeout));
        return ;
    });
    // Make the observation longer than the previous Windows 50 ms polling interval.
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    const int32_t prior_result = result.load();
    const auto interrupt_time = std::chrono::steady_clock::now();
    const int32_t interrupt_result = event_loop_interrupt(&loop);
    waiter.join();
    const auto elapsed = std::chrono::steady_clock::now() - interrupt_time;
    event_loop_destroy(&loop);

    FT_ASSERT_EQ(STILL_WAITING, prior_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, interrupt_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.load());
    FT_ASSERT_EQ(0, event_count);
    FT_ASSERT(elapsed < std::chrono::milliseconds(500));
    return (1);
}

FT_TEST(test_networking_event_loop_windows_interrupt_breaks_finite_wait)
{
    return (test_event_loop_interrupt_wait(1500));
}

FT_TEST(test_networking_event_loop_windows_interrupt_breaks_indefinite_wait)
{
    return (test_event_loop_interrupt_wait(-1));
}

FT_TEST(test_networking_event_loop_windows_full_read_set_keeps_tail_and_wake_socket)
{
    int32_t connection[2];
    FT_ASSERT_EQ(0, make_socket_pair(connection));
    event_loop loop;
    event_loop_init(&loop);
    int32_t idle_sockets[FD_SETSIZE];
    int32_t opened = 0;
    int32_t add_result = FT_ERR_SUCCESS;
    while (opened < FD_SETSIZE)
    {
        const int32_t descriptor = nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (descriptor < 0)
            break ;
        idle_sockets[opened++] = descriptor;
        add_result = event_loop_add_interest(&loop, descriptor, EVENT_LOOP_INTEREST_READ);
        if (add_result != FT_ERR_SUCCESS)
            break ;
    }
    const int32_t tail_result = event_loop_add_interest(&loop, connection[0],
        EVENT_LOOP_INTEREST_READ);
    const ssize_t sent = nw_send(connection[1], "x", 1, 0);
    event_loop_ready_event event{};
    uint32_t ready_count = 0;
    const int32_t read_result = event_loop_wait(&loop, &event, 1, &ready_count, 500);
    if (ready_count == 1 && event.file_descriptor == connection[0])
        consume_one_byte(connection[0]);

    std::atomic<int32_t> result(-1);
    uint32_t wake_count = 0;
    std::thread waiter([&]()
    {
        event_loop_ready_event wake_event;
        result.store(event_loop_wait(&loop, &wake_event, 1, &wake_count, 1500));
        return ;
    });
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    const int32_t prior_result = result.load();
    const auto interrupt_time = std::chrono::steady_clock::now();
    const int32_t interrupted = event_loop_interrupt(&loop);
    waiter.join();
    const auto elapsed = std::chrono::steady_clock::now() - interrupt_time;

    event_loop_clear(&loop);
    close_socket_pair(connection);
    const int32_t socket_count = opened;
    while (opened > 0)
        nw_close(idle_sockets[--opened]);

    FT_ASSERT_EQ(FD_SETSIZE, socket_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, add_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tail_result);
    FT_ASSERT_EQ(1, sent);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, read_result);
    FT_ASSERT_EQ(1, ready_count);
    FT_ASSERT_EQ(connection[0], event.file_descriptor);
    FT_ASSERT((event.ready_mask & EVENT_LOOP_READY_READ) != 0);
    FT_ASSERT_EQ(-1, prior_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, interrupted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.load());
    FT_ASSERT_EQ(0, wake_count);
    FT_ASSERT(elapsed < std::chrono::milliseconds(500));
    return (1);
}

FT_TEST(test_networking_event_loop_windows_standard_read_set_needs_no_heap)
{
    constexpr uint32_t SOCKET_COUNT = 64U;
    int32_t connection[2];
    FT_ASSERT_EQ(0, make_socket_pair(connection));
    event_loop loop;
    event_loop_init(&loop);
    int32_t idle_sockets[SOCKET_COUNT - 1U];
    uint32_t opened = 0U;
    int32_t add_result = FT_ERR_SUCCESS;
    while (opened < SOCKET_COUNT - 1U)
    {
        const int32_t descriptor = nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (descriptor < 0)
            break ;
        idle_sockets[opened++] = descriptor;
        add_result = event_loop_add_interest(&loop, descriptor, EVENT_LOOP_INTEREST_READ);
        if (add_result != FT_ERR_SUCCESS)
            break ;
    }
    const int32_t tail_result = event_loop_add_interest(&loop, connection[0],
        EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE);
    const ssize_t sent = nw_send(connection[1], "x", 1U, 0);
    int32_t readable_descriptor = connection[0];
    const int32_t readable = nw_poll(&readable_descriptor, 1, ft_nullptr, 0, 500);
    event_loop_ready_event event{};
    uint32_t ready_count = 0U;
    cma_set_alloc_limit(1U);
    const int32_t wait_result = event_loop_wait(&loop, &event, 1U, &ready_count, 100);
    const int32_t counted = event_loop_run(&loop, 100);
    cma_set_alloc_limit(0U);
    const int32_t ready_descriptor = connection[0];
    event_loop_clear(&loop);
    close_socket_pair(connection);
    const uint32_t opened_count = opened;
    while (opened > 0U)
        nw_close(idle_sockets[--opened]);

    FT_ASSERT_EQ(SOCKET_COUNT - 1U, opened_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, add_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tail_result);
    FT_ASSERT_EQ(1, sent);
    FT_ASSERT_EQ(1, readable);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, wait_result);
    FT_ASSERT_EQ(1U, ready_count);
    FT_ASSERT_EQ(1, counted);
    FT_ASSERT_EQ(ready_descriptor, event.file_descriptor);
    FT_ASSERT_EQ(EVENT_LOOP_READY_READ | EVENT_LOOP_READY_WRITE, event.ready_mask);
    return (1);
}

FT_TEST(test_networking_event_loop_windows_96_combined_interests_need_no_heap)
{
    constexpr uint32_t SOCKET_COUNT = 96U;
    event_loop loop;
    event_loop_init(&loop);
    int32_t descriptors[SOCKET_COUNT];
    uint32_t count = 0U;
    int32_t add_result = FT_ERR_SUCCESS;
    while (count < SOCKET_COUNT)
    {
        const int32_t descriptor = nw_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (descriptor < 0)
            break ;
        descriptors[count++] = descriptor;
        add_result = event_loop_add_interest(&loop, descriptor,
            EVENT_LOOP_INTEREST_READ | EVENT_LOOP_INTEREST_WRITE);
        if (add_result != FT_ERR_SUCCESS)
            break ;
    }
    cma_set_alloc_limit(1U);
    const int32_t ready = event_loop_run(&loop, 0);
    cma_set_alloc_limit(0U);
    event_loop_clear(&loop);
    const uint32_t opened = count;
    while (count > 0U)
        nw_close(descriptors[--count]);
    FT_ASSERT_EQ(SOCKET_COUNT, opened);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, add_result);
    FT_ASSERT_EQ(static_cast<int32_t>(SOCKET_COUNT), ready);
    return (1);
}
#endif

FT_TEST(test_networking_event_loop_add_while_waiting_wakes_and_reports)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    std::atomic<int32_t> wait_result;
    std::atomic<uint32_t> observed_count;
    std::thread waiter;
    int descriptors[2];
    char value;

    if (make_pipe(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    wait_result.store(WAIT_PENDING);
    observed_count.store(0U);
    waiter = std::thread([&loop, &event, &event_count, &wait_result,
        &observed_count]()
    {
        uint32_t wait_attempt_index;
        int32_t result_code;

        wait_attempt_index = 0U;
        result_code = FT_ERR_SUCCESS;
        event_count = 0U;
        while (wait_attempt_index < 100U)
        {
            result_code = event_loop_wait(&loop, &event, 1U, &event_count,
                -1);
            if (result_code != FT_ERR_SUCCESS || event_count != 0U)
                break ;
            wait_attempt_index += 1U;
        }
        wait_result.store(result_code);
        observed_count.store(event_count);
        return ;
    });
    const ft_bool active = await_active_wait(loop, wait_result);
    if (!active || event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS
        || write_test_descriptor(descriptors[1], "x", 1U) != 1)
    {
        std::fprintf(stderr, "event-loop add/write failed: read=%d write=%d\\n",
            loop.read_count, loop.write_count);
        (void)event_loop_interrupt(&loop);
        waiter.join();
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    waiter.join();
    if (wait_result.load() != FT_ERR_SUCCESS || observed_count.load() != 1U
        || event.file_descriptor != descriptors[0]
        || (event.ready_mask & EVENT_LOOP_READY_READ) == 0U)
    {
        std::fprintf(stderr, "event-loop wake result=%d count=%u fd=%d expected=%d mask=%u\\n",
            wait_result.load(), observed_count.load(), event.file_descriptor,
            descriptors[0], event.ready_mask);
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    (void)value;
    (void)consume_one_byte(descriptors[0]);
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_remove_while_waiting_is_safe)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    std::atomic<int32_t> wait_result;
    std::thread waiter;
    int descriptors[2];

    if (make_pipe(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    if (event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    wait_result.store(WAIT_PENDING);
    waiter = std::thread([&loop, &event, &event_count, &wait_result]()
    {
        event_count = 0U;
        wait_result.store(event_loop_wait(&loop, &event, 1U, &event_count,
            -1));
        return ;
    });
    const ft_bool active = await_active_wait(loop, wait_result);
    if (!active || event_loop_remove_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS)
    {
        (void)event_loop_interrupt(&loop);
        waiter.join();
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    (void)event_loop_interrupt(&loop);
    waiter.join();
    if (wait_result.load() != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_count = 0U;
    if (event_loop_wait(&loop, &event, 1U, &event_count, 0)
        != FT_ERR_SUCCESS || event_count != 0U)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_destroy_wakes_waiter)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    std::atomic<int32_t> wait_result;
    std::thread waiter;

    event_loop_init(&loop);
    wait_result.store(WAIT_PENDING);
    waiter = std::thread([&loop, &event, &event_count, &wait_result]()
    {
        event_count = 0U;
        wait_result.store(event_loop_wait(&loop, &event, 1U, &event_count,
            -1));
        return ;
    });
    const ft_bool active = await_active_wait(loop, wait_result);
    event_loop_clear(&loop);
    waiter.join();
    if (!active || wait_result.load() != FT_ERR_INVALID_STATE)
        return (0);
    return (1);
}

FT_TEST(test_networking_event_loop_repeated_waits_keep_registration)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    int descriptors[2];
    char value;

    if (make_pipe(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    if (event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    if (write_test_descriptor(descriptors[1], "a", 1U) != 1
        || wait_for_descriptor(&loop, descriptors[0], EVENT_LOOP_READY_READ,
            10U) == FT_FALSE)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    (void)value;
    (void)consume_one_byte(descriptors[0]);
    if (write_test_descriptor(descriptors[1], "b", 1U) != 1
        || wait_for_descriptor(&loop, descriptors[0], EVENT_LOOP_READY_READ,
            10U) == FT_FALSE)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    (void)value;
    (void)consume_one_byte(descriptors[0]);
    event_count = 0U;
    if (event_loop_remove_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS
        || event_loop_wait(&loop, &event, 1U, &event_count, 0)
            != FT_ERR_SUCCESS || event_count != 0U)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    event_loop_clear(&loop);
    close_pipe(descriptors);
    return (1);
}

FT_TEST(test_networking_event_loop_finite_timeout_is_honoured)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    std::chrono::steady_clock::time_point start_time;
    std::chrono::steady_clock::time_point finish_time;
    int64_t elapsed_milliseconds;

    event_loop_init(&loop);
    start_time = std::chrono::steady_clock::now();
    event_count = 0U;
    if (event_loop_wait(&loop, &event, 1U, &event_count, 20)
        != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        return (0);
    }
    finish_time = std::chrono::steady_clock::now();
    elapsed_milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(
        finish_time - start_time).count();
    event_loop_clear(&loop);
    if (event_count != 0U || elapsed_milliseconds < 10
        || elapsed_milliseconds > 500)
        return (0);
    return (1);
}

FT_TEST(test_networking_event_loop_second_waiter_is_rejected)
{
    event_loop loop;
    event_loop_ready_event first_event;
    event_loop_ready_event second_event;
    uint32_t first_event_count;
    uint32_t second_event_count;
    std::atomic<int32_t> first_result;
    std::thread waiter;

    event_loop_init(&loop);
    first_result.store(WAIT_PENDING);
    waiter = std::thread([&loop, &first_event, &first_event_count,
        &first_result]()
    {
        first_event_count = 0U;
        first_result.store(event_loop_wait(&loop, &first_event, 1U,
            &first_event_count, -1));
        return ;
    });
    const ft_bool active = await_active_wait(loop, first_result);
    second_event_count = 0U;
    if (!active || event_loop_wait(&loop, &second_event, 1U, &second_event_count, 0)
        != FT_ERR_THREAD_BUSY)
    {
        (void)event_loop_interrupt(&loop);
        waiter.join();
        event_loop_clear(&loop);
        return (0);
    }
    (void)event_loop_interrupt(&loop);
    waiter.join();
    event_loop_clear(&loop);
    if (first_result.load() != FT_ERR_SUCCESS)
        return (0);
    return (1);
}

FT_TEST(test_networking_event_loop_peer_close_reports_error_or_hangup)
{
    event_loop loop;
    event_loop_ready_event event;
    uint32_t event_count;
    int descriptors[2];

    if (make_socket_pair(descriptors) != 0)
        return (0);
    event_loop_init(&loop);
    if (event_loop_add_interest(&loop, descriptors[0],
        EVENT_LOOP_INTEREST_READ) != FT_ERR_SUCCESS)
    {
        event_loop_clear(&loop);
        close_pipe(descriptors);
        return (0);
    }
    close_one_socket(descriptors[1]);
    descriptors[1] = -1;
    event_count = 0U;
    if (event_loop_wait(&loop, &event, 1U, &event_count, 100)
        != FT_ERR_SUCCESS || event_count != 1U
        || event.file_descriptor != descriptors[0]
        || (event.ready_mask & (EVENT_LOOP_READY_ERROR
            | EVENT_LOOP_READY_HANGUP)) == 0U)
    {
        event_loop_clear(&loop);
        close_one_socket(descriptors[0]);
        return (0);
    }
    event_loop_clear(&loop);
    close_one_socket(descriptors[0]);
    return (1);
}

#include "../../Modules/PThread/pthread_internal.hpp"

// NED-E01
FT_TEST(test_networking_loop_initialize_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_initialize(ft_nullptr));
    return (1);
}

// NED-E02
FT_TEST(test_networking_loop_destroy_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_destroy(ft_nullptr));
    return (1);
}

// NED-E09
FT_TEST(test_networking_loop_interrupt_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_interrupt(ft_nullptr));
    return (1);
}

// NED-E10
FT_TEST(test_networking_loop_prepare_thread_safety_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_prepare_thread_safety(ft_nullptr));
    return (1);
}

// NED-E11
FT_TEST(test_networking_loop_lock_null)
{
    ft_bool acquired = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// NED-E03
FT_TEST(test_networking_loop_first_mutex_failure)
{
    event_loop loop = {};
    pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, event_loop_initialize(&loop));
    FT_ASSERT(loop.mutex == ft_nullptr && loop.wait_mutex == ft_nullptr);
    FT_ASSERT(loop.registrations == ft_nullptr && loop.backend_events == ft_nullptr);
    FT_ASSERT_EQ(-1, loop.backend_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_read_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_write_descriptor);
    return (1);
}

// NED-E04
FT_TEST(test_networking_loop_repeat_destroy)
{
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    FT_ASSERT(loop.mutex == ft_nullptr && loop.wait_mutex == ft_nullptr);
    FT_ASSERT(loop.registrations == ft_nullptr && loop.backend_events == ft_nullptr);
    FT_ASSERT_EQ(-1, loop.backend_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_read_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_write_descriptor);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    FT_ASSERT(loop.mutex == ft_nullptr && loop.wait_mutex == ft_nullptr);
    FT_ASSERT(loop.registrations == ft_nullptr && loop.backend_events == ft_nullptr);
    FT_ASSERT_EQ(-1, loop.backend_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_read_descriptor);
    FT_ASSERT_EQ(-1, loop.wakeup_write_descriptor);
    return (1);
}

// NED-E05
FT_TEST(test_networking_loop_empty_interest)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_add_interest(&loop, socket.get_fd(), EVENT_LOOP_INTEREST_READ));
    const auto before = loop.registrations[0];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_add_interest(&loop, socket.get_fd(), 0U));
    FT_ASSERT_EQ(1U, loop.registration_count);
    FT_ASSERT_EQ(before.interest_mask, loop.registrations[0].interest_mask);
    FT_ASSERT_EQ(before.file_descriptor, loop.registrations[0].file_descriptor);
    FT_ASSERT_EQ(before.generation, loop.registrations[0].generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E06
FT_TEST(test_networking_loop_unknown_remove_interest)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_add_interest(&loop, socket.get_fd(), EVENT_LOOP_INTEREST_READ));
    const auto before = loop.registrations[0];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_remove_interest(&loop, socket.get_fd(), 0x80000000U));
    FT_ASSERT_EQ(1U, loop.registration_count);
    FT_ASSERT_EQ(before.interest_mask, loop.registrations[0].interest_mask);
    FT_ASSERT_EQ(before.file_descriptor, loop.registrations[0].file_descriptor);
    FT_ASSERT_EQ(before.generation, loop.registrations[0].generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E18
FT_TEST(test_networking_loop_unknown_add_interest)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_add_interest(&loop, socket.get_fd(), EVENT_LOOP_INTEREST_READ));
    const auto before = loop.registrations[0];
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_add_interest(&loop, socket.get_fd(), 0x80000000U));
    FT_ASSERT_EQ(1U, loop.registration_count);
    FT_ASSERT_EQ(before.interest_mask, loop.registrations[0].interest_mask);
    FT_ASSERT_EQ(before.file_descriptor, loop.registrations[0].file_descriptor);
    FT_ASSERT_EQ(before.generation, loop.registrations[0].generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E07
FT_TEST(test_networking_loop_null_count)
{
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    event_loop_ready_event event = {23, 45U, 67};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_wait(&loop, &event, 1U, ft_nullptr, 0));
    FT_ASSERT_EQ(23, event.file_descriptor);
    FT_ASSERT_EQ(45U, event.ready_mask);
    FT_ASSERT_EQ(67, event.error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E08
FT_TEST(test_networking_loop_negative_timeout)
{
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    event_loop_ready_event event = {23, 45U, 67};
    uint32_t count = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, event_loop_wait(&loop, &event, 1U, &count, -2));
    FT_ASSERT_EQ(99U, count);
    FT_ASSERT_EQ(23, event.file_descriptor);
    FT_ASSERT_EQ(45U, event.ready_mask);
    FT_ASSERT_EQ(67, event.error_code);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E12
FT_TEST(test_networking_loop_udp_null_read)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    FT_ASSERT_EQ(-1, udp_event_loop_wait_read(ft_nullptr, socket, 0));
    return (1);
}

// NED-E13
FT_TEST(test_networking_loop_udp_null_write)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    FT_ASSERT_EQ(-1, udp_event_loop_wait_write(ft_nullptr, socket, 0));
    return (1);
}

// NED-E14
FT_TEST(test_networking_loop_udp_null_buffer_send)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    socklen_t length = sizeof(address);
    FT_ASSERT_EQ(-1, udp_event_loop_send(&loop, socket, ft_nullptr, 1U, 0,
        reinterpret_cast<sockaddr *>(&address), length, 0));
    FT_ASSERT_EQ(sizeof(address), length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}

// NED-E15
FT_TEST(test_networking_loop_udp_null_buffer_receive)
{
    udp_socket socket;
    sockaddr_in address = {};
    FT_ASSERT_EQ(0, bind_udp_loopback(socket, address));
    event_loop loop = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_initialize(&loop));
    socklen_t length = sizeof(address);
    FT_ASSERT_EQ(-1, udp_event_loop_receive(&loop, socket, ft_nullptr, 1U, 0,
        reinterpret_cast<sockaddr *>(&address), &length, 0));
    FT_ASSERT_EQ(sizeof(address), length);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event_loop_destroy(&loop));
    return (1);
}
