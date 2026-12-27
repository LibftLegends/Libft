#pragma once
#include "test_logger_allocation_fixture.hpp"
#include "../../Modules/Logger/logger_file_test_hooks.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <fcntl.h>
#include <string>
#include <unistd.h>

namespace
{
struct file_probe
{
    ft_logger owner;
    s_file_sink *sink{};
    char path[256]{};
    std::string archive;
    logger_file_probe trace;
    int32_t deliveries{};
    const t_log_level old_level = g_level.load();

    int32_t prepare()
    {
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        const auto fd = test_create_temp_file_from_template(path, sizeof(path), ft_nullptr);
        if (fd < 0)
            return (0);
        trace.path = path;
        archive = std::string(path) + ".1";
        int64_t written = 0;
        const auto status = cmp_write(fd, "seed", 4U, &written);
        (void)cmp_close(fd);
        if (status != FT_ERR_SUCCESS || written != 4 || owner.initialize() != FT_ERR_SUCCESS)
            return (0);
        owner.set_level(LOG_LEVEL_INFO);
        logger_file_trace = &trace;
        return (1);
    }

    int32_t configure(ft_size_t limit = 0U)
    {
        if (owner.set_file(path, limit) != FT_ERR_SUCCESS)
            return (0);
        const auto count = g_sinks.size();
        if (!count || g_sinks[count - 1U].function != ft_file_sink)
            return (0);
        sink = static_cast<s_file_sink *>(g_sinks[count - 1U].user_data);
        return (sink && sink->file_descriptor >= 0);
    }

    std::string contents(const char *name)
    {
        const auto fd = open(name, O_RDONLY);
        if (fd < 0)
            return ("<missing>");
        char buffer[1024]{};
        const auto length = read(fd, buffer, sizeof(buffer) - 1U);
        (void)close(fd);
        if (length < 0)
            return ("<error>");
        return (std::string(buffer, static_cast<ft_size_t>(length)));
    }

    ~file_probe()
    {
        logger_file_trace = ft_nullptr;
        ft_log_close();
        ft_log_set_level(old_level);
        if (trace.path)
        {
            (void)unlink(path);
            (void)unlink(archive.c_str());
        }
    }
};
}
