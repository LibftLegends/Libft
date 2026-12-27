#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include <cstdint>
#include <new>

static ft_bool cma_test_pointer_is_aligned(const void *pointer, ft_size_t alignment)
{
    uintptr_t address;

    address = reinterpret_cast<uintptr_t>(pointer);
    if ((address % alignment) == 0)
        return (FT_TRUE);
    return (FT_FALSE);
}

FT_TEST(test_cma_malloc_is_sixteen_byte_aligned_for_every_size)
{
    const ft_size_t sizes[] = {1, 16, 200, 1000, 2047, 2048, 4000, 4096, 5000,
        20000, 100000, 1000000};
    ft_size_t index;
    void *pointer;

    index = 0;
    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        pointer = cma_malloc(sizes[index]);
        FT_ASSERT(pointer != ft_nullptr);
        FT_ASSERT(cma_test_pointer_is_aligned(pointer, 16) == FT_TRUE);
        cma_free(pointer);
        index += 1;
    }
    return (1);
}

FT_TEST(test_cma_aligned_alloc_honours_the_requested_alignment)
{
    const ft_size_t alignments[] = {16, 32, 64, 128, 256, 4096};
    const ft_size_t sizes[] = {1, 24, 100, 1000, 4096, 20000};
    ft_size_t alignment_index;
    ft_size_t size_index;
    void *pointer;

    alignment_index = 0;
    while (alignment_index < sizeof(alignments) / sizeof(alignments[0]))
    {
        size_index = 0;
        while (size_index < sizeof(sizes) / sizeof(sizes[0]))
        {
            pointer = cma_aligned_alloc(alignments[alignment_index], sizes[size_index]);
            FT_ASSERT(pointer != ft_nullptr);
            FT_ASSERT(cma_test_pointer_is_aligned(pointer, alignments[alignment_index]) == FT_TRUE);
            cma_free(pointer);
            size_index += 1;
        }
        alignment_index += 1;
    }
    return (1);
}

FT_TEST(test_cma_global_new_is_default_aligned_for_medium_sizes)
{
    const ft_size_t sizes[] = {1000, 4096, 20000};
    ft_size_t index;
    void *pointer;

    /* Apple frameworks fault on a misaligned operator new result. */
    index = 0;
    while (index < sizeof(sizes) / sizeof(sizes[0]))
    {
        pointer = ::operator new(sizes[index]);
        FT_ASSERT(cma_test_pointer_is_aligned(pointer, 16) == FT_TRUE);
        ::operator delete(pointer);
        index += 1;
    }
    return (1);
}
