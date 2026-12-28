#include "compatebility_internal.hpp"
#include "../System_utils/system_utils.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Errno/errno.hpp"
#include <cerrno>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

int32_t cmp_su_write(int32_t file_descriptor, const char *buffer,
    ft_size_t length, int64_t *bytes_written_out)
{
    int64_t bytes_written_value;
    int32_t error_code;

    if (bytes_written_out != ft_nullptr)
        *bytes_written_out = 0;
    errno = 0;
    if (length != 0U && file_descriptor < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    bytes_written_value = su_write_with_error(file_descriptor, buffer, length, &error_code);
    if (bytes_written_value < 0)
        return (error_code);
    if (bytes_written_out != ft_nullptr)
        *bytes_written_out = bytes_written_value;
    return (FT_ERR_SUCCESS);
}
