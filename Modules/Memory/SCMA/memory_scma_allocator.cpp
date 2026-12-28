#include <cstdlib>
#include <cstring>
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Core/Basic/limits.hpp"
#include "SCMA.hpp"
#include "scma_internal.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

// Keep generations unique across allocator shutdown and reinitialization.
static ft_size_t g_scma_last_generation = 0;

int32_t    scma_initialize(ft_size_t initial_capacity)
{
    int32_t thread_safety_result;
    unsigned char *&heap_data = scma_heap_data_ref();
    scma_block *&blocks_data = scma_blocks_data_ref();
    ft_size_t &heap_capacity = scma_heap_capacity_ref();
    ft_size_t &block_capacity = scma_block_capacity_ref();
    ft_size_t &block_count = scma_block_count_ref();
    ft_size_t &used_size = scma_used_size_ref();
    ft_size_t &live_size = scma_live_size_ref();
    int32_t &initialised = scma_initialised_ref();

    thread_safety_result = scma_enable_thread_safety();
    if (thread_safety_result != FT_ERR_SUCCESS)
        return (static_cast<uint32_t>(thread_safety_result));
    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
    }
    if (initialised)
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_ALREADY_INITIALISED)));
    }
    if (initial_capacity == 0)
        initial_capacity = 1024;
    if (initial_capacity > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX))
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_OUT_OF_RANGE)));
    }
    if (heap_data)
    {
        std::free(heap_data);
        heap_data = ft_nullptr;
    }
    heap_capacity = 0;
    if (!scma_should_fail_allocation(scma_allocation_site::initial_heap))
        heap_data = static_cast<unsigned char *>(
            std::malloc(FT_UINT64_TO_NATIVE_SIZE_CAST(initial_capacity)));
    if (!heap_data)
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_NO_MEMORY)));
    }
    heap_capacity = initial_capacity;
    if (blocks_data)
    {
        std::free(blocks_data);
        blocks_data = ft_nullptr;
    }
    block_capacity = 0;
    block_count = 0;
    used_size = 0;
    live_size = 0;
    scma_live_head_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_live_tail_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_free_head_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_compaction_needed_ref() = FT_FALSE;
    scma_reset_compaction();
    initialised = 1;
    return (static_cast<uint32_t>(scma_unlock_and_return_int(FT_ERR_SUCCESS)));
}

void    scma_shutdown(void)
{
    unsigned char *&heap_data = scma_heap_data_ref();
    scma_block *&blocks_data = scma_blocks_data_ref();
    ft_size_t &heap_capacity = scma_heap_capacity_ref();
    ft_size_t &block_capacity = scma_block_capacity_ref();
    ft_size_t &block_count = scma_block_count_ref();
    ft_size_t &used_size = scma_used_size_ref();
    ft_size_t &live_size = scma_live_size_ref();
    int32_t &initialised = scma_initialised_ref();

    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return ;
    }
    if (!initialised)
    {
        scma_unlock_and_return_void();
        return ;
    }
    if (heap_data)
    {
        scma_secure_bzero(heap_data, heap_capacity);
#ifdef LIBFT_TEST_BUILD
        if (scma_release_for_test)
            scma_release_for_test(heap_data, heap_capacity);
#endif
        std::free(heap_data);
        heap_data = ft_nullptr;
    }
    if (blocks_data)
    {
        scma_secure_bzero(blocks_data, block_capacity * sizeof(scma_block));
#ifdef LIBFT_TEST_BUILD
        if (scma_release_for_test)
            scma_release_for_test(blocks_data, block_capacity * sizeof(scma_block));
#endif
        std::free(blocks_data);
        blocks_data = ft_nullptr;
    }
    heap_capacity = 0;
    block_capacity = 0;
    block_count = 0;
    used_size = 0;
    live_size = 0;
    scma_live_head_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_live_tail_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_free_head_ref() = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
    scma_compaction_needed_ref() = FT_FALSE;
    scma_reset_compaction();
    initialised = 0;
    scma_unlock_and_return_void();
    return ;
}

