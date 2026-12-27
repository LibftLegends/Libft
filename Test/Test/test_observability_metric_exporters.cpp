#include "../test_internal.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/Observability/observability_game_metrics.hpp"
#include "../../Modules/Observability/observability_networking_metrics.hpp"
#include <future>
#include <chrono>
#include <thread>
#include <string>

namespace
{
struct metric_scope
{
    static inline metric_scope *active = ft_nullptr;
    ft_game_observability_sample game{{"jump", "hero", "height"}, 1, 2, "m", FT_ERR_SUCCESS, ft_nullptr, FT_FALSE};
    ft_networking_observability_sample net{{"client", "send", "local", "path"}, 7, 3, 5, 400,
        FT_ERR_SUCCESS, ft_nullptr, FT_FALSE};
    int32_t calls = 0;
    int32_t replacements = 0;
    int32_t code = FT_ERR_SUCCESS;
    std::string tag;
    const char *explicit_tag = "fixture-diagnostic";
    ft_bool preserved = FT_FALSE;
    ft_bool block = FT_FALSE;
    std::promise<void> entered;
    std::promise<void> release;

    metric_scope()
    {
        observability_game_metrics_shutdown();
        observability_networking_metrics_disable_thread_safety();
        active = this;
    }

    ~metric_scope()
    {
        observability_game_metrics_shutdown();
        observability_networking_metrics_disable_thread_safety();
        active = ft_nullptr;
    }

    static void capture(int32_t code, const char *tag)
    {
        ++active->calls;
        active->code = code;
        if (tag)
            active->tag = tag;
        active->preserved = tag == active->explicit_tag;
        if (active->block && active->calls == 1)
        {
            active->entered.set_value();
            active->release.get_future().wait();
        }
    }

    static void on_game(const ft_game_observability_sample &sample)
    {
        capture(sample.error_code, sample.error_tag);
    }

    static void on_net(const ft_networking_observability_sample &sample)
    {
        capture(sample.error_code, sample.error_tag);
    }

    static void alternate(const ft_networking_observability_sample &)
    {
        ++active->replacements;
    }
};
}

// OBS-GM-I01a
FT_TEST(test_observability_game_missing_event_name)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.game.labels.event_name = ft_nullptr;
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-GM-I01b
FT_TEST(test_observability_game_missing_entity)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.game.labels.entity = ft_nullptr;
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-GM-I01c
FT_TEST(test_observability_game_missing_attribute)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.game.labels.attribute = ft_nullptr;
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-GM-I01d
FT_TEST(test_observability_game_missing_unit)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.game.unit = ft_nullptr;
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-GM-I02
FT_TEST(test_observability_game_default_failure_tag)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, scope.code);
    FT_ASSERT_EQ(FT_TRUE, scope.tag == ft_strerror(FT_ERR_INTERNAL));
    return (1);
}

// OBS-GM-I03
FT_TEST(test_observability_game_explicit_failure_tag)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.game.error_tag = scope.explicit_tag;
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, scope.code);
    FT_ASSERT_EQ(FT_TRUE, scope.preserved && scope.tag == scope.explicit_tag);
    return (1);
}

// OBS-NM-I01
FT_TEST(test_observability_networking_default_failure_tag)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, scope.code);
    FT_ASSERT_EQ(FT_TRUE, scope.tag == ft_strerror(FT_ERR_INTERNAL));
    return (1);
}

// OBS-NM-I02
FT_TEST(test_observability_networking_explicit_failure_tag)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    scope.net.error_tag = scope.explicit_tag;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(1, scope.calls);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, scope.code);
    FT_ASSERT_EQ(FT_TRUE, scope.preserved && scope.tag == scope.explicit_tag);
    return (1);
}

// OBS-GM-L01
FT_TEST(test_observability_game_enable_no_exporter)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, observability_game_metrics_is_thread_safe());
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-GM-L02
FT_TEST(test_observability_game_disable_thread_safety_state)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, observability_game_metrics_is_thread_safe());
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(1, scope.calls);
    return (1);
}

// OBS-GM-L03
FT_TEST(test_observability_game_shutdown_state)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_shutdown());
    FT_ASSERT_EQ(FT_FALSE, observability_game_metrics_is_thread_safe());
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-NM-I03
FT_TEST(test_observability_networking_disabled_record_status)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-NM-I04
FT_TEST(test_observability_networking_enabled_no_exporter)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(0, scope.calls);
    return (1);
}

// OBS-NM-L01
FT_TEST(test_observability_networking_disabled_initialize)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_FALSE, observability_networking_metrics_is_active());
    return (1);
}

// OBS-NM-L02
FT_TEST(test_observability_networking_disabled_shutdown)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, observability_networking_metrics_shutdown());
    FT_ASSERT_EQ(FT_FALSE, observability_networking_metrics_is_active());
    return (1);
}

// OBS-NM-L03
FT_TEST(test_observability_networking_active_registration)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, observability_networking_metrics_is_active());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_TRUE, observability_networking_metrics_is_active());
    return (1);
}

// OBS-NM-L04
FT_TEST(test_observability_networking_keep_exporter)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(1, scope.calls);
    return (1);
}

// OBS-NM-L05
FT_TEST(test_observability_networking_replace_after_shutdown)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::alternate));
    FT_ASSERT_EQ(FT_TRUE, observability_networking_metrics_is_active());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(0, scope.calls);
    FT_ASSERT_EQ(1, scope.replacements);
    return (1);
}

// OBS-GM-L04
FT_TEST(test_observability_game_stop_in_flight)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_game_metrics_initialize(metric_scope::on_game));
    scope.block = FT_TRUE;
    auto entry = scope.entered.get_future();
    std::thread emitter([&]() { observability_game_metrics_record(scope.game); });
    const ft_bool started = entry.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    auto stop = std::async(std::launch::async, observability_game_metrics_shutdown);
    const ft_bool stopped = stop.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    scope.release.set_value();
    emitter.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stop.get());
    FT_ASSERT_EQ(FT_TRUE, started && stopped);
    observability_game_metrics_record(scope.game);
    FT_ASSERT_EQ(1, scope.calls);
    return (1);
}

// OBS-NM-L06
FT_TEST(test_observability_networking_stop_in_flight)
{
    metric_scope scope;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, observability_networking_metrics_initialize(metric_scope::on_net));
    scope.block = FT_TRUE;
    int32_t result = FT_ERR_IO;
    auto entry = scope.entered.get_future();
    std::thread emitter([&]() { result = observability_networking_metrics_record(scope.net); });
    const ft_bool started = entry.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    auto stop = std::async(std::launch::async, observability_networking_metrics_disable_thread_safety);
    const ft_bool stopped = stop.wait_for(std::chrono::seconds(3)) == std::future_status::ready;
    scope.release.set_value();
    emitter.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stop.get());
    FT_ASSERT_EQ(FT_TRUE, started && stopped);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, observability_networking_metrics_record(scope.net));
    FT_ASSERT_EQ(1, scope.calls);
    return (1);
}
