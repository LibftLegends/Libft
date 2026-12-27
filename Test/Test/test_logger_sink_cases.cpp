#include "test_logger_format_fixture.hpp"
#include "../../Modules/CMA/cma_internal.hpp"
#include <unistd.h>

namespace
{
struct dispatch_order
{
    int32_t calls{};
    int32_t order[12]{};
};

struct destination
{
    dispatch_order *log{};
    int32_t id{};
};

int32_t note_delivery(const char *text, void *data)
{
    auto *entry = static_cast<destination *>(data);
    auto &log = *entry->log;
    if (ft_strcmp(text, "ready") != 0 || log.calls >= 12)
        return (FT_ERR_INVALID_ARGUMENT);
    log.order[log.calls++] = entry->id;
    return (FT_ERR_SUCCESS);
}

struct registry_case
{
    dispatch_order log;
    destination slots[10]{};
    ft_string text;

    int32_t prepare(int32_t count)
    {
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        if (logger_lock_sinks() != FT_ERR_SUCCESS)
            return (0);
        const auto reset = g_sinks.destroy();
        const auto ready = g_sinks.initialize();
        (void)logger_unlock_sinks();
        if (reset != FT_ERR_SUCCESS || ready != FT_ERR_SUCCESS
            || text.initialize("ready") != FT_ERR_SUCCESS)
            return (0);
        int32_t index = 0;
        while (index < 10)
        {
            slots[index] = {&log, index};
            if (index < count && ft_log_add_sink(note_delivery, &slots[index]) != FT_ERR_SUCCESS)
                return (0);
            ++index;
        }
        return (1);
    }

    int32_t deliver()
    {
        ft_bool present = FT_FALSE;
        const auto status = logger_deliver_to_sinks(text, FT_FALSE, present, FT_FALSE);
        if (!present)
            return (FT_ERR_NOT_FOUND);
        return (status);
    }

    int32_t ordered(int32_t count)
    {
        if (log.calls != count)
            return (0);
        int32_t index = 0;
        while (index < count)
        {
            if (log.order[index] != index)
                return (0);
            ++index;
        }
        return (1);
    }

    ~registry_case()
    {
        ft_log_close();
        if (logger_lock_sinks() == FT_ERR_SUCCESS)
        {
            if (g_sinks.size() == 0U)
                (void)g_sinks.destroy();
            (void)logger_unlock_sinks();
        }
    }
};

struct json_output
{
    format_fixture f;
    char path[256]{};
    int32_t descriptor = -1;

    int32_t prepare()
    {
        if (!f.start(FT_FALSE))
            return (0);
        descriptor = test_create_temp_file_from_template(path, sizeof(path), ft_nullptr);
        if (descriptor < 0)
            return (0);
        f.capture.descriptor = descriptor;
        return (1);
    }

    int32_t send(const char *line)
    {
        f.intercept();
        const auto result = ft_json_sink(line, &descriptor);
        f.restore();
        return (result);
    }

    ~json_output()
    {
        if (descriptor >= 0)
        {
            (void)close(descriptor);
            (void)unlink(path);
        }
    }
};
}

// LOG-SNK-01
FT_TEST(test_logger_sink_null_callback)
{
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_log_add_sink(ft_nullptr, &f.slots[1]));
    FT_ASSERT_EQ(1U, g_sinks.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(1));
    return (1);
}

// LOG-SNK-02
FT_TEST(test_logger_sink_registration_failure)
{
    logger_allocations tracker;
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(1));
    FT_ASSERT_EQ(1U, g_sinks.size());
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(1U));
    const auto result = ft_log_add_sink(note_delivery, &f.slots[1]);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(sizeof(s_log_sink_registration), tracker.control.denied_size);
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(1U, g_sinks.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(1));
    return (1);
}

// LOG-SNK-03
FT_TEST(test_logger_sink_registry_growth_failure)
{
    logger_allocations tracker;
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(8));
    FT_ASSERT_EQ(8U, g_sinks.size());
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(2U));
    const auto result = ft_log_add_sink(note_delivery, &f.slots[8]);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(16U * sizeof(s_log_sink), tracker.control.denied_size);
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(8U, g_sinks.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(8));
    return (1);
}

