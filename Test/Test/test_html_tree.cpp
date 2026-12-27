#include "../test_internal.hpp"
#include "test_cma_failure_injection.hpp"
#include "../../Modules/HTML/html_parser.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

namespace
{
struct html_fixture
{
    test_cma_failure_controller control{};
    html_node *root = ft_nullptr;
    html_node *nested = ft_nullptr;
    html_node *later = ft_nullptr;

    int32_t begin()
    {
        if (test_cma_failure_controller_initialize(control) != FT_ERR_SUCCESS)
            return (0);
        return (test_cma_failure_controller_begin(control) == FT_ERR_SUCCESS);
    }

    static ft_bool attach(html_node *node, const char *key, const char *value)
    {
        auto *attribute = html_create_attr(key, value);
        if (!attribute)
            return (FT_FALSE);
        html_add_attr(node, attribute);
        return (FT_TRUE);
    }

    int32_t tree()
    {
        if (!begin())
            return (0);
        root = html_create_node("section", "outer");
        nested = html_create_node("span", "exact text");
        later = html_create_node("span", "later");
        if (!root || !nested || !later)
            return (0);
        html_add_child(root, nested);
        html_append_node(&root, later);
        return (attach(nested, "id", "main") && attach(nested, "class", "note")
            && attach(nested, "label", "a=b") && attach(nested, "empty", "")
            && attach(nested, "role", "item") && attach(later, "role", "item"));
    }

    int32_t release()
    {
        html_free_nodes(root);
        root = ft_nullptr;
        return (control.allocation_slots == 0U);
    }

    ~html_fixture()
    {
        if (control.active)
        {
            if (root)
                html_free_nodes(root);
            (void)test_cma_failure_controller_end(control);
        }
    }
};
}

// HTML-SL-01
FT_TEST(test_html_tree_tag_child)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    fixture.root->next = ft_nullptr;
    html_free_nodes(fixture.later);
    FT_ASSERT(html_find_by_tag(fixture.root, "span") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-02
FT_TEST(test_html_tree_tag_preorder)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_tag(fixture.root, "span") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-03
FT_TEST(test_html_tree_tag_case)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_tag(fixture.root, "SPAN") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-04
FT_TEST(test_html_tree_tag_null)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_tag(fixture.root, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-05
FT_TEST(test_html_tree_tag_empty_tree)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_tag(ft_nullptr, "span") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-06
FT_TEST(test_html_tree_attr_nested)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_attr(fixture.root, "id", "main") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-07
FT_TEST(test_html_tree_attr_present)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_attr(fixture.root, "role", ft_nullptr) == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-08
FT_TEST(test_html_tree_attr_mismatch)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_attr(fixture.root, "id", "mai") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-09
FT_TEST(test_html_tree_attr_null)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_attr(fixture.root, ft_nullptr, "main") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-10
FT_TEST(test_html_tree_attr_empty_tree)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_attr(ft_nullptr, "id", "main") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-11
FT_TEST(test_html_tree_text_exact)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_text(fixture.root, "exact text") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-12
FT_TEST(test_html_tree_text_prefix)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_text(fixture.root, "exact") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-13
FT_TEST(test_html_tree_text_null)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_text(fixture.root, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-14
FT_TEST(test_html_tree_text_empty_tree)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_text(ft_nullptr, "exact text") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-15
FT_TEST(test_html_tree_count_levels)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.root = html_create_node("p", ft_nullptr);
    FT_ASSERT(fixture.root != ft_nullptr);
    auto *branch = html_create_node("div", ft_nullptr);
    FT_ASSERT(branch != ft_nullptr);
    html_add_child(fixture.root, branch);
    html_add_child(branch, html_create_node("p", ft_nullptr));
    html_append_node(&fixture.root, html_create_node("p", ft_nullptr));
    FT_ASSERT_EQ(3U, html_count_nodes_by_tag(fixture.root, "p"));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-16
FT_TEST(test_html_tree_count_absent)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT_EQ(0U, html_count_nodes_by_tag(fixture.root, "aside"));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-17
FT_TEST(test_html_tree_count_null_name)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT_EQ(0U, html_count_nodes_by_tag(fixture.root, ft_nullptr));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-18
FT_TEST(test_html_tree_count_null_tree)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT_EQ(0U, html_count_nodes_by_tag(ft_nullptr, "span"));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-19
FT_TEST(test_html_tree_query_tag)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_query_selector(fixture.root, "span") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-20
FT_TEST(test_html_tree_query_id)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_query_selector(fixture.root, "#main") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-21
FT_TEST(test_html_tree_query_class)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_query_selector(fixture.root, ".note") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-22
FT_TEST(test_html_tree_query_null)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_query_selector(fixture.root, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-23
FT_TEST(test_html_tree_query_empty)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_query_selector(fixture.root, "") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-24
FT_TEST(test_html_tree_find_tag)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "span") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-25
FT_TEST(test_html_tree_find_id)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "#main") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-26
FT_TEST(test_html_tree_find_class)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, ".note") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-27
FT_TEST(test_html_tree_find_null)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-28
FT_TEST(test_html_tree_find_empty)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-29
FT_TEST(test_html_tree_selector_null_tree)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(ft_nullptr, "[id]") == ft_nullptr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-30
FT_TEST(test_html_tree_selector_unquoted)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "[id=main]") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-31
FT_TEST(test_html_tree_selector_empty_value)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "[empty=\"\"]") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-32
FT_TEST(test_html_tree_selector_order)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "[role=item]") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-SL-33
FT_TEST(test_html_tree_selector_equals)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(html_find_by_selector(fixture.root, "[label=\"a=b\"]") == fixture.nested);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-01
FT_TEST(test_html_tree_node_no_tag)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    FT_ASSERT(html_create_node(ft_nullptr, "text") == ft_nullptr);
    FT_ASSERT_EQ(0U, fixture.control.allocation_attempts);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-01
