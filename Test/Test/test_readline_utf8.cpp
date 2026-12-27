#include "../test_internal.hpp"
#include "../../Modules/ReadLine/readline_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_readline_utf8_measures_cursor_and_full_line_together)
{
    char line[] = "Ae\xCC\x81\xE4\xB8\xAD\t\x7F\xFF" "B";
    constexpr int32_t expected_columns[] = {0, 1, 2, 3, 2, 3, 4, 4, 4, 4, 5, 6};
    constexpr int32_t LINE_LENGTH = sizeof(line) - 1;
    readline_state_t state;
    state.buffer = line;
    int32_t position = 0;
    while (position <= LINE_LENGTH)
    {
        state.position = position;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_update_display_metrics(&state));
        FT_ASSERT_EQ(expected_columns[position], state.display_pos);
        FT_ASSERT_EQ(6, state.prev_display_columns);
        FT_ASSERT_EQ(LINE_LENGTH, state.prev_buffer_length);
        ++position;
    }
    state.position = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_update_display_metrics(&state));
    FT_ASSERT_EQ(0, state.position);
    FT_ASSERT_EQ(0, state.display_pos);
    state.position = LINE_LENGTH + 10;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_update_display_metrics(&state));
    FT_ASSERT_EQ(LINE_LENGTH, state.position);
    FT_ASSERT_EQ(6, state.display_pos);
    int32_t columns = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns(line, &columns));
    FT_ASSERT_EQ(6, columns);
    return (1);
}

FT_TEST(test_readline_utf8_navigation_preserves_combining_and_invalid_byte_boundaries)
{
    const char line[] = "Ae\xCC\x81\xFF" "B";
    int32_t start = 0;
    int32_t end = 0;
    int32_t columns = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_next_grapheme(line, 1, &start, &end, &columns));
    FT_ASSERT_EQ(1, start);
    FT_ASSERT_EQ(4, end);
    FT_ASSERT_EQ(1, columns);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_previous_grapheme(line, 4, &start, &end, &columns));
    FT_ASSERT_EQ(1, start);
    FT_ASSERT_EQ(4, end);
    FT_ASSERT_EQ(1, columns);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_next_grapheme(line, 2, &start, &end, &columns));
    FT_ASSERT_EQ(4, start);
    FT_ASSERT_EQ(5, end);
    FT_ASSERT_EQ(1, columns);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, rl_utf8_find_previous_grapheme("", 1, &start, &end, &columns));
    return (1);
}

FT_TEST(test_readline_utf8_cursor_skips_ascii_prefix_without_crossing_combining_marks)
{
    const char line[] = "\xFF" "A\tBe\xCC\x81" "Z";
    int32_t start = 0;
    int32_t end = 0;
    int32_t width = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_previous_grapheme(line, 3, &start, &end, &width));
    FT_ASSERT_EQ(2, start);
    FT_ASSERT_EQ(3, end);
    FT_ASSERT_EQ(0, width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_next_grapheme(line, 4, &start, &end, &width));
    FT_ASSERT_EQ(4, start);
    FT_ASSERT_EQ(7, end);
    FT_ASSERT_EQ(1, width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_previous_grapheme(line, 7, &start, &end, &width));
    FT_ASSERT_EQ(4, start);
    FT_ASSERT_EQ(7, end);
    FT_ASSERT_EQ(1, width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_previous_grapheme(line, 6, &start, &end, &width));
    FT_ASSERT_EQ(5, start);
    FT_ASSERT_EQ(6, end);
    FT_ASSERT_EQ(1, width);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_previous_grapheme(line, 99, &start, &end, &width));
    FT_ASSERT_EQ(7, start);
    FT_ASSERT_EQ(8, end);
    FT_ASSERT_EQ(1, width);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, rl_utf8_find_next_grapheme(line, 8, &start, &end, &width));
    return (1);
}

// RDU-01
FT_TEST(test_readline_utf8_width_u1100)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xE1\x84\x80" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-02
FT_TEST(test_readline_utf8_width_u1f600)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xF0\x9F\x98\x80" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-03
FT_TEST(test_readline_utf8_width_u0085)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xC2\x85" "B", &columns));
    FT_ASSERT_EQ(2, columns);
    return (1);
}