// LOG-SNK-04
FT_TEST(test_logger_sink_duplicate_pair)
{
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_sink(note_delivery, &f.slots[0]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT_EQ(2, f.log.calls);
    FT_ASSERT_EQ(0, f.log.order[0]);
    FT_ASSERT_EQ(0, f.log.order[1]);
    return (1);
}

// LOG-SNK-05
FT_TEST(test_logger_sink_remove_one_pair)
{
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_log_add_sink(note_delivery, &f.slots[0]));
    ft_log_remove_sink(note_delivery, &f.slots[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(1));
    return (1);
}

// LOG-SNK-06
FT_TEST(test_logger_sink_remove_matching_data)
{
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(2));
    ft_log_remove_sink(note_delivery, &f.slots[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT_EQ(1, f.log.calls);
    FT_ASSERT_EQ(1, f.log.order[0]);
    return (1);
}

// LOG-SNK-07
FT_TEST(test_logger_sink_remove_absent)
{
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(1));
    ft_log_remove_sink(note_delivery, &f.slots[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(1));
    return (1);
}

// LOG-SNK-08
FT_TEST(test_logger_sink_heap_delivery_failure)
{
    logger_allocations tracker;
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(9));
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.deliver());
    FT_ASSERT_EQ(9U * sizeof(s_log_sink), tracker.control.denied_size);
    FT_ASSERT_EQ(0, f.log.calls);
    FT_ASSERT_EQ(9U, g_sinks.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT(f.ordered(9));
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    return (1);
}

// LOG-SNK-09
FT_TEST(test_logger_sink_inline_snapshot)
{
    logger_allocations tracker;
    registry_case f;
    FT_ASSERT_EQ(1, f.prepare(8));
    FT_ASSERT_EQ(1, tracker.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.deliver());
    FT_ASSERT_EQ(0U, tracker.control.allocation_attempts);
    FT_ASSERT(f.ordered(8));
    return (1);
}

// LOG-SNK-10
FT_TEST(test_logger_sink_json_null_message)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, out.send(ft_nullptr));
    FT_ASSERT_EQ(0, out.f.capture.calls);
    return (1);
}

// LOG-SNK-11
FT_TEST(test_logger_sink_json_quoted_key)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.send("time=2026-01-01T00:00:00Z level=INFO severity=20 message=\"plain\" \"key name\"=value\n"));
    FT_ASSERT_EQ(1, out.f.capture.calls);
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"key name\":\"value\""));
    return (1);
}

// LOG-SNK-12
FT_TEST(test_logger_sink_json_flag)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.send("time=2026-01-01T00:00:00Z level=INFO severity=20 message=\"plain\" active\n"));
    FT_ASSERT_EQ(1, out.f.capture.calls);
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"active\":true"));
    return (1);
}

// LOG-SNK-13
FT_TEST(test_logger_sink_json_no_severity)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.send("time=2026-01-01T00:00:00Z level=INFO message=\"plain\"\n"));
    FT_ASSERT_EQ(1, out.f.capture.calls);
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"level\":\"INFO\""));
    FT_ASSERT(!std::strstr(out.f.capture.bytes, "\"severity\""));
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"message\":\"plain\""));
    return (1);
}

// LOG-SNK-14
FT_TEST(test_logger_sink_json_plain)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.send("time=2026-01-01T00:00:00Z level=INFO severity=20 message=\"plain\"\n"));
    FT_ASSERT_EQ(1, out.f.capture.calls);
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"message\":\"plain\""));
    return (1);
}

// LOG-SNK-15
FT_TEST(test_logger_sink_json_failed_write)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    out.f.capture.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, out.send("level=INFO message=first\n"));
    FT_ASSERT_EQ(1, out.f.capture.calls);
    out.f.capture.fail = FT_FALSE;
    out.f.capture.used = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.send("level=INFO message=retry\n"));
    FT_ASSERT_EQ(2, out.f.capture.calls);
    FT_ASSERT(std::strstr(out.f.capture.bytes, "\"message\":\"retry\""));
    return (1);
}

// LOG-SNK-16
FT_TEST(test_logger_sink_json_field_growth)
{
    json_output out;
    FT_ASSERT_EQ(1, out.prepare());
    // The private JSON field contains two strings and a presence flag.
    struct field_layout
    {
        ft_string key;
        ft_string value;
        ft_bool has_value;
    };
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    const ft_size_t request = 16U * sizeof(field_layout);
    g_cma_malloc_failure_for_test = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(request - 1U));
    const auto status = out.send("level=INFO message=x a=1 b=2 c=3 d=4 e=5 f=6 g=7 h=8 i=9\n");
    const auto denied = g_cma_malloc_failure_for_test;
    const auto reset = cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(request, denied.size);
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(0, out.f.capture.calls);
    return (1);
}
