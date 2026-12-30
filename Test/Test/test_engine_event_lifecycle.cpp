#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Event/event.hpp"

static int32_t count_event(void *context, const ft_event &) noexcept
{
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_engine_event_lifecycle_destroy_reinitialize_discards_work_and_handlers)
{
    ft_event_queue queue;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, queue._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, queue._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.subscribe(1U, count_event, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 2U, 3U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, queue._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.initialize());
    FT_ASSERT_EQ(0U, queue.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, queue.dispatch());
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

FT_TEST(test_engine_event_lifecycle_move_live_replaces_destination_and_self_move)
{
    ft_event_queue source;
    ft_event_queue destination;
    uint32_t first = 0U;
    uint32_t second = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.subscribe(1U, count_event, &first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.subscribe(1U, count_event, &second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.post({1U, 0U, 0U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(1U, destination.pending());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.dispatch());
    FT_ASSERT_EQ(1U, first);
    FT_ASSERT_EQ(0U, second);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(0U, source.pending());
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unsubscribe(1U, count_event, &first));
    return (1);
}

FT_TEST(test_engine_event_lifecycle_move_destroyed_source)
{
    ft_event_queue source;
    ft_event_queue destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.post({1U, 2U, 3U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(0U, destination.pending());
    return (1);
}

FT_TEST(test_engine_event_post_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.post({});
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_subscribe_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.subscribe(0U, nullptr, nullptr);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_unsubscribe_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.unsubscribe(0U, nullptr, nullptr);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_dispatch_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.dispatch();
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_pending_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.pending();
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            (void)queue.move(queue);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_post_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            if (queue.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)queue.post({});
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_subscribe_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            if (queue.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)queue.subscribe(0U, nullptr, nullptr);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_unsubscribe_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            if (queue.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)queue.unsubscribe(0U, nullptr, nullptr);
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_dispatch_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            if (queue.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)queue.dispatch();
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_pending_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            if (queue.destroy() != FT_ERR_SUCCESS)
                return ;
            (void)queue.pending();
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            (void)queue.initialize();
            return ;
        }));
    return (1);
}

FT_TEST(test_engine_event_post_moved_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_event_queue>(
        [](ft_event_queue &queue)
        {
            if (queue.initialize() != FT_ERR_SUCCESS)
                return ;
            ft_event_queue destination;

            if (destination.move(queue) != FT_ERR_SUCCESS)
                return ;
            (void)queue.post({});
            return ;
        }));
    return (1);
}
