#ifndef COMPATEBILITY_IO_TEST_HOOKS_HPP
# define COMPATEBILITY_IO_TEST_HOOKS_HPP
# if defined(LIBFT_TEST_BUILD) && (defined(_WIN32) || defined(_WIN64))
#  include <io.h>
#  include <windows.h>
inline thread_local decltype(&::_open_osfhandle) g_cmp_attach_descriptor = ::_open_osfhandle;
inline thread_local decltype(&::VirtualAlloc) g_cmp_allocate_pages = ::VirtualAlloc;
# endif
#endif