#ifdef LIBFT_TEST_BUILD
void    scma_test_secure_wipe_runtime(void)
{
    unsigned char *&heap_data = scma_heap_data_ref();
    scma_block *&blocks_data = scma_blocks_data_ref();

    scma_secure_bzero(heap_data, scma_heap_capacity_ref());
    scma_secure_bzero(blocks_data, scma_block_capacity_ref() * sizeof(scma_block));
    return ;
}
#endif

int32_t    scma_is_initialised(void)
{
    int32_t initialised;

    initialised = 0;
    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (0);
    }
    if (scma_initialised_ref())
    {
        initialised = 1;
    }
    return (scma_unlock_and_return_int(initialised));
}

scma_handle    scma_allocate(ft_size_t size)
{
    scma_handle result_handle;
    ft_size_t required_size;
    ft_size_t index;
    scma_block *block;
    ft_size_t &used_size = scma_used_size_ref();
    ft_size_t &live_size = scma_live_size_ref();
    ft_size_t &block_count = scma_block_count_ref();

    result_handle = scma_invalid_handle();
    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (result_handle);
    }
    if (!scma_initialised_ref())
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (size == 0)
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX))
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (g_scma_last_generation == static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX) - 1)
        return (scma_unlock_and_return_handle(result_handle));
    required_size = used_size + size;
    if (required_size < used_size)
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (required_size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX))
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (scma_take_free_span(size, &index) != FT_ERR_SUCCESS)
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (index != static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX))
    {
        block = &scma_blocks_data_ref()[index];
        block->in_use = 1;
        block->generation = ++g_scma_last_generation;
        block->prev_index = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
        block->next_index = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
#ifdef LIBFT_TEST_BUILD
        block->leak_ignored = FT_FALSE;
        scma_capture_leak_stack(block, 2);
#endif
        scma_link_block_at_tail(index);
        const ft_size_t block_end = block->offset + block->size;
        if (block_end > used_size)
            used_size = block_end;
        live_size += size;
        result_handle.index = index;
        result_handle.generation = block->generation;
        return (scma_unlock_and_return_handle(result_handle));
    }
    if (scma_compaction_needed_ref() == FT_TRUE)
    {
        if (scma_compact_incremental(static_cast<ft_size_t>(65536))
                != FT_ERR_SUCCESS)
            return (scma_unlock_and_return_handle(result_handle));
        if (scma_compaction_needed_ref() == FT_TRUE
            && scma_compact() != FT_ERR_SUCCESS)
            return (scma_unlock_and_return_handle(result_handle));
        required_size = used_size + size;
        if (required_size < used_size)
            return (scma_unlock_and_return_handle(result_handle));
    }
    if (required_size > scma_heap_capacity_ref()
        && scma_compaction_needed_ref() == FT_TRUE)
    {
        if (scma_compact() != FT_ERR_SUCCESS)
            return (scma_unlock_and_return_handle(result_handle));
        if (size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX) - used_size)
            return (scma_unlock_and_return_handle(result_handle));
        required_size = used_size + size;
    }
    if (!scma_ensure_block_capacity(block_count + 1)
        || !scma_ensure_capacity(required_size))
    {
        return (scma_unlock_and_return_handle(result_handle));
    }
    scma_discard_free_spans_from(used_size);
    {
        scma_block *&blocks_data = scma_blocks_data_ref();
        ft_size_t new_index;

        new_index = block_count;
        block = &blocks_data[new_index];
        block->offset = used_size;
        block->size = size;
        block->in_use = 1;
        block->generation = ++g_scma_last_generation;
        block->prev_index = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
        block->next_index = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
        block->next_free_index = static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX);
        std::memset(scma_get_heap_data() + used_size, 0,
            FT_UINT64_TO_NATIVE_SIZE_CAST(size));
#ifdef LIBFT_TEST_BUILD
        block->leak_ignored = FT_FALSE;
        scma_capture_leak_stack(block, 2);
