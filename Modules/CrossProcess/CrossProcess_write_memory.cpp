#include "cross_process_layout.hpp"
#include "../Compatebility/compatebility_cross_process.hpp"

int32_t cp_write_memory(const cross_process_message &message,
    const uint8_t *payload, ft_size_t payload_length, int32_t error_code)
{
    if (payload == ft_nullptr && payload_length != 0)
    {
        errno = EINVAL;
        return (FT_ERR_INVALID_ARGUMENT);
    }
    cross_process_memory_layout layout;
    int32_t status = cp_memory_layout(message, layout);
    if (status != FT_ERR_SUCCESS)
        return (status);

    cmp_cross_process_mapping mapping{};
    cmp_cross_process_mutex_state mutex_state{};
    status = cmp_cross_process_open_mapping(message, &mapping);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = cmp_cross_process_lock_mutex(message, &mapping, &mutex_state);
    if (status == FT_ERR_SUCCESS)
    {
        if (mutex_state.owner_recovered == FT_TRUE)
            status = FT_ERR_INVALID_STATE;
        else if (payload_length > layout.writable_length)
            status = FT_ERR_OUT_OF_RANGE;
        else
        {
            unsigned char *destination = mapping.mapping_address + layout.data_offset;
            if (payload_length != 0)
                (void)ft_memmove(destination, payload, payload_length);
            if (payload_length < layout.writable_length)
                (void)ft_memset(destination + payload_length, 0, layout.writable_length - payload_length);
            if (layout.has_error_slot == FT_TRUE)
                (void)ft_memcpy(mapping.mapping_address + layout.error_offset, &error_code, sizeof(error_code));
        }
        const int32_t unlock_status = cmp_cross_process_unlock_mutex(message, &mapping, &mutex_state);
        if (status == FT_ERR_SUCCESS && unlock_status != FT_ERR_SUCCESS)
            status = unlock_status;
    }
    const int32_t close_status = cmp_cross_process_close_mapping(&mapping);
    if (status == FT_ERR_SUCCESS && close_status != FT_ERR_SUCCESS)
        return (close_status);
    return (status);
}
