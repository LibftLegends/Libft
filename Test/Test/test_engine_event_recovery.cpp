#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Event/event.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

static int32_t receive_event(void *context, const ft_event &) noexcept
{
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

static int32_t receive_ten(void *context, const ft_event &) noexcept
{
    *static_cast<uint32_t *>(context) += 10U;
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_event_dispatch_moved_aborts)
{
    ft_event_queue queue;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    ft_event_queue owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(queue));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)queue.dispatch();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_event_pending_moved_aborts)
{
    ft_event_queue queue;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    ft_event_queue owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(queue));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)queue.pending();
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_event_subscribe_moved_aborts)
{
    ft_event_queue queue;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    ft_event_queue owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(queue));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)queue.subscribe(1U, nullptr, nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_event_unsubscribe_moved_aborts)
{
    ft_event_queue queue;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    ft_event_queue owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(queue));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)queue.unsubscribe(1U, nullptr, nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_event_distinct_handlers)
{
    ft_event_queue queue;
    uint32_t received = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, receive_event, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, receive_ten, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, UINT64_MAX, UINT64_MAX}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(11U, received);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, receive_ten, &received));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.unsubscribe(1U, receive_ten, &received));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(12U, received);
    return (1);
}

FT_TEST(test_engine_event_handler_identity_includes_context_and_type)
{
    ft_event_queue queue;
    uint32_t first = 0U;
    uint32_t second = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, receive_event, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, receive_event, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(2U, receive_event, &first));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.unsubscribe(2U, receive_event, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(1U, first);
    FT_ASSERT_EQ(1U, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.unsubscribe(1U, receive_event, &first));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, queue.unsubscribe(1U, receive_event, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(1U, first);
    FT_ASSERT_EQ(2U, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({2U, 0, 0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(2U, first);
    FT_ASSERT_EQ(2U, second);
    return (1);
}
