#include "../../Modules/Multiplayer/Session/session.hpp"
#include <cstdio>

int main()
{
    ft_multiplayer_session session;
    ft_entity_handle handles[64] = {};
    if (session.initialize(64U) != FT_ERR_SUCCESS)
        return (1);
    uint32_t round = 0U;
    while (round < 256U)
    {
        uint32_t index = 0U;
        while (index < 64U)
        {
            const ft_entity_handle previous = handles[index];
            uint64_t id = 0U;
            if (session.join(index + 1U, handles[index]) != FT_ERR_SUCCESS
                || session.identify(previous, id) != FT_ERR_NOT_FOUND
                || session.identify(handles[index], id) != FT_ERR_SUCCESS || id != index + 1U
                || session.set_ready(handles[index], FT_TRUE) != FT_ERR_SUCCESS)
                return (1);
            ++index;
        }
        if (session.start(64U) != FT_ERR_SUCCESS || !session.playing())
            return (1);
        while (index)
        {
            --index;
            if (session.leave(handles[index]) != FT_ERR_SUCCESS || session.size() != index
                || session.playing() != (index != 0U))
                return (1);
        }
        ++round;
    }
    std::printf("16384 player lifetimes verified\n");
    return (0);
}
