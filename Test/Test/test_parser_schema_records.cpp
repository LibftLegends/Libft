#include "test_parser_dom_fixture.hpp"

// PSRL-15
FT_TEST(test_parser_rule_copy)
{
    ft_dom_schema_rule source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    source.type = FT_DOM_NODE_ELEMENT;
    source.required = FT_TRUE;
    const auto *bytes = source.path.c_str();
    ft_dom_schema_rule dest;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("child", dest.path.c_str()));
    FT_ASSERT_EQ(FT_DOM_NODE_ELEMENT, dest.type);
    FT_ASSERT(dest.required);
    FT_ASSERT(bytes != dest.path.c_str());
    return (1);
}

// PSRL-16
FT_TEST(test_parser_rule_move)
{
    ft_dom_schema_rule source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    source.type = FT_DOM_NODE_ELEMENT;
    source.required = FT_TRUE;
    const auto *bytes = source.path.c_str();
    ft_dom_schema_rule dest;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(ft_move(source)));
    FT_ASSERT_EQ(0, ft_strcmp("child", dest.path.c_str()));
    FT_ASSERT_EQ(FT_DOM_NODE_ELEMENT, dest.type);
    FT_ASSERT(dest.required);
    FT_ASSERT(bytes == dest.path.c_str());
    return (1);
}

// PSRL-17
FT_TEST(test_parser_rule_destroy)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_schema_rule source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    source.type = FT_DOM_NODE_ELEMENT;
    source.required = FT_TRUE;
    FT_ASSERT(heap.control.allocation_slots > 0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!source.required && !source.path.is_initialised());
    FT_ASSERT_EQ(FT_DOM_NODE_NULL, source.type);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSRL-18
FT_TEST(test_parser_validation_error_copy)
{
    ft_dom_validation_error source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.message.initialize("invalid"));
    ft_dom_validation_error dest;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("child", dest.path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", dest.message.c_str()));
    FT_ASSERT(source.path.c_str() != dest.path.c_str());
    FT_ASSERT(source.message.c_str() != dest.message.c_str());
    return (1);
}

// PSRL-19
FT_TEST(test_parser_validation_error_destroy)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_error source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.message.initialize("invalid"));
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(!source.path.is_initialised() && !source.message.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// PSF-11
FT_TEST(test_parser_validation_error_fail_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_error source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.message.initialize("invalid"));
    ft_dom_validation_error dest;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, dest.initialize(source));
    FT_ASSERT_EQ(11U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!dest.path.is_initialised() && !dest.message.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("child", dest.path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", dest.message.c_str()));
    FT_ASSERT(source.path.c_str() != dest.path.c_str());
    FT_ASSERT(source.message.c_str() != dest.message.c_str());
    return (1);
}

// PSF-12
FT_TEST(test_parser_validation_error_fail_message)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    ft_dom_validation_error source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.path.initialize("child"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.message.initialize("invalid"));
    ft_dom_validation_error dest;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, dest.initialize(source));
    FT_ASSERT_EQ(15U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(!dest.path.is_initialised() && !dest.message.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dest.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("child", dest.path.c_str()));
    FT_ASSERT_EQ(0, ft_strcmp("invalid", dest.message.c_str()));
    FT_ASSERT(source.path.c_str() != dest.path.c_str());
    FT_ASSERT(source.message.c_str() != dest.message.c_str());
    return (1);
}
