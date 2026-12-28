#ifndef FT_POINTER_ALLOCATION_HPP
# define FT_POINTER_ALLOCATION_HPP

#include "../Basic/basic.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include <limits>
#include <new>

namespace ft_pointer_detail
{

template <typename ManagedType, typename Allocate>
int32_t allocate(ManagedType *&pointer, Allocate factory) noexcept
{
    try
    {
        pointer = factory();
    }
    catch (const std::bad_array_new_length &)
    {
        return (FT_ERR_OUT_OF_RANGE);
    }
    catch (const std::bad_alloc &)
    {
        return (FT_ERR_NO_MEMORY);
    }
    catch (...)
    {
        return (FT_ERR_INTERNAL);
    }
    if (pointer == ft_nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

template <typename ManagedType>
ft_bool array_count_fits(ft_size_t count) noexcept
{
    constexpr std::size_t maximum_count =
        std::numeric_limits<std::size_t>::max() / sizeof(ManagedType);
    return (count <= maximum_count);
}

template <typename ManagedType>
int32_t allocate_array(ManagedType *&pointer, ft_size_t count) noexcept
{
    if (array_count_fits<ManagedType>(count) == FT_FALSE)
        return (FT_ERR_OUT_OF_RANGE);
    if (count == 0)
        return (FT_ERR_SUCCESS);
    return (allocate(pointer, [count]()
    {
        return (new (std::nothrow) ManagedType[static_cast<std::size_t>(count)]);
    }));
}

}

#endif
