#include "cross_process_layout.hpp"
#include "../Basic/limits.hpp"
#include "../CMA/CMA.hpp"
#include "../Compatebility/compatebility_cross_process.hpp"

int32_t cp_receive_memory(int32_t socket_file_descriptor, cross_process_read_result &result)
{
    result.consumed = FT_FALSE;
    cross_process_message message;
    int32_t status = cp_receive_descriptor(socket_file_descriptor, message);
    if (status != FT_ERR_SUCCESS)
        return (status);
    cross_process_memory_layout layout;
    status = cp_memory_layout(message, layout);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (layout.readable_length == FT_SYSTEM_SIZE_MAX)
        return (FT_ERR_OUT_OF_RANGE);

    cmp_cross_process_mapping mapping{};
    status = cmp_cross_process_open_mapping(message, &mapping);
    if (status != FT_ERR_SUCCESS)
    {
        if (errno == ENOENT)
            return (FT_ERR_IO);
        return (status);
    }

    ft_string staged_name;
    ft_string staged_payload;
    char *payload_buffer = ft_nullptr;
    status = staged_name.initialize(message.shared_memory_name);
    if (status == FT_ERR_SUCCESS)
    {
        payload_buffer = static_cast<char *>(cma_malloc(layout.readable_length + 1U));
        if (payload_buffer == ft_nullptr)
            status = FT_ERR_NO_MEMORY;
        else
        {
            payload_buffer[layout.readable_length] = '\0';
            status = ft_string_take_owned_buffer(staged_payload, payload_buffer, layout.readable_length);
            if (status != FT_ERR_SUCCESS)
                cma_free(payload_buffer);
        }
    }

    cmp_cross_process_mutex_state mutex_state{};
    if (status == FT_ERR_SUCCESS)
        status = cmp_cross_process_lock_mutex(message, &mapping, &mutex_state);
    if (status == FT_ERR_SUCCESS)
    {
        if (mutex_state.owner_recovered == FT_TRUE)
            status = FT_ERR_INVALID_STATE;
        else
        {
            unsigned char *source = mapping.mapping_address + layout.data_offset;
            (void)ft_memcpy(payload_buffer, source, layout.readable_length);
            (void)ft_memset(source, 0, layout.readable_length);
            result.consumed = FT_TRUE;
        }
        const int32_t unlock_status = cmp_cross_process_unlock_mutex(message, &mapping, &mutex_state);
        if (unlock_status != FT_ERR_SUCCESS)
            status = unlock_status;
    }
    const int32_t close_status = cmp_cross_process_close_mapping(&mapping);
    if (result.consumed == FT_TRUE)
    {
        int32_t publish_status = result.shared_memory_name.move(staged_name);
        if (publish_status == FT_ERR_SUCCESS)
            publish_status = result.payload.move(staged_payload);
        if (status == FT_ERR_SUCCESS)
            status = publish_status;
    }
    if (close_status != FT_ERR_SUCCESS)
        return (close_status);
    return (status);
}
