#pragma once
#include "../../Modules/GetNextLine/get_next_line.hpp"
#include <cstring>
#include <unistd.h>

namespace
{
struct cache_file
{
    char path[1024]{};
    int32_t fd = -1;

    int32_t prepare(const char *text)
    {
        fd = test_create_temp_file_from_template(path, sizeof(path), "cacheXXXXXX");
        if (fd < 0)
            return (0);
        const auto length = std::strlen(text);
        if (write(fd, text, static_cast<uint32_t>(length)) != static_cast<ssize_t>(length))
            return (0);
        return (lseek(fd, 0, SEEK_SET) == 0);
    }

    ~cache_file()
    {
        if (fd >= 0)
            (void)close(fd);
        if (path[0] != 0)
            (void)unlink(path);
    }

    int32_t expect(const char *text)
    {
        char *line = get_next_line(fd, 32);
        const ft_bool matches = line != ft_nullptr && std::strcmp(line, text) == 0;
        cma_free(line);
        return (matches);
    }
};
}