#endif
        block_count = block_count + 1;
        scma_link_block_at_tail(new_index);
        used_size += size;
        live_size += size;
        result_handle.index = new_index;
        result_handle.generation = block->generation;
        return (scma_unlock_and_return_handle(result_handle));
    }
}

int32_t    scma_free(scma_handle handle)
{
    scma_block *block;
    ft_size_t block_offset;
    ft_size_t block_size;
    ft_size_t &used_size = scma_used_size_ref();
    ft_bool was_tail;

    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
    }
    if (!scma_validate_handle(handle, &block))
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_INVALID_HANDLE)));
    }
    block_offset = block->offset;
    block_size = block->size;
    was_tail = FT_FALSE;
    if (block_offset <= used_size && block_size == used_size - block_offset)
        was_tail = FT_TRUE;
    scma_secure_bzero(scma_get_heap_data() + block_offset, block_size);
    scma_unlink_block(handle.index);
    block->in_use = 0;
#ifdef LIBFT_TEST_BUILD
    block->leak_ignored = FT_FALSE;
    block->leak_stack_frame_count = 0;
    block->leak_test_name = nullptr;
#endif
    if (scma_live_size_ref() >= block_size)
        scma_live_size_ref() -= block_size;
    else
        scma_live_size_ref() = 0;
    scma_push_free_block(handle.index);
    scma_coalesce_free_block(handle.index);
    if (was_tail == FT_TRUE)
    {
        const ft_size_t live_tail_index = scma_live_tail_ref();
        const scma_block_span span = scma_get_block_span();

        /* The coalesced free range gives an upper bound for the live end.
         * If the last linked handle reaches it, there is nothing to scan.
         * Hole reuse can change link order, so keep the general fallback. */
        if (scma_live_size_ref() == 0)
            used_size = 0;
        else if (live_tail_index < span.count && span.data[live_tail_index].in_use
            && span.data[live_tail_index].offset <= block->offset
            && span.data[live_tail_index].size
                == block->offset - span.data[live_tail_index].offset)
            used_size = block->offset;
        else
            scma_recompute_used_size();
    }
    else
    {
        scma_reset_compaction();
        scma_compaction_needed_ref() = FT_TRUE;
    }
    return (static_cast<uint32_t>(scma_unlock_and_return_int(FT_ERR_SUCCESS)));
}

