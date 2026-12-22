#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Logger/logger.hpp"

FT_TEST(test_logger_receiver_log_g_01u_set_global)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_global();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_01d_set_global)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_global();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_02u_set_level)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_level(LOG_LEVEL_INFO);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_02d_set_level)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_level(LOG_LEVEL_INFO);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_03u_set_file)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_file("build_logs/guard.log", 1024);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_03d_set_file)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_file("build_logs/guard.log", 1024);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_04u_set_rotation)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_rotation(1024, 2, 60);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_04d_set_rotation)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_rotation(1024, 2, 60);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_05u_get_rotation)
{
    ft_logger owner;
    ft_size_t size = 0;
    ft_size_t retention = 0;
    uint32_t age = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_rotation(&size, &retention, &age);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_05d_get_rotation)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_size_t size = 0;
    ft_size_t retention = 0;
    uint32_t age = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_rotation(&size, &retention, &age);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_06u_add_sink)
{
    ft_logger owner;
    t_log_sink sink = [](const char *, void *) -> int32_t { return (FT_ERR_SUCCESS); };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_sink(sink, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_06d_add_sink)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    t_log_sink sink = [](const char *, void *) -> int32_t { return (FT_ERR_SUCCESS); };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_sink(sink, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_07u_remove_sink)
{
    ft_logger owner;
    t_log_sink sink = [](const char *, void *) -> int32_t { return (FT_ERR_SUCCESS); };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_sink(sink, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_07d_remove_sink)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    t_log_sink sink = [](const char *, void *) -> int32_t { return (FT_ERR_SUCCESS); };

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_sink(sink, ft_nullptr);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_08u_set_alloc_logging)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_alloc_logging(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_08d_set_alloc_logging)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_alloc_logging(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_09u_get_alloc_logging)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_alloc_logging();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_09d_get_alloc_logging)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_alloc_logging();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_10u_set_api_logging)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_api_logging(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_10d_set_api_logging)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_api_logging(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_11u_get_api_logging)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_api_logging();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_11d_get_api_logging)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_api_logging();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_12u_set_color)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_color(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_12d_set_color)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_color(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_13u_get_color)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_color();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_13d_get_color)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_color();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_14u_close)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.close();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_14d_close)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.close();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_15u_set_syslog)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_syslog("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_15d_set_syslog)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_syslog("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_16u_set_remote_sink)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_remote_sink("127.0.0.1", 1234, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_16d_set_remote_sink)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_remote_sink("127.0.0.1", 1234, FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_17u_enable_thread_safety)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_17d_enable_thread_safety)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_18u_set_async_queue_limit)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_async_queue_limit(32);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_18d_set_async_queue_limit)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_async_queue_limit(32);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_19u_get_async_queue_limit)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_async_queue_limit();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_19d_get_async_queue_limit)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_async_queue_limit();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_20u_get_async_metrics)
{
    ft_logger owner;
    s_log_async_metrics metrics = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_async_metrics(&metrics);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_20d_get_async_metrics)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_async_metrics metrics = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_async_metrics(&metrics);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_21u_reset_async_metrics)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset_async_metrics();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_21d_reset_async_metrics)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.reset_async_metrics();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_22u_enable_remote_health)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_remote_health(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_22d_enable_remote_health)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_remote_health(FT_FALSE);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_23u_set_remote_health_interval)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_remote_health_interval(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_23d_set_remote_health_interval)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_remote_health_interval(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_24u_probe_remote_health)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.probe_remote_health();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_24d_probe_remote_health)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.probe_remote_health();
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_25u_get_remote_health)
{
    ft_logger owner;
    s_log_remote_health status = {};
    ft_size_t count = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_remote_health(&status, 1, &count);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_25d_get_remote_health)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_remote_health status = {};
    ft_size_t count = 0;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_remote_health(&status, 1, &count);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_26u_push_context)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_context(&field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_26d_push_context)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.push_context(&field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_27u_pop_context)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.pop_context(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_27d_pop_context)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.pop_context(1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_28u_make_context_guard)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.make_context_guard(&field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_28d_make_context_guard)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.make_context_guard(&field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_29u_debug)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.debug("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_29d_debug)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.debug("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_30u_info)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.info("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_30d_info)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.info("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_31u_warn)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.warn("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_31d_warn)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.warn("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_32u_error)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.error("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_32d_error)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.error("test");
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_33u_structured)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured(LOG_LEVEL_INFO, "test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_33d_structured)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured(LOG_LEVEL_INFO, "test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_34u_structured_debug)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_debug("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_34d_structured_debug)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_debug("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_35u_structured_info)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_info("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_35d_structured_info)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_info("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_36u_structured_warn)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_warn("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_36d_structured_warn)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_warn("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_37u_structured_error)
{
    ft_logger owner;
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_error("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_g_37d_structured_error)
{
    ft_logger owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    s_log_field field;
    field.key = "key";
    field.value = "value";

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.structured_error("test", &field, 1);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_lt_01_duplicate_initialize)
{
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize("build_logs/guard.log", 1024, LOG_LEVEL_INFO);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_lt_03_uninitialised_self)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_lt_04_uninitialised_self)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}

FT_TEST(test_logger_receiver_log_lt_05_uninitialised_self)
{
    ft_logger owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(owner);
        return ;
    }));
    return (1);
}
