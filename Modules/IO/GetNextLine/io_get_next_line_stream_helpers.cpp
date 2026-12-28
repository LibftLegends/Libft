#include "gnl_internal.hpp"
#include "../../System/System_utils/system_utils.hpp"
#include "gnl_test_hooks.hpp"

#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/CPP_class/class_string.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Template/move.hpp"

#include <fcntl.h>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Template/vector.hpp"

static int32_t append_line_to_vector(ft_vector<ft_string> &lines, char *line_buffer)
{
    ft_string line_string;
    int32_t initialize_error;

    if (line_buffer == ft_nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    gnl_observe("convert");
    initialize_error = line_string.initialize(line_buffer);
    cma_free(line_buffer);
    if (initialize_error != FT_ERR_SUCCESS)
        return (initialize_error);
    gnl_observe("push");
    return (lines.push_back(ft_move(line_string)));
}

int32_t ft_read_file_lines(int32_t file_descriptor, ft_vector<ft_string> &lines, ft_size_t buffer_size)
{
    int32_t status;

    if (buffer_size == 0U || buffer_size >= SIZE_MAX || file_descriptor < 0)
        return (FT_ERR_INVALID_ARGUMENT);
    while (FT_TRUE)
    {
        char *line = gnl_read_line(file_descriptor, buffer_size, status);
        if (line == ft_nullptr)
            break ;
        status = append_line_to_vector(lines, line);
        if (status != FT_ERR_SUCCESS)
            break ;
    }
    const int32_t clear_status = gnl_clear_stream(file_descriptor);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (clear_status);
}

int32_t ft_open_and_read_file(const char *path, ft_vector<ft_string> &lines, ft_size_t buffer_size)
{
    int32_t file_descriptor;
    int32_t read_result;
    int32_t close_result;
    int32_t open_error;

    if (path == ft_nullptr || buffer_size == 0U || buffer_size >= SIZE_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    gnl_observe("open");
    if (su_open_with_error(path, O_RDONLY, 0, &file_descriptor, &open_error) != FT_ERR_SUCCESS)
        return (open_error);
    gnl_observe("opened", static_cast<ft_size_t>(file_descriptor));
    read_result = ft_read_file_lines(file_descriptor, lines, buffer_size);
#ifdef LIBFT_TEST_BUILD
    if (g_gnl_close != ft_nullptr)
        close_result = g_gnl_close(file_descriptor);
    else
#endif
        close_result = cmp_close(file_descriptor);
    if (close_result != FT_ERR_SUCCESS)
    {
        if (read_result == FT_ERR_SUCCESS)
            return (close_result);
    }
    if (read_result != FT_ERR_SUCCESS)
        return (read_result);
    return (FT_ERR_SUCCESS);
}
