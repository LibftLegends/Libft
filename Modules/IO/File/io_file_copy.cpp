#include "file_internal.hpp"

#include "../../Core/CPP_class/class_file.hpp"
#include "../../Core/CPP_class/class_file_stream.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"

#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#if defined(_WIN32) || defined(_WIN64)
# include <fcntl.h>
# define FILE_BINARY_FLAG O_BINARY
#else
# include <fcntl.h>
# define FILE_BINARY_FLAG 0
#endif

ft_size_t file_default_copy_buffer_size(void) noexcept
{
    return (ft_file_default_buffer_size());
}

int32_t file_copy_using_buffer(const char *source_path, const char *destination_path,
    char *buffer, ft_size_t buffer_size)
{
    int32_t source_flags;
    int32_t destination_flags;

    if (source_path == ft_nullptr || destination_path == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_file source_file;
    ft_file destination_file;

    if (source_file.initialize() != FT_ERR_SUCCESS
        || destination_file.initialize() != FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    source_flags = O_RDONLY | FILE_BINARY_FLAG;
    if (source_file.open(source_path, source_flags) != FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    destination_flags = O_WRONLY | O_CREAT | FILE_BINARY_FLAG;
    if (destination_file.open(destination_path, destination_flags, 0644) != FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    ft_bool regular_file_pair;
    if (cmp_prepare_file_copy_destination(source_file.get_file_descriptor(),
            destination_file.get_file_descriptor(), regular_file_pair) != 0)
        return (FT_ERR_IO);
    int32_t copy_result;
    if (buffer == ft_nullptr)
        copy_result = ft_file_stream_copy(source_file, destination_file, buffer_size);
    else
        copy_result = ft_file_stream_copy_into_buffer(source_file, destination_file, buffer, buffer_size);
    if (copy_result != FT_ERR_SUCCESS)
        return (FT_ERR_IO);
    return (FT_ERR_SUCCESS);
}

int32_t file_copy_with_buffer(const char *source_path, const char *destination_path, ft_size_t buffer_size)
{
    return (file_copy_using_buffer(source_path, destination_path, ft_nullptr, buffer_size));
}

int32_t file_copy(const char *source_path, const char *destination_path)
{
    return (file_copy_with_buffer(source_path, destination_path, file_default_copy_buffer_size()));
}
