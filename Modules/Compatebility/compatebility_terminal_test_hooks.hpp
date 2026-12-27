#ifndef COMPATEBILITY_TERMINAL_TEST_HOOKS_HPP
# define COMPATEBILITY_TERMINAL_TEST_HOOKS_HPP
# ifdef LIBFT_TEST_BUILD
#  include "compatebility_internal.hpp"
#  if !defined(_WIN32) && !defined(_WIN64)
#   include <termios.h>
#   include <unistd.h>
#   include <sys/ioctl.h>
#  endif

struct cmp_terminal_native_calls
{
#  if defined(_WIN32) || defined(_WIN64)
    decltype(&::GetStdHandle) call_GetStdHandle = ::GetStdHandle;
    decltype(&::GetConsoleMode) call_GetConsoleMode = ::GetConsoleMode;
    decltype(&::SetConsoleMode) call_SetConsoleMode = ::SetConsoleMode;
    decltype(&::GetConsoleScreenBufferInfo) call_GetConsoleScreenBufferInfo = ::GetConsoleScreenBufferInfo;
#  else
    decltype(&::isatty) call_isatty = ::isatty;
    decltype(&::tcgetattr) call_tcgetattr = ::tcgetattr;
    decltype(&::tcsetattr) call_tcsetattr = ::tcsetattr;
    decltype(&::ioctl) call_ioctl = ::ioctl;
#  endif
};

inline thread_local cmp_terminal_native_calls g_cmp_terminal_native;
# endif
#endif
