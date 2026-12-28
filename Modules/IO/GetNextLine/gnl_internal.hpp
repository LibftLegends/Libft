#ifndef GNL_INTERNAL_HPP
#define GNL_INTERNAL_HPP
#ifndef LIBFT_INTERNAL_HEADERS
#error "Internal GetNextLine header"
#endif

#include "get_next_line.hpp"

char *gnl_read_line(int32_t file_descriptor, ft_size_t buffer_size, int32_t &status);

#endif
