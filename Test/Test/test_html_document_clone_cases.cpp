#include "test_html_document_fixture.hpp"

namespace
{
struct clone_injection
{
    test_cma_failure_controller control{};

    int32_t begin(ft_size_t ordinal)
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        if (test_cma_failure_controller_begin(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_fail_on_call(control,
            TEST_CMA_FAILURE_ALLOCATE, ordinal) == FT_ERR_SUCCESS);
    }

    ~clone_injection()
    {
        if (control.active)
            (void)test_cma_failure_controller_end(control);
    }
};

int32_t check_clone_failure(ft_size_t ordinal, ft_size_t size, ft_size_t levels)
{
    html_document source;
    html_document copy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    const char *text = ft_nullptr;
    if (levels == 0U)
        text = "body";
    auto *root = source.create_node("p", text);
    FT_ASSERT(root != ft_nullptr);
    source.append_node(root);
    auto *cursor = root;
    html_node *children[17]{};
    html_node *siblings[17]{};
    if (levels == 0U)
    {
        root->attributes = source.create_attr("id", "main");
        FT_ASSERT(root->attributes != ft_nullptr);
        root->children = source.create_node("b", ft_nullptr);
        FT_ASSERT(root->children != ft_nullptr);
    }
    ft_size_t index = 0;
    while (index < levels)
    {
        cursor->next = source.create_node("s", ft_nullptr);
        FT_ASSERT(cursor->next != ft_nullptr);
        siblings[index] = cursor->next;
        cursor->children = source.create_node("c", ft_nullptr);
        FT_ASSERT(cursor->children != ft_nullptr);
        children[index] = cursor->children;
        cursor = cursor->children;
        ++index;
    }
    auto *original_attr = root->attributes;
    auto *original_child = root->children;
    {
        clone_injection injection;
        FT_ASSERT_EQ(1, injection.begin(ordinal));
        const auto status = copy.initialize(source);
        const auto error = copy.get_error();
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
        FT_ASSERT_EQ(ordinal, injection.control.allocation_attempts);
        FT_ASSERT_EQ(size, injection.control.denied_size);
        FT_ASSERT_EQ(0U, injection.control.allocation_slots);
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copy._initialised_state);
        FT_ASSERT(!copy._root);
    }
    FT_ASSERT(source.get_root() == root);
    FT_ASSERT(root->attributes == original_attr && root->children == original_child);
    FT_ASSERT_STR_EQ("p", root->tag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    auto *cloned = copy.get_root();
    FT_ASSERT(cloned && cloned != root && cloned->tag != root->tag);
    FT_ASSERT_STR_EQ("p", cloned->tag);
    if (!levels)
    {
        FT_ASSERT_STR_EQ("body", root->text);
        FT_ASSERT_STR_EQ("id", original_attr->key);
        FT_ASSERT_STR_EQ("main", original_attr->value);
        FT_ASSERT(cloned->attributes && cloned->attributes != original_attr);
        FT_ASSERT(cloned->children && cloned->children != original_child);
        FT_ASSERT_STR_EQ("main", cloned->attributes->value);
        FT_ASSERT_STR_EQ("b", cloned->children->tag);
    }
    cursor = root;
    index = 0;
    while (index < levels)
    {
        FT_ASSERT(cursor->next == siblings[index] && cursor->children == children[index]);
        FT_ASSERT(cloned->next && cloned->next != cursor->next);
        FT_ASSERT(cloned->children && cloned->children != cursor->children);
        FT_ASSERT_STR_EQ("s", cloned->next->tag);
        FT_ASSERT_STR_EQ("c", cloned->children->tag);
        cursor = cursor->children;
        cloned = cloned->children;
        ++index;
    }
    return (1);
}
}

// HTML-DC-01
FT_TEST(test_html_document_clone_deny_root)
{
    return (check_clone_failure(1U, sizeof(html_node), 0U));
}

// HTML-DC-02
FT_TEST(test_html_document_clone_deny_tag)
{
    return (check_clone_failure(2U, 2U, 0U));
}

// HTML-DC-03
FT_TEST(test_html_document_clone_deny_text)
{
    return (check_clone_failure(3U, 5U, 0U));
}

// HTML-DC-04
FT_TEST(test_html_document_clone_deny_attribute)
{
    return (check_clone_failure(4U, sizeof(html_attr), 0U));
}

// HTML-DC-05
FT_TEST(test_html_document_clone_deny_key)
{
    return (check_clone_failure(5U, 3U, 0U));
}

// HTML-DC-06
FT_TEST(test_html_document_clone_deny_value)
{
    return (check_clone_failure(6U, 5U, 0U));
}

// HTML-DC-07
FT_TEST(test_html_document_clone_deny_child)
{
    return (check_clone_failure(7U, sizeof(html_node), 0U));
}

// HTML-DC-08
FT_TEST(test_html_document_clone_deny_sibling)
{
    return (check_clone_failure(5U, sizeof(html_node), 1U));
}

// HTML-DC-09
FT_TEST(test_html_document_clone_deny_second_growth)
{
    return (check_clone_failure(36U, 32U * 2U * sizeof(html_node *), 17U));
}
