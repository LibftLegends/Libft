#include "communication.hpp"

int32_t ai_broadcast(const ft_ai_listener &sender, ft_ai_listener *listeners,
    ft_size_t count, uint32_t range, ft_ai_memory message, uint64_t now,
    ft_size_t &cursor) noexcept
{
    if (!sender.id || (!listeners && count) || cursor > count || !message.subject
        || message.observed > now || now - message.observed >= message.lifetime)
        return (FT_ERR_INVALID_ARGUMENT);
    uint64_t limit = static_cast<uint64_t>(range) * range;
    while (cursor < count)
    {
        ft_ai_listener &listener = listeners[cursor];
        if (!listener.id)
            return (FT_ERR_INVALID_ARGUMENT);
        int64_t horizontal = static_cast<int64_t>(listener.x) - sender.x;
        int64_t vertical = static_cast<int64_t>(listener.y) - sender.y;
        if (horizontal < 0)
            horizontal = -horizontal;
        if (vertical < 0)
            vertical = -vertical;
        uint64_t width = static_cast<uint64_t>(horizontal);
        uint64_t height = static_cast<uint64_t>(vertical);
        if (listener.id != sender.id && width * width <= limit
            && height * height <= limit - width * width)
        {
            int32_t status = ai_remember(listener.memory, message, now);
            if (status != FT_ERR_SUCCESS && status != FT_ERR_INVALID_OPERATION)
                return (status);
        }
        cursor++;
    }
    return (FT_ERR_SUCCESS);
}
