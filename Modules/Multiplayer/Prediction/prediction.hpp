#ifndef FT_MULTIPLAYER_PREDICTION_HPP
# define FT_MULTIPLAYER_PREDICTION_HPP

#include "../Replication/replication.hpp"

struct ft_predicted_input
{
    uint64_t tick;
    uint64_t actions;
};

typedef int32_t (*ft_predict_step)(void *context, const ft_predicted_input &input,
    uint64_t (&fields)[64]) noexcept;

int32_t prediction_reconcile(const ft_replica &confirmed, const ft_predicted_input *history,
    ft_size_t count, ft_predict_step step, void *context, ft_replica &output) noexcept;

#endif
