#ifndef XML_FILE_OPERATIONS_HPP
# define XML_FILE_OPERATIONS_HPP

#include "../../System/Compatebility/compatebility_internal.hpp"
#include <cstdio>

struct xml_file_operations
{
    decltype(&cmp_file_stream_size) metadata = cmp_file_stream_size;
    decltype(&std::fseek) seek = std::fseek;
    decltype(&std::ftell) tell = std::ftell;
    decltype(&std::fread) read = std::fread;
    decltype(&std::fwrite) write = std::fwrite;
    decltype(&std::fclose) close = std::fclose;
};

#ifdef LIBFT_TEST_BUILD
inline thread_local xml_file_operations g_xml_file_operations;
#else
inline constexpr xml_file_operations g_xml_file_operations = {};
#endif
#endif
