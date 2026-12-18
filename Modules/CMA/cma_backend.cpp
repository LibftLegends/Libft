#include "CMA.hpp"
#include "cma_internal.hpp"

#include "../Errno/errno.hpp"
#include "../Basic/basic.hpp"
#include <cstdlib>
#include <cstring>
#include "../Basic/limits.hpp"

static cma_backend_hooks g_cma_backend_hooks = {nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr, nullptr};
static ft_bool g_cma_backend_enabled = FT_FALSE;

static void cma_backend_set_error(int32_t *error_code, int32_t value)
{
    if (error_code != nullptr)
        *error_code = value;
    return ;
}

static ft_size_t cma_backend_query_size(const void *memory_pointer)
{
    if (!g_cma_backend_hooks.get_allocation_size)
        return (0);
    return (g_cma_backend_hooks.get_allocation_size(memory_pointer,
            g_cma_backend_hooks.user_data));
}

static ft_bool cma_backend_query_ownership(const void *memory_pointer)
{
    if (!g_cma_backend_hooks.owns_allocation)
        return (FT_FALSE);
    if (!memory_pointer)
        return (FT_FALSE);
    if (g_cma_backend_hooks.owns_allocation(memory_pointer,
            g_cma_backend_hooks.user_data) == FT_TRUE)
        return (FT_TRUE);
    return (FT_FALSE);
}

