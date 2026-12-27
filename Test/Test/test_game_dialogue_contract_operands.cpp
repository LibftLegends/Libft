#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_behavior_profile.hpp"
#include "../../Modules/Game/game_dialogue_script.hpp"

// GBED-77
FT_TEST(test_game_behavior_contract_profile_initialize_actions_fresh)
{
    game_behavior_profile owner;
    ft_vector<game_behavior_action> actions;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_profile_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, 0.25, 0.75, actions);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_profile_id());
    return (1);
}

// GBED-78
FT_TEST(test_game_behavior_contract_profile_initialize_actions_destroyed)
{
    game_behavior_profile owner;
    ft_vector<game_behavior_action> actions;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_profile_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(actions));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, 0.25, 0.75, actions);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_profile_id());
    return (1);
}

// GBED-79
FT_TEST(test_game_behavior_contract_profile_set_actions_fresh)
{
    game_behavior_profile owner;
    ft_vector<game_behavior_action> actions;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_profile_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_actions(actions);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_profile_id());
    return (1);
}

// GBED-80
FT_TEST(test_game_behavior_contract_profile_set_actions_destroyed)
{
    game_behavior_profile owner;
    ft_vector<game_behavior_action> actions;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_profile_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(actions));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_actions(actions);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_profile_id());
    return (1);
}

// GBED-81
FT_TEST(test_game_behavior_contract_line_initialize_speaker_fresh)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_line_ids.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-82
FT_TEST(test_game_behavior_contract_line_initialize_speaker_destroyed)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_line_ids.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(speaker));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-83
FT_TEST(test_game_behavior_contract_line_initialize_text_fresh)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, speaker.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_line_ids.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-84
FT_TEST(test_game_behavior_contract_line_initialize_text_destroyed)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, speaker.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_line_ids.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(text));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-85
FT_TEST(test_game_behavior_contract_line_initialize_next_line_ids_fresh)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, speaker.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("new"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-86
FT_TEST(test_game_behavior_contract_line_initialize_next_line_ids_destroyed)
{
    game_dialogue_line owner;
    ft_string speaker;
    ft_string text;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, speaker.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("new"));
    FT_ASSERT_EQ(1, test_guard_destroy(next_line_ids));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, speaker, text, next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-87
FT_TEST(test_game_behavior_contract_line_set_speaker_fresh)
{
    game_dialogue_line owner;
    ft_string speaker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_speaker(speaker);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-88
FT_TEST(test_game_behavior_contract_line_set_speaker_destroyed)
{
    game_dialogue_line owner;
    ft_string speaker;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(speaker));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_speaker(speaker);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-89
FT_TEST(test_game_behavior_contract_line_set_text_fresh)
{
    game_dialogue_line owner;
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_text(text);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-90
FT_TEST(test_game_behavior_contract_line_set_text_destroyed)
{
    game_dialogue_line owner;
    ft_string text;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(text));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_text(text);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-91
FT_TEST(test_game_behavior_contract_line_set_next_line_ids_fresh)
{
    game_dialogue_line owner;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_next_line_ids(next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-92
FT_TEST(test_game_behavior_contract_line_set_next_line_ids_destroyed)
{
    game_dialogue_line owner;
    ft_vector<int32_t> next_line_ids;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_line_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(next_line_ids));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_next_line_ids(next_line_ids);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_line_id());
    return (1);
}

// GBED-93
FT_TEST(test_game_behavior_contract_script_initialize_title_fresh)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, summary.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-94
FT_TEST(test_game_behavior_contract_script_initialize_title_destroyed)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, summary.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(title));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-95
FT_TEST(test_game_behavior_contract_script_initialize_summary_fresh)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, title.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-96
FT_TEST(test_game_behavior_contract_script_initialize_summary_destroyed)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, title.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(summary));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-97
FT_TEST(test_game_behavior_contract_script_initialize_lines_fresh)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, title.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, summary.initialize("new"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-98
FT_TEST(test_game_behavior_contract_script_initialize_lines_destroyed)
{
    game_dialogue_script owner;
    ft_string title;
    ft_string summary;
    ft_vector<game_dialogue_line> lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, title.initialize("new"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, summary.initialize("new"));
    FT_ASSERT_EQ(1, test_guard_destroy(lines));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(42, title, summary, 5, lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-99
FT_TEST(test_game_behavior_contract_script_set_title_fresh)
{
    game_dialogue_script owner;
    ft_string title;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_title(title);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-100
FT_TEST(test_game_behavior_contract_script_set_title_destroyed)
{
    game_dialogue_script owner;
    ft_string title;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(title));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_title(title);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-101
FT_TEST(test_game_behavior_contract_script_set_summary_fresh)
{
    game_dialogue_script owner;
    ft_string summary;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_summary(summary);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-102
FT_TEST(test_game_behavior_contract_script_set_summary_destroyed)
{
    game_dialogue_script owner;
    ft_string summary;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(summary));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_summary(summary);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-103
FT_TEST(test_game_behavior_contract_script_set_lines_fresh)
{
    game_dialogue_script owner;
    ft_vector<ft_sharedptr<game_dialogue_line> > lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_lines(lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}

// GBED-104
FT_TEST(test_game_behavior_contract_script_set_lines_destroyed)
{
    game_dialogue_script owner;
    ft_vector<ft_sharedptr<game_dialogue_line> > lines;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_script_id(27);
    FT_ASSERT_EQ(1, test_guard_destroy(lines));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_lines(lines);
        return ;
    }));
    FT_ASSERT_EQ(27, owner.get_script_id());
    return (1);
}
