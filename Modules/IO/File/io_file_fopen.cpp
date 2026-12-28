#include "../../Core/Basic/config.hpp"
#include "file_utils.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include <cstdio>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

FILE *ft_fopen(const char *filename, const char *mode)
{
    if (filename == ft_nullptr || mode == ft_nullptr)
        return (ft_nullptr);
    return (std::fopen(filename, mode));
}
