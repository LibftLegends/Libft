#include "../../Modules/Multiplayer/Session/session.hpp"
#include "../../Modules/Multiplayer/Matchmaking/matchmaking.hpp"
#include "../../Modules/Multiplayer/Synchronisation/synchronisation.hpp"
#include "../../Modules/Multiplayer/Prediction/prediction.hpp"
#include <cstdio>

static int32_t advance(void *, const ft_predicted_input &input, uint64_t (&positions)[64]) noexcept
{
    positions[0] += input.actions & 1U;
    positions[1] += (input.actions >> 1U) & 1U;
    return (FT_ERR_SUCCESS);
}

static int32_t send_snapshot(const ft_replica *previous, const ft_replica &host,
    ft_replica &client) noexcept
{
    uint8_t bytes[544] = {};
    ft_size_t size = 0U;
    const int32_t status = replica_encode(previous, host, bytes, sizeof(bytes), size);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (replica_apply(client, bytes, size));
}

static int32_t race(ft_multiplayer_session &session, const ft_match_pair &match) noexcept
{
    ft_entity_handle first = {};
    ft_entity_handle second = {};
    int32_t status = session.join(match.first, first);
    if (status == FT_ERR_SUCCESS)
        status = session.join(match.second, second);
    if (status == FT_ERR_SUCCESS)
        status = session.set_ready(first, FT_TRUE);
    if (status == FT_ERR_SUCCESS)
        status = session.set_ready(second, FT_TRUE);
    if (status == FT_ERR_SUCCESS)
        status = session.start(2U);
    if (status != FT_ERR_SUCCESS)
        return (status);

    ft_replica host = {1U, 1U, {}};
    ft_replica client;
    status = send_snapshot(nullptr, host, client);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const ft_predicted_input inputs[] = {{2U, 3U}, {3U, 1U}, {4U, 3U}, {5U, 3U}};
    ft_replica predicted;
    status = prediction_reconcile(client, inputs, 4U, advance, nullptr, predicted);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (predicted.fields[0] != 4U || predicted.fields[1] != 3U)
        return (FT_ERR_INVALID_STATE);

    // The host rules out the first runner's move on the second tick.
    const ft_replica start = host;
    host.tick = 2U;
    host.fields[1] = 1U;
    status = send_snapshot(&start, host, client);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = prediction_reconcile(client, inputs, 4U, advance, nullptr, predicted);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (predicted.fields[0] != 3U || predicted.fields[1] != 3U)
        return (FT_ERR_INVALID_STATE);

    const uint64_t ticks[] = {client.tick, predicted.tick};
    ft_tick_sync clock = {};
    ft_tick_pair pair = {};
    status = sync_observe(clock, 10U, 12U, client.tick);
    if (status == FT_ERR_SUCCESS)
        status = sync_playback(clock, 14U, 0U, ticks, 2U, pair);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (ticks[pair.first] != 5U || pair.first != pair.second)
        return (FT_ERR_INVALID_STATE);
    return (session.finish());
}

int main()
{
    const ft_match_ticket queue[] = {{12, 0, 1, 100, 10}, {14, 1, 1, 160, 10}, {36, 2, 1, 105, 10}};
    ft_match_pair pair = {};
    ft_multiplayer_session session;
    if (matchmaking_select(queue, 3U, pair) != FT_ERR_SUCCESS || pair.first != 12U || pair.second != 36U
        || session.initialize(2U) != FT_ERR_SUCCESS || race(session, pair) != FT_ERR_SUCCESS
        || session.destroy() != FT_ERR_SUCCESS)
        return (1);
    std::printf("Runners 12 and 36 drew 3-3 after correction.\n");
    return (0);
}
