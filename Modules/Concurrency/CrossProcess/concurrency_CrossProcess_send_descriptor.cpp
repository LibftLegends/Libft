#include "../../System/Compatebility/compatebility_cross_process.hpp"

int32_t cp_send_descriptor(int32_t socket_file_descriptor,
    const cross_process_message &message)
{
    return (cmp_cross_process_send_descriptor(socket_file_descriptor, message));
}
