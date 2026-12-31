#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Matchmaking/matchmaking.hpp"

FT_TEST(test_multiplayer_matchmaking_oldest)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_other_mode)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].mode = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(3U, output.first);
    FT_ASSERT_EQ(4U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_skip_unmatched)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].tolerance = 4U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(3U, output.first);
    FT_ASSERT_EQ(4U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_equal_gap)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].rating = 105U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_gap_time)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].rating = 105U;
    tickets[2].queued = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_tie_id)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].rating = 105U;
    tickets[1].queued = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_reverse_id)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].rating = 105U;
    tickets[1].queued = 3U;
    tickets[1].player = 99U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_older_last)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[3].queued = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(4U, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_timestamp_max)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].queued = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(2U, output.first);
    FT_ASSERT_EQ(1U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_exact)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[2].rating = 100U;
    tickets[0].tolerance = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_inclusive)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_long)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].rating = UINT32_MAX;
    tickets[1].rating = 0U;
    tickets[0].tolerance = UINT32_MAX;
    tickets[1].tolerance = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_reject_opponent)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[2].tolerance = 4U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(4U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_largest_id)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].player = UINT64_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(UINT64_MAX, output.first);
    FT_ASSERT_EQ(3U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_empty)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, matchmaking_select(nullptr, 0U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_single)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, matchmaking_select(tickets, 1U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_missing)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, matchmaking_select(nullptr, 2U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_oversize)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, matchmaking_select(tickets, SIZE_MAX, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_zero)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[3].player = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_duplicate)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[3].player = 1U;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_duplicate_mode)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[3].player = 1U;
    tickets[3].mode = 42U;
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, matchmaking_select(tickets, 4U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_mode)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].mode = 1U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_candidate)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[0].tolerance = 9U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}

FT_TEST(test_multiplayer_matchmaking_opponent)
{
    ft_match_ticket tickets[] = {{1U, 1U, 0U, 100U, 10U}, {2U, 2U, 0U, 110U, 10U},
        {3U, 3U, 0U, 95U, 10U}, {4U, 4U, 0U, 94U, 10U}};
    ft_match_pair output = {77U, 88U};

    tickets[1].tolerance = 9U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(77U, output.first);
    FT_ASSERT_EQ(88U, output.second);
    tickets[0].tolerance = 10U;
    tickets[1].tolerance = 10U;
    tickets[1].mode = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, matchmaking_select(tickets, 2U, output));
    FT_ASSERT_EQ(1U, output.first);
    FT_ASSERT_EQ(2U, output.second);
    return (1);
}
