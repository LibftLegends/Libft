#ifndef COMPRESSION_OPTIONS_INTERNAL_HPP
# define COMPRESSION_OPTIONS_INTERNAL_HPP
# ifndef LIBFT_INTERNAL_HEADERS
#  error "Internal Compression options header"
# endif
# include "compression.hpp"

struct s_compress_stream_options_snapshot
{
    std::size_t                            input_buffer_size;
    std::size_t                            output_buffer_size;
    t_compress_stream_progress_callback    progress_callback;
    t_compress_stream_cancel_callback      cancel_callback;
    void                                   *callback_user_data;
    int                                     compression_level;
    int                                     window_bits;
    int                                     memory_level;
    int                                     strategy;
};

#endif
