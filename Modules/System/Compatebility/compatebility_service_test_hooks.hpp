#ifndef COMPATEBILITY_SERVICE_TEST_HOOKS_HPP
# define COMPATEBILITY_SERVICE_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  include <csignal>

struct cmp_service_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&std::signal) install = std::signal;
    decltype(&::SetConsoleCtrlHandler) console = ::SetConsoleCtrlHandler;
#  else
    decltype(&::sigaction) install = ::sigaction;
#  endif
};

inline thread_local cmp_service_native_calls g_cmp_service_native;
# endif
#endif
