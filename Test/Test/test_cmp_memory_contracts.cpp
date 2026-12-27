#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_cma_platform.hpp"
#include "../../Modules/Compatebility/compatebility_io_test_hooks.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include <cstring>

// CMF-01
FT_TEST(test_cmp_memory_contract_zero_page)
{
    ft_size_t size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_get_page_size(&size));
    FT_ASSERT(size > 0U);
    unsigned char *memory = static_cast<unsigned char *>(cmp_cma_memory_map_read_write(size));
    FT_ASSERT(memory != ft_nullptr);
    ft_size_t index = 0;
    while (index < size && memory[index] == 0)
        ++index;
    std::memset(memory, 0x37, size);
    const ft_bool writable = memory[0] == 0x37 && memory[size - 1U] == 0x37;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_memory_unmap(memory, size));
    FT_ASSERT_EQ(size, index);
    FT_ASSERT(writable);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CMF-02
FT_TEST(test_cmp_memory_contract_neighbor)
{
    ft_size_t size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_get_page_size(&size));
    FT_ASSERT(size > 0U);
    char *base = static_cast<char *>(cmp_cma_memory_map_read_write(size * 2U));
    FT_ASSERT(base != ft_nullptr);
    const int32_t status = cmp_cma_memory_protect_none(base + size, size);
    MEMORY_BASIC_INFORMATION first = {};
    MEMORY_BASIC_INFORMATION second = {};
    VirtualQuery(base, &first, sizeof(first));
    VirtualQuery(base + size, &second, sizeof(second));
    const int32_t restored = cmp_cma_memory_protect_read_write(base + size, size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_memory_unmap(base, size * 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(PAGE_READWRITE, first.Protect);
    FT_ASSERT_EQ(PAGE_NOACCESS, second.Protect);
    return (1);
}

// CMF-03
FT_TEST(test_cmp_memory_contract_reserved)
{
    ft_size_t size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_get_page_size(&size));
    FT_ASSERT(size > 0U);
    void *base = VirtualAlloc(ft_nullptr, size, MEM_RESERVE, PAGE_NOACCESS);
    FT_ASSERT(base != ft_nullptr);
    const int32_t status = cmp_cma_memory_protect_read_write(base, size);
    FT_ASSERT(VirtualFree(base, 0, MEM_RELEASE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    return (1);
}

// CMF-04
FT_TEST(test_cmp_memory_contract_interior)
{
    ft_size_t size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_get_page_size(&size));
    FT_ASSERT(size > 0U);
    char *base = static_cast<char *>(cmp_cma_memory_map_read_write(size * 2U));
    FT_ASSERT(base != ft_nullptr);
    const int32_t status = cmp_cma_memory_unmap(base + size, size);
    if (status != FT_ERR_SUCCESS)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_memory_unmap(base, size * 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, status);
    return (1);
}

namespace
{
thread_local ft_size_t requested = 0;
thread_local int32_t calls = 0;

static LPVOID WINAPI deny_page(LPVOID address, SIZE_T length, DWORD flags, DWORD access)
{
    ++calls;
    if (!address && flags == (MEM_COMMIT | MEM_RESERVE) && access == PAGE_READWRITE)
        requested = length;
    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
    return (ft_nullptr);
}
}

// CMF-05
FT_TEST(test_cmp_memory_contract_allocation_failure)
{
    ft_size_t size = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_cma_get_page_size(&size));
    FT_ASSERT(size > 0U);
    calls = 0;
    requested = 0;
    const auto saved = g_cmp_allocate_pages;
    g_cmp_allocate_pages = deny_page;
    void *memory = cmp_cma_memory_map_read_write(size);
    g_cmp_allocate_pages = saved;
    if (memory)
        cmp_cma_memory_unmap(memory, size);
    FT_ASSERT_EQ(ft_nullptr, memory);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(size, requested);
    return (1);
}
#endif
