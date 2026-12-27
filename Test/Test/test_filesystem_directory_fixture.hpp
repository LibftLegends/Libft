#ifndef TEST_FILESYSTEM_DIRECTORY_FIXTURE_HPP
#define TEST_FILESYSTEM_DIRECTORY_FIXTURE_HPP
#include "../../Modules/Basic/basic.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>
#else
# include <unistd.h>
#endif

namespace
{
struct filesystem_fixture
{
    char root[64] = {};
    char leaf[96] = {};
    char peer[96] = {};
    char nested[128] = {};
    ft_bool owned = FT_FALSE;

    ft_bool create()
    {
#if defined(_WIN32) || defined(_WIN64)
        const int32_t pid = _getpid();
#else
        const int32_t pid = getpid();
#endif
        std::snprintf(root, sizeof(root), "libft_fs_%d", pid);
        std::snprintf(leaf, sizeof(leaf), "%s/first", root);
        std::snprintf(peer, sizeof(peer), "%s/second", root);
        std::snprintf(nested, sizeof(nested), "%s/inside", leaf);
        std::error_code error;
        owned = std::filesystem::create_directory(root, error);
        return (owned);
    }

    static ft_bool seed(const char *path)
    {
        FILE *file = std::fopen(path, "wb");
        if (!file)
            return (FT_FALSE);
        const int32_t result = std::fputs("old data with a longer tail", file);
        return (std::fclose(file) == 0 && result >= 0);
    }

    ft_bool exact(const char *expected)
    {
        FILE *file = std::fopen(leaf, "rb");
        if (!file)
            return (FT_FALSE);
        char bytes[64] = {};
        const ft_size_t size = std::fread(bytes, 1U, sizeof(bytes), file);
        const ft_bool complete = std::feof(file) && !std::ferror(file);
        return (std::fclose(file) == 0 && complete && size == std::strlen(expected)
            && std::memcmp(bytes, expected, size) == 0);
    }

    ~filesystem_fixture()
    {
        if (!owned)
            return ;
        std::error_code error;
        std::filesystem::remove(nested, error);
        std::filesystem::remove(leaf, error);
        std::filesystem::remove(peer, error);
        std::filesystem::remove(root, error);
    }
};
}
#endif
