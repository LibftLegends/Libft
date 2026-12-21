#include "test_xml_failure_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

// Ordinals include the two attribute map arrays and its mutex. A plain
// node occupies seven allocation slots before text, attributes or children.
static const char NINE_CHILDREN[] = "<root><a/><b/><c/><d/><e/><f/><g/><h/><i/></root>";

FT_TEST(test_xml_allocation_attribute_storage)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 2, 10 * sizeof(ft_pair<char *, char *>)));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_flags)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 3, 10));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_mutex)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 4, sizeof(pt_recursive_mutex)));
    return (1);
}

FT_TEST(test_xml_allocation_full_name)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 5, 5));
    return (1);
}

FT_TEST(test_xml_allocation_prefix)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<pre:root xmlns:pre='urn:value'/>", 6, 4));
    return (1);
}

FT_TEST(test_xml_allocation_local_name)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 6, 5));
    return (1);
}

FT_TEST(test_xml_allocation_qualified_local_name)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<pre:root xmlns:pre='urn:value'/>", 7, 5));
    return (1);
}

FT_TEST(test_xml_allocation_node_mutex)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 7, sizeof(pt_recursive_mutex)));
    return (1);
}

FT_TEST(test_xml_allocation_native_node_mutex)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root/>", 7, sizeof(pt_recursive_mutex), FT_TRUE));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_key)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root key='value'/>", 8, 4));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_value)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root key='value'/>", 9, 6));
    return (1);
}

FT_TEST(test_xml_allocation_binding)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<pre:root xmlns:pre='urn:value'/>", 11, 4 * sizeof(void *)));
    return (1);
}

FT_TEST(test_xml_allocation_binding_prefix)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<pre:root xmlns:pre='urn:value'/>", 12, 4));
    return (1);
}

FT_TEST(test_xml_allocation_binding_uri)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<pre:root xmlns:pre='urn:value'/>", 13, 10));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_growth)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root a='01' b='02' c='03' d='04' e='05' f='06'/>", 20, 20 * sizeof(ft_pair<char *, char *>)));
    return (1);
}

FT_TEST(test_xml_allocation_attribute_flags_growth)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root a='01' b='02' c='03' d='04' e='05' f='06'/>", 21, 20));
    return (1);
}

FT_TEST(test_xml_allocation_child_vector_growth)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        NINE_CHILDREN, 71, 16 * sizeof(xml_node *)));
    return (1);
}

FT_TEST(test_xml_allocation_text)
{
    FT_ASSERT_EQ(1, check_xml_parse_allocation(
        "<root>example text</root>", 8, 13));
    return (1);
}

static int32_t check_xml_clone_denial(const char *text, ft_size_t call,
    ft_size_t size, ft_bool synchronize, ft_bool native)
{
    xml_document source;
    xml_document copy;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.load_from_string(text));
    if (synchronize)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const xml_node *original = source.get_root();
    FT_ASSERT_EQ(1, check_xml_allocation(call, size, [&]()
    {
        return (copy.initialize(source));
    }, native));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, copy.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, copy._initialised_state);
    FT_ASSERT(!copy._root && !copy._mutex);
    FT_ASSERT(source.get_root() == original);
    FT_ASSERT_EQ(0, std::strcmp(original->name, "root"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.initialize(source));
    FT_ASSERT(copy.get_root() && copy.get_root() != original);
    FT_ASSERT_EQ(synchronize, copy.is_thread_safe());
    return (1);
}

FT_TEST(test_xml_clone_denial_attribute_key)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        "<root key='value'/>", 7, 4, FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_xml_clone_denial_attribute_value)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        "<root key='value'/>", 8, 6, FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_xml_clone_denial_reserve)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        NINE_CHILDREN, 7, 9 * sizeof(xml_node *), FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_xml_clone_denial_node_mutex)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        "<root/>", 7, sizeof(pt_recursive_mutex), FT_FALSE, FT_FALSE));
    return (1);
}

FT_TEST(test_xml_clone_denial_document_mutex)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        "<root/>", 8, sizeof(pt_recursive_mutex), FT_TRUE, FT_FALSE));
    return (1);
}

FT_TEST(test_xml_clone_denial_native_document_mutex)
{
    FT_ASSERT_EQ(1, check_xml_clone_denial(
        "<root/>", 8, sizeof(pt_recursive_mutex), FT_TRUE, FT_TRUE));
    return (1);
}

FT_TEST(test_xml_document_mutex_denial_native)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x/>"));
    const xml_node *original = document.get_root();
    FT_ASSERT_EQ(1, check_xml_allocation(1, sizeof(pt_recursive_mutex), [&]()
    {
        return (document.enable_thread_safety());
    }, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, document.get_error());
    FT_ASSERT(document._mutex == ft_nullptr && document.get_root() == original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    return (1);
}

FT_TEST(test_xml_standalone_mutex_denial_native)
{
    xml_node node;

    FT_ASSERT_EQ(1, check_xml_allocation(1, sizeof(pt_recursive_mutex), [&]()
    {
        return (xml_node_prepare_thread_safety(&node));
    }, FT_TRUE));
    FT_ASSERT(node.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_prepare_thread_safety(&node));
    xml_node_teardown_thread_safety(&node);
    return (1);
}

FT_TEST(test_xml_document_mutex_denial_outer)
{
    xml_document document;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.load_from_string("<x/>"));
    const xml_node *original = document.get_root();
    FT_ASSERT_EQ(1, check_xml_allocation(1, sizeof(pt_recursive_mutex), [&]()
    {
        return (document.enable_thread_safety());
    }, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, document.get_error());
    FT_ASSERT(document._mutex == ft_nullptr && document.get_root() == original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, document.enable_thread_safety());
    return (1);
}

FT_TEST(test_xml_standalone_mutex_denial_outer)
{
    xml_node node;

    FT_ASSERT_EQ(1, check_xml_allocation(1, sizeof(pt_recursive_mutex), [&]()
    {
        return (xml_node_prepare_thread_safety(&node));
    }, FT_FALSE));
    FT_ASSERT(node.mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, xml_node_prepare_thread_safety(&node));
    xml_node_teardown_thread_safety(&node);
    return (1);
}
#endif