int32_t    scma_resize(scma_handle handle, ft_size_t new_size)
{
    scma_block *block;
    ft_size_t old_size;
    ft_size_t required_size;
    ft_size_t old_offset;
    unsigned char *heap_data;
    ft_size_t &used_size = scma_used_size_ref();
    ft_size_t &live_size = scma_live_size_ref();

    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
    }
    if (new_size == 0)
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_INVALID_ARGUMENT)));
    }
    if (!scma_validate_handle(handle, &block))
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_INVALID_HANDLE)));
    }
    old_size = block->size;
    old_offset = block->offset;
    // Shrinking an interior block leaves the live end unchanged.
    // Growth takes place at the live end, with relocation if necessary.
    if (new_size == old_size)
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_SUCCESS)));
    heap_data = scma_get_heap_data();
    if (new_size < old_size)
    {
        scma_secure_bzero(heap_data + old_offset + new_size,
            old_size - new_size);
        block->size = new_size;
        if (live_size >= old_size - new_size)
            live_size -= old_size - new_size;
        else
            live_size = 0;
        if (old_offset <= used_size && old_size == used_size - old_offset)
            used_size = old_offset + new_size;
        else
        {
            scma_reset_compaction();
            scma_compaction_needed_ref() = FT_TRUE;
        }
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_SUCCESS)));
    }
    if (old_offset <= used_size && old_size == used_size - old_offset)
    {
        if (new_size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX) - old_offset)
            return (static_cast<uint32_t>(scma_unlock_and_return_int(
                        FT_ERR_OUT_OF_RANGE)));
        required_size = old_offset + new_size;
        if (!scma_ensure_capacity(required_size))
            return (static_cast<uint32_t>(scma_unlock_and_return_int(
                        FT_ERR_NO_MEMORY)));
        scma_discard_free_spans_from(used_size);
        std::memset(scma_get_heap_data() + old_offset + old_size, 0,
            FT_UINT64_TO_NATIVE_SIZE_CAST(new_size - old_size));
        block->size = new_size;
        used_size = required_size;
        live_size += new_size - old_size;
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_SUCCESS)));
    }
    if (new_size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX) - used_size)
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_OUT_OF_RANGE)));
    }
    required_size = used_size + new_size;
    if (required_size > scma_heap_capacity_ref()
        && scma_compaction_needed_ref() == FT_TRUE)
    {
        if (scma_compact() != FT_ERR_SUCCESS)
            return (static_cast<uint32_t>(scma_unlock_and_return_int(
                        FT_ERR_INVALID_STATE)));
        old_offset = block->offset;
        heap_data = scma_get_heap_data();
        if (old_offset <= used_size && old_size == used_size - old_offset)
        {
            if (new_size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX)
                - old_offset)
                return (static_cast<uint32_t>(scma_unlock_and_return_int(
                            FT_ERR_OUT_OF_RANGE)));
            required_size = old_offset + new_size;
            if (!scma_ensure_capacity(required_size))
                return (static_cast<uint32_t>(scma_unlock_and_return_int(
                            FT_ERR_NO_MEMORY)));
            std::memset(scma_get_heap_data() + old_offset + old_size, 0,
                FT_UINT64_TO_NATIVE_SIZE_CAST(new_size - old_size));
            block->size = new_size;
            used_size = required_size;
            live_size += new_size - old_size;
            return (static_cast<uint32_t>(scma_unlock_and_return_int(
                        FT_ERR_SUCCESS)));
        }
        if (new_size > static_cast<ft_size_t>(FT_SYSTEM_SIZE_MAX) - used_size)
            return (static_cast<uint32_t>(scma_unlock_and_return_int(
                        FT_ERR_OUT_OF_RANGE)));
        required_size = used_size + new_size;
    }
    if (!scma_ensure_capacity(required_size))
    {
        return (static_cast<uint32_t>(scma_unlock_and_return_int(
                    FT_ERR_NO_MEMORY)));
    }
    scma_discard_free_spans_from(used_size);
    heap_data = scma_get_heap_data();
    std::memmove(heap_data + used_size, heap_data + old_offset, old_size);
    std::memset(heap_data + used_size + old_size, 0,
        FT_UINT64_TO_NATIVE_SIZE_CAST(new_size - old_size));
    scma_secure_bzero(heap_data + old_offset, old_size);
    scma_unlink_block(handle.index);
    block->offset = used_size;
    block->size = new_size;
    scma_link_block_at_tail(handle.index);
    used_size = required_size;
    live_size += new_size - old_size;
    scma_compaction_needed_ref() = FT_TRUE;
    scma_reset_compaction();
    return (static_cast<uint32_t>(scma_unlock_and_return_int(FT_ERR_SUCCESS)));
}

ft_size_t    scma_get_size(scma_handle handle)
{
    ft_size_t size_result;
    scma_block *block;

    size_result = 0;
    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (0);
    }
    if (!scma_validate_handle(handle, &block))
    {
        return (scma_unlock_and_return_size(0));
    }
    size_result = block->size;
    return (scma_unlock_and_return_size(size_result));
}

int32_t    scma_handle_is_valid(scma_handle handle)
{
    int32_t valid;

    valid = 0;
    if (scma_mutex_lock() != FT_ERR_SUCCESS)
    {
        return (0);
    }
    if (scma_validate_handle(handle, ft_nullptr))
    {
        valid = 1;
        return (scma_unlock_and_return_int(valid));
    }
    return (scma_unlock_and_return_int(valid));
}
