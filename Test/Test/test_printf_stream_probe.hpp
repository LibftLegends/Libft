#ifndef TEST_PRINTF_STREAM_PROBE_HPP
# define TEST_PRINTF_STREAM_PROBE_HPP
#include "../test_internal.hpp"
#include "../../Modules/Printf/printf_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <cstring>
#include <cerrno>

struct stream_probe
{
    FILE *file = std::tmpfile();
    uint32_t flushes = 0U;
    uint32_t tells = 0U;
    uint32_t opens = 0U;
    uint32_t writes = 0U;
    uint32_t reject_flush = 0U;
    ft_bool exact = FT_FALSE;
    inline static thread_local stream_probe *current = ft_nullptr;

    static ft_size_t reject_write(const char *data, ft_size_t size, FILE *stream)
    {
        ++current->writes;
        current->exact = current->file == stream && size == 4U
            && std::memcmp(data, "fail", 4U) == 0;
        errno = EIO;
        return (0U);
    }

    static int32_t flush(FILE *stream)
    {
        if (++current->flushes == current->reject_flush)
        {
            errno = EIO;
            return (-1);
        }
        return (std::fflush(stream));
    }

    static int64_t tell(FILE *stream)
    {
        ++current->tells;
        return (std::ftell(stream));
    }

    static int64_t reject_tell(FILE *)
    {
        ++current->tells;
        errno = EIO;
        return (-1);
    }

    static FILE *open()
    {
        ++current->opens;
        return (std::tmpfile());
    }

    stream_probe()
    {
        current = this;
    }

    void reset()
    {
        pf_set_stream_write_probe(ft_nullptr);
        pf_reset_fflush_function();
        pf_reset_ftell_function();
        pf_reset_tmpfile_function();
    }

    ft_bool contains(const char *expected)
    {
        reset();
        char actual[32] = {};
        if (std::fflush(file) != 0 || std::fseek(file, 0, SEEK_SET) != 0)
            return (FT_FALSE);
        const ft_size_t size = std::fread(actual, 1U, sizeof(actual), file);
        return (std::ferror(file) == 0 && size == std::strlen(expected)
            && std::memcmp(actual, expected, size) == 0);
    }

    ~stream_probe()
    {
        reset();
        current = ft_nullptr;
        if (file != ft_nullptr)
            std::fclose(file);
    }
};

#endif
