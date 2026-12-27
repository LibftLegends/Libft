#pragma once
#include "../../Modules/ReadLine/readline.hpp"
#include "../../Modules/ReadLine/readline_internal.hpp"
#include <cstring>

namespace
{
struct isolated_suggestions
{
    char *entries[MAX_SUGGESTIONS]{};
    int32_t count = suggestion_count;

    isolated_suggestions()
    {
        std::memcpy(entries, suggestions, sizeof(entries));
        std::memset(suggestions, 0, sizeof(entries));
        suggestion_count = 0;
    }

    isolated_suggestions(const isolated_suggestions &) = delete;
    isolated_suggestions &operator=(const isolated_suggestions &) = delete;

    ~isolated_suggestions()
    {
        rl_clear_suggestions();
        std::memcpy(suggestions, entries, sizeof(entries));
        suggestion_count = count;
    }
};
}
