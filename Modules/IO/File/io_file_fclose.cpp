#include "../../Core/Basic/config.hpp"
#include "file_utils.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include <cstdio>
#ifdef LIBFT_TEST_BUILD
# include "file_stdio_test_hooks.hpp"
#endif
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

int32_t ft_fclose(FILE *stream)
{
    if (stream == ft_nullptr)
        return (EOF);
    auto close_stream = std::fclose;
#ifdef LIBFT_TEST_BUILD
    close_stream = g_file_stdio.close;
#endif
    if (close_stream(stream) != 0)
        return (EOF);
    return (FT_ERR_SUCCESS);
}