// RDU-12
FT_TEST(test_readline_utf8_width_u2329)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xE2\x8C\xA9" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-13
FT_TEST(test_readline_utf8_width_uac00)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEA\xB0\x80" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-14
FT_TEST(test_readline_utf8_width_uf900)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEF\xA4\x80" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-15
FT_TEST(test_readline_utf8_width_ufe10)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEF\xB8\x90" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-16
FT_TEST(test_readline_utf8_width_ufe30)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEF\xB8\xB0" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-17
FT_TEST(test_readline_utf8_width_uff10)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEF\xBC\x90" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-18
FT_TEST(test_readline_utf8_width_uffe0)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xEF\xBF\xA0" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-19
FT_TEST(test_readline_utf8_width_u1f9d0)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xF0\x9F\xA7\x90" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-20
FT_TEST(test_readline_utf8_width_u20000)
{
    int32_t columns = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_compute_columns("A\xF0\xA0\x80\x80" "B", &columns));
    FT_ASSERT_EQ(4, columns);
    return (1);
}

// RDU-28
FT_TEST(test_readline_utf8_columns_null_input)
{
    int32_t columns = 17;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_compute_columns(ft_nullptr, &columns));
    FT_ASSERT_EQ(17, columns);
    return (1);
}

// RDU-29
FT_TEST(test_readline_utf8_columns_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_compute_columns("a", ft_nullptr));
    return (1);
}

// RDU-30
FT_TEST(test_readline_utf8_metrics_null_state)
{
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_update_display_metrics(ft_nullptr));
    return (1);
}

// RDU-31
FT_TEST(test_readline_utf8_metrics_missing_buffer)
{
    readline_state_t state;
    FT_ASSERT(state.buffer == ft_nullptr);
    state.position = 2;
    state.prev_buffer_length = 9;
    state.display_pos = 3;
    state.prev_display_columns = 11;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_update_display_metrics(&state));
    FT_ASSERT_EQ(2, state.position);
    FT_ASSERT_EQ(9, state.prev_buffer_length);
    FT_ASSERT_EQ(3, state.display_pos);
    FT_ASSERT_EQ(11, state.prev_display_columns);
    return (1);
}

// RDU-32
FT_TEST(test_readline_utf8_previous_null_buffer)
{
    int32_t start = 11;
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_previous_grapheme(
        ft_nullptr, 1, &start, &end, &width));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(12, end);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-33
FT_TEST(test_readline_utf8_previous_null_start)
{
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_previous_grapheme(
        "a", 1, ft_nullptr, &end, &width));
    FT_ASSERT_EQ(12, end);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-34
FT_TEST(test_readline_utf8_previous_null_end)
{
    int32_t start = 11;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_previous_grapheme(
        "a", 1, &start, ft_nullptr, &width));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-35
FT_TEST(test_readline_utf8_previous_null_width)
{
    int32_t start = 11;
    int32_t end = 12;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_previous_grapheme(
        "a", 1, &start, &end, ft_nullptr));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(12, end);
    return (1);
}

// RDU-36
FT_TEST(test_readline_utf8_next_null_buffer)
{
    int32_t start = 11;
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_next_grapheme(
        ft_nullptr, 0, &start, &end, &width));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(12, end);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-37
FT_TEST(test_readline_utf8_next_null_start)
{
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_next_grapheme(
        "a", 0, ft_nullptr, &end, &width));
    FT_ASSERT_EQ(12, end);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-38
FT_TEST(test_readline_utf8_next_null_end)
{
    int32_t start = 11;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_next_grapheme(
        "a", 0, &start, ft_nullptr, &width));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-39
FT_TEST(test_readline_utf8_next_null_width)
{
    int32_t start = 11;
    int32_t end = 12;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, rl_utf8_find_next_grapheme(
        "a", 0, &start, &end, ft_nullptr));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(12, end);
    return (1);
}

// RDU-40
FT_TEST(test_readline_utf8_previous_at_begin)
{
    int32_t start = 11;
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, rl_utf8_find_previous_grapheme(
        "a", 0, &start, &end, &width));
    FT_ASSERT_EQ(11, start);
    FT_ASSERT_EQ(12, end);
    FT_ASSERT_EQ(13, width);
    return (1);
}

// RDU-41
FT_TEST(test_readline_utf8_next_negative_cursor)
{
    int32_t start = 11;
    int32_t end = 12;
    int32_t width = 13;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_utf8_find_next_grapheme(
        "a", -1, &start, &end, &width));
    FT_ASSERT_EQ(0, start);
    FT_ASSERT_EQ(1, end);
    FT_ASSERT_EQ(1, width);
    return (1);
}
