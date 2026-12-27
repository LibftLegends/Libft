#include "../test_internal.hpp"
#include <cstring>
#include "../../Modules/Compatebility/compatebility_cma_platform.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#if defined(_WIN32) || defined(_WIN64)
# include <windows.h>
#endif

FT_TEST(test_compatebility_cma_platform_rejects_zero_and_null_arguments)
{
    unsigned char local_byte;
    int32_t page_size_status;
    int32_t protect_none_null_status;
    int32_t protect_none_zero_status;
    int32_t protect_read_write_null_status;
    int32_t protect_read_write_zero_status;
    int32_t unmap_null_status;
    int32_t unmap_zero_status;

    local_byte = 0U;
    page_size_status = cmp_cma_get_page_size(ft_nullptr);
    protect_none_null_status = cmp_cma_memory_protect_none(ft_nullptr, 1U);
    protect_none_zero_status = cmp_cma_memory_protect_none(&local_byte, 0U);
    protect_read_write_null_status =
        cmp_cma_memory_protect_read_write(ft_nullptr, 1U);
    protect_read_write_zero_status =
        cmp_cma_memory_protect_read_write(&local_byte, 0U);
    unmap_null_status = cmp_cma_memory_unmap(ft_nullptr, 1U);
    unmap_zero_status = cmp_cma_memory_unmap(&local_byte, 0U);

    FT_ASSERT_EQ(ft_nullptr, cmp_cma_memory_map_read_write(0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, page_size_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, protect_none_null_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, protect_none_zero_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, protect_read_write_null_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, protect_read_write_zero_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, unmap_null_status);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, unmap_zero_status);
    return (1);
}

FT_TEST(test_compatebility_cma_platform_maps_protects_restores_and_unmaps)
{
    const unsigned char expected_bytes[8] = {
        0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U};
    unsigned char observed_bytes[8] = {};
    ft_size_t page_size;
    int32_t page_size_status;
    int32_t protect_none_status;
    int32_t restore_status;
    int32_t unmap_status;
    void *memory_pointer;
    ft_bool payload_matches;
#if defined(_WIN32) || defined(_WIN64)
    MEMORY_BASIC_INFORMATION blocked = {};
    MEMORY_BASIC_INFORMATION restored = {};
#endif

    page_size = 0U;
    page_size_status = cmp_cma_get_page_size(&page_size);
    protect_none_status = FT_ERR_INVALID_STATE;
    restore_status = FT_ERR_INVALID_STATE;
    unmap_status = FT_ERR_INVALID_STATE;
    memory_pointer = ft_nullptr;
    payload_matches = FT_FALSE;
    if (page_size_status == FT_ERR_SUCCESS)
        memory_pointer = cmp_cma_memory_map_read_write(page_size);
    if (memory_pointer != ft_nullptr)
    {
        std::memcpy(memory_pointer, expected_bytes, sizeof(expected_bytes));
        protect_none_status = cmp_cma_memory_protect_none(memory_pointer,
            page_size);
#if defined(_WIN32) || defined(_WIN64)
        VirtualQuery(memory_pointer, &blocked, sizeof(blocked));
#endif
        if (protect_none_status == FT_ERR_SUCCESS)
            restore_status = cmp_cma_memory_protect_read_write(memory_pointer,
                page_size);
#if defined(_WIN32) || defined(_WIN64)
        VirtualQuery(memory_pointer, &restored, sizeof(restored));
        if (restored.Protect != PAGE_READWRITE)
            restore_status = FT_ERR_INVALID_STATE;
#endif
        if (restore_status == FT_ERR_SUCCESS)
        {
            std::memcpy(observed_bytes, memory_pointer,
                sizeof(observed_bytes));
            if (std::memcmp(expected_bytes, observed_bytes,
                    sizeof(expected_bytes)) == 0)
                payload_matches = FT_TRUE;
        }
        unmap_status = cmp_cma_memory_unmap(memory_pointer, page_size);
    }

    FT_ASSERT_EQ(FT_ERR_SUCCESS, page_size_status);
    FT_ASSERT(memory_pointer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, protect_none_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restore_status);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(PAGE_NOACCESS, blocked.Protect);
    FT_ASSERT_EQ(PAGE_READWRITE, restored.Protect);
#endif
    FT_ASSERT_EQ(FT_TRUE, payload_matches);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, unmap_status);
    return (1);
}

FT_TEST(test_compatebility_cma_platform_preserves_native_protection_failure)
{
    ft_size_t page_size;
    int32_t page_size_status;
    int32_t protection_status;
    void *memory_pointer;
    ft_bool mapping_released;

    page_size = 0U;
    page_size_status = cmp_cma_get_page_size(&page_size);
    protection_status = FT_ERR_INVALID_STATE;
    memory_pointer = ft_nullptr;
    mapping_released = FT_FALSE;
#if defined(_WIN32) || defined(_WIN64)
    if (page_size_status == FT_ERR_SUCCESS)
        memory_pointer = VirtualAlloc(ft_nullptr, static_cast<size_t>(page_size), MEM_RESERVE,
            PAGE_NOACCESS);
    if (memory_pointer != ft_nullptr)
    {
        protection_status = cmp_cma_memory_protect_none(memory_pointer,
            page_size);
        if (VirtualFree(memory_pointer, 0U, MEM_RELEASE) != 0)
            mapping_released = FT_TRUE;
    }
#else
    if (page_size_status == FT_ERR_SUCCESS)
        memory_pointer = cmp_cma_memory_map_read_write(page_size);
    if (memory_pointer != ft_nullptr)
    {
        unsigned char *unaligned_pointer =
            static_cast<unsigned char *>(memory_pointer) + 1U;

        protection_status = cmp_cma_memory_protect_none(unaligned_pointer,
            1U);
        if (cmp_cma_memory_unmap(memory_pointer, page_size) == FT_ERR_SUCCESS)
            mapping_released = FT_TRUE;
    }
#endif

    FT_ASSERT_EQ(FT_ERR_SUCCESS, page_size_status);
    FT_ASSERT(memory_pointer != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, protection_status);
    FT_ASSERT_EQ(FT_TRUE, mapping_released);
    return (1);
}