int32_t cma_set_backend(const cma_backend_hooks *hooks)
{
    if (!hooks || !hooks->allocate || !hooks->deallocate
        || !hooks->get_allocation_size || !hooks->owns_allocation)
        return (FT_ERR_INVALID_ARGUMENT);
    if (cma_enable_thread_safety() != FT_ERR_SUCCESS)
        return (FT_ERR_INITIALIZATION_FAILED);
    if (cma_metadata_make_writable() != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_STATE);
    cma_metadata_make_inaccessible();
    g_cma_backend_hooks = *hooks;
    g_cma_backend_enabled = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t cma_clear_backend(void)
{
    std::memset(&g_cma_backend_hooks, 0, sizeof(g_cma_backend_hooks));
    g_cma_backend_enabled = FT_FALSE;
    return (FT_ERR_SUCCESS);
}

ft_bool cma_backend_is_enabled(void)
{
    if (g_cma_backend_enabled)
        return (FT_TRUE);
    return (FT_FALSE);
}

ft_bool cma_backend_owns_pointer(const void *memory_pointer)
{
    if (!g_cma_backend_enabled)
        return (FT_FALSE);
    return (cma_backend_query_ownership(memory_pointer));
}

static void cma_backend_record_allocation(void *memory_pointer)
{
    ft_size_t allocation_size = cma_backend_query_size(memory_pointer);
    g_cma_allocation_count++;
    if (allocation_size != 0)
    {
        g_cma_current_bytes += allocation_size;
        if (g_cma_current_bytes > g_cma_peak_bytes)
            g_cma_peak_bytes = g_cma_current_bytes;
    }
    return ;
}

void *cma_backend_allocate(ft_size_t size, int32_t *error_code)
{
    if (!g_cma_backend_enabled)
    {
        cma_backend_set_error(error_code, FT_ERR_INVALID_STATE);
        return (nullptr);
    }
    if (!g_cma_backend_hooks.allocate)
    {
        cma_backend_set_error(error_code, FT_ERR_INVALID_STATE);
        return (nullptr);
    }
    if (size == 0)
        size = 1;
    void *memory_pointer = g_cma_backend_hooks.allocate(size,
            g_cma_backend_hooks.user_data);
    if (!memory_pointer)
    {
        cma_backend_set_error(error_code, FT_ERR_NO_MEMORY);
        return (nullptr);
    }
    cma_backend_record_allocation(memory_pointer);
    cma_backend_set_error(error_code, FT_ERR_SUCCESS);
    return (memory_pointer);
}

int32_t cma_backend_deallocate(void *memory_pointer)
{
    if (!memory_pointer)
        return (FT_ERR_SUCCESS);
    if (!g_cma_backend_enabled)
        return (FT_ERR_INVALID_STATE);
    if (!g_cma_backend_hooks.deallocate)
        return (FT_ERR_INVALID_STATE);
    ft_size_t allocation_size = cma_backend_query_size(memory_pointer);
    if (allocation_size != 0)
    {
        if (g_cma_current_bytes >= allocation_size)
            g_cma_current_bytes -= allocation_size;
        else
            g_cma_current_bytes = 0;
    }
    g_cma_free_count++;
    g_cma_backend_hooks.deallocate(memory_pointer, g_cma_backend_hooks.user_data);
    return (FT_ERR_SUCCESS);
}

void *cma_backend_aligned_allocate(ft_size_t alignment, ft_size_t size,
        int32_t *error_code)
{
    if (!g_cma_backend_enabled)
    {
        cma_backend_set_error(error_code, FT_ERR_INVALID_STATE);
        return (nullptr);
    }
    void *memory_pointer;
    if (g_cma_backend_hooks.aligned_allocate)
        memory_pointer = g_cma_backend_hooks.aligned_allocate(alignment,
                size, g_cma_backend_hooks.user_data);
    else
        memory_pointer = g_cma_backend_hooks.allocate(size,
                g_cma_backend_hooks.user_data);
    if (!memory_pointer)
    {
        cma_backend_set_error(error_code, FT_ERR_NO_MEMORY);
        return (nullptr);
    }
    if (alignment == 0U || reinterpret_cast<uintptr_t>(memory_pointer) % alignment != 0U)
    {
        g_cma_backend_hooks.deallocate(memory_pointer, g_cma_backend_hooks.user_data);
        cma_backend_set_error(error_code, FT_ERR_INVALID_ARGUMENT);
        return (nullptr);
    }
    cma_backend_record_allocation(memory_pointer);
    cma_backend_set_error(error_code, FT_ERR_SUCCESS);
    return (memory_pointer);
}

void *cma_backend_reallocate(void *memory_pointer, ft_size_t size,
        int32_t *error_code)
{
    if (!g_cma_backend_enabled)
    {
        cma_backend_set_error(error_code, FT_ERR_INVALID_STATE);
        return (nullptr);
    }
    if (!memory_pointer)
        return (cma_backend_allocate(size, error_code));
    if (size == 0)
    {
        cma_backend_set_error(error_code, cma_backend_deallocate(memory_pointer));
        return (nullptr);
    }
    ft_size_t previous_size = cma_backend_query_size(memory_pointer);
    if (g_cma_backend_hooks.reallocate)
    {
        void *new_pointer = g_cma_backend_hooks.reallocate(memory_pointer,
                size, g_cma_backend_hooks.user_data);
        if (!new_pointer)
        {
            cma_backend_set_error(error_code, FT_ERR_NO_MEMORY);
            return (nullptr);
        }
        ft_size_t new_size_value = cma_backend_query_size(new_pointer);
        if (previous_size != 0)
        {
            if (g_cma_current_bytes >= previous_size)
                g_cma_current_bytes -= previous_size;
            else
                g_cma_current_bytes = 0;
        }
        if (new_size_value != 0)
        {
            g_cma_current_bytes += new_size_value;
            if (g_cma_current_bytes > g_cma_peak_bytes)
                g_cma_peak_bytes = g_cma_current_bytes;
        }
        cma_backend_set_error(error_code, FT_ERR_SUCCESS);
        return (new_pointer);
    }
    void *new_pointer = cma_backend_allocate(size, error_code);
    if (!new_pointer)
        return (nullptr);
    ft_size_t copy_size = previous_size;
    if (copy_size > size)
        copy_size = size;
    if (copy_size != 0)
        ft_memcpy(new_pointer, memory_pointer, copy_size);
    cma_backend_set_error(error_code, cma_backend_deallocate(memory_pointer));
    return (new_pointer);
}

ft_size_t cma_backend_block_size(const void *memory_pointer)
{
    if (!g_cma_backend_enabled || !memory_pointer)
        return (0);
    if (!cma_backend_query_ownership(memory_pointer))
        return (0);
    return (cma_backend_query_size(memory_pointer));
}

int32_t cma_backend_checked_block_size(const void *memory_pointer,
        ft_size_t *block_size)
{
    if (!block_size)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!g_cma_backend_enabled || !memory_pointer)
        return (FT_ERR_INVALID_STATE);
    if (!cma_backend_query_ownership(memory_pointer))
        return (FT_ERR_INVALID_STATE);
    *block_size = cma_backend_query_size(memory_pointer);
    return (FT_ERR_SUCCESS);
}