FT_TEST(test_html_tree_attr_no_key)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    FT_ASSERT(html_create_attr(ft_nullptr, "value") == ft_nullptr);
    FT_ASSERT_EQ(0U, fixture.control.allocation_attempts);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-02
FT_TEST(test_html_tree_attr_no_value)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    FT_ASSERT(html_create_attr("key", ft_nullptr) == ft_nullptr);
    FT_ASSERT_EQ(0U, fixture.control.allocation_attempts);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-02
FT_TEST(test_html_tree_node_no_text)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    char tag[] = "article";
    fixture.root = html_create_node(tag, ft_nullptr);
    auto *node = fixture.root;
    FT_ASSERT(node != ft_nullptr);
    FT_ASSERT(node->tag != tag);
    FT_ASSERT_EQ(0, std::strcmp(tag, node->tag));
    FT_ASSERT(!node->text && !node->children && !node->attributes && !node->next);
    FT_ASSERT_EQ(2U, fixture.control.allocation_slots);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-10
FT_TEST(test_html_tree_deny_node_owner)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 1U);
    auto *failed = html_create_node("span", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(html_node), control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_node("span", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = retry;
    FT_ASSERT_EQ(0, std::strcmp("span", retry->tag));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->text));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-03
FT_TEST(test_html_tree_deny_tag_copy)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 2U);
    auto *failed = html_create_node("span", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(2U, control.allocation_attempts);
    FT_ASSERT_EQ(5U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_node("span", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = retry;
    FT_ASSERT_EQ(0, std::strcmp("span", retry->tag));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->text));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-04
FT_TEST(test_html_tree_deny_text_copy)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 3U);
    auto *failed = html_create_node("span", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(3U, control.allocation_attempts);
    FT_ASSERT_EQ(8U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_node("span", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = retry;
    FT_ASSERT_EQ(0, std::strcmp("span", retry->tag));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->text));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-06
FT_TEST(test_html_tree_deny_attr_owner)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 1U);
    auto *failed = html_create_attr("role", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(html_attr), control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_attr("role", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = html_create_node("main", ft_nullptr);
    FT_ASSERT(fixture.root != ft_nullptr);
    html_add_attr(fixture.root, retry);
    FT_ASSERT_EQ(0, std::strcmp("role", retry->key));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-03
FT_TEST(test_html_tree_deny_key_copy)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 2U);
    auto *failed = html_create_attr("role", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(2U, control.allocation_attempts);
    FT_ASSERT_EQ(5U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_attr("role", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = html_create_node("main", ft_nullptr);
    FT_ASSERT(fixture.root != ft_nullptr);
    html_add_attr(fixture.root, retry);
    FT_ASSERT_EQ(0, std::strcmp("role", retry->key));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-04
FT_TEST(test_html_tree_deny_value_copy)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto &control = fixture.control;
    const auto armed = test_cma_failure_controller_fail_on_call(control, TEST_CMA_FAILURE_ALLOCATE, 3U);
    auto *failed = html_create_attr("role", "example");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT(failed == ft_nullptr);
    FT_ASSERT_EQ(3U, control.allocation_attempts);
    FT_ASSERT_EQ(8U, control.denied_size);
    FT_ASSERT_EQ(0U, control.allocation_slots);
    auto *retry = html_create_attr("role", "example");
    FT_ASSERT(retry != ft_nullptr);
    fixture.root = html_create_node("main", ft_nullptr);
    FT_ASSERT(fixture.root != ft_nullptr);
    html_add_attr(fixture.root, retry);
    FT_ASSERT_EQ(0, std::strcmp("role", retry->key));
    FT_ASSERT_EQ(0, std::strcmp("example", retry->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-05
FT_TEST(test_html_tree_free_populated)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(fixture.attach(fixture.root, "lang", "en"));
    FT_ASSERT_EQ(30U, fixture.control.allocation_slots);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-09
FT_TEST(test_html_tree_copy_inputs)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    char tag[] = "tag";
    char text[] = "text";
    fixture.root = html_create_node(tag, text);
    FT_ASSERT(fixture.root != ft_nullptr);
    tag[0] = 'Z';
    text[1] = 'Y';
    FT_ASSERT(fixture.root->tag != tag && fixture.root->text != text);
    FT_ASSERT_EQ(0, std::strcmp("tag", fixture.root->tag));
    FT_ASSERT_EQ(0, std::strcmp("text", fixture.root->text));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-07
FT_TEST(test_html_tree_append_chain)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    fixture.root = html_create_node("a", ft_nullptr);
    auto *second = html_create_node("b", ft_nullptr);
    auto *third = html_create_node("c", ft_nullptr);
    FT_ASSERT(fixture.root && second && third);
    second->next = third;
    html_append_node(&fixture.root, second);
    FT_ASSERT(fixture.root->next == second && second->next == third && !third->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-08
FT_TEST(test_html_tree_no_parent)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *original = fixture.root;
    const auto live = fixture.control.allocation_slots;
    html_add_child(ft_nullptr, original);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == original && original->next == fixture.later);
    FT_ASSERT(original->children == fixture.nested && !fixture.nested->next && !fixture.later->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-11
FT_TEST(test_html_tree_no_child)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *original = fixture.root;
    const auto live = fixture.control.allocation_slots;
    html_add_child(original, ft_nullptr);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == original && original->next == fixture.later);
    FT_ASSERT(original->children == fixture.nested && !fixture.nested->next && !fixture.later->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-12
FT_TEST(test_html_tree_no_head_slot)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *original = fixture.root;
    const auto live = fixture.control.allocation_slots;
    html_append_node(ft_nullptr, original);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == original && original->next == fixture.later);
    FT_ASSERT(original->children == fixture.nested && !fixture.nested->next && !fixture.later->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-13
FT_TEST(test_html_tree_no_append)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *original = fixture.root;
    const auto live = fixture.control.allocation_slots;
    html_append_node(&fixture.root, ft_nullptr);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == original && original->next == fixture.later);
    FT_ASSERT(original->children == fixture.nested && !fixture.nested->next && !fixture.later->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-ND-14
FT_TEST(test_html_tree_first_append)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto *first = html_create_node("a", ft_nullptr);
    FT_ASSERT(first != ft_nullptr);
    html_append_node(&fixture.root, first);
    FT_ASSERT(fixture.root == first && !first->next);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-07
FT_TEST(test_html_tree_attach_no_target)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.begin());
    auto *attr = html_create_attr("key", "value");
    FT_ASSERT(attr != ft_nullptr);
    html_add_attr(ft_nullptr, attr);
    FT_ASSERT_EQ(3U, fixture.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp("key", attr->key));
    FT_ASSERT_EQ(0, std::strcmp("value", attr->value));
    FT_ASSERT(!attr->next);
    fixture.root = html_create_node("a", ft_nullptr);
    FT_ASSERT(fixture.root != ft_nullptr);
    html_add_attr(fixture.root, attr);
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-08
FT_TEST(test_html_tree_add_missing)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *first = fixture.nested->attributes;
    auto *second = first->next;
    const auto live = fixture.control.allocation_slots;
    const auto attempts = fixture.control.allocation_attempts;
    html_add_attr(fixture.nested, ft_nullptr);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT_EQ(attempts, fixture.control.allocation_attempts);
    FT_ASSERT(fixture.nested->attributes == first && first->next == second);
    FT_ASSERT_EQ(0, std::strcmp("id", first->key));
    FT_ASSERT_EQ(0, std::strcmp("class", second->key));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-09
FT_TEST(test_html_tree_remove_no_target)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *first = fixture.nested->attributes;
    auto *second = first->next;
    const auto live = fixture.control.allocation_slots;
    const auto attempts = fixture.control.allocation_attempts;
    html_remove_attr(ft_nullptr, "id");
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT_EQ(attempts, fixture.control.allocation_attempts);
    FT_ASSERT(fixture.nested->attributes == first && first->next == second);
    FT_ASSERT_EQ(0, std::strcmp("id", first->key));
    FT_ASSERT_EQ(0, std::strcmp("class", second->key));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-10
FT_TEST(test_html_tree_remove_no_key)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *first = fixture.nested->attributes;
    auto *second = first->next;
    const auto live = fixture.control.allocation_slots;
    const auto attempts = fixture.control.allocation_attempts;
    html_remove_attr(fixture.nested, ft_nullptr);
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT_EQ(attempts, fixture.control.allocation_attempts);
    FT_ASSERT(fixture.nested->attributes == first && first->next == second);
    FT_ASSERT_EQ(0, std::strcmp("id", first->key));
    FT_ASSERT_EQ(0, std::strcmp("class", second->key));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-AT-11
FT_TEST(test_html_tree_remove_absent)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    auto *first = fixture.nested->attributes;
    auto *second = first->next;
    const auto live = fixture.control.allocation_slots;
    const auto attempts = fixture.control.allocation_attempts;
    html_remove_attr(fixture.nested, "absent");
    FT_ASSERT_EQ(live, fixture.control.allocation_slots);
    FT_ASSERT_EQ(attempts, fixture.control.allocation_attempts);
    FT_ASSERT(fixture.nested->attributes == first && first->next == second);
    FT_ASSERT_EQ(0, std::strcmp("id", first->key));
    FT_ASSERT_EQ(0, std::strcmp("class", second->key));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-RM-01
FT_TEST(test_html_tree_remove_tag)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(fixture.attach(fixture.root, "lang", "en"));
    FT_ASSERT_EQ(30U, fixture.control.allocation_slots);
    html_remove_nodes_by_tag(&fixture.root, "section");
    FT_ASSERT_EQ(6U, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == fixture.later && !fixture.root->next);
    FT_ASSERT_EQ(0, std::strcmp("later", fixture.root->text));
    FT_ASSERT_EQ(0, std::strcmp("item", fixture.root->attributes->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-RM-02
FT_TEST(test_html_tree_remove_attr)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(fixture.attach(fixture.root, "lang", "en"));
    FT_ASSERT_EQ(30U, fixture.control.allocation_slots);
    html_remove_nodes_by_attr(&fixture.root, "lang", "en");
    FT_ASSERT_EQ(6U, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == fixture.later && !fixture.root->next);
    FT_ASSERT_EQ(0, std::strcmp("later", fixture.root->text));
    FT_ASSERT_EQ(0, std::strcmp("item", fixture.root->attributes->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}

// HTML-RM-03
FT_TEST(test_html_tree_remove_text)
{
    html_fixture fixture;
    FT_ASSERT_EQ(1, fixture.tree());
    FT_ASSERT(fixture.attach(fixture.root, "lang", "en"));
    FT_ASSERT_EQ(30U, fixture.control.allocation_slots);
    html_remove_nodes_by_text(&fixture.root, "outer");
    FT_ASSERT_EQ(6U, fixture.control.allocation_slots);
    FT_ASSERT(fixture.root == fixture.later && !fixture.root->next);
    FT_ASSERT_EQ(0, std::strcmp("later", fixture.root->text));
    FT_ASSERT_EQ(0, std::strcmp("item", fixture.root->attributes->value));
    FT_ASSERT_EQ(1, fixture.release());
    return (1);
}
