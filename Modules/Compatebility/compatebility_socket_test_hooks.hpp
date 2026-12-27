#pragma once
#ifdef LIBFT_TEST_BUILD
# ifdef _WIN32
#  include <winsock2.h>
# else
#  include <sys/socket.h>
# endif

struct cmp_socket_native_calls
{
    decltype(&::send) call_send = ::send;
    decltype(&::setsockopt) call_setsockopt = ::setsockopt;
};

inline thread_local cmp_socket_native_calls g_cmp_socket_native;
# define CSK_NATIVE(name) g_cmp_socket_native.call_##name
#else
# define CSK_NATIVE(name) ::name
#endif
