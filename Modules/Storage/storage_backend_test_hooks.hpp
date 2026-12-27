#pragma once
#ifdef LIBFT_TEST_BUILD
namespace storage_backend_test
{
inline thread_local int32_t (*lock_error)(const void *) = ft_nullptr;
inline thread_local ft_bool (*reject)(const char *, ft_bool) = ft_nullptr;
}
#endif
