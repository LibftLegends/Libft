#ifndef COMPRESSION_BUFFER_TEST_HOOKS_HPP
# define COMPRESSION_BUFFER_TEST_HOOKS_HPP

# ifdef LIBFT_TEST_BUILD
#  include <zlib.h>

extern thread_local decltype(&compress2) g_compression_encode_for_test;
extern thread_local decltype(&uncompress) g_compression_decode_for_test;
# endif

#endif
