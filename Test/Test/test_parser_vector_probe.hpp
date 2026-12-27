#pragma once
#include "../../Modules/Template/vector.hpp"

// Inspect storage after destroy without invoking a guarded vector method.
struct parser_vector_probe
{
    template <typename T>
    static pt_recursive_mutex *mutex(const ft_vector<T> &values)
    {
        return (values._mutex);
    }

    template <typename T>
    static ft_size_t count(const ft_vector<T> &values)
    {
        return (values._size);
    }
};
