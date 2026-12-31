#include "../../Modules/Multiplayer/Prediction/prediction.hpp"
#include <cstdio>

static int32_t apply_input(void *, const ft_predicted_input &input, uint64_t (&fields)[64]) noexcept
{
    fields[0] += input.actions;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_predicted_input history[64] = {};
    ft_replica receiver;
    uint64_t tick = 1U;
    while (tick <= 4096U)
    {
        const ft_replica authoritative = {1U, tick, {tick * 5U}};
        uint8_t bytes[544] = {};
        ft_size_t size = 0U;
        if (replica_encode(nullptr, authoritative, bytes, 544U, size) != FT_ERR_SUCCESS
            || replica_apply(receiver, bytes, size) != FT_ERR_SUCCESS)
            return (1);
        uint64_t index = 0U;
        while (index < 64U)
        {
            history[index] = {tick + index, index};
            ++index;
        }
        const uint64_t pending = tick % 64U;
        ft_replica predicted = {};
        if (prediction_reconcile(receiver, history, pending + 1U, apply_input, nullptr, predicted)
            != FT_ERR_SUCCESS || predicted.tick != tick + pending
            || predicted.fields[0] != tick * 5U + pending * (pending + 1U) / 2U
            || receiver.fields[0] != tick * 5U)
            return (1);
        ++tick;
    }
    std::printf("4096 network corrections verified\n");
    return (0);
}
