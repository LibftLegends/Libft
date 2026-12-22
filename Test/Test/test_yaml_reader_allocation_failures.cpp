#include "test_yaml_failure_fixture.hpp"

static int32_t check_yaml_parse_failure(const char *text, ft_size_t call,
    ft_size_t request)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(text));
    FT_ASSERT_EQ(1, check_yaml_denial(call, request, [&]()
    {
        const std::unique_ptr<yaml_value> root(yaml_read_from_string(input));

        return (root.get() == ft_nullptr);
    }));
    const std::unique_ptr<yaml_value> retry(yaml_read_from_string(input));
    FT_ASSERT(retry.get() != ft_nullptr);
    return (1);
}

FT_TEST(test_yaml_reader_denial_root_scalar_buffer)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("value",
        2, 11));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_key)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        2, 9));
    return (1);
}

FT_TEST(test_yaml_reader_denial_second_child)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("- one\n- second\n",
        4, sizeof(yaml_value)));
    return (1);
}

FT_TEST(test_yaml_reader_denial_second_child_text)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("- one\n- second\n",
        5, 13));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_child)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        3, sizeof(yaml_value)));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_value)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        4, 7));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_temporary_key)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        5, 9));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_order_key)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        6, 9));
    return (1);
}

FT_TEST(test_yaml_reader_denial_map_storage)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("name: Ada\n",
        7, sizeof(Pair<ft_string, yaml_value *>)));
    return (1);
}

FT_TEST(test_yaml_reader_denial_list_growth)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("- a\n- b\n- c\n- d\n- e\n- f\n- g\n- h\n- i\n",
        20, 16 * sizeof(yaml_value *)));
    return (1);
}

FT_TEST(test_yaml_reader_denial_key_vector_growth)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("a: b\nc: d\ne: f\ng: h\ni: j\nk: l\nm: n\no: p\nq: r\n",
        50, 16 * sizeof(ft_string)));
    return (1);
}

FT_TEST(test_yaml_reader_denial_ninth_ordered_key)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("a: b\nc: d\ne: f\ng: h\ni: j\nk: l\nm: n\no: p\nq: r\n",
        51, 3));
    return (1);
}

FT_TEST(test_yaml_reader_denial_ninth_map_entry)
{
    FT_ASSERT_EQ(1, check_yaml_parse_failure("a: b\nc: d\ne: f\ng: h\ni: j\nk: l\nm: n\no: p\nq: r\n",
        52, 16 * sizeof(Pair<ft_string, yaml_value *>)));
    return (1);
}

FT_TEST(test_yaml_substr_denial_object)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("first"));
    FT_ASSERT_EQ(1, check_yaml_denial(1, sizeof(ft_string), [&]()
    {
        const std::unique_ptr<ft_string> result(yaml_substr(input, 0, 3));

        return (result.get() == ft_nullptr);
    }));
    const std::unique_ptr<ft_string> retry(yaml_substr(input, 0, 3));
    FT_ASSERT(retry && std::strcmp(retry->c_str(), "fir") == 0);
    return (1);
}

FT_TEST(test_yaml_substr_denial_buffer)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("first"));
    FT_ASSERT_EQ(1, check_yaml_denial(2, 7, [&]()
    {
        const std::unique_ptr<ft_string> result(yaml_substr(input, 0, 3));

        return (result.get() == ft_nullptr);
    }));
    const std::unique_ptr<ft_string> retry(yaml_substr(input, 0, 3));
    FT_ASSERT(retry && std::strcmp(retry->c_str(), "fir") == 0);
    return (1);
}

FT_TEST(test_yaml_split_denial_vector_growth)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("\n\n\n\n\n\n\n\n\n"));
    FT_ASSERT_EQ(1, check_yaml_denial(1, 16 * sizeof(ft_string), [&]()
    {
        ft_vector<ft_string> lines;
        const int32_t status = yaml_split_lines(input, lines);

        return (status == FT_ERR_NO_MEMORY && lines.size() == 8
            && lines[0].size() == 0 && lines[7].size() == 0);
    }));
    return (1);
}

FT_TEST(test_yaml_split_denial_second_line)
{
    ft_string input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize("first\nsecond\n"));
    FT_ASSERT_EQ(1, check_yaml_denial(2, 13, [&]()
    {
        ft_vector<ft_string> lines;
        const int32_t status = yaml_split_lines(input, lines);

        return (status == FT_ERR_NO_MEMORY && lines.size() == 1
            && std::strcmp(lines[0].c_str(), "first") == 0);
    }));
    return (1);
}
