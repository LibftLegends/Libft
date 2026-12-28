#pragma once
#include "../../System/Compatebility/sqlite_support.hpp"

#if defined(LIBFT_TEST_BUILD) && SQLITE3_AVAILABLE
# include <sqlite3.h>

struct rl_sqlite_setup_calls
{
    decltype(&sqlite3_open) open = sqlite3_open;
    decltype(&sqlite3_exec) execute = sqlite3_exec;
    decltype(&sqlite3_close) close = sqlite3_close;
};
inline thread_local rl_sqlite_setup_calls g_rl_sqlite_setup;
#endif
