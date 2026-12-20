#ifndef TEST_CARD_GAME_REPLAY_FIXTURE_HPP
# define TEST_CARD_GAME_REPLAY_FIXTURE_HPP

#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/CardGame/card_game_replay.hpp"
#include "../../Modules/File/file_utils.hpp"

inline card_game_replay_header replay_header()
{
    card_game_replay_header header{};

    header.visibility_mode = CARD_GAME_REPLAY_FULL_INFORMATION;
    header.profile_id = 1U;
    header.format_id = 2U;
    header.corpus_version = 3U;
    header.rules_hash = 44U;
    return (header);
}

inline card_game_replay_event replay_event(uint64_t sequence)
{
    card_game_replay_event event{};

    event.sequence = sequence;
    event.command_type = CARD_GAME_INTENT_END_TURN;
    event.player_id = 1U;
    event.state_hash_before = 19U;
    event.state_hash_after = 29U;
    return (event);
}

inline int32_t populate_replay(card_game_replay &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(2U)));
    return (1);
}

inline int32_t check_replay(const card_game_replay &owner)
{
    card_game_replay_header header{};
    card_game_replay_event event{};

    FT_ASSERT_EQ(1U, owner.event_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_header(&header));
    FT_ASSERT_EQ(44U, header.rules_hash);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_event(0U, &event));
    FT_ASSERT_EQ(2U, event.sequence);
    FT_ASSERT_EQ(CARD_GAME_INTENT_END_TURN, event.command_type);
    FT_ASSERT_EQ(29U, event.state_hash_after);
    return (1);
}

inline int32_t prepare_replay_engine(card_game_engine &engine)
{
    const card_game_rules rules{2U, 4U, 20U, 5U, 10U, 10U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(rules));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    return (1);
}

#endif
