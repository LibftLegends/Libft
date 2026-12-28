#pragma once

#ifdef LIBFT_TEST_BUILD
#include "../../System/Compatebility/compatebility_internal.hpp"
#include <cerrno>
#include <cstring>

struct logger_file_probe
{
    const char *path{};
    int32_t descriptor = -1;
    int32_t opens{};
    int32_t closes{};
    int32_t queries{};
    int32_t reject_query{};
    ft_bool reject_open{};
    void (*after_open)() = ft_nullptr;
};

inline thread_local logger_file_probe *logger_file_trace = ft_nullptr;

inline int32_t logger_test_open(const char *path, int32_t flags, uint16_t mode)
{
    auto *probe = logger_file_trace;
    if (!probe || std::strcmp(probe->path, path) != 0)
        return (cmp_open(path, flags, mode));
    ++probe->opens;
    if (probe->reject_open)
    {
        errno = EIO;
        return (-1);
    }
    probe->descriptor = cmp_open(path, flags, mode);
    if (probe->descriptor >= 0 && probe->after_open)
        probe->after_open();
    return (probe->descriptor);
}

inline int32_t logger_test_close(int32_t descriptor)
{
    auto *probe = logger_file_trace;
    const auto status = cmp_close(descriptor);
    if (probe && descriptor == probe->descriptor && status == 0)
        ++probe->closes;
    return (status);
}

inline int32_t logger_test_metadata(const char *path, ft_size_t *size, t_time *modified,
    int32_t *error)
{
    auto *probe = logger_file_trace;
    if (probe && std::strcmp(probe->path, path) == 0
        && ++probe->queries == probe->reject_query)
    {
        errno = EIO;
        return (FT_ERR_IO);
    }
    return (cmp_file_get_size_and_mtime(path, size, modified, error));
}
#endif
