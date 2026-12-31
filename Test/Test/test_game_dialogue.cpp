#include "../test_internal.hpp"
#include "../../Modules/Game/game_dialogue_line.hpp"
#include "../../Modules/Game/game_dialogue_script.hpp"
#include "../../Modules/Game/game_behavior_action.hpp"
#include "../../Modules/Template/vector.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_game_dialogue_line_property_updates)
{
    ft_vector<int> next_ids;
    game_dialogue_line line;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_ids.push_back(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_ids.push_back(5));

    ft_string empty_speaker;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty_speaker.initialize(""));
    ft_string empty_text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty_text.initialize(""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.initialize(0, empty_speaker, empty_text, next_ids));

    line.set_line_id(8);
    ft_string guide;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guide.initialize("guide"));
    line.set_speaker(guide);
    ft_string step_text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step_text.initialize("step"));
    line.set_text(step_text);
    line.set_next_line_ids(next_ids);

    FT_ASSERT_EQ(8, line.get_line_id());
    FT_ASSERT_STR_EQ("guide", line.get_speaker().c_str());
    FT_ASSERT_EQ(2U, line.get_next_line_ids().size());

    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_ids.push_back(11));
    line.set_next_line_ids(next_ids);
    FT_ASSERT_EQ(3U, line.get_next_line_ids().size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, line.get_error());
    return (1);
}

FT_TEST(test_game_dialogue_script_line_management)
{
    ft_vector<int> next_ids;
    ft_vector<ft_sharedptr<game_dialogue_line>> lines;
    ft_sharedptr<game_dialogue_line> first_line(new (std::nothrow) game_dialogue_line());
    FT_ASSERT(first_line.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next_ids.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.initialize());
    ft_string npc;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, npc.initialize("npc"));
    ft_string intro;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, intro.initialize("intro"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_line->initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first_line->initialize(10, npc,
        intro, next_ids));

    FT_ASSERT_EQ(FT_ERR_SUCCESS, lines.push_back(first_line));
    game_dialogue_script script;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, script.initialize());
    script.set_script_id(5);
    ft_string quest;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, quest.initialize("quest"));
    ft_string start;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, start.initialize("start"));
    script.set_title(quest);
    script.set_summary(start);
    script.set_start_line_id(10);
    script.set_lines(lines);

    const ft_vector<ft_sharedptr<game_dialogue_line>> &script_lines = script.get_lines();
    FT_ASSERT_EQ(1U, script_lines.size());
    FT_ASSERT(script_lines[0].get() != ft_nullptr);
    FT_ASSERT_EQ(10, script_lines[0]->get_line_id());
    return (1);
}

FT_TEST(test_game_behavior_action_move_assignment_resets_source)
{
    game_behavior_action source;
    game_behavior_action destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(6, 0.5, 1.25));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));

    FT_ASSERT_EQ(6, destination.get_action_id());
    FT_ASSERT_DOUBLE_EQ(0.5, destination.get_weight());
    FT_ASSERT_DOUBLE_EQ(1.25, destination.get_cooldown_seconds());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0, source._action_id);
    FT_ASSERT_DOUBLE_EQ(0.0, source._weight);
    FT_ASSERT_DOUBLE_EQ(0.0, source._cooldown_seconds);
    return (1);
}
