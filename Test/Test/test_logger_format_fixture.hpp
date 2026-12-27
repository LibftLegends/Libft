#pragma once
#include "test_logger_allocation_fixture.hpp"
#include "../../Modules/Sink/sink.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Basic/basic.hpp"
#include <cerrno>
#include <cstring>
#include <string>

namespace
{
struct format_capture
{
    char bytes[4096]{};
    ft_size_t used{};
    int32_t calls{};
    int32_t descriptor = 1;
    ft_bool fail{};

    int32_t append(const char *data, ft_size_t size)
    {
        ++calls;
        if (size >= sizeof(bytes) - used)
            return (FT_ERR_NO_MEMORY);
        std::memcpy(bytes + used, data, size);
        used += size;
        bytes[used] = '\0';
        return (FT_ERR_SUCCESS);
    }
};
thread_local format_capture *active_capture;

int32_t capture_message(const char *message, void *data)
{
    return (static_cast<format_capture *>(data)->append(message, std::strlen(message)));
}

int64_t capture_write(int32_t descriptor, const void *data, ft_size_t length)
{
    if (!active_capture || descriptor != active_capture->descriptor)
    {
        int64_t written = 0;
        if (cmp_write(descriptor, data, length, &written) != FT_ERR_SUCCESS)
            return (-1);
        return (written);
    }
    const auto status = active_capture->append(static_cast<const char *>(data), length);
    if (active_capture->fail || status != FT_ERR_SUCCESS)
    {
        errno = EIO;
        return (-1);
    }
    return (static_cast<int64_t>(length));
}

struct format_fixture
{
    ft_logger owner;
    format_capture capture;
    s_log_field field;
    const t_log_level old_level = g_level.load();
    const ft_bool old_color = g_use_color.load();

    int32_t start(ft_bool callback = FT_TRUE)
    {
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        ft_log_clear_redactions();
        logger_context_clear();
        sink_clear();
        field.key = "label";
        field.value = "sample";
        if (owner.initialize() != FT_ERR_SUCCESS)
            return (0);
        owner.set_level(LOG_LEVEL_INFO);
        owner.set_color(FT_FALSE);
        if (callback && owner.add_sink(capture_message, &capture) != FT_ERR_SUCCESS)
            return (0);
        owner.set_error(FT_ERR_IO);
        return (1);
    }

    void intercept()
    {
        active_capture = &capture;
        su_set_write_syscall_hook(capture_write);
    }

    void restore()
    {
        if (active_capture == &capture)
        {
            su_reset_write_syscall_hook();
            active_capture = ft_nullptr;
        }
    }

    ~format_fixture()
    {
        restore();
        log_field_teardown_thread_safety(&field);
        ft_log_close();
        ft_log_clear_redactions();
        logger_context_clear();
        sink_clear();
        ft_log_set_level(old_level);
        ft_log_set_color(old_color);
    }

    int32_t records(ft_size_t expected)
    {
        ft_size_t count = 0;
        return (sink_get_record_count(&count) == FT_ERR_SUCCESS && count == expected);
    }

    int32_t framed(const std::string &value)
    {
        const std::string line(capture.bytes, capture.used);
        const std::string tail = " level=INFO severity=20 message=\"" + value + "\"\n";
        return (capture.calls == 1 && line.find("time=") == 0
            && line.size() > tail.size() + 5U
            && line.find('\n') == line.size() - 1U
            && line.compare(line.size() - tail.size(), tail.size(), tail) == 0);
    }
};
}
